#include "VaultHouseLamp.h"
#include "VaultCharacter.h"
#include "VaultStableId.h"
#include "VaultVitality.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

AVaultHouseLamp::AVaultHouseLamp()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Foot")));
	auto Mesh = [this](const TCHAR* Name) {
		auto* Part = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Part->SetupAttachment(RootComponent);
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		return Part;
	};
	Body = Mesh(TEXT("Body"));
	// Its own tray would darken the floor round it.
	Body->SetCastShadow(false);
	Flame = Mesh(TEXT("Flame"));
	Flame->SetVisibility(false);
	Flame->SetCastShadow(false);
	Solid = CreateDefaultSubobject<UBoxComponent>(TEXT("Solid"));
	Solid->SetupAttachment(RootComponent);
	Solid->SetCollisionProfileName(TEXT("BlockAll"));
	Light = CreateDefaultSubobject<UPointLightComponent>(TEXT("Light"));
	Light->SetupAttachment(RootComponent);
	Light->SetMobility(EComponentMobility::Movable);
	Light->SetLightColor({1, .56f, .24f});
	Light->SetIntensity(0);
	Strike = LoadObject<USoundBase>(nullptr, TEXT("/Game/OrmsHouse/Gear/Strike.Strike"));
	Puff = LoadObject<USoundBase>(nullptr, TEXT("/Game/OrmsHouse/Gear/Puff.Puff"));
}
AVaultHouseLamp& AVaultHouseLamp::Place(UWorld& World, FVector Foot, EVaultHouseLamp Kind, const FBox& Room,
                                        TArray<FName> Keepers)
{
	auto* Lamp = World.SpawnActor<AVaultHouseLamp>(Foot, FRotator::ZeroRotator);
	Lamp->Space = Room;
	Lamp->Guards = MoveTemp(Keepers);
	const bool bHearth = Kind == EVaultHouseLamp::Hearth;
	auto Wear = [](UStaticMeshComponent& Part, const TCHAR* Name) {
		Part.SetStaticMesh(LoadObject<UStaticMesh>(
		    nullptr, *FString::Printf(TEXT("/Game/OrmsHouse/Gear/%s.%s"), Name, Name)));
	};
	Wear(*Lamp->Body, bHearth ? TEXT("HearthFire") : TEXT("LampStand"));
	Wear(*Lamp->Flame, bHearth ? TEXT("HearthFlame") : TEXT("LampFlame"));
	Lamp->Solid->SetBoxExtent(bHearth ? FVector(34, 48, 26) : FVector(15, 15, 82));
	Lamp->Solid->SetRelativeLocation({0, 0, bHearth ? 26. : 82.});
	Lamp->Light->SetRelativeLocation({bHearth ? -52. : 0., 0, bHearth ? 62. : 168.});
	Lamp->Power = bHearth ? 9000 : 7000;
	Lamp->Light->SetAttenuationRadius(bHearth ? 950 : 850);
	return *Lamp;
}
bool AVaultHouseLamp::Lights(const FVector& Point) const
{
	return bLit && Space.IsInsideOrOn(Point) && FVector::Dist2D(Point, GetActorLocation()) < Reach;
}
bool AVaultHouseLamp::IsLitAt(const UWorld& World, const FVector& Point)
{
	for (TActorIterator<AVaultHouseLamp> Lamp(&World); Lamp; ++Lamp)
		if (Lamp->Lights(Point))
			return true;
	return false;
}
AVaultHouseLamp* AVaultHouseLamp::Nearest(const UWorld& World, const FBox& Room, const FVector& Point)
{
	AVaultHouseLamp* Best = nullptr;
	double Least = UE_BIG_NUMBER;
	for (TActorIterator<AVaultHouseLamp> Lamp(&World); Lamp; ++Lamp)
		if (const double Away = FVector::Dist2D(Point, Lamp->GetActorLocation());
		    Lamp->bLit && Away < Least && Room.IsInsideOrOn(Lamp->GetActorLocation()))
		{
			Least = Away;
			Best = *Lamp;
		}
	return Best;
}
void AVaultHouseLamp::SetLit(bool bNow)
{
	if (bNow == bLit)
		return;
	bLit = bNow;
	Flame->SetVisibility(bLit);
	UGameplayStatics::PlaySoundAtLocation(this, bLit ? Strike : Puff, Light->GetComponentLocation(), .8f);
}
void AVaultHouseLamp::Restore()
{
	int32 Beaten = 0;
	for (TActorIterator<AActor> Actor(GetWorld()); Actor; ++Actor)
		if (Guards.Contains(UVaultStableId::Of(**Actor)))
			if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
				Beaten += Life->Health <= 0;
	bLit = bKeeps && Beaten == Guards.Num();
	Glow = bLit ? 1 : 0;
	Flame->SetVisibility(bLit);
}
FVaultOffer AVaultHouseLamp::Offer() const
{
	if (bLit)
		return {};
	const auto* Hero = Cast<AVaultCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
	if (const FString Why = Hero && Refusal ? Refusal(*Hero) : FString(); !Why.IsEmpty())
		return {Why, false};
	return {TEXT("Light the ") + FString(Power > 8000 ? TEXT("fire") : TEXT("lamp")), true};
}
void AVaultHouseLamp::Use(APawn&)
{
	if (Offer().bAvailable)
		SetLit(true);
}
void AVaultHouseLamp::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Glow = FMath::FInterpConstantTo(Glow, bLit ? 1.f : 0.f, DeltaSeconds, bLit ? 2.5f : 6.f);
	const float Time = GetWorld()->GetTimeSeconds() + GetActorLocation().X * .01f;
	Light->SetIntensity(Power * Glow * (1 + .035f * FMath::Sin(9 * Time) + .025f * FMath::Sin(23 * Time)));
}
