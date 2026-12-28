#include "VaultShade.h"
#include "VaultCharacter.h"
#include "VaultHouseLamp.h"
#include "VaultVitality.h"
#include "Components/CapsuleComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundBase.h"

AVaultShade::AVaultShade()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Floor")));
	Life = CreateDefaultSubobject<UVaultVitality>(TEXT("Life"));
	Life->Deflection = TEXT("Only light can hold it. Light a lamp");
	auto* Hull = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Hull"));
	Hull->SetupAttachment(RootComponent);
	Hull->SetCapsuleSize(34, 92);
	Hull->SetRelativeLocation({0, 0, 104});
	Hull->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Hull->SetCollisionResponseToAllChannels(ECR_Ignore);
	Hull->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	Figure = CreateDefaultSubobject<USceneComponent>(TEXT("Figure"));
	Figure->SetupAttachment(RootComponent);
	auto Part = [this](const TCHAR* Name, const TCHAR* Asset) {
		auto* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Mesh->SetupAttachment(Figure);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/OrmsHouse/Shade/%s.%s"), Asset, Asset)));
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetCastShadow(false);
		return Mesh;
	};
	Shroud = Part(TEXT("Shroud"), TEXT("Shroud"));
	Hands[0] = Part(TEXT("Left hand"), TEXT("ShadeHand"));
	Hands[1] = Part(TEXT("Right hand"), TEXT("ShadeHand"));
	Chill = CreateDefaultSubobject<UPointLightComponent>(TEXT("Chill"));
	Chill->SetupAttachment(Figure);
	Chill->SetRelativeLocation({30, 0, 130});
	Chill->SetLightColor(FLinearColor(.45f, .72f, 1.f));
	Chill->SetAttenuationRadius(300);
	Chill->SetIntensity(130);
	Chill->SetCastShadows(false);
}
void AVaultShade::Haunt(const FBox& Room)
{
	Ghost.Room = Room;
	Ghost.Home = GetActorLocation();
	Ghost.Yaw = GetActorRotation().Yaw;
	Ghost.Damage = Damage;
}
void AVaultShade::BeginPlay()
{
	Super::BeginPlay();
	Ghost.Sound = [this](const TCHAR* Name) {
		UGameplayStatics::PlaySoundAtLocation(
		    this,
		    LoadObject<USoundBase>(nullptr,
		                           *FString::Printf(TEXT("/Game/OrmsHouse/Shade/%s.%s"), Name, Name)),
		    GetActorLocation() + FVector(0, 0, 120), .8f);
	};
	Life->OnHit.AddUObject(this, &AVaultShade::React);
	Life->OnRestore.AddUObject(this, &AVaultShade::Restore);
	Life->Deflect.BindLambda([this](int32, const FVector&) { return !IsLit(); });
	for (UStaticMeshComponent* Part : {Shroud.Get(), Hands[0].Get(), Hands[1].Get()})
		for (int32 Slot = 0; Slot < Part->GetNumMaterials(); ++Slot)
			Skins.Add(Part->CreateDynamicMaterialInstance(Slot));
	Pose(0);
}
bool AVaultShade::IsLit() const
{
	return AVaultHouseLamp::IsLitAt(*GetWorld(), GetActorLocation() + FVector(0, 0, 20));
}
void AVaultShade::React(int32 Remaining, int32 Stagger)
{
	Flinch = .3f;
	if (Remaining > 0)
	{
		Life->bStopped = Ghost.Struck(Stagger);
		return;
	}
	Ghost.Enter(FVaultHaunt::EPhase::Over);
	Ghost.Sound(TEXT("Moan"));
	SetActorEnableCollision(false);
}
void AVaultShade::Restore(int32 Health)
{
	Ghost.Restore(*this, Health > 0);
	Fade = Health > 0 ? 1 : 0;
	Solid = Lean = Reach = Rise = Flinch = 0;
	SetActorHiddenInGame(Health <= 0);
	SetActorEnableCollision(Health > 0);
	Pose(0);
}
void AVaultShade::Tick(float Delta)
{
	Super::Tick(Delta);
	if (auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
		Ghost.Advance(*this, *Hero, Delta);
	Pose(Delta);
}
void AVaultShade::Pose(float Delta)
{
	using EPhase = FVaultHaunt::EPhase;
	const EPhase Phase = Ghost.Phase;
	const float Time = GetWorld()->GetTimeSeconds();
	if (Phase == EPhase::Over && Fade > 0)
	{
		Fade = FMath::Max(0.f, Fade - Delta * .9f);
		if (Fade <= 0)
			SetActorHiddenInGame(true);
	}
	Flinch = FMath::Max(0.f, Flinch - Delta);
	auto Ease = [Delta](float& Value, float Goal, float Rate) {
		Value = Delta > 0 ? FMath::FInterpTo(Value, Goal, Delta, Rate) : Goal;
	};
	const bool bWarn = Phase == EPhase::Warn, bRush = Phase == EPhase::Rush, bSnuff = Phase == EPhase::Snuff;
	Ease(Solid, IsLit() ? 1 : 0, 6);
	Ease(Rise,
	     bWarn || Phase == EPhase::Moan ? 38 * FMath::Max(Ghost.Warning(), .5f)
	     : Phase == EPhase::Over        ? 70
	                                    : 0,
	     7);
	Ease(Lean, bRush ? 34 : bWarn ? -14 : bSnuff ? 16 : Phase == EPhase::Drift ? 8 : 0, bRush ? 16 : 5);
	Ease(Reach, bRush ? 1 : bWarn ? .75f : bSnuff ? .6f : .1f, bRush ? 16 : 6);
	Figure->SetRelativeLocation({0, 0, 8 + Rise + 6 * FMath::Sin(Time * 1.7f)});
	Figure->SetRelativeRotation(FRotator(-Lean + 40 * Flinch, 4 * FMath::Sin(Time * .9f), 0));
	for (int32 Side = 0; Side < 2; ++Side)
	{
		const float Sign = Side ? 1 : -1;
		const float Raise = bWarn ? 46 : bRush ? 8 : 0;
		Hands[Side]->SetRelativeLocation(
		    {FMath::Lerp(16.f, 58.f, Reach), Sign * FMath::Lerp(24.f, 20.f, Reach),
		     FMath::Lerp(88.f, 124.f, Reach) + Raise + 3 * FMath::Sin(Time * 2.3f + Side)});
		Hands[Side]->SetRelativeRotation(FRotator(FMath::Lerp(-62.f, bWarn ? 34.f : 6.f, Reach), 0, 0));
		Hands[Side]->SetRelativeScale3D({1, Sign, 1});
	}
	Chill->SetIntensity((130 + 420 * Ghost.Warning()) * Fade);
	for (const auto& Skin : Skins)
	{
		Skin->SetScalarParameterValue(TEXT("Solid"), Solid);
		Skin->SetScalarParameterValue(TEXT("Fade"), Fade);
		Skin->SetScalarParameterValue(TEXT("Anger"), FMath::Max(Ghost.Warning(), Flinch * 2));
	}
}
