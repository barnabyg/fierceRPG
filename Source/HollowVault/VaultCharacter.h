#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VaultCharacterRecord.h"
#include "VaultSnapshot.h"
#include "VaultInventory.h"
#include "VaultJournal.h"
#include "VaultPause.h"
#include "VaultSheet.h"
#include "VaultCharacter.generated.h"

UCLASS()
class HOLLOWVAULT_API AVaultCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVaultCharacter();
	void AwardExperience(FName Source, int32 Amount);
	// Also starts any available adventure that begins with this discovery.
	void Discover(FName Source);
	bool HasDiscovered(FName Source) const
	{
		return Record.Discoveries.Contains(Source);
	}
	// What the player is doing now, out of the adventures in this world. Null when nothing is left to do.
	const FVaultAdventure* CurrentAdventure() const;
	// Changes the status and has the game mode restock the merchants, once for each adventure. The status
	// never goes back, whatever the character does later.
	void CompleteAdventure(FName Id);
	bool HasCompleted(FName Id) const
	{
		return Record.Adventures.FindRef(Id) == EVaultAdventureStatus::Complete;
	}
	// Copy out or replace everything that belongs to the character.
	FVaultCharacterRecord CaptureRecord() const;
	void RestoreRecord(const FVaultCharacterRecord& Saved);
	FString LevelNotice() const;
	const FVaultExperience& Experience() const
	{
		return Record.Experience;
	}
	const FVaultAttributes& Attributes() const
	{
		return Record.Attributes;
	}
	const FString& CharacterName() const
	{
		return Record.Name;
	}
	FName ClassId() const
	{
		return Record.Class;
	}
	FVaultBuild Build() const
	{
		return Record.Build();
	}
	bool HasLearned(FName Skill) const
	{
		return Record.Skills.Contains(Skill);
	}
	bool CanLearn(FName Skill) const
	{
		return Record.CanLearn(Skill);
	}
	bool IsSkillForClass(const struct FVaultSkill& Skill) const
	{
		return Record.IsSkillForClass(Skill);
	}
	int32 SkillPointsLeft() const
	{
		return Record.SkillPointsLeft();
	}
	FString PointsWaiting() const
	{
		return Record.PointsWaiting();
	}
	// Use a skill point. It changes nothing already in progress, so a raised guard keeps its time.
	void LearnSkill(FName Skill);
	// Spend one waiting point on an attribute. More health or stamina also fills its bar.
	void SpendPoint(EVaultAttribute Attribute);
	int32 Health() const
	{
		return Record.Health;
	}
	bool IsDefeated() const
	{
		return Record.Health == 0;
	}
	float Stamina() const
	{
		return Record.Stamina;
	}
	bool TrySpendStamina(float Cost);
	void Tick(float DeltaSeconds) override;
	FString CombatPrompt() const;
	void ReceiveImpact(int32 Amount);
	// A blow that comes round any guard. The notice says to step out of its way.
	void ReceiveSweep(int32 Amount);
	void CancelCombat();
	void Hurt(int32 Amount);
	const FString& ReturnPointName() const
	{
		return Latest.ReturnPointName;
	}
	bool CanRetry() const
	{
		return IsDefeated() && !Latest.ReturnPointId.IsNone();
	}
	// The latest save, or in a practice room the latest checkpoint. It has no return point before the first.
	const FVaultSnapshot& LastSnapshot() const
	{
		return Latest;
	}
	// Make this moment the latest save. FVaultAutosave decides when, and writes it to disk.
	void CaptureSnapshot(const struct FVaultLanding& Landing);
	// Show a line above the lower edge of the screen for a while.
	void Announce(FString Text, float Seconds)
	{
		Notice = MoveTemp(Text);
		NoticeTime = Seconds;
	}
	// Put the character and their world back to this moment and make it the latest save.
	void RestoreSnapshot(const FVaultSnapshot& Saved);
	bool IsExhausted() const
	{
		return Record.bExhausted;
	}
	// Whether stamina is returning faster than it would without a skill.
	bool IsRecoveringFast() const
	{
		return Record.RecoveryDelay <= 0 && Record.Stamina < Record.Attributes.MaxStamina() &&
		       Record.Build().Recovery() > FVaultBuild::BaseRecovery;
	}
	bool Heal(int32 Amount);
	bool RestoreStamina(int32 Amount);
	void BeginPlay() override;
	void CalcCamera(float Delta, FMinimalViewInfo& View) override;
	void SetupPlayerInputComponent(UInputComponent* Input) override;
	// Dye both gloves in one of the VaultGloves colours.
	void ApplyGloveColour(FName Id);
	// Hold both gloves up in a colour that the player may choose, to the right of the menu. The record keeps
	// its own colour, which comes back with HideGloves.
	void ShowGloves(FName Colour);
	void HideGloves();

	// Menu owners must outlive the open menu. The departure gate lasts for the level.
	bool OpenMenu(IVaultMenu& Menu);
	void CloseMenu();
	// Turn from the open menu to another without closing in between.
	void SwapMenu(IVaultMenu& Menu)
	{
		ActiveMenu = &Menu;
	}
	void SetPaused(bool bPause);
	// From the pause menu. The world runs on, as it does with the rest of the book.
	void OpenJournal();
	bool IsMenuOpen(const IVaultMenu& Menu) const
	{
		return ActiveMenu == &Menu;
	}
	bool HasInteracted() const
	{
		return Record.bHasInteracted;
	}
	bool HasMenu() const
	{
		return ActiveMenu != nullptr;
	}
	FVaultPage MenuPage() const;
	// The mouse has moved onto something on the open page, or clicked it.
	void PointAt(const FVaultTouch& Touch);
	void Click(const FVaultTouch& Touch);
	// Take a typed character for the open menu.
	void Type(TCHAR Character);
	bool IsTyping() const
	{
		return ActiveMenu && ActiveMenu->IsTyping();
	}

private:
	void StartAdventures();
	// Inventory holds the working pack. CaptureRecord fills in Record.Pack.
	FVaultCharacterRecord Record;
	double NoticeLevelUntil = 0;
	FVaultSnapshot Latest;
	void Retry();
	bool bSprintHeld = false;
	void FixtureDamage();
	void StartCharge();
	void StartBlock();
	void EndBlock();
	void AdvanceCombat(float Delta);
	void CreateSounds();
	void Cue(class USoundBase* Sound, float Pitch = 1);
	UPROPERTY()
	TObjectPtr<USoundBase> Rush;
	UPROPERTY()
	TObjectPtr<USoundBase> Resound;
	UPROPERTY()
	TObjectPtr<USoundBase> Chime;
	UPROPERTY()
	TObjectPtr<USoundBase> Bruise;
	float PowerTime = .48f;
	float Charge = -1;
	bool bGuardHeld = false;
	double GuardUntil = 0;
	double RecoverUntil = 0;
	// When the raised guard would have dropped without a skill.
	double PlainGuardUntil = 0;
	// The first quick strike before this is a riposte.
	double RiposteUntil = 0;
	bool bRiposte = false;
	bool IsRiposteReady() const;
	void Catch(const FVaultItem& Guard);
	bool bGuardExpired = false;
	void CheckGuardExpiry();
	bool bPower = false;
	bool bBackhand = false;
	bool bNextBackhand = false;
	float GuardImpact = 0;
	float GuardPose = 0;
	float Windup = 0;
	float ImpactTime = 0;
	float FinishTime = 0;
	void Strike();
	void Contact();
	float Elapsed = -1;
	FString Notice;
	float NoticeTime = 0;
	UPROPERTY()
	TObjectPtr<class UVaultInventory> Inventory;
	IVaultMenu* ActiveMenu = nullptr;
	UPROPERTY()
	TObjectPtr<class UVaultDialogue> Dialogue;
	bool bMovementHeld = false;
	double PortraitEnd = -1;
	TOptional<FTransform> Portrait;
	bool FrameSpeaker(FMinimalViewInfo& View);
	void CreateHands();
	bool bShowingGloves = false;
	void PoseShownGloves(FMinimalViewInfo& View);
	void ToggleDraw();
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Grip;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Reach;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Held;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> HeldShield;
	UPROPERTY()
	TObjectPtr<class UStaticMesh> OpenGlove;
	UPROPERTY()
	TObjectPtr<class UMaterialInterface> DyedLeather;
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> GloveLamp;
	float Stride = 0;
	float Motion = 0;
	FVaultSheet Sheet{*this};
	void ToggleInventory();
	void ToggleSheet();
	void ToggleJournal();
	FVaultJournal Journal{*this};
	// The pages that the player carries. The numbers and the tabs along the top turn between them.
	enum ETab
	{
		PackTab,
		SheetTab,
		JournalTab,
		Tabs
	};
	IVaultMenu& TabPage(int32 Tab);
	int32 OpenTab();
	void TurnTo(int32 Tab);
	void ToggleTab(int32 Tab);
	void BindMenuKeys(UInputComponent& Input);
	void Steer(int32 Across, int32 Down);
	// Letters steer only a menu that takes no typing. Held keys repeat, but not one that was already down
	// when the menu opened.
	void PressSteer(FKey Key, int32 Across, int32 Down);
	void RepeatSteer(FKey Key, int32 Across, int32 Down);
	FKey Steering;
	void PressNumber(int32 Number);
	void TurnSection(int32 Delta);
	void ClickCursor();
	void Confirm();
	bool bPaused = false;
	FVaultPause Pause{*this};
	// The title screen or character creation is open. Nobody is being played, so nothing may happen to this
	// character.
	bool IsUnplayed() const;
	void QuitPaused();
	void Discard();
	void Turn(float Value);
	void Look(float Value);
	void Cancel();
	void StartJump();
	void Interact();
	void EndInteract();
	// E confirmed something in a menu and has not been let go since.
	bool bInteractHeld = false;
	void Forward(float Value);
	void Right(float Value);
	void Sprint();
	void Walk();
	void Duck();
	void Stand();
};
