#include "VaultMineThings.h"
#include "VaultCharacter.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AVaultMineThing::AVaultMineThing()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Place")));
}
AVaultMineThing& AVaultMineThing::Place(UWorld& World, FVector Position, FVaultMineUse Use)
{
	auto* Thing = World.SpawnActor<AVaultMineThing>(Position, FRotator::ZeroRotator);
	Thing->Purpose = MoveTemp(Use);
	return *Thing;
}
void AVaultMineThing::Pass(AVaultCharacter& Hero, const FVector& Floor, double Yaw)
{
	auto* Player = Hero.GetController<APlayerController>();
	if (!Player)
		return;
	Hero.GetCharacterMovement()->StopMovementImmediately();
	Hero.SetActorLocationAndRotation(Floor + FVector(0, 0, 92), FRotator(0, Yaw, 0), false, nullptr,
	                                 ETeleportType::TeleportPhysics);
	Player->SetControlRotation({0, Yaw, 0});
	// The doors open in the dark, because nothing is behind them.
	if (Player->PlayerCameraManager)
		Player->PlayerCameraManager->StartCameraFade(1, 0, 1.1f, FLinearColor::Black);
	UGameplayStatics::PlaySound2D(&Hero,
	                              LoadObject<USoundBase>(nullptr, TEXT("/Game/Puzzle/OakSwing.OakSwing")));
}
UStaticMeshComponent& AVaultMineThing::Part(UStaticMesh* Shape, FVector Offset, FVector Scale)
{
	auto* Mesh = NewObject<UStaticMeshComponent>(this);
	Mesh->SetupAttachment(GetRootComponent());
	Mesh->SetStaticMesh(Shape);
	Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	Mesh->SetRelativeTransform(FTransform(FRotator::ZeroRotator, Offset, Scale));
	Mesh->RegisterComponent();
	return *Mesh;
}
void AVaultMineThing::Guard(FVector Offset, FVector Size)
{
	Part(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")), Offset, Size / 100.)
	    .SetVisibility(false);
}
void AVaultMineThing::Target(FVector Offset, FVector Size)
{
	auto& Aim =
	    Part(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")), Offset, Size / 100.);
	Aim.SetVisibility(false);
	Aim.SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Aim.SetCollisionResponseToAllChannels(ECR_Ignore);
	Aim.SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}
AVaultCharacter* AVaultMineThing::Hero() const
{
	return Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}
void AVaultMineThing::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	const auto* User = Hero();
	if (!User || !Purpose.Present)
		return;
	const bool bPresent = Purpose.Present(*User);
	SetActorHiddenInGame(!bPresent);
	SetActorEnableCollision(bPresent);
}
FVaultOffer AVaultMineThing::Offer() const
{
	const auto* User = Hero();
	const FString Why = User && Purpose.Refusal ? Purpose.Refusal(*User) : FString();
	return Why.IsEmpty() ? FVaultOffer{Purpose.Prompt, true} : FVaultOffer{Why, false};
}
void AVaultMineThing::Use(APawn& User)
{
	auto* Visitor = Cast<AVaultCharacter>(&User);
	if (!Visitor || !Offer().bAvailable || (!Purpose.Words.IsEmpty() && !Visitor->OpenMenu(*this)))
		return;
	if (Purpose.Act)
		Purpose.Act(*Visitor);
}
FVaultPage AVaultMineThing::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Reading;
	Page.Title = Purpose.Title;
	Page.Body = Purpose.Words;
	Page.Help = {{TEXT("E / Esc"), TEXT("Close")}};
	return Page;
}
void AVaultMineThing::Cancel()
{
	if (auto* Reader = Hero())
		Reader->CloseMenu();
}

AVaultMineCage::AVaultMineCage()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Deck")));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Hemp(TEXT("/Game/Mine/Rooms/CageRope.CageRope"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Drawn(TEXT("/Game/Mine/Rooms/Cage.Cage"));
	auto* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	Body->SetStaticMesh(Drawn.Object);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// The drawn cage has no collision of its own. These parts stop people and are never seen.
	auto Part = [this](const FString& Name, FVector Position, FVector Size) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetStaticMesh(Cube.Object);
		Mesh->SetRelativeLocation(Position);
		Mesh->SetRelativeScale3D(Size / 100.);
		Mesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));
		Mesh->SetVisibility(false);
		return Mesh;
	};
	// Gaps between the slats let the lamp at the foot of the shaft show from the Winding Hall.
	for (int32 Slat = 0; Slat < 6; ++Slat)
	{
		const double Y = -100 + 40 * Slat;
		Part(FString::Printf(TEXT("Deck %d"), Slat), {0, Y, -6}, {2 * Half, 31, 12});
		Part(FString::Printf(TEXT("Roof %d"), Slat), {0, Y, Tall - 6}, {2 * Half, 31, 12});
	}
	for (int32 Corner = 0; Corner < 4; ++Corner)
		Part(FString::Printf(TEXT("Post %d"), Corner),
		     {(Corner % 2) != 0 ? 113. : -113., Corner >= 2 ? 113. : -113., 114}, {12, 12, 228});
	// Open on the east side only.
	Part(TEXT("Back"), {-116, 0, 55}, {6, 214, 110});
	Part(TEXT("South side"), {0, -116, 55}, {214, 6, 110});
	Part(TEXT("North side"), {0, 116, 55}, {214, 6, 110});
	Part(TEXT("Brake"), {-96, 60, 58}, {12, 12, 116});
	Part(TEXT("Brake grip"), {-90, 60, 118}, {34, 26, 12});
	Rope = Part(TEXT("Rope"), {0, 0, 300}, {5, 5, 100});
	Rope->SetStaticMesh(Hemp.Object);
	Rope->SetVisibility(true);
	Rope->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Winding = LoadObject<USoundBase>(nullptr, TEXT("/Game/Puzzle/Grind.Grind"));
}
void AVaultMineCage::BeginPlay()
{
	Super::BeginPlay();
	Foot = GetActorLocation();
	SettleParts();
}
void AVaultMineCage::SettleParts()
{
	SetActorLocation(Foot + FVector(0, 0, State.Height));
	// To the headgear over the Winding Hall.
	const double Length = 1265 - Tall - State.Height;
	Rope->SetRelativeLocation({0, 0, Tall + Length / 2});
	Rope->SetRelativeScale3D({1, 1, Length / 100});
}
void AVaultMineCage::Restore(const FVaultLiftState& Saved)
{
	State = Saved;
	SettleParts();
}
bool AVaultMineCage::IsAboard(const APawn* User) const
{
	if (!User)
		return false;
	const FVector Offset = User->GetActorLocation() - GetActorLocation();
	return FMath::Abs(Offset.X) < Half && FMath::Abs(Offset.Y) < Half && Offset.Z > 0 && Offset.Z < Tall;
}
bool AVaultMineCage::WouldCrush(float NextHeight) const
{
	const auto* Hero = UGameplayStatics::GetPlayerCharacter(this, 0);
	if (!Hero || NextHeight > State.Height)
		return false;
	const FVector Offset = Hero->GetActorLocation() - GetActorLocation();
	// The capsule stands 88 cm above and below its centre.
	return FMath::Abs(Offset.X) < Half + 40 && FMath::Abs(Offset.Y) < Half + 40 && Offset.Z < 0 &&
	       Offset.Z + 88 > -20;
}
void AVaultMineCage::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!State.bReleased)
		return;
	const float Next =
	    FMath::FInterpConstantTo(State.Height, State.bDescending ? 0.f : Top, DeltaSeconds, 180);
	if (Next == State.Height || WouldCrush(Next))
		return;
	State.Height = Next;
	SettleParts();
}
FVaultOffer AVaultMineCage::Offer() const
{
	if (!State.bReleased)
		return {TEXT("Jammed. It can only be freed from below."), false};
	if (!IsAboard(UGameplayStatics::GetPlayerPawn(this, 0)))
		return {TEXT("Step into the cage"), false};
	if (!IsAt(true) && !IsAt(false))
		return {TEXT("The cage is moving"), false};
	return {IsAt(true) ? TEXT("Ride down to the Fall") : TEXT("Ride up to the Winding Hall"), true};
}
void AVaultMineCage::Use(APawn&)
{
	if (Offer().bAvailable)
		Call(!IsAt(true));
}
void AVaultMineCage::Release()
{
	State.bReleased = true;
	Call(false);
}
void AVaultMineCage::Call(bool bUp)
{
	if (!State.bReleased)
		return;
	State.bDescending = !bUp;
	UGameplayStatics::PlaySoundAtLocation(this, Winding, GetActorLocation(), .6f, .8f);
}
