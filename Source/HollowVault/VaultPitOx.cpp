#include "VaultPitOx.h"
#include "VaultCharacter.h"
#include "VaultPursuit.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

namespace
{
constexpr float OxWalkSpeed = 135, TurnTime = 1.1f;
// How near along the rails somebody has to be for it to hook at them.
constexpr double Beside = 165;
// The road is this wide from the middle of the rails to either wall, and a little more.
constexpr double RoadHalf = 262;
// It needs this much rail in front of it to get up speed.
constexpr double OxRunUp = 90;
constexpr double OxShoulder = 92, OxHip = 88, OxKnee = 44;
} // namespace

AVaultPitOx::AVaultPitOx()
{
	PrimaryActorTick.bCanEverTick = true;
	auto* Hull = CreateDefaultSubobject<UBoxComponent>(TEXT("Hull"));
	Hull->SetBoxExtent({112, 34, 62});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	SetRootComponent(Hull);
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Pit Ox");
	Life->Deflection = TEXT("Yoke held");
	Life->Health = 80;
	Life->RewardXP = 70;
	auto Part = [this](const FString& Name, USceneComponent* Parent, const TCHAR* Asset, FVector Pivot) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetRelativeLocation(Pivot);
		Mesh->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Mine/PitOx/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Barrel = Part(TEXT("Barrel"), Hull, TEXT("Barrel"), {0, 0, 20});
	Head = Part(TEXT("Head"), Barrel, TEXT("Head"), {OxShoulder, 0, 12});
	Tail = Part(TEXT("Tail"), Barrel, TEXT("Tail"), {-101, 0, 20});
	for (int32 Index = 0; Index < 4; ++Index)
	{
		const bool bRear = Index > 1;
		const double Across = (Index % 2) ? 1 : -1;
		auto* Upper =
		    Part(FString::Printf(TEXT("Upper %d"), Index), Barrel, bRear ? TEXT("Haunch") : TEXT("Foreleg"),
		         {bRear ? -74. : 62., Across * 20, OxHip - BodyHeight - 20});
		Upper->SetRelativeScale3D({1, Across, 1});
		Uppers.Add(Upper);
		Lowers.Add(Part(FString::Printf(TEXT("Lower %d"), Index), Upper, bRear ? TEXT("Hock") : TEXT("Shank"),
		                {0, 3, -OxKnee}));
	}
	auto Wave = [](const TCHAR* Name) {
		return LoadObject<USoundWave>(nullptr, *FString::Printf(TEXT("/Game/Mine/PitOx/%s.%s"), Name, Name));
	};
	Chains = Wave(TEXT("Chains"));
	Rails = Wave(TEXT("Rails"));
	Hoof = Wave(TEXT("Hoof"));
	Crash = Wave(TEXT("Crash"));
}
void AVaultPitOx::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorTransform();
	Life->Deflect.BindUObject(this, &AVaultPitOx::GuardFront);
	Life->OnHit.AddUObject(this, &AVaultPitOx::React);
	Life->OnRestore.AddUObject(this, &AVaultPitOx::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.AttenuationShapeExtents = FVector(260, 0, 0);
	Range->Attenuation.FalloffDistance = 1500;
	Pose(0);
}
void AVaultPitOx::Sound(USoundWave* Wave, float Volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, Wave, GetActorLocation(), Volume, 1, 0, Range);
}
void AVaultPitOx::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	Life->bStopped = false;
	if (Next == EPhase::Lower)
		Sound(Rails, 1);
	if (Next == EPhase::Lower || Next == EPhase::Draw || Next == EPhase::Turn)
		Sound(Chains, Next == EPhase::Turn ? .5f : .9f);
	if (Next == EPhase::Charge || Next == EPhase::Hook)
		bConnected = false;
	if (Next == EPhase::Dazed)
		Sound(Crash, 1);
	if (Next == EPhase::Fallen)
		SetActorEnableCollision(false);
}
bool AVaultPitOx::GuardFront(int32, const FVector& Attacker)
{
	// Dazed, it lets the yoke hang.
	return Life->Health > 0 && Phase != EPhase::Dazed &&
	       FVector::DotProduct(GetActorForwardVector(), (Attacker - GetActorLocation()).GetSafeNormal2D()) >
	           .8;
}
void AVaultPitOx::React(int32 Remaining, int32 Stagger)
{
	Flinch = FMath::Clamp(.14f * Stagger, .08f, .4f);
	if (!Remaining)
	{
		Sound(Crash, .5f);
		Enter(EPhase::Fallen);
	}
	else if (Stagger >= FVaultItem::StopsAttack && (Phase == EPhase::Lower || Phase == EPhase::Draw))
	{
		Enter(EPhase::Recover);
		Life->bStopped = true;
	}
}
void AVaultPitOx::RestoreEncounter(int32 Health)
{
	Along = 0;
	Facing = 1;
	Flinch = Stride = Low = Swing = 0;
	SetActorTransform(Home);
	Enter(Health > 0 ? EPhase::Watch : EPhase::Fallen);
	SetActorEnableCollision(Health > 0);
	SetActorTickEnabled(Health > 0);
	if (Health <= 0)
		Age = 2;
	Pose(0);
}
bool AVaultPitOx::Haul(double Travel)
{
	const double Before = Along;
	Along = FMath::Clamp(Along + Travel, -static_cast<double>(Behind), static_cast<double>(Ahead));
	SetActorLocation(Home.GetLocation() + Home.GetUnitAxis(EAxis::X) * Along);
	Stride += FMath::Abs(Along - Before);
	return FMath::IsNearlyEqual(Along - Before, Travel, .01);
}
void AVaultPitOx::Decide(const AVaultCharacter& Hero, float Delta)
{
	const FVector There = Home.InverseTransformPositionNoScale(Hero.GetActorLocation());
	const double Off = There.X - Along;
	const double Across = FMath::Abs(There.Y);
	const bool bOnRoad = !Hero.IsDefeated() && Across < RoadHalf && FMath::Abs(There.Z) < 160 &&
	                     There.X > -Behind - 420 && There.X < Ahead + 440 &&
	                     FVaultPursuit::HasSight(*this, Hero);
	// Nobody to mind. Walk back to the post and face as it did.
	const double Goal = bOnRoad ? There.X - FMath::Sign(Off) * 120 : 0;
	const double Left = Goal - Along;
	if (bOnRoad && FMath::Abs(Off) < Beside && Across < HookReach)
	{
		Side = There.Y * Facing < 0 ? -1 : 1;
		Enter(EPhase::Draw);
		return;
	}
	const bool bBehind = Off * Facing < 0;
	const bool bWrongWay = bOnRoad                 ? bBehind && FMath::Abs(Off) > 130
	                       : FMath::Abs(Left) > 20 ? Left * Facing < 0
	                                               : Facing < 0;
	if (bWrongWay)
	{
		Enter(EPhase::Turn);
		return;
	}
	const double Room = Facing > 0 ? Ahead - Along : Behind + Along;
	// Somebody past the end of the run has a tub between them and it.
	if (bOnRoad && Across < RailReach && !bBehind && Room > OxRunUp && FMath::Abs(Off) < Room + 150)
	{
		Enter(EPhase::Lower);
		return;
	}
	if (FMath::Abs(Left) > (bOnRoad ? 25 : 1) && !(bOnRoad && bBehind))
		Haul(FMath::Clamp(Left, -OxWalkSpeed * Delta, OxWalkSpeed * Delta));
}
void AVaultPitOx::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	const double Before = Along;
	const FVector There = Home.InverseTransformPositionNoScale(Hero->GetActorLocation());
	const double Across = FMath::Abs(There.Y);
	const bool bLevel = FMath::Abs(There.Z) < 160;
	switch (Phase)
	{
	case EPhase::Watch:
		Decide(*Hero, Delta);
		break;
	case EPhase::Turn: {
		const double Turned = FMath::SmoothStep(0.f, TurnTime, Age);
		SetActorRotation(Home.Rotator() + FRotator(0, Facing > 0 ? 180 * Turned : 180 - 180 * Turned, 0));
		if (Age >= TurnTime)
		{
			Facing = -Facing;
			Enter(EPhase::Watch);
		}
		break;
	}
	case EPhase::Lower:
		if (Age >= ChargeWarning)
			Enter(EPhase::Charge);
		break;
	case EPhase::Charge: {
		const bool bClear = Haul(Facing * ChargeSpeed * Delta);
		// Everything from its nose back to its shoulder, over the ground that it covered.
		const double From = FMath::Min(Before * Facing, Along * Facing) + 40;
		const double To = FMath::Max(Before * Facing, Along * Facing) + 150;
		if (!bConnected && bLevel && Across < RailReach && There.X * Facing > From && There.X * Facing < To)
		{
			bConnected = true;
			Hero->ReceiveImpact(Damage);
			Enter(EPhase::Recover);
		}
		else if (!bClear)
			Enter(EPhase::Dazed);
		break;
	}
	case EPhase::Dazed:
		if (Age >= Dazed)
			Enter(EPhase::Watch);
		break;
	case EPhase::Draw:
		if (Age >= HookWarning)
			Enter(EPhase::Hook);
		break;
	case EPhase::Hook: {
		const bool bSameSide = There.Y * Facing * Side > 0 || Across < 30;
		if (!bConnected && Age >= HookTime * .5f && bLevel && bSameSide && Across < HookReach &&
		    FMath::Abs(There.X - Along) < Beside + 15)
		{
			bConnected = true;
			Hero->ReceiveImpact(Damage);
		}
		if (Age >= HookTime)
			Enter(EPhase::Recover);
		break;
	}
	case EPhase::Recover:
		if (Age >= Recovery)
			Enter(EPhase::Watch);
		break;
	case EPhase::Fallen:
		if (Age > 1.2f)
			SetActorTickEnabled(false);
		break;
	}
	if (Along != Before && GetWorld()->GetTimeSeconds() >= StepAt)
	{
		const bool bRun = Phase == EPhase::Charge;
		Sound(Hoof, bRun ? 1 : .5f);
		StepAt = GetWorld()->GetTimeSeconds() + (bRun ? .14 : .42);
	}
	Pose(Delta);
}
void AVaultPitOx::Pose(float Delta)
{
	const bool bRun = Phase == EPhase::Charge;
	const float Fall = Phase == EPhase::Fallen ? FMath::SmoothStep(0.f, .9f, Age) : 0;
	const float Daze = Phase == EPhase::Dazed ? 1 - FMath::SmoothStep(Dazed - .6f, Dazed, Age) : 0;
	// The yoke goes down for a charge and stays down through it.
	const float LowGoal = Phase == EPhase::Lower ? FMath::SmoothStep(0.f, .55f, Age) : bRun ? 1.f : 0.f;
	Low = Delta > 0 ? FMath::FInterpTo(Low, LowGoal, Delta, 9) : LowGoal;
	// It draws its head away from its victim, then throws it across.
	const float SwingGoal = Phase == EPhase::Draw   ? -FMath::SmoothStep(0.f, .6f * HookWarning, Age)
	                        : Phase == EPhase::Hook ? 1.f
	                                                : 0.f;
	Swing = Delta > 0 ? FMath::FInterpTo(Swing, SwingGoal, Delta, Phase == EPhase::Hook ? 26 : 7) : SwingGoal;
	const float Tremble = Phase == EPhase::Lower ? FMath::Sin(Age * 47) * ChargeCue() : 0;
	const float Sway = Daze * FMath::Sin(Age * 5.2f);
	const float Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * 1.3);
	// One stride of a walk is 105 cm, and of a run twice that.
	const float Step = Stride / (bRun ? 210 : 105) * TWO_PI;
	const float Bob = bRun ? 5 * FMath::Sin(Step) : FMath::Sin(2 * Step);
	const float Jolt = Phase == EPhase::Dazed ? FMath::Exp(-7 * Age) : 0;
	Barrel->SetRelativeLocationAndRotation(
	    {-16 * Jolt - 7 * Low * (bRun ? 0 : 1), 5 * Sway, 20 + Bob - 6 * Low - 47 * Fall + .5 * Breath},
	    FRotator(-4 * Low + (bRun ? 4 * FMath::Cos(Step) : 0) - 9 * Jolt, 3 * Side * Swing,
	             4 * Sway + 7 * Flinch + 84 * Fall));
	Head->SetRelativeRotation(
	    FRotator(-30 * Low - 24 * Daze - 14 * Fall + 2 * Breath + 18 * Jolt + 2 * Tremble,
	             Side * 38 * Swing + 9 * Sway, 3 * Tremble + Side * 16 * Swing + 12 * Sway));
	Tail->SetRelativeRotation(FRotator(-8 * Low, 9 * Breath + 14 * Sway, 0));
	for (int32 Index = 0; Index < Uppers.Num(); ++Index)
	{
		const bool bRear = Index > 1;
		// Opposite corners move together at a walk. At a run the pairs do.
		const float At = Step + (bRun                         ? (bRear ? PI : 0) + .5f * (Index % 2)
		                         : (Index == 1 || Index == 2) ? PI
		                                                      : 0);
		const float Reach = bRun ? 34 : 17;
		const bool bGoing = Phase != EPhase::Fallen;
		// In a turn it marks time.
		const float Mark = Phase == EPhase::Turn ? FMath::Sin(Age * 14 + At) : 0;
		const float Paw = Phase == EPhase::Lower && Index == 0 ? FMath::Max(0.f, FMath::Sin(Age * 9)) : 0;
		const float Hip =
		    bGoing ? Reach * FMath::Sin(At) * FMath::Min(1.f, Stride / 40) + 14 * Mark + 26 * Paw : 0;
		const float Lift = bGoing ? FMath::Max(0.f, FMath::Cos(At)) * FMath::Min(1.f, Stride / 40) : 0;
		const float Brace = Low * (bRun ? 0 : bRear ? 10 : -9) + Daze * (bRear ? -8 : 11);
		Uppers[Index]->SetRelativeRotation(FRotator(Hip + Brace + Fall * (bRear ? -24 : 18), 0, 0));
		const float Bend =
		    (bRear ? -1 : 1) * ((bRun ? 46 : 26) * Lift + 30 * FMath::Max(0.f, Mark) + 40 * Paw);
		Lowers[Index]->SetRelativeRotation(FRotator(-Bend - Brace - Fall * (bRear ? 30 : 42), 0, 0));
	}
}
