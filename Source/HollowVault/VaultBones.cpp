#include "VaultBones.h"
#include "VaultCharacter.h"
#include "VaultHouseLamp.h"
#include "VaultLimb.h"
#include "VaultVitality.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

namespace BoneFrame
{
enum EPart
{
	Pelvis,
	Ribs,
	Skull,
	LeftUpperArm,
	RightUpperArm,
	LeftForearm,
	RightForearm,
	LeftHand,
	RightHand,
	LeftThigh,
	RightThigh,
	LeftShin,
	RightShin,
	LeftFoot,
	RightFoot,
	Hatchet,
	Count
};
constexpr double HipHeight = 91, Thigh = 43, Shin = 40, Ankle = 8, UpperArm = 30, Forearm = 26;
// From the hips.
const FVector Neck(0, 0, 51), Shoulder(-1, 17, 45);
constexpr float StalkSpeed = 128;
constexpr double Close = 132;
} // namespace BoneFrame

AVaultBones::AVaultBones()
{
	using namespace BoneFrame;
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Floor")));
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Deflection = TEXT("It will get up again. Light a lamp over it");
	Hull = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hull"));
	Hull->SetupAttachment(RootComponent);
	static const TCHAR* Assets[] = {TEXT("Pelvis"),   TEXT("Ribs"),    TEXT("Skull"),   TEXT("UpperArm"),
	                                TEXT("UpperArm"), TEXT("Forearm"), TEXT("Forearm"), TEXT("Hand"),
	                                TEXT("Hand"),     TEXT("Thigh"),   TEXT("Thigh"),   TEXT("Shin"),
	                                TEXT("Shin"),     TEXT("Foot"),    TEXT("Foot"),    TEXT("Hatchet")};
	static_assert(UE_ARRAY_COUNT(Assets) == BoneFrame::Count);
	for (int32 Index = 0; Index < BoneFrame::Count; ++Index)
	{
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*FString::Printf(TEXT("Bone %d"), Index));
		Mesh->SetupAttachment(RootComponent);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/OrmsHouse/Bones/%s.%s"), Assets[Index], Assets[Index])));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Parts.Add(Mesh);
	}
	Now = Goal();
}
void AVaultBones::Haunt(const FBox& InRoom)
{
	Room = InRoom;
	Home = GetActorTransform();
}
void AVaultBones::BeginPlay()
{
	Super::BeginPlay();
	Life->OnHit.AddUObject(this, &AVaultBones::React);
	Life->OnRestore.AddUObject(this, &AVaultBones::Restore);
	Life->Refuse.BindLambda([this] { return !IsLit(); });
	Life->Deflect.BindLambda([this](int32, const FVector&) { return !IsWhole(); });
	Stand(!bSleeper);
	Pose(0);
}
void AVaultBones::Sleep()
{
	bSleeper = true;
	Phase = EPhase::Asleep;
	Fallen = 1;
}
void AVaultBones::Rouse()
{
	if (Phase == EPhase::Asleep)
		Enter(EPhase::Rise);
}
void AVaultBones::LayToRest()
{
	if (Phase == EPhase::Over)
		return;
	Life->Health = 0;
	if (Fallen < .5f)
		Sound(TEXT("Collapse"));
	Enter(EPhase::Over);
}
bool AVaultBones::IsLit() const
{
	return AVaultHouseLamp::IsLitAt(*GetWorld(), GetActorLocation() + FVector(0, 0, 20));
}
bool AVaultBones::IsWhole() const
{
	return Phase != EPhase::Asleep && Phase != EPhase::Down && Phase != EPhase::Over && Phase != EPhase::Rise;
}
void AVaultBones::Sound(const TCHAR* Name, float Volume) const
{
	UGameplayStatics::PlaySoundAtLocation(
	    this,
	    LoadObject<USoundBase>(nullptr, *FString::Printf(TEXT("/Game/OrmsHouse/Bones/%s.%s"), Name, Name)),
	    GetActorLocation() + FVector(0, 0, 70), Volume);
}
void AVaultBones::Stand(bool bUp)
{
	// Lying down it stops nobody, but a blow can still find it.
	Hull->SetCapsuleSize(bUp ? 30 : 26, bUp ? 90 : 26);
	Hull->SetRelativeLocation({0, 0, bUp ? 90. : 18.});
	Hull->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	if (!bUp)
	{
		Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
		Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	}
	SetActorEnableCollision(Phase != EPhase::Over && Phase != EPhase::Asleep);
}
void AVaultBones::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	Life->bStopped = false;
	switch (Next)
	{
	case EPhase::Warn:
		Sound(TEXT("Rattle"));
		break;
	case EPhase::Down:
		Sound(TEXT("Collapse"));
		Stand(false);
		break;
	case EPhase::Rise:
		Sound(TEXT("Gather"));
		break;
	case EPhase::Over:
		Stand(false);
		break;
	default:
		break;
	}
}
void AVaultBones::React(int32 Remaining, int32 Stagger)
{
	Flinch = .3f;
	if (Remaining <= 0)
	{
		if (Phase != EPhase::Down)
			Sound(TEXT("Collapse"));
		Enter(EPhase::Over);
	}
	else if (Life->bRefused)
		Enter(EPhase::Down);
	else if (Warning() > 0 && Stagger >= FVaultItem::StopsAttack)
	{
		Enter(EPhase::Recover);
		Life->bStopped = true;
	}
	else if (Phase == EPhase::Wait || Phase == EPhase::Return)
		Enter(EPhase::Stalk);
}
void AVaultBones::Restore(int32 Health)
{
	SetActorTransform(Home);
	Flinch = Stride = Pace = Age = 0;
	Phase = Health <= 0 ? EPhase::Over : bSleeper ? EPhase::Asleep : EPhase::Wait;
	Fallen = Phase == EPhase::Wait ? 0 : 1;
	Now = Goal();
	Stand(Phase == EPhase::Wait);
	Pose(0);
}
bool AVaultBones::Move(const FVector& Direction, double Distance, FVector* Wall)
{
	const FVector From = GetActorLocation() + FVector(0, 0, 95);
	FHitResult Hit;
	const bool bBlocked = GetWorld()->SweepSingleByChannel(
	    Hit, From, From + Direction * Distance, FQuat::Identity, ECC_Pawn,
	    FCollisionShape::MakeCapsule(30, 74), FCollisionQueryParams(NAME_None, false, this));
	if (bBlocked && Wall)
		*Wall = Hit.ImpactNormal.GetSafeNormal2D();
	const double Travel = bBlocked ? FMath::Max(0., Hit.Distance - 1) : Distance;
	const FVector To = GetActorLocation() + Direction * Travel;
	if (!Room.IsInsideOrOn(To))
		return false;
	SetActorLocation(To);
	Stride += Travel;
	return !bBlocked;
}
void AVaultBones::Walk(const FVector& Way, float Delta)
{
	const FVector Flat = Way.GetSafeNormal2D();
	const double Step = FMath::Min<double>(BoneFrame::StalkSpeed * Delta, Way.Size2D());
	Skirting = FMath::Max(0.f, Skirting - Delta);
	FVector Wall = FVector::ZeroVector;
	if (Move(Flat, Step, &Wall) || Wall.IsNearlyZero())
		return;
	const FVector Along(-Wall.Y, Wall.X, 0);
	// Keep to one side until it is past, or it would shuffle to and fro.
	if (Skirting <= 0)
		Turning = FVector::DotProduct(Along, Flat) < 0 ? -1 : 1;
	Skirting = 1;
	if (!Move(Along * Turning, Step))
		Turning = -Turning;
}
void AVaultBones::Face(const FVector& Direction, float Delta, float Rate)
{
	if (!Direction.IsNearlyZero(1))
		SetActorRotation(
		    FMath::RInterpConstantTo(GetActorRotation(), {0, Direction.Rotation().Yaw, 0}, Delta, Rate));
}
void AVaultBones::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	const float Before = Stride;
	const FVector Offset = Hero->GetActorLocation() - GetActorLocation();
	const FVector Ahead = Offset.GetSafeNormal2D();
	const double Distance = Offset.Size2D();
	const bool bInRoom = !Hero->IsDefeated() && Room.IsInsideOrOn(Hero->GetActorLocation());
	if (!bInRoom && (Phase == EPhase::Stalk || Phase == EPhase::Warn || Phase == EPhase::Recover))
		Enter(EPhase::Return);
	switch (Phase)
	{
	case EPhase::Wait:
		if (bInRoom)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Stalk:
		Face(Offset, Delta, 230);
		if (Distance < BoneFrame::Close && FVector::DotProduct(GetActorForwardVector(), Ahead) > .9)
			Enter(EPhase::Warn);
		else if (Distance >= BoneFrame::Close)
			Walk(Offset, Delta);
		break;
	case EPhase::Warn:
		// The last part of a blow is committed. Step aside then, or guard.
		if (Warning() < .7f)
			Face(Offset, Delta, 170);
		if (Warning() >= 1)
		{
			Sound(TEXT("Chop"));
			FCollisionQueryParams Sight(NAME_None, false, this);
			Sight.AddIgnoredActor(Hero);
			if (Distance < BlowReach && FVector::DotProduct(GetActorForwardVector(), Ahead) > .6 &&
			    !GetWorld()->LineTraceTestByChannel(GetActorLocation() + FVector(0, 0, 100),
			                                        Hero->GetActorLocation(), ECC_Visibility, Sight))
				Hero->ReceiveImpact(Damage);
			Enter(EPhase::Recover);
		}
		break;
	case EPhase::Recover:
		if (Age >= RecoverTime)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Down:
		// A lamp lit over it ends it, whoever lit the lamp.
		if (Age > .5f && IsLit())
			Life->Hit(Life->Health, 0, *Hero);
		else if (Age >= DownTime)
			Enter(EPhase::Rise);
		break;
	case EPhase::Rise:
		if (IsLit() && !bSleeper)
			Life->Hit(Life->Health, 0, *Hero);
		else if (Age >= RiseTime)
		{
			if (Life->Health < Life->MaxHealth() / 2)
				Life->Health = Life->MaxHealth() / 2;
			Phase = EPhase::Stalk;
			Age = 0;
			Stand(true);
		}
		break;
	case EPhase::Return: {
		const FVector Back = Home.GetLocation() - GetActorLocation();
		if (bInRoom)
			Enter(EPhase::Stalk);
		else if (Back.Size2D() < 6 || Age > 12)
		{
			SetActorTransform(Home);
			Enter(EPhase::Wait);
		}
		else
		{
			Face(Back, Delta, 230);
			Walk(Back, Delta);
		}
		break;
	}
	case EPhase::Asleep:
	case EPhase::Over:
		break;
	}
	Pace = FMath::FInterpTo(Pace, Delta > 0 ? (Stride - Before) / Delta : 0, Delta, 12);
	if (FMath::FloorToInt(Stride / 52) != FMath::FloorToInt(Before / 52))
		Sound(TEXT("Tread"), .5f);
	Pose(Delta);
}
AVaultBones::FPosture AVaultBones::Goal() const
{
	using namespace BoneFrame;
	const FPosture Ready{{30, 22, 112}, {24, -20, 104}, HipHeight - 6, 10, 6, 118};
	const FPosture Raised{{-10, 24, 190}, {36, -18, 128}, HipHeight - 2, -10, 16, 205};
	const FPosture Struck{{62, 4, 92}, {10, -34, 96}, HipHeight - 16, 32, -16, 78};
	auto Mix = [](const FPosture& A, const FPosture& B, double T) {
		return FPosture{FMath::Lerp(A.Right, B.Right, T), FMath::Lerp(A.Left, B.Left, T),
		                FMath::Lerp(A.Hip, B.Hip, T),     FMath::Lerp(A.Lean, B.Lean, T),
		                FMath::Lerp(A.Twist, B.Twist, T), FMath::Lerp(A.Cut, B.Cut, T)};
	};
	switch (Phase)
	{
	case EPhase::Wait:
		return {{12, 24, 72}, {12, -24, 72}, HipHeight - 3, 14, 0, 72};
	case EPhase::Warn:
		return Mix(Raised, Struck, FMath::Square(FMath::Clamp((Warning() - .84f) / .16f, 0.f, 1.f)));
	case EPhase::Recover:
		return Mix(Life->bStopped ? Raised : Struck, Ready, FMath::SmoothStep(.35f, .9f, Age));
	default:
		return Ready;
	}
}
void AVaultBones::Pose(float Delta)
{
	using namespace BoneFrame;
	const FPosture Aim = Goal();
	const double Blend = Delta > 0 ? 1 - FMath::Exp(-(Warning() > .84f ? 42 : 8) * Delta) : 1;
	Now.Right = FMath::Lerp(Now.Right, Aim.Right, Blend);
	Now.Left = FMath::Lerp(Now.Left, Aim.Left, Blend);
	Now.Hip = FMath::Lerp(Now.Hip, Aim.Hip, Blend);
	Now.Lean = FMath::Lerp(Now.Lean, Aim.Lean, Blend);
	Now.Twist = FMath::Lerp(Now.Twist, Aim.Twist, Blend);
	Now.Cut = FMath::Lerp(Now.Cut, Aim.Cut, Blend);
	if (Delta > 0)
	{
		const bool bLies = Phase == EPhase::Down || Phase == EPhase::Over || Phase == EPhase::Asleep;
		Fallen = FMath::FInterpConstantTo(Fallen, bLies ? 1.f : 0.f, Delta, bLies ? 2.2f : 1 / RiseTime);
	}

	const double Time = GetWorld() ? GetWorld()->GetTimeSeconds() : 0;
	const double Going = FMath::Clamp(Pace / 90, 0., 1.);
	const double Step = Stride / 104 * TWO_PI;
	// Loose joints never hang quite still.
	const double Shiver = 1.2 * FMath::Sin(Time * 3.1) + .7 * FMath::Sin(Time * 7.3);
	const FVector Hips(-2, 0, Now.Hip + 2 * Going * FMath::Abs(FMath::Sin(Step)));
	const FQuat Upright =
	    FRotator(-Now.Lean + 40 * Flinch + .5 * Shiver, Now.Twist, 4 * Going * FMath::Sin(Step)).Quaternion();
	Parts[Pelvis]->SetRelativeLocationAndRotation(Hips, FRotator(-.3 * Now.Lean, .3 * Now.Twist, 0));
	Parts[Ribs]->SetRelativeLocationAndRotation(Hips, Upright);
	Parts[Skull]->SetRelativeLocationAndRotation(
	    Hips + Upright.RotateVector(Neck),
	    FRotator(Phase == EPhase::Wait ? -26 : 4 + Shiver, .4 * Now.Twist, 2.5 * Shiver));
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const double Sign = Side ? 1 : -1;
		const FVector Joint = Hips + Upright.RotateVector(Shoulder * FVector(1, Sign, 1));
		const FVector Hand =
		    VaultLimb::Bend(*Parts[LeftUpperArm + Side], *Parts[LeftForearm + Side], Joint,
		                    Side ? Now.Right : Now.Left, {-.6, .6 * Sign, -.5}, UpperArm, Forearm);
		const FQuat Palm = FRotator(Side ? Now.Cut - 90 : 50, 0, 0).Quaternion();
		Parts[LeftHand + Side]->SetRelativeLocationAndRotation(Hand, Palm);
		Parts[LeftHand + Side]->SetRelativeScale3D({1, Sign, 1});
		if (Side)
			// It lies across the palm, with the blade away from the wrist.
			Parts[Hatchet]->SetRelativeLocationAndRotation(Hand + Palm.RotateVector({0, 0, -7}), Palm);
		const double At = Step + (Side ? PI : 0);
		const FVector Foot(25 * Going * FMath::Sin(At) + (1 - Going) * (Side ? -9 : 12), Sign * 11,
		                   Ankle + 9 * Going * FMath::Max(0., FMath::Cos(At)));
		const FVector Heel =
		    VaultLimb::Bend(*Parts[LeftThigh + Side], *Parts[LeftShin + Side],
		                    Hips + FVector(0, Sign * 9, -4), Foot, {1, .1 * Sign, .2}, Thigh, Shin);
		Parts[LeftFoot + Side]->SetRelativeLocationAndRotation(
		    Heel, FRotator(-24 * Going * FMath::Max(0., -FMath::Sin(At)), 6 * Sign, 0));
		Parts[LeftFoot + Side]->SetRelativeScale3D({1, Sign, 1});
	}
	if (Fallen <= 0)
		return;
	// Each bone drops where it was and rolls a little way. The same bones gather again.
	FRandomStream Lot(4127);
	for (int32 Index = 0; Index < BoneFrame::Count; ++Index)
	{
		const double Turn = Lot.FRandRange(0, 360), Away = Lot.FRandRange(8, 46);
		const bool bLink = Index >= LeftUpperArm && Index != LeftHand && Index != RightHand &&
		                   Index != LeftFoot && Index != RightFoot;
		FVector Rest = FRotator(0, Turn, 0).RotateVector({Away, 0, 0});
		FRotator Lie(bLink ? 88 : 0, Turn, bLink ? 0 : Lot.FRandRange(-24, 24));
		Rest.Z = Index == Ribs ? 14 : Index == Pelvis ? 10 : Index == Skull ? 3 : 3.5;
		if (Index == Ribs)
		{
			Rest = {-34, 4, 15};
			Lie = {-86, 0, 0};
		}
		else if (Index == Skull)
			Rest = {38, -16, 9};
		const double T = Fallen * Fallen * (3 - 2 * Fallen);
		auto& Part = *Parts[Index];
		const FVector From = Part.GetRelativeLocation();
		// Gravity: the fall is late and quick, the roll even.
		Part.SetRelativeLocationAndRotation(
		    {FMath::Lerp(From.X, Rest.X, T), FMath::Lerp(From.Y, Rest.Y, T),
		     FMath::Lerp(From.Z, Rest.Z, FMath::Square(Fallen))},
		    FQuat::Slerp(Part.GetRelativeRotation().Quaternion(), Lie.Quaternion(), T));
	}
}
