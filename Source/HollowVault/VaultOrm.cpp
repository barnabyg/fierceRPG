#include "VaultOrm.h"
#include "Presentation/Eira.h"
#include "VaultBones.h"
#include "VaultCharacter.h"
#include "VaultHouseLamp.h"
#include "VaultLimb.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkinnedMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundBase.h"

namespace OrmBody
{
constexpr double UpperArm = 33, Forearm = 31, Kneel = 52;
// From the floor beneath him while he stands.
const FVector Shoulder(-1, 21, 143), Neck(1, 0, 158);
} // namespace OrmBody

AVaultOrm::AVaultOrm()
{
	PrimaryActorTick.bCanEverTick = true;
	CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Legs")))
	    ->SetCollisionProfileName(TEXT("NoCollision"));
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Deflection = TEXT("Only light can hold him. Light a lamp");
	Figure = CreateDefaultSubobject<USceneComponent>(TEXT("Figure"));
	Figure->SetupAttachment(RootComponent);
	auto Part = [this](const FString& Name, const TCHAR* Asset) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(*Name);
		Mesh->SetupAttachment(Figure);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/OrmsHouse/Orm/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Mesh;
	};
	Robe = Part(TEXT("Robe"), TEXT("Robe"));
	Skull = Part(TEXT("Skull"), TEXT("Head"));
	Skull->SetRelativeLocation(OrmBody::Neck);
	for (const TCHAR* Side : {TEXT("left"), TEXT("right")})
		for (const TCHAR* Link : {TEXT("Sleeve"), TEXT("Cuff"), TEXT("Palm")})
			Arms.Add(Part(FString(Link) + TEXT(" ") + Side, Link));
	Chill = CreateDefaultSubobject<UPointLightComponent>(TEXT("Chill"));
	Chill->SetupAttachment(Figure);
	Chill->SetRelativeLocation({52, -48, 150});
	Chill->SetLightColor(FLinearColor(.68f, .8f, 1.f));
	Chill->SetAttenuationRadius(340);
	Chill->SetIntensity(170);
	Chill->SetCastShadows(false);
	FVaultPresentation Kneeling;
	Kneeling.Eyes = {14, 0, 122};
	Kneeling.MotionRange = .6f;
	Kneeling.Tempo = .6f;
	Kneeling.Lens = {128, 12, 124};
	Kneeling.Target = {10, 0, 106};
	Kneeling.YawOffset = -17;
	Kneeling.FieldOfView = 60;
	Kneeling.Details = {{20, 0, 104}, {36, 0, 60}};
	Present(Kneeling);
	SpeakFrom(*Skull);
	Conversation.Speaker = TEXT("Orm");
}
void AVaultOrm::Haunt(const FBox& Room, AVaultBones& Servant)
{
	Ghost.Room = Room;
	Ghost.Home = GetActorLocation();
	Ghost.Yaw = GetActorRotation().Yaw;
	Ghost.Damage = Damage;
	Ghost.SnuffTime = 1.8f;
	Ghost.bMaster = true;
	Steward = &Servant;
}
void AVaultOrm::BeginPlay()
{
	Super::BeginPlay();
	Ghost.Sound = [this](const TCHAR* Name) {
		UGameplayStatics::PlaySoundAtLocation(
		    this,
		    LoadObject<USoundBase>(nullptr,
		                           *FString::Printf(TEXT("/Game/OrmsHouse/Shade/%s.%s"), Name, Name)),
		    GetActorLocation() + FVector(0, 0, 130), 1, .78f);
	};
	Ghost.OnMoaned = [this] { Steward->Rouse(); };
	Life->OnHit.AddUObject(this, &AVaultOrm::React);
	Life->OnRestore.AddUObject(this, &AVaultOrm::Restore);
	Life->Deflect.BindLambda([this](int32, const FVector&) { return !IsLit(); });
	TInlineComponentArray<UStaticMeshComponent*> Meshes(this);
	for (auto* Mesh : Meshes)
		for (int32 Slot = 0; Slot < Mesh->GetNumMaterials(); ++Slot)
			Skins.Add(Mesh->CreateDynamicMaterialInstance(Slot));
	Stand(false);
	Pose(0);
}
bool AVaultOrm::IsLit() const
{
	return AVaultHouseLamp::IsLitAt(*GetWorld(), GetActorLocation() + FVector(0, 0, 20));
}
FVaultOffer AVaultOrm::Offer() const
{
	return IsKneeling() && Ghost.Age > 1.4f ? Super::Offer() : FVaultOffer{};
}
void AVaultOrm::Stand(bool bKneeling)
{
	auto* Body = CastChecked<UBoxComponent>(GetDefaultSubobjectByName(TEXT("Body")));
	const double Half = bKneeling ? 64 : 96;
	Body->SetRelativeLocation({0, 0, Half + 4});
	Body->SetBoxExtent({28, 30, Half});
	Body->SetCollisionProfileName(TEXT("BlockAll"));
	if (bKneeling)
		return;
	// A ghost stops nobody. A blow can still find him.
	Body->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Body->SetCollisionResponseToAllChannels(ECR_Ignore);
	Body->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}
void AVaultOrm::React(int32 Remaining, int32 Stagger)
{
	Flinch = .3f;
	if (Remaining > 0)
	{
		Ghost.bHalfBeaten |= Remaining * 2 <= Life->MaxHealth();
		Life->bStopped = Ghost.Struck(Stagger);
		return;
	}
	Ghost.Sound(TEXT("Moan"));
	Ghost.Enter(FVaultHaunt::EPhase::Over);
	Stand(true);
	// The fight goes out of the whole room with him.
	Steward->LayToRest();
	for (TActorIterator<AVaultHouseLamp> Lamp(GetWorld()); Lamp; ++Lamp)
		if (Ghost.Room.IsInsideOrOn(Lamp->GetActorLocation()))
			Lamp->SetLit(false);
}
void AVaultOrm::Restore(int32 Health)
{
	Ghost.Restore(*this, Health > 0);
	Ghost.Age = 5;
	Ghost.bHalfBeaten = Health * 2 <= Life->MaxHealth();
	Solid = Lean = Reach = Lift = Rise = Flinch = 0;
	Sink = Health > 0 ? 0 : 1;
	Stand(Health <= 0);
	Pose(0);
}
bool AVaultOrm::Express(const FQuat& Look, FVector2D, float)
{
	Attention = Look;
	return true;
}
void AVaultOrm::Tick(float Delta)
{
	Super::Tick(Delta);
	auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (Hero && !IsHidden())
		Ghost.Advance(*this, *Hero, Delta);
	Pose(Delta);
}
void AVaultOrm::Pose(float Delta)
{
	using namespace OrmBody;
	using EPhase = FVaultHaunt::EPhase;
	const EPhase Phase = Ghost.Phase;
	const double Time = GetWorld()->GetTimeSeconds();
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto Ease = [Delta](float& Value, float Goal, float Rate) {
		Value = Delta > 0 ? FMath::FInterpTo(Value, Goal, Delta, Rate) : Goal;
	};
	const bool bWarn = Phase == EPhase::Warn, bRush = Phase == EPhase::Rush, bMoan = Phase == EPhase::Moan;
	const bool bSnuff = Phase == EPhase::Snuff;
	Ease(Solid, IsLit() || IsKneeling() ? 1 : 0, 6);
	Ease(Sink, IsKneeling() ? 1 : 0, 2.6f);
	Ease(Rise, bWarn ? 30 * FMath::Max(Ghost.Warning(), .5f) : bMoan ? 46 : 0, 6);
	Ease(Lean, IsKneeling() ? 12 : bRush ? 30 : bWarn ? -12 : bMoan ? -18 : bSnuff ? 14 : 6, bRush ? 16 : 5);
	Ease(Reach,
	     IsKneeling() ? 0
	     : bRush      ? 1
	     : bWarn      ? .7f
	     : bMoan      ? .45f
	     : bSnuff     ? .7f
	                  : .12f,
	     bRush ? 16 : 6);
	Ease(Lift, bWarn ? 1 : bMoan ? 1.5f : 0, 6);
	const double Bob = (1 - Sink) * (5 + 5 * FMath::Sin(Time * 1.4));
	Figure->SetRelativeLocation({0, 0, Bob + Rise - Kneel * Sink});
	const FQuat Tilt = FRotator(-Lean + 34 * Flinch, 0, 0).Quaternion();
	// The robe bends from the waist, so its hem stays over the floor.
	Robe->SetRelativeRotation(FRotator(-.45 * Lean + 20 * Flinch, 3 * FMath::Sin(Time * .8), 0));
	const FQuat Upper = FRotator(-.45 * Lean + 20 * Flinch, 0, 0).Quaternion();
	Skull->SetRelativeLocation(Upper.RotateVector(Neck));
	Skull->SetRelativeRotation(Tilt.Inverse() * FRotator(-Lean * .6 - 16 * Sink, 0, 0).Quaternion() *
	                           FQuat::Slerp(FQuat::Identity, Attention, Sink));
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const double Sign = Side ? 1 : -1;
		const FVector Joint = Upper.RotateVector(Shoulder * FVector(1, Sign, 1));
		const FVector Low(20, 26, 92), High(60, 17, 138), Lap(30, 13, 84);
		FVector Hand = FMath::Lerp(Low, High, Reach) + FVector(-6, 16, 44) * Lift;
		Hand.Z += 2.5 * FMath::Sin(Time * 1.9 + Side);
		Hand = FMath::Lerp(Hand, Lap, Sink) * FVector(1, Sign, 1);
		const FVector Wrist = VaultLimb::Bend(*Arms[3 * Side], *Arms[3 * Side + 1], Joint, Hand,
		                                      {-.5, .7 * Sign, -.6}, UpperArm, Forearm);
		Arms[3 * Side + 2]->SetRelativeLocationAndRotation(
		    Wrist, FRotator(FMath::Lerp(-60.f, 4.f, Reach) + 26 * Lift, 0, 0));
		Arms[3 * Side + 2]->SetRelativeScale3D({1, Sign, 1});
	}
	Chill->SetIntensity(170 + 500 * Ghost.Warning() + (bMoan ? 600 : 0) - 80 * Sink);
	for (const auto& Skin : Skins)
	{
		Skin->SetScalarParameterValue(TEXT("Solid"), Solid);
		Skin->SetScalarParameterValue(TEXT("Anger"),
		                              FMath::Max3(Ghost.Warning(), Flinch * 2, bMoan ? .8f : 0));
	}
}

AVaultEira::AVaultEira()
{
	auto Pose = VaultPresentation::ForEira();
	Dress(TEXT("Eira"), Pose);
	// A child of ten.
	SetActorScale3D(FVector(.8));
	for (double* Height : {&Pose.Lens.Z, &Pose.Target.Z, &Pose.Eyes.Z, &Pose.Lens.X, &Pose.Target.X})
		*Height *= .8;
	for (FVector& Detail : Pose.Details)
		Detail *= .8;
	Present(Pose);
	auto* Pale = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/OrmsHouse/Shade/M_Pale.M_Pale"));
	ForEachComponent<USkinnedMeshComponent>(false, [Pale](USkinnedMeshComponent* Part) {
		Part->SetOverlayMaterial(Pale);
		Part->SetCastShadow(false);
	});
	// Her candle is behind her, so her face needs a little light of its own.
	Paleness = CreateDefaultSubobject<UPointLightComponent>(TEXT("Paleness"));
	Paleness->SetupAttachment(RootComponent);
	Paleness->SetRelativeLocation({95, 24, 135});
	Paleness->SetLightColor({.62f, .78f, 1});
	Paleness->SetIntensity(190);
	Paleness->SetAttenuationRadius(230);
	Paleness->SetCastShadows(false);
	Conversation.Speaker = TEXT("Eira");
}
void AVaultEira::Show(bool bShown)
{
	SetActorHiddenInGame(!bShown);
	SetActorEnableCollision(bShown);
}
