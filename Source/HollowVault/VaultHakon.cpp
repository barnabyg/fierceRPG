#include "VaultHakon.h"
#include "VaultCharacter.h"
#include "VaultPresentation.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundWave.h"

namespace HakonBody
{
constexpr double HipHeight = 91, Thigh = 44, Shin = 42, Ankle = 9;
constexpr double UpperArm = 31, Forearm = 30;
constexpr double Neck = 54;
const FVector Shoulder(-1, 26, 52);
constexpr float StalkSpeed = 148, SearchSpeed = 95;
constexpr float WakeTime = 1.25f, QuenchTime = 1.5f;
// Close enough to start on somebody, and far enough to run at them.
constexpr double Close = 150, Far = 420;

// Turn a link that hangs along -Z so that it joins two points.
void Join(USceneComponent& Link, const FVector& Start, const FVector& End, double Length)
{
	const FVector Span = End - Start;
	Link.SetRelativeLocationAndRotation(
	    Start, FQuat::FindBetweenNormals(-FVector::UpVector,
	                                     Span.GetSafeNormal(UE_SMALL_NUMBER, -FVector::UpVector)));
	Link.SetRelativeScale3D({1, 1, FMath::Max(.6, Span.Size() / Length)});
}
// Bend a limb of two links towards the pole. Returns where its end came to, if the target is out of reach.
FVector Bend(USceneComponent& Upper, USceneComponent& Lower, const FVector& Root, FVector End,
             const FVector& Pole, double First, double Second)
{
	const FVector Along = (End - Root).GetSafeNormal(UE_SMALL_NUMBER, -FVector::UpVector);
	const double Reach =
	    FMath::Clamp(FVector::Dist(Root, End), FMath::Abs(First - Second) + 1, First + Second - .5);
	End = Root + Along * Reach;
	const double Base = (First * First - Second * Second + Reach * Reach) / (2 * Reach);
	const double Out = FMath::Sqrt(FMath::Max(0., First * First - Base * Base));
	const FVector Side = (Pole - Along * FVector::DotProduct(Pole, Along)).GetSafeNormal();
	const FVector Joint = Root + Along * Base + Side * Out;
	Join(Upper, Root, Joint, First);
	Join(Lower, Joint, End, Second);
	return End;
}
} // namespace HakonBody

AVaultHakon::AVaultHakon()
{
	PrimaryActorTick.bCanEverTick = true;
	CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Legs")))
	    ->SetCollisionProfileName(TEXT("NoCollision"));
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Label = TEXT("Hakon");
	Life->Health = 150;
	Life->RewardXP = 160;
	auto Part = [this](const FString& Name, const TCHAR* Asset, USceneComponent* Parent) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
		Mesh->SetupAttachment(Parent);
		Mesh->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Mine/Hakon/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Torso = Part(TEXT("Torso"), TEXT("Torso"), RootComponent);
	Skirt = Part(TEXT("Skirt"), TEXT("Skirt"), RootComponent);
	Skull = Part(TEXT("Skull"), TEXT("Head"), Torso);
	Skull->SetRelativeLocation({3, 0, HakonBody::Neck});
	Hammer = Part(TEXT("Hammer"), TEXT("Hammer"), RootComponent);
	for (const bool bRight : {false, true})
	{
		auto Limb = [&](const TCHAR* Asset) {
			auto* Mesh =
			    Part(FString(Asset) + (bRight ? TEXT(" right") : TEXT(" left")), Asset, RootComponent);
			return Mesh;
		};
		UpperArms.Add(Limb(TEXT("UpperArm")));
		Forearms.Add(Limb(TEXT("Forearm")));
		Fists.Add(Limb(TEXT("Fist")));
		Thighs.Add(Limb(TEXT("Thigh")));
		Shins.Add(Limb(TEXT("Shin")));
		Boots.Add(Limb(TEXT("Boot")));
	}
	// The stub of a candle on his cap. It is all that shows once the lamps are out.
	Candle = CreateDefaultSubobject<UPointLightComponent>(TEXT("Candle"));
	Candle->SetupAttachment(Skull);
	Candle->SetRelativeLocation({34, 0, 30});
	Candle->SetLightColor(FLinearColor(1, .55f, .22f));
	Candle->SetAttenuationRadius(520);
	Candle->SetIntensity(120);
	Candle->SetCastShadows(false);
	for (const TCHAR* Name : {TEXT("Knock"), TEXT("Scrape"), TEXT("Heft"), TEXT("Sweep"), TEXT("Crash"),
	                          TEXT("Quench"), TEXT("Step")})
		Sounds.Add(Name, LoadObject<USoundWave>(
		                     nullptr, *FString::Printf(TEXT("/Game/Mine/Hakon/%s.%s"), Name, Name)));
	FVaultPresentation Kneeling;
	Kneeling.Eyes = {16, 0, 123};
	Kneeling.MotionRange = .6f;
	Kneeling.Lens = {150, 10, 122};
	Kneeling.Target = {12, 0, 104};
	Kneeling.YawOffset = -17;
	Kneeling.FieldOfView = 62;
	Kneeling.Details = {{20, 0, 104}, {40, 0, 60}};
	Present(Kneeling);
	SpeakFrom(*Skull);
	Conversation.Speaker = TEXT("Hakon");
	Now = Goal();
}
void AVaultHakon::BeginPlay()
{
	Super::BeginPlay();
	Home = GetActorTransform();
	Life->OnHit.AddUObject(this, &AVaultHakon::React);
	Life->OnRestore.AddUObject(this, &AVaultHakon::RestoreEncounter);
	Range = NewObject<USoundAttenuation>(this);
	Range->Attenuation.AttenuationShapeExtents = FVector(350, 0, 0);
	Range->Attenuation.FalloffDistance = 2200;
	for (TActorIterator<AActor> Actor(GetWorld()); Actor; ++Actor)
	{
		if (*Actor == this)
			continue;
		TInlineComponentArray<UPointLightComponent*> Found(*Actor);
		for (auto* Light : Found)
			if (Hall.IsInsideOrOn(Light->GetComponentLocation()))
				Lamps.Add({Light, Light->Intensity});
	}
	Stand(false);
	Pose(0);
}
FVaultOffer AVaultHakon::Offer() const
{
	// Nobody talks to him before he has put down the hammer.
	return Phase == EPhase::Kneel && Age > 1.2f ? Super::Offer() : FVaultOffer{};
}
void AVaultHakon::Stand(bool bKneeling)
{
	auto* Body = CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Body")));
	const double Half = bKneeling ? 66 : 94;
	Body->SetRelativeLocation({bKneeling ? 6. : 0., 0, Half});
	Body->SetBoxExtent({31, 32, Half});
}
void AVaultHakon::Sound(const TCHAR* Name, float Volume)
{
	UGameplayStatics::PlaySoundAtLocation(this, Sounds.FindRef(Name), GetActorLocation() + FVector(0, 0, 60),
	                                      Volume, 1, 0, Range);
}
float AVaultHakon::Warning() const
{
	const float Length = Phase == EPhase::FirstBlow          ? FirstWarning
	                     : Phase == EPhase::SecondBlow       ? SecondWarning
	                     : Phase == EPhase::Scrape           ? ScrapeWarning
	                     : Phase == EPhase::Lower            ? ChargeWarning
	                     : Phase == EPhase::Quench && !bDark ? QuenchWarning
	                                                         : 0;
	return Length > 0 ? FMath::Clamp(Age / Length, 0.f, 1.f) : 0;
}
void AVaultHakon::Enter(EPhase Next)
{
	Phase = Next;
	Age = 0;
	Life->bStopped = false;
	switch (Next)
	{
	case EPhase::Wake:
	case EPhase::FirstBlow:
	case EPhase::SecondBlow:
	case EPhase::Lower:
		Sound(TEXT("Heft"));
		break;
	case EPhase::Scrape:
		Sound(TEXT("Scrape"));
		break;
	case EPhase::Sweep:
		bConnected = false;
		Sound(TEXT("Sweep"));
		break;
	case EPhase::Charge:
		bConnected = false;
		Run = GetActorForwardVector();
		RunLeft = 1100;
		break;
	case EPhase::Stagger:
		Sound(TEXT("Crash"));
		break;
	case EPhase::Kneel:
		Stand(true);
		bDark = false;
		break;
	default:
		break;
	}
}
void AVaultHakon::React(int32 Remaining, int32 Stagger)
{
	Flinch = FMath::Clamp(.14f * Stagger, .1f, .42f);
	if (!Remaining)
	{
		Sound(TEXT("Heft"));
		Sound(TEXT("Crash"), .4f);
		Enter(EPhase::Kneel);
		return;
	}
	// A blow tells him where they are.
	if (const auto* Hero = UGameplayStatics::GetPlayerCharacter(this, 0))
	{
		Heard = Hero->GetActorLocation();
		Quiet = 0;
	}
	// Half beaten, he goes for the lamps at once, whatever he was doing.
	if (!bDark && Phase != EPhase::Quench && Remaining * 2 <= Life->MaxHealth())
		Enter(EPhase::Quench);
	else if (Stagger >= FVaultItem::StopsAttack && Warning() > 0 && Phase != EPhase::Quench)
	{
		Enter(EPhase::Recover);
		Life->bStopped = true;
	}
	else if (Phase == EPhase::Wait || Phase == EPhase::Return)
		Enter(EPhase::Wake);
	else if (Phase == EPhase::Listen)
		Enter(EPhase::FirstBlow);
}
void AVaultHakon::RestoreEncounter(int32 Health)
{
	SetActorTransform(Home);
	Flinch = Stride = Pace = 0;
	Quiet = Hush;
	RestedAt = 0;
	bDark = false;
	bWasAirborne = false;
	Enter(Health > 0 ? EPhase::Wait : EPhase::Kneel);
	Stand(Health <= 0);
	if (Health <= 0)
		Age = 5;
	Now = Goal();
	Gloom = 0;
	Shade(0);
	Pose(0);
}
void AVaultHakon::Hear(const AVaultCharacter& Hero)
{
	const auto& Feet = *Hero.GetCharacterMovement();
	const bool bLanded = bWasAirborne && Feet.IsMovingOnGround();
	bWasAirborne = !Feet.IsMovingOnGround();
	if (bLanded || (Feet.IsMovingOnGround() && Hero.GetVelocity().Size2D() > 45))
	{
		Heard = Hero.GetActorLocation();
		Quiet = 0;
	}
}
bool AVaultHakon::Reaches(const AVaultCharacter& Hero, double Reach, double Front) const
{
	const FVector Offset = Hero.GetActorLocation() - GetActorLocation();
	FCollisionQueryParams Sight(NAME_None, false, this);
	Sight.AddIgnoredActor(&Hero);
	return Offset.Size2D() < Reach && Offset.Z < 190 &&
	       FVector::DotProduct(GetActorForwardVector(), Offset.GetSafeNormal2D()) > Front &&
	       !GetWorld()->LineTraceTestByChannel(GetActorLocation() + FVector(0, 0, 90),
	                                           Hero.GetActorLocation(), ECC_Visibility, Sight);
}
bool AVaultHakon::IsKeptClear(const FVector& Place) const
{
	return KeepClear.ContainsByPredicate(
	    [&Place](const FBox& Doorway) { return Doorway.IsInsideOrOn(Place); });
}
bool AVaultHakon::Move(const FVector& Direction, double Distance)
{
	const FVector From = GetActorLocation() + FVector(0, 0, 100);
	FHitResult Hit;
	const bool bBlocked = GetWorld()->SweepSingleByChannel(
	    Hit, From, From + Direction * Distance, FQuat::Identity, ECC_Pawn,
	    FCollisionShape::MakeCapsule(34, 78), FCollisionQueryParams(NAME_None, false, this));
	const double Travel = bBlocked ? FMath::Max(0., Hit.Distance - 1) : Distance;
	const FVector To = GetActorLocation() + Direction * Travel;
	if (IsKeptClear(To))
		return false;
	SetActorLocation(To);
	Stride += Travel;
	return !bBlocked;
}
void AVaultHakon::Face(const FVector& Direction, float Delta, float Rate)
{
	if (!Direction.IsNearlyZero(1))
		SetActorRotation(
		    FMath::RInterpConstantTo(GetActorRotation(), {0, Direction.Rotation().Yaw, 0}, Delta, Rate));
}
void AVaultHakon::Tick(float Delta)
{
	Super::Tick(Delta);
	Age += Delta;
	Quiet += Delta;
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (!Hero)
		return;
	Hear(*Hero);
	const FVector Position = GetActorLocation();
	const FVector Player = Hero->GetActorLocation();
	const bool bInHall = !Hero->IsDefeated() && Hall.IsInsideOrOn(Player);
	const float Before = Stride;
	if (!bInHall && Phase != EPhase::Wait && Phase != EPhase::Return && Phase != EPhase::Kneel)
		Enter(EPhase::Return);
	// With the lamps out he has only his ears.
	const FVector Mark = bDark ? Heard : Player;
	const FVector Offset = Mark - Position;
	const FVector Ahead = Offset.GetSafeNormal2D();
	const double Distance = Offset.Size2D();
	switch (Phase)
	{
	case EPhase::Wait:
		if (bInHall)
			Enter(EPhase::Wake);
		break;
	case EPhase::Wake:
		Face(Offset, Delta, 200);
		if (Age >= HakonBody::WakeTime)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Stalk: {
		Face(Offset, Delta, 260);
		if (bDark && Quiet > Hush && Distance < HakonBody::Close)
		{
			Enter(EPhase::Listen);
			break;
		}
		if (Distance < HakonBody::Close)
		{
			Enter(EPhase::FirstBlow);
			break;
		}
		const double Facing = FVector::DotProduct(GetActorForwardVector(), Ahead);
		if (!bDark && Distance > HakonBody::Far && Facing > .98 && GetWorld()->GetTimeSeconds() > RestedAt)
		{
			Enter(EPhase::Lower);
		if (Move(Ahead, FMath::Min<double>(Speed * Delta, Distance)))
			break;
		// He strikes at somebody in a doorway from outside it.
		if (Distance < BlowReach && (!bDark || Quiet <= Hush))
			Enter(EPhase::FirstBlow);
			break;
		}
		const float Speed = Quiet > Hush && bDark ? HakonBody::SearchSpeed : HakonBody::StalkSpeed;
		// He goes round whatever is in his way, and gives up on a sound that he cannot reach.
		if (!Move(Ahead, FMath::Min<double>(Speed * Delta, Distance)) &&
		    !Move(FVector(-Ahead.Y, Ahead.X, 0), Speed * Delta) && bDark)
			Enter(EPhase::Listen);
		break;
	}
	case EPhase::FirstBlow:
	case EPhase::SecondBlow: {
		const bool bFirst = Phase == EPhase::FirstBlow;
		// The last part of a blow is committed. Step aside then, or guard.
		if (Warning() < .72f)
		{
			Face(Offset, Delta, 150);
			if (Distance > 125 && Distance < 320)
				Move(Ahead, 70 * Delta);
		}
		if (Warning() >= 1)
		{
			Sound(TEXT("Knock"));
			if (Reaches(*Hero, BlowReach, .55))
				Hero->ReceiveImpact(Damage);
			Enter(bFirst ? EPhase::SecondBlow : EPhase::Scrape);
		}
		break;
	}
	case EPhase::Scrape:
		if (Warning() < .6f)
			Face(Offset, Delta, 90);
		if (Warning() >= 1)
			Enter(EPhase::Sweep);
		break;
	case EPhase::Sweep:
		if (!bConnected && Age >= SweepTime * .4f)
		{
			bConnected = true;
			if (Reaches(*Hero, SweepReach, -.5))
				Hero->ReceiveSweep(Damage);
		}
		if (Age >= SweepTime)
			Enter(EPhase::Recover);
		break;
	case EPhase::Recover:
		if (Age >= Recovery)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Lower:
		if (Warning() < .75f)
			Face(Offset, Delta, 200);
		if (Warning() >= 1)
			Enter(EPhase::Charge);
		break;
	case EPhase::Charge: {
		const double Step = FMath::Min<double>(ChargeSpeed * Delta, RunLeft);
		RunLeft -= Step;
		const bool bClear = Move(Run, Step);
		RestedAt = GetWorld()->GetTimeSeconds() + 6;
		if (FVector::Dist2D(Player, GetActorLocation()) < 82 &&
		    FVector::DotProduct(Run, Player - Position) > 0)
		{
			Hero->ReceiveImpact(Damage);
			Enter(EPhase::Recover);
		}
		else if (!bClear)
			Enter(IsKeptClear(GetActorLocation() + Run * (Step + 2)) ? EPhase::Recover : EPhase::Stagger);
		else if (RunLeft <= 0 || FVector::DotProduct(Run, Player - GetActorLocation()) < -260)
			Enter(EPhase::Recover);
		break;
	}
	case EPhase::Stagger:
		if (Age >= Staggered)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Quench:
		if (!bDark && Warning() < .7f)
			Face(Offset, Delta, 150);
		if (!bDark && Warning() >= 1)
		{
			if (Reaches(*Hero, BlowReach, .55))
				Hero->ReceiveImpact(Damage);
			bDark = true;
			Sound(TEXT("Knock"));
			Sound(TEXT("Quench"));
		}
		if (Age >= HakonBody::QuenchTime)
			Enter(EPhase::Stalk);
		break;
	case EPhase::Listen:
		if (Quiet == 0 && Age > .25f && Age < ListenTime - .7f)
			// He has them again. The hammer has to come up first.
			Age = ListenTime - .7f;
		if (Age >= ListenTime)
		{
			// Hearing nothing, he tries the middle of the hall.
			if (Quiet > Hush)
				Heard = Home.GetLocation();
			Enter(EPhase::Stalk);
		}
		break;
	case EPhase::Return: {
		bDark = false;
		const FVector Back = Home.GetLocation() - Position;
		if (bInHall)
			Enter(EPhase::Wake);
		else if (Back.Size2D() < 6 || Age > 12)
		{
			SetActorTransform(Home);
			Enter(EPhase::Wait);
		}
		else
		{
			Face(Back, Delta, 260);
			if (!Move(Back.GetSafeNormal2D(),
			          FMath::Min<double>(HakonBody::StalkSpeed * Delta, Back.Size2D())))
				Move(FVector(-Back.Y, Back.X, 0).GetSafeNormal(), HakonBody::StalkSpeed * Delta);
		}
		break;
	}
	case EPhase::Kneel:
		break;
	}
	Pace = FMath::FInterpTo(Pace, Delta > 0 ? (Stride - Before) / Delta : 0, Delta, 12);
	if (FMath::FloorToInt(Stride / 58) != FMath::FloorToInt(Before / 58))
		Sound(TEXT("Step"), Phase == EPhase::Charge ? 1 : .6f);
	Shade(Delta);
	Pose(Delta);
}
void AVaultHakon::Shade(float Delta)
{
	const float Goal = bDark ? 1 : 0;
	if (Delta > 0 && Gloom == Goal)
		return;
	Gloom = FMath::FInterpConstantTo(Gloom, Goal, Delta, bDark ? 3.5f : .8f);
	for (const auto& [Light, Intensity] : Lamps)
		if (Light.IsValid())
			// Enough is left to see the walls by.
			Light->SetIntensity(Intensity * FMath::Lerp(1.f, .17f, Gloom));
}
bool AVaultHakon::Express(const FQuat& Look, FVector2D, float)
{
	Attention = Look;
	return true;
}
AVaultHakon::FStance AVaultHakon::Goal() const
{
	using namespace HakonBody;
	const FStance Ready{{34, 20, 88}, {58, -34, 138}, HipHeight - 4, 7, -8, 4};
	const FStance Raised{{16, 6, 158}, {-44, 4, 226}, HipHeight, -11, 0, 8};
	const FStance Struck{{62, 4, 66}, {128, 2, 9}, HipHeight - 22, 38, 0, -14};
	const FStance Dragged{{6, 40, 66}, {-58, 112, 9}, HipHeight - 13, 15, 52, 2};
	const FStance Swept{{22, -34, 76}, {8, -128, 52}, HipHeight - 9, 14, -52, 2};
	auto Mix = [](const FStance& A, const FStance& B, double T) {
		return FStance{FMath::Lerp(A.Butt, B.Butt, T),   FMath::Lerp(A.Head, B.Head, T),
		               FMath::Lerp(A.Hip, B.Hip, T),     FMath::Lerp(A.Lean, B.Lean, T),
		               FMath::Lerp(A.Twist, B.Twist, T), FMath::Lerp(A.Nod, B.Nod, T)};
	};
	switch (Phase)
	{
	case EPhase::Wait: {
		// Leaning on the hammer with his head down.
		return {{40, 0, 96}, {46, 0, 5}, HipHeight - 5, 17, 0, -26};
	}
	case EPhase::FirstBlow:
	case EPhase::SecondBlow: {
		const float Fall = FMath::Square(FMath::Clamp((Warning() - .86f) / .14f, 0.f, 1.f));
		return Mix(Raised, Struck, Fall);
	}
	case EPhase::Scrape:
		return Dragged;
	case EPhase::Sweep: {
		// Round the front, close to the ground.
		const double T = FMath::SmoothStep(0.f, 1.f, Age / SweepTime);
		FStance Swing = Mix(Dragged, Swept, T);
		const double Yaw = FMath::DegreesToRadians(FMath::Lerp(118., -88., T));
		Swing.Head = FVector(FMath::Cos(Yaw) * 128, FMath::Sin(Yaw) * 128, FMath::Lerp(9., 50., T));
		Swing.Butt = FVector(FMath::Cos(Yaw) * 42, FMath::Sin(Yaw) * 42, 74);
		return Swing;
	}
	case EPhase::Recover:
		return Mix(Life->bStopped ? Raised : Swept, {{26, 14, 82}, {70, -30, 9}, HipHeight - 11, 25, -8, -14},
		           FMath::SmoothStep(.1f, .5f, Age));
	case EPhase::Lower:
	case EPhase::Charge:
		return {{40, 34, 112}, {52, -52, 122}, HipHeight - 13, 33, 14, 20};
	case EPhase::Stagger:
		return {{20, 28, 78},
		        {44, 74, 8},
		        HipHeight - 24,
		        28 + 5 * FMath::Sin(Age * 4.),
		        12 * FMath::Sin(Age * 2.6),
		        -30};
	case EPhase::Quench:
		return Mix(Raised, Struck,
		           FMath::Square(FMath::Clamp((Age / QuenchWarning - .86f) / .14f, 0.f, 1.f)));
	case EPhase::Listen:
		return {{34, 22, 96}, {-12, 38, 176}, HipHeight - 9, 9, 24 * FMath::Sin(Age * 2.1), 5};
	case EPhase::Kneel:
		return {{58, 44, 7}, {66, -50, 8}, 48, 15, 0, -6};
	default:
		return Ready;
	}
}
void AVaultHakon::Pose(float Delta)
{
	using namespace HakonBody;
	const FStance Aim = Goal();
	const bool bSwift = Warning() > .86f || Phase == EPhase::Sweep || Phase == EPhase::Quench;
	const float Rate = bSwift ? 40 : Phase == EPhase::Kneel ? 3.2f : 7;
	const double Blend = Delta > 0 ? 1 - FMath::Exp(-Rate * Delta) : 1;
	Now.Butt = FMath::Lerp(Now.Butt, Aim.Butt, Blend);
	Now.Head = FMath::Lerp(Now.Head, Aim.Head, Blend);
	Now.Hip = FMath::Lerp(Now.Hip, Aim.Hip, Blend);
	Now.Lean = FMath::Lerp(Now.Lean, Aim.Lean, Blend);
	Now.Twist = FMath::Lerp(Now.Twist, Aim.Twist, Blend);
	Now.Nod = FMath::Lerp(Now.Nod, Aim.Nod, Blend);

	const double Going = FMath::Clamp(Pace / 110, 0., 1.);
	const double Step = Stride / 116 * TWO_PI;
	const double Breath = FMath::Sin(GetWorld()->GetTimeSeconds() * 1.7);
	const double Kneeling = FMath::Clamp((HipHeight - 26 - Now.Hip) / 17, 0., 1.);
	const FVector Hips(-3, 0, Now.Hip + 1.6 * Going * FMath::Abs(FMath::Sin(Step)));
	const FQuat Upright = FRotator(-Now.Lean + 9 * Flinch / .3 + .6 * Breath, Now.Twist, 0).Quaternion();
	Torso->SetRelativeLocationAndRotation(Hips, Upright);
	Skirt->SetRelativeLocationAndRotation(
	    Hips + FVector(0, 0, 3),
	    FRotator(-.35 * Now.Lean - 11 * Kneeling + 3 * Going * FMath::Sin(Step), .35 * Now.Twist, 0));
	// Kneeling, the hem spreads over the ground.
	Skirt->SetRelativeScale3D({1 + .22 * Kneeling, 1 + .16 * Kneeling, 1 - .16 * Kneeling});
	// Keep his face towards whoever he is fighting or talking to, however far he leans.
	Skull->SetRelativeRotation(FRotator(.72 * Now.Lean + Now.Nod, -.6 * Now.Twist, 0).Quaternion() *
	                           FQuat::Slerp(FQuat::Identity, Attention,
	                                        Phase == EPhase::Kneel ? FMath::Clamp(Age - 1.f, 0.f, 1.f) : 0));

	const FVector Haft = (Now.Head - Now.Butt).GetSafeNormal();
	const FQuat Held =
	    FRotationMatrix::MakeFromZX(Haft, FVector::ForwardVector + FVector(.01, 0, .02)).ToQuat();
	Hammer->SetRelativeLocationAndRotation(Now.Butt - Haft * 6, Held);
	for (int32 Index = 0; Index < 2; ++Index)
	{
		const double Side = Index ? 1 : -1;
		const FVector Joint = Hips + Upright.RotateVector(Shoulder * FVector(1, Side, 1));
		// The right hand holds the end of the haft and the left hand slides up it.
		FVector Grip = Now.Butt + Haft * (Index ? 4 : 34);
		FQuat Palm = Held;
		if (Index == 0)
		{
			// Kneeling, he rests it on his knee.
			const FVector Knee(37, -17, 57);
			Grip = FMath::Lerp(Grip, Knee, Kneeling);
			Palm = FQuat::Slerp(Held, FRotator(90, 0, 0).Quaternion(), Kneeling);
		}
		const FVector Hand = Bend(*UpperArms[Index], *Forearms[Index], Joint, Grip, {-.55, .75 * Side, -.6},
		                          UpperArm, Forearm);
		Fists[Index]->SetRelativeLocationAndRotation(Hand, Palm);
		Fists[Index]->SetRelativeScale3D({1, Side, 1});

		const double At = Step + (Index ? PI : 0);
		const double Reach = Phase == EPhase::Charge ? 44 : 27;
		FVector Foot(Reach * Going * FMath::Sin(At) + (1 - Going) * (Index ? -13 : 15), Side * 15,
		             Ankle + 11 * Going * FMath::Max(0., FMath::Cos(At)));
		double Tip = -26 * Going * FMath::Max(0., -FMath::Sin(At));
		// One knee goes to the ground.
		Foot = FMath::Lerp(Foot, Index ? FVector(-43, 15, 13) : FVector(36, -17, Ankle), Kneeling);
		Tip = FMath::Lerp(Tip, Index ? -62. : 0., Kneeling);
		const FVector Heel = Bend(*Thighs[Index], *Shins[Index], Hips + FVector(2, Side * 11, 0), Foot,
		                          {1, .12 * Side, Index ? -.5 * Kneeling : .2}, Thigh, Shin);
		Boots[Index]->SetRelativeLocationAndRotation(Heel, FRotator(Tip, 5 * Side, 0));
		Boots[Index]->SetRelativeScale3D({1, Side, 1});
	}
	Candle->SetIntensity(120 + 9 * FMath::Sin(GetWorld()->GetTimeSeconds() * 11.3) + 2 * Breath);
}
