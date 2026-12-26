#include "VaultDelver.h"
#include "VaultCharacter.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

namespace
{
// The middle of the body when it stands on the surface.
constexpr float DelverHeight = 20;
constexpr float DigSpeed = 235, ReturnSpeed = 190;
// It stops this far short of the last footstep.
constexpr float StandOff = 150;
constexpr float DiveTime = .4f;
// It gives up when it has heard nothing for this long.
constexpr float Patience = 4;
// It goes under this soon after a blow.
constexpr float Startled = .45f;
} // namespace

AVaultDelver::AVaultDelver()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Hull"));
	// As high as the hump, so that a dagger reaches it from above.
	Hull->SetBoxExtent({50, 27, 34});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Delver");
	Life->Health = 45;
	Life->RewardXP = 40;
	Ground = CreateDefaultSubobject<USceneComponent>(TEXT("Ground"));
	Ground->SetupAttachment(Hull);
	Ground->SetRelativeLocation({0, 0, -DelverHeight});
	auto Part = [this](const TCHAR* Name, USceneComponent* Parent, const TCHAR* Asset, FVector Pivot) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetRelativeLocation(Pivot);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/Mine/Delver/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Mound = Part(TEXT("Mound"), Ground, TEXT("Mound"), FVector::ZeroVector);
	// The ridge that it leaves behind.
	for (int32 Index = 0; Index < 3; ++Index)
		Wake.Add(Part(*FString::Printf(TEXT("Wake %d"), Index), Ground, TEXT("Mound"),
		              {-46. - 34 * Index, Index % 2 ? 6. : -5., -2. - 3 * Index}));
	Trunk = Part(TEXT("Trunk"), Ground, TEXT("Trunk"), {0, 0, DelverHeight});
	Skull = Part(TEXT("Skull"), Trunk, TEXT("Skull"), {33, 0, 2});
	Jaw = Part(TEXT("Jaw"), Skull, TEXT("Jaw"), {6, 0, -5});
	for (const double Side : {-1., 1.})
	{
		const TCHAR* Which = Side < 0 ? TEXT("left") : TEXT("right");
		auto* Spade =
		    Part(*FString::Printf(TEXT("Spade %s"), Which), Trunk, TEXT("Spade"), {23, Side * 17, -3});
		Spade->SetRelativeScale3D({1, Side, 1});
		Spades.Add(Spade);
		auto* Hind =
		    Part(*FString::Printf(TEXT("Hind %s"), Which), Trunk, TEXT("Hind"), {-31, Side * 15, -7});
		Hind->SetRelativeScale3D({1, Side, 1});
		Hinds.Add(Hind);
	}
	Rumble = LoadObject<USoundWave>(nullptr, TEXT("/Game/Mine/Delver/Rumble.Rumble"));
	Rattle = LoadObject<USoundWave>(nullptr, TEXT("/Game/Mine/Delver/Rattle.Rattle"));
	Break = LoadObject<USoundWave>(nullptr, TEXT("/Game/Mine/Delver/Break.Break"));
}
void AVaultDelver::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorTransform();
	Life->OnHit.AddUObject(this, &AVaultDelver::React);
	Life->OnRestore.AddUObject(this, &AVaultDelver::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.AttenuationShapeExtents = FVector(200, 0, 0);
	Range->Attenuation.FalloffDistance = 800;
	Enter(EPhase::Rest);
	// Settle on the slope at its post.
	Advance(FVector::ZeroVector, 0);
	Pose();
}
void AVaultDelver::Sound(USoundWave* Wave, float Volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, Wave, GetActorLocation(), Volume, 1, 0, Range);
}
void AVaultDelver::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	SetActorEnableCollision(!IsBuried() && Next != EPhase::Fallen);
	if (Next == EPhase::Warn)
		Sound(Rattle, 1);
	if (Next == EPhase::Burst)
		bConnected = false;
	if (Next == EPhase::Burst || Next == EPhase::Listen)
		Sound(Break, Next == EPhase::Burst ? 1 : .6f);
}
void AVaultDelver::React(int32 Remaining, int32 Stagger)
{
	Flinch = FMath::Clamp(.15f * Stagger, .1f, .45f);
	if (!Remaining)
	{
		Enter(EPhase::Fallen);
		return;
	}
	// A wound sends it under. There is still time to strike again.
	const float Open = Phase == EPhase::Listen ? ListenTime : Recovery;
	if (Phase == EPhase::Listen || Phase == EPhase::Recover)
		Age = FMath::Max(Age, Open - Startled);
}
void AVaultDelver::RestoreEncounter(int32 Health)
{
	SetActorTransform(Home);
	Flinch = Stride = 0;
	Quiet = Patience;
	bHeroWasAirborne = false;
	Enter(Health > 0 ? EPhase::Rest : EPhase::Fallen);
	SetActorTickEnabled(Health > 0);
	Rise = Health > 0 ? 0 : 1;
	if (Health <= 0)
		Age = 1;
	Advance(FVector::ZeroVector, 0);
	Pose();
}
bool AVaultDelver::IsOnTimber(const FVector& Point) const
{
	return Timber.ContainsByPredicate([&Point](const FBox& Stage) { return Stage.IsInsideOrOn(Point); });
}
bool AVaultDelver::Advance(const FVector& Direction, float Travel)
{
	const FVector Position = GetActorLocation();
	const FVector Next = Position + Direction * Travel;
	const FCollisionQueryParams Params(NAME_None, false, this);
	const FCollisionObjectQueryParams Stone(ECC_WorldStatic);
	FHitResult Hit;
	// Probe at the height of its back, so that loose stones do not stop it.
	const FVector Back(0, 0, 25);
	if ((Travel > 0 && GetWorld()->LineTraceSingleByObjectType(
	                       Hit, Position + Back, Next + Back + Direction * 30, Stone, Params)) ||
	    !GetWorld()->LineTraceSingleByObjectType(Hit, Next + FVector(0, 0, 70), Next - FVector(0, 0, 130),
	                                             Stone, Params) ||
	    (Travel > 0 && IsOnTimber(Hit.ImpactPoint)))
		return false;
	SetActorLocation(Hit.ImpactPoint + FVector(0, 0, DelverHeight));
	// Lie along the slope, whatever way it faces.
	const FVector Up = GetActorTransform().InverseTransformVectorNoScale(Hit.ImpactNormal);
	Ground->SetRelativeRotation(FQuat::FindBetweenNormals(FVector::UpVector, Up));
	Stride += Travel;
	return true;
}
void AVaultDelver::Listen(const AVaultCharacter& Hero)
{
	const auto& Feet = *Hero.GetCharacterMovement();
	const FVector Floor = Hero.GetActorLocation() - FVector(0, 0, 88);
	const bool bLanded = bHeroWasAirborne && Feet.IsMovingOnGround();
	bHeroWasAirborne = !Feet.IsMovingOnGround();
	const bool bStep = Feet.IsMovingOnGround() && Hero.GetVelocity().Size2D() > QuietSpeed;
	if ((bStep || bLanded) && !Hero.IsDefeated() && !IsOnTimber(Floor) &&
	    FVector::Dist(Floor, GetActorLocation()) < HearingRange &&
	    FVector::Dist2D(Floor, Home.GetLocation()) < Territory &&
	    FMath::Abs(Floor.Z - GetActorLocation().Z) < 300)
	{
		Heard = Floor;
		Quiet = 0;
	}
}
void AVaultDelver::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Quiet += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	Listen(*Hero);
	const FVector Position = GetActorLocation();
	const FVector ToHeard = Heard - Position;
	const float Before = Stride;
	switch (Phase)
	{
	case EPhase::Rest:
	case EPhase::Return:
		if (Quiet == 0)
			Enter(EPhase::Hunt);
		else if (Phase == EPhase::Return)
		{
			const FVector ToHome = Home.GetLocation() - Position;
			const float Step = ReturnSpeed * Delta;
			SetActorRotation(ToHome.GetSafeNormal2D().Rotation());
			if (ToHome.Size2D() <= Step || !Advance(ToHome.GetSafeNormal2D(), Step))
			{
				SetActorTransform(Home);
				Advance(FVector::ZeroVector, 0);
				Enter(EPhase::Rest);
			}
		}
		break;
	case EPhase::Hunt: {
		if (ToHeard.SizeSquared2D() > 1)
			SetActorRotation(ToHeard.GetSafeNormal2D().Rotation());
		const double Left = ToHeard.Size2D() - StandOff;
		if (Left > 0 && Advance(ToHeard.GetSafeNormal2D(), FMath::Min<float>(DigSpeed * Delta, Left)))
			break;
		// Whoever has stopped by now is lost, and so is anyone it cannot get to.
		Enter(Left <= 0 && Quiet < Hush ? EPhase::Warn : EPhase::Listen);
		break;
	}
	case EPhase::Warn:
		if (ToHeard.SizeSquared2D() > 1)
			SetActorRotation(ToHeard.GetSafeNormal2D().Rotation());
		if (Age >= WarningTime)
			Enter(Quiet < Hush ? EPhase::Burst : EPhase::Listen);
		break;
	case EPhase::Burst: {
		// The heading is fixed. Sweep the travelled segment even on a slow frame.
		const float Duration = FMath::Clamp(BurstTime - (Age - Delta), 0.f, Delta);
		const bool bMoved = Advance(GetActorForwardVector(), BurstSpeed * Duration);
		const FVector Target = Hero->GetActorLocation();
		const FVector Nearest = FMath::ClosestPointOnSegment(Target, Position, GetActorLocation());
		if (!bConnected && FVector::Dist2D(Nearest, Target) < BurstReach &&
		    FMath::Abs(Nearest.Z + 68 - Target.Z) < 70)
		{
			bConnected = true;
			Hero->ReceiveImpact(Damage);
		}
		if (!bMoved || Age >= BurstTime)
			Enter(EPhase::Recover);
		break;
	}
	case EPhase::Recover:
		if (Age >= Recovery)
			Enter(EPhase::Dive);
		break;
	case EPhase::Listen:
		if (Age >= ListenTime)
			Enter(EPhase::Dive);
		break;
	case EPhase::Dive:
		if (Age >= DiveTime)
			Enter(Quiet < Patience ? EPhase::Hunt : EPhase::Return);
		break;
	case EPhase::Fallen:
		if (Age > .8f)
			SetActorTickEnabled(false);
		break;
	}
	if (Stride != Before && IsBuried() && GetWorld()->GetTimeSeconds() >= RumbleAt)
	{
		Sound(Rumble, .8f);
		RumbleAt = GetWorld()->GetTimeSeconds() + .42;
	}
	const bool bUp = !IsBuried() && Phase != EPhase::Dive;
	Rise = FMath::FInterpConstantTo(Rise, bUp ? 1.f : 0.f, Delta, Phase == EPhase::Burst ? 8.f : 3.2f);
	Pose();
}
void AVaultDelver::Pose()
{
	const float Out = FMath::SmoothStep(0.f, 1.f, Rise);
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .55f, Age) : 0;
	const float Sunk = Phase == EPhase::Warn
	                       ? FMath::SmoothStep(WarningTime - Silence, WarningTime - .4f * Silence, Age)
	                       : 0;
	const float Swell = Warning() * (1 - Sunk);
	const float Shake = Swell > 0 ? FMath::Sin(Age * 58) * (.4f + .6f * Swell) : 0;
	const bool bDigging = Phase == EPhase::Hunt || Phase == EPhase::Return;
	const float Dig = FMath::Sin(Stride / 13);
	// The heap swells as it warns and is thrown flat when it comes out.
	const double Heap = FMath::Lerp(1. + .34 * Swell - .25 * Sunk + (bDigging ? .07 * Dig : 0.), .45, Out);
	Mound->SetRelativeLocationAndRotation({-26. * Out, 1.4 * Shake, 0}, FRotator(0, 3 * Shake, 2.5 * Shake));
	Mound->SetRelativeScale3D({1 + .5 * Out, 1 + .4 * Out, Heap});

	for (int32 Index = 0; Index < Wake.Num(); ++Index)
	{
		const double Size = .74 - .17 * Index;
		Wake[Index]->SetRelativeScale3D(
		    {Size, Size,
		     Size * FMath::Lerp(.8 + (bDigging ? .1 * FMath::Sin(Stride / 13 - Index) : 0), .3, Out)});
	}

	const float Leap = Phase == EPhase::Burst ? FMath::Sin(PI * FMath::Clamp(Age / BurstTime, 0.f, 1.f)) : 0;
	// It sits up on its haunches to listen, with the head turning from side to side.
	const bool bListening = Phase == EPhase::Listen;
	const float Up = bListening ? FMath::SmoothStep(.15f, .55f, Age) *
	                                  (1 - FMath::SmoothStep(ListenTime - .35f, ListenTime, Age))
	                            : 0;
	const float Pant =
	    Phase == EPhase::Recover ? FMath::Sin(Age * 13) * (1 - FMath::SmoothStep(1.f, Recovery, Age)) : 0;
	const double Height = FMath::Lerp(-38., static_cast<double>(DelverHeight), static_cast<double>(Out));
	Trunk->SetRelativeLocationAndRotation(
	    {-8 * Up - 5 * Flinch, 0, Height + 24 * Leap + 9 * Up + Pant - 7 * Fall},
	    FRotator(24 * Up + 20 * Leap - 28 * (1 - Out) + 16 * Flinch, 0, 104 * Fall));
	const float Search = Up * FMath::Sin(Age * 3.1f);
	Skull->SetRelativeRotation(
	    FRotator(-12 * Up + 12 * Leap + 2 * Pant - 12 * Fall, 27 * Search, 9 * Search));
	Jaw->SetRelativeRotation(FRotator(-4 - 27 * Leap - 5 * FMath::Abs(Pant), 0, 0));
	for (int32 Index = 0; Index < Spades.Num(); ++Index)
	{
		const double Side = Index == 0 ? -1 : 1;
		const double Paddle = (bDigging ? 32 * Side * Dig : 0) + 46 * Leap - 20 * Up;
		Spades[Index]->SetRelativeRotation(
		    FRotator(Paddle - 24 * Fall, Side * (8 * Up - 24 * Leap), Side * (12 * Leap + 15 * Fall)));
		Hinds[Index]->SetRelativeRotation(
		    FRotator(-24 * Up - 26 * Leap + (bDigging ? -18 * Side * Dig : 0) + 20 * Fall, 0, 0));
	}
}
