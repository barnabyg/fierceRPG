#include "VaultCharacter.h"
#include "VaultFareCounter.h"
#include "VaultGameMode.h"
#include "VaultInteraction.h"
#include "VaultInventory.h"
#include "VaultSpeaker.h"
#include "EngineUtils.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "GameFramework/PlayerController.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AVaultCharacter::AVaultCharacter()
{
	Dialogue = CreateDefaultSubobject<UVaultDialogue>(TEXT("Dialogue"));
	CreateHands();
	CreateSounds();
	Inventory = CreateDefaultSubobject<UVaultInventory>(TEXT("Inventory"));
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 120;
	Walk();
}

void AVaultCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
	Super::SetupPlayerInputComponent(Input);
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")) ||
	    FParse::Param(FCommandLine::Get(), TEXT("InteractionRoom")))
		Input->BindKey(EKeys::H, IE_Pressed, this, &AVaultCharacter::FixtureDamage);
	Input->BindAction("Primary", IE_Pressed, this, &AVaultCharacter::StartCharge);
	Input->BindAction("Secondary", IE_Pressed, this, &AVaultCharacter::StartBlock);
	Input->BindAction("Secondary", IE_Released, this, &AVaultCharacter::EndBlock).bExecuteWhenPaused = true;
	Input->BindAction("Primary", IE_Released, this, &AVaultCharacter::Strike);
	Input->BindAction("Draw", IE_Pressed, this, &AVaultCharacter::ToggleDraw);
	Input->BindAction("Inventory", IE_Pressed, this, &AVaultCharacter::ToggleInventory);
	Input->BindAction("CharacterSheet", IE_Pressed, this, &AVaultCharacter::ToggleSheet);
	Input->BindKey(EKeys::Left, IE_Pressed, this, &AVaultCharacter::Lower);
	Input->BindKey(EKeys::Right, IE_Pressed, this, &AVaultCharacter::Raise);
	Input->BindAction("Previous", IE_Pressed, this, &AVaultCharacter::Previous);
	Input->BindAction("Next", IE_Pressed, this, &AVaultCharacter::Next);
	Input->BindAction("Confirm", IE_Pressed, this, &AVaultCharacter::Confirm);
	Input->BindAction("Dismiss", IE_Pressed, this, &AVaultCharacter::Cancel).bExecuteWhenPaused = true;
	Input->BindKey(EKeys::Q, IE_Pressed, this, &AVaultCharacter::QuitPaused).bExecuteWhenPaused = true;
	Input->BindAction("Interact", IE_Pressed, this, &AVaultCharacter::Interact);
	Input->BindAction("Interact", IE_Released, this, &AVaultCharacter::EndInteract);
	Input->BindAxis("Forward", this, &AVaultCharacter::Forward);
	Input->BindAxis("Right", this, &AVaultCharacter::Right);
	Input->BindAxis("Turn", static_cast<APawn*>(this), &APawn::AddControllerYawInput);
	Input->BindAxis("Look", static_cast<APawn*>(this), &APawn::AddControllerPitchInput);
	Input->BindAction("Jump", IE_Pressed, this, &AVaultCharacter::StartJump);
	Input->BindAction("Jump", IE_Released, static_cast<ACharacter*>(this), &ACharacter::StopJumping);
	Input->BindAction("Sprint", IE_Pressed, this, &AVaultCharacter::Sprint);
	Input->BindAction("Sprint", IE_Released, this, &AVaultCharacter::Walk).bExecuteWhenPaused = true;
	Input->BindAction("Crouch", IE_Pressed, this, &AVaultCharacter::Duck);
	Input->BindAction("Crouch", IE_Released, this, &AVaultCharacter::Stand).bExecuteWhenPaused = true;
}

void AVaultCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (FParse::Param(FCommandLine::Get(), TEXT("ChapelRoom")))
		Inventory->Collect({TEXT("Fixture.Sunbrand"), TEXT("Sword"), 1});
	if (FParse::Param(FCommandLine::Get(), TEXT("ResourceRoom")))
		Inventory->Collect({TEXT("Fixture.Tonics"), TEXT("Potion"), 2});
}
void AVaultCharacter::AwardExperience(FName Source, int32 Amount)
{
	if (Amount <= 0 || Source.IsNone() || Record.Experience.Awards.Contains(Source))
		return;
	Record.Experience.Awards.Add(Source);
	const int32 Before = Record.Experience.Level();
	Record.Experience.Gain(Amount);
	if (Record.Experience.Level() > Before)
		NoticeLevelUntil = GetWorld()->GetTimeSeconds() + 3;
}
void AVaultCharacter::Discover(FName Source)
{
	if (Source.IsNone())
		return;
	Record.Discoveries.Add(Source);
	StartAdventures();
}
const FVaultAdventure* AVaultCharacter::CurrentAdventure() const
{
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	return Mode ? VaultAdventure::Current(Mode->Adventures, Record) : nullptr;
}
void AVaultCharacter::CompleteAdventure(FName Id)
{
	if (HasCompleted(Id))
		return;
	Record.Adventures.Add(Id, EVaultAdventureStatus::Complete);
	for (TActorIterator<AVaultFareCounter> Counter(GetWorld()); Counter; ++Counter)
		Counter->Restock();
	// The next one may already have been discovered.
	StartAdventures();
}
void AVaultCharacter::StartAdventures()
{
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (!Mode)
		return;
	for (const auto& Adventure : Mode->Adventures)
		if (HasDiscovered(Adventure.Start) && Record.StatusOf(Adventure) == EVaultAdventureStatus::Available)
			Record.Adventures.Add(Adventure.Id, EVaultAdventureStatus::Active);
}
FVaultCharacterRecord AVaultCharacter::CaptureRecord() const
{
	FVaultCharacterRecord Current = Record;
	Current.Pack = Inventory->Snapshot();
	return Current;
}
void AVaultCharacter::RestoreRecord(const FVaultCharacterRecord& Saved)
{
	Record = Saved;
	Inventory->Restore(Saved.Pack);
	ApplyGloveColour(Record.GloveColour);
	NoticeLevelUntil = 0;
	RiposteUntil = 0;
}
FString AVaultCharacter::LevelNotice() const
{
	return GetWorld()->GetTimeSeconds() < NoticeLevelUntil
	           ? FString::Printf(TEXT("Level %d reached"), Record.Experience.Level())
	           : FString();
}
bool AVaultCharacter::Heal(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || Record.Health >= Record.Attributes.MaxHealth())
		return false;
	Record.Health += FMath::Min(Amount, Record.Attributes.MaxHealth() - Record.Health);
	return true;
}
bool AVaultCharacter::RestoreStamina(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || Record.Stamina >= Record.Attributes.MaxStamina())
		return false;
	Record.Stamina = FMath::Min(Record.Stamina + Amount, static_cast<float>(Record.Attributes.MaxStamina()));
	if (Record.Stamina >= 30)
		Record.bExhausted = false;
	return true;
}
void AVaultCharacter::FixtureDamage()
{
	if (!HasMenu())
		ReceiveImpact(30);
}
void AVaultCharacter::Hurt(int32 Amount)
{
	if (Amount <= 0 || IsDefeated() || IsUnplayed())
		return;
	Record.Health = FMath::Max(0, Record.Health - Amount);
	if (IsDefeated())
	{
		CancelCombat();
		CloseMenu();
		StopJumping();
		GetCharacterMovement()->DisableMovement();
		if (CanRetry())
			GetController()->SetIgnoreLookInput(true);
	}
}
void AVaultCharacter::Forward(float Value)
{
	AddMovementInput(GetActorForwardVector(), Value);
}
void AVaultCharacter::Right(float Value)
{
	AddMovementInput(GetActorRightVector(), Value);
}
bool AVaultCharacter::TrySpendStamina(float Cost)
{
	if (IsDefeated() || !FMath::IsFinite(Cost) || Cost <= 0 || Cost > Record.Stamina)
		return false;
	Record.Stamina -= Cost;
	Record.RecoveryDelay = .65f;
	if (Record.Stamina <= 0)
		Record.bExhausted = true;
	return true;
}
void AVaultCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// Movement ticks before the character. Resume next frame so the first
	// view after dismissal still has the original jump or crouch height.
	if (bMovementHeld && !IsMenuOpen(*Dialogue))
	{
		GetCharacterMovement()->SetComponentTickEnabled(true);
		bMovementHeld = false;
	}
	if (IsDefeated())
		return;
	// A page hides the notice, so keep it until the page has closed.
	if (HasMenu() && !LevelNotice().IsEmpty())
		NoticeLevelUntil += DeltaSeconds;
	AdvanceCombat(DeltaSeconds);
	auto* Movement = GetCharacterMovement();
	const bool Running = bSprintHeld && !HasMenu() && !bIsCrouched && !Record.bExhausted;
	if (Running && Movement->IsMovingOnGround() && GetVelocity().SizeSquared2D() > 1 &&
	    !Movement->GetCurrentAcceleration().IsNearlyZero())
	{
		TrySpendStamina(FMath::Min(Record.Stamina, 40.f * DeltaSeconds));
	}
	else
	{
		const float Rest = FMath::Max(0.f, DeltaSeconds - Record.RecoveryDelay);
		Record.RecoveryDelay = FMath::Max(0.f, Record.RecoveryDelay - DeltaSeconds);
		Record.Stamina = FMath::Min(static_cast<float>(Record.Attributes.MaxStamina()),
		                            Record.Stamina + Record.Build().Recovery() * Rest);
		if (Record.Stamina >= 30)
			Record.bExhausted = false;
	}
	Movement->MaxWalkSpeed = Running && !Record.bExhausted ? 550 : 280;
	if (auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>(); Mode && !IsUnplayed())
		Mode->Autosave.Update(*this);
}
bool AVaultCharacter::IsUnplayed() const
{
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	return Mode && Mode->Title.IsOpen(*this);
}
void AVaultCharacter::Sprint()
{
	bSprintHeld = !HasMenu() && !IsDefeated();
}
void AVaultCharacter::Walk()
{
	bSprintHeld = false;
	GetCharacterMovement()->MaxWalkSpeed = 280;
}
void AVaultCharacter::Duck()
{
	if (!HasMenu() && !IsDefeated())
		Crouch();
}
void AVaultCharacter::Stand()
{
	UnCrouch();
}
bool AVaultCharacter::OpenMenu(IVaultMenu& Menu)
{
	if (IsDefeated() || HasMenu() || !GetController())
		return false;
	CancelCombat();
	ActiveMenu = &Menu;
	Walk();
	GetController()->SetIgnoreMoveInput(true);
	GetController()->SetIgnoreLookInput(true);
	StopJumping();
	ConsumeMovementInputVector();
	return true;
}
void AVaultCharacter::CloseMenu()
{
	if (!HasMenu())
		return;
	ActiveMenu = nullptr;
	PortraitEnd = -1;
	if (auto* OwnerController = GetController())
	{
		OwnerController->SetIgnoreMoveInput(false);
		OwnerController->SetIgnoreLookInput(false);
	}
}
void AVaultCharacter::ToggleDraw()
{
	if (!HasMenu() && !IsDefeated())
	{
		CancelCombat();
		Inventory->ToggleDraw();
	}
}
void AVaultCharacter::SpendPoint(EVaultAttribute Attribute)
{
	if (IsDefeated() || Record.Experience.Pending <= 0)
		return;
	--Record.Experience.Pending;
	Record.Attributes = Record.Attributes.With(Attribute);
	if (Attribute == EVaultAttribute::Vigour)
		Heal(Record.Attributes.MaxHealth());
	else if (Attribute == EVaultAttribute::Endurance)
		RestoreStamina(Record.Attributes.MaxStamina());
}
void AVaultCharacter::LearnSkill(FName Skill)
{
	if (!IsDefeated() && CanLearn(Skill))
		Record.Skills.Add(Skill);
}
void AVaultCharacter::ToggleInventory()
{
	if (ActiveMenu == Inventory.Get())
		Inventory->Cancel();
	else
		OpenMenu(*Inventory);
}
void AVaultCharacter::ToggleSheet()
{
	if (IsMenuOpen(Sheet))
		Sheet.Cancel();
	else
		Sheet.Open();
}
void AVaultCharacter::Lower()
{
	if (ActiveMenu)
		ActiveMenu->Adjust(-1);
}
void AVaultCharacter::Raise()
{
	if (ActiveMenu)
		ActiveMenu->Adjust(1);
}
void AVaultCharacter::Previous()
{
	if (ActiveMenu)
		ActiveMenu->Select(-1);
}
void AVaultCharacter::Next()
{
	if (ActiveMenu)
		ActiveMenu->Select(1);
}
void AVaultCharacter::Confirm()
{
	if (CanRetry())
		Retry();
	else if (ActiveMenu)
		ActiveMenu->Confirm();
}
void AVaultCharacter::Type(TCHAR Character)
{
	// The key that opened this menu may still be held, and Windows repeats whatever letter it makes.
	if (IsTyping() && !bInteractHeld)
		ActiveMenu->Type(Character);
}
FVaultPage AVaultCharacter::MenuPage() const
{
	if (!bPaused)
		return ActiveMenu ? ActiveMenu->Page() : FVaultPage{};
	FVaultPage Page;
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	const TCHAR* Quit = Mode && Mode->Autosave.UsesDisk() ? TEXT("Quit to title") : TEXT("Quit game");
	if (QuitPrompt != EQuitPrompt::None)
	{
		const bool bUnsaved = QuitPrompt == EQuitPrompt::Unsaved;
		Page.Kind = EVaultPage::Notice;
		Page.Title = bUnsaved ? TEXT("Leave without saving?") : TEXT("Leave the vault?");
		if (Mode)
			Page.Body = Mode->Autosave.Report();
		Page.Help = {{TEXT("Esc"), TEXT("Back to pause")},
		             {TEXT("Q"), bUnsaved ? TEXT("Leave anyway") : Quit}};
		return Page;
	}
	Page.Kind = EVaultPage::Pause;
	Page.Title = TEXT("Paused");
	const auto* Adventure = CurrentAdventure();
	Page.Body = Adventure
	                ? Adventure->Pause(*this)
	                : TEXT("You have nothing left to do for now. Rest in Hollowmere or walk where you like.");
	Page.Exploration = {{TEXT("WASD"), TEXT("Walk")},         {TEXT("Mouse"), TEXT("Look")},
	                    {TEXT("Left Shift"), TEXT("Sprint")}, {TEXT("Left Ctrl"), TEXT("Crouch")},
	                    {TEXT("Space"), TEXT("Jump")},        {TEXT("E"), TEXT("Interact")},
	                    {TEXT("Tab"), TEXT("Open pack")},     {TEXT("C"), TEXT("Character sheet")}};
	Page.Combat = {{TEXT("R"), TEXT("Draw or stow weapon")},
	               {TEXT("Left click"), TEXT("Strike")},
	               {TEXT("Hold left, release"), TEXT("Power strike")},
	               {TEXT("Right click"), TEXT("Block just before impact")}};
	Page.Help = {{TEXT("Esc"), TEXT("Resume")}, {TEXT("Q"), Quit}};
	return Page;
}
void AVaultCharacter::QuitPaused()
{
	if (!bPaused)
		return;
	auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (!Mode)
		return;
	// The prompt says whether the game is saved, so find out now. Try once more before leaving.
	Mode->Autosave.Flush();
	if (QuitPrompt == EQuitPrompt::None)
		QuitPrompt = EQuitPrompt::Ask;
	else if (QuitPrompt == EQuitPrompt::Ask && Mode->Autosave.WouldLose())
		QuitPrompt = EQuitPrompt::Unsaved;
	else
		Mode->Title.Return();
}
void AVaultCharacter::Cancel()
{
	if (QuitPrompt != EQuitPrompt::None)
	{
		QuitPrompt = EQuitPrompt::None;
		return;
	}
	if (ActiveMenu)
	{
		ActiveMenu->Cancel();
		return;
	}
	auto* Player = Cast<APlayerController>(GetController());
	if (!IsDefeated() && Player && Player->SetPause(!bPaused))
	{
		bPaused = !bPaused;
		// A mouse release while paused must not leave a charged strike armed.
		Charge = -1;
		StopJumping();
	}
}
void AVaultCharacter::StartJump()
{
	if (!HasMenu() && !IsDefeated())
		Jump();
}
void AVaultCharacter::EndInteract()
{
	bInteractHeld = false;
}
void AVaultCharacter::Interact()
{
	if (IsDefeated())
		return;
	if (HasMenu())
	{
		if (!IsTyping())
		{
			bInteractHeld = true;
			Confirm();
		}
		return;
	}
	if (auto* Player = Cast<APlayerController>(GetController()))
	{
		auto* Target = IVaultInteraction::Focus(*Player);
		if (Target && Target->Offer().bAvailable)
		{
			Record.bHasInteracted = true;
			Target->Use(*this);
			if (Cast<AVaultPosedSpeaker>(Dialogue->ActiveSpeaker()))
			{
				// Stop coasting on foot. In midair retain velocity for the rest
				// of the jump. Crouch releases take effect when movement resumes.
				auto* Movement = GetCharacterMovement();
				if (Movement->IsMovingOnGround())
					Movement->StopMovementImmediately();
				Movement->SetComponentTickEnabled(false);
				bMovementHeld = true;
			}
		}
	}
}
