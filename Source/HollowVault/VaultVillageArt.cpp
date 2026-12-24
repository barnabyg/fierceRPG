#include "VaultVillageArt.h"
#include "Camera/PlayerCameraManager.h"
#include "VaultDeparture.h"
#include "VaultSmithy.h"
#include "VaultFareCounter.h"
#include "VaultStableId.h"
#include "Engine/World.h"
#include "VaultStonework.h"
#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SpotLightComponent.h"
#include "Sound/SoundWave.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

namespace
{
struct FEnvirons : FVaultStonework
{
	UStaticMeshComponent* SetPiece(const TCHAR* Name, FVector Centre, double Yaw = 0,
	                               FVector Scale = FVector::OneVector, bool Solid = false,
	                               const TCHAR* Folder = TEXT("Village")) const
	{
		const FString Directory = Folder[0] == '/' ? FString(Folder) : FString(TEXT("/Game/")) + Folder;
		const FString Path = FString::Printf(TEXT("%s/%s.%s"), *Directory, Name, Name);
		auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *Path));
		Mesh->SetWorldTransform(FTransform(FRotator(0, Yaw, 0), Centre, Scale));
		if (Solid)
			Mesh->SetCollisionProfileName(TEXT("BlockAll"));
		else
			Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->RegisterComponent();
		return Mesh;
	}

	void Drift(FVector Base, double Width) const
	{
		auto* Smoke = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Village/M_Smoke.M_Smoke"));
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		for (double Angle : {23., 113.})
		{
			auto* Plume =
			    Piece(Plane, Base + FVector(0, 0, Width * .5), {Width, Width, 100}, Smoke, {0, Angle, 90});
			Plume->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Plume->SetCastShadow(false);
		}
	}

	void Lantern(FVector Base) const
	{
		SetPiece(TEXT("Lantern"), Base, 34, FVector(1.2), false, TEXT("Camp"))->SetCastShadow(false);
		Light(Base + FVector(0, 0, 30), {1, .38f, .09f}, 680, 420);
	}

	void Hammering(FVector Source) const
	{
		auto* Hammer = NewObject<UAudioComponent>(&Room);
		Hammer->bAutoActivate = false;
		Hammer->SetSound(LoadObject<USoundWave>(nullptr, TEXT("/Game/Supplies/Chime.Chime")));
		Hammer->bOverrideAttenuation = true;
		Hammer->AttenuationOverrides.AttenuationShapeExtents = {370, 0, 0};
		Hammer->AttenuationOverrides.FalloffDistance = 750;
		Hammer->SetWorldLocation(Source);
		Hammer->RegisterComponent();

		// A heavy blow and two lighter taps. Bryn rests as the visitor approaches.
		FTimerHandle Rhythm;
		Room.GetWorld()->GetTimerManager().SetTimer(
		    Rhythm,
		    FTimerDelegate::CreateWeakLambda(
		        Hammer,
		        [Hammer, Beat = 5]() mutable {
			        const auto* Hero = UGameplayStatics::GetPlayerPawn(Hammer, 0);
			        Beat = (Beat + 1) % 6;
			        if (Hero && Beat < 3 &&
			            FVector::Dist2D(Hero->GetActorLocation(), Hammer->GetComponentLocation()) > 290)
			        {
				        Hammer->SetPitchMultiplier(Beat == 0 ? .78f : .94f);
				        Hammer->SetVolumeMultiplier(Beat == 0 ? .74f : .48f);
				        Hammer->Play();
			        }
		        }),
		    .63f, true);
	}

	void Smithy() const
	{
		SetPiece(TEXT("Smithy"), {-1950, 350, 301}, 0, FVector::OneVector, true, TEXT("Village/Smithy"));
		Room.GetWorld()->SpawnActor<AVaultBryn>(FVector(-1950, 390, 301), FRotator(0, -90, 0));
		auto Station = [this](FVector Base, EVaultStation Kind, const TCHAR* Model, const TCHAR* Name,
		                      const TCHAR* Action) {
			auto* Target = Room.GetWorld()->SpawnActor<AVaultWorkstation>(Base, FRotator::ZeroRotator);
			Target->SetUp(Kind, Model, Name, Action);
		};
		Station({-2290, 350, 301}, EVaultStation::LeatherBench, TEXT("LeatherBench"), TEXT("Leather bench"),
		        TEXT("Use leather bench"));
		Station({-2120, 280, 301}, EVaultStation::Anvil, TEXT("Anvil"), TEXT("Anvil"), TEXT("Use anvil"));
		auto* Counter =
		    Room.GetWorld()->SpawnActor<AVaultFareCounter>(FVector(-1630, 350, 301), FRotator::ZeroRotator);
		Counter->SetUp(EVaultMerchant::Bryn);
		UVaultStableId::Assign(*Counter, TEXT("Hollowmere.Smithy.Counter"));
		Sign({-1630, 311, 350}, TEXT("MATERIALS"), 22, -90);

		SetPiece(TEXT("Forge"), {-2120, 414, 301}, 0, FVector::OneVector, false, TEXT("Armoury"));
		Piece(Cube, {-2120, 414, 344}, {203, 121, 88}, Stone)->SetVisibility(false);
		auto* Plane = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Plane.Plane"));
		auto* Flame = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Flame.M_Flame"));
		for (double Yaw : {-28., 28.})
		{
			auto* Fire = Piece(Plane, {-2120, 392, 439}, {104, 130, 100}, Flame, {0, Yaw, 90});
			Fire->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Fire->SetCastShadow(false);
		}
		Hammering({-2120, 280, 398});
		Drift({-2120, 454, 707}, 276);
		Light({-1640, 238, 487}, {1, .78f, .58f}, 18500, 382);
		Light({-2120, 362, 434}, {1, .23f, .04f}, 45800, 460);
		Light({-1920, 241, 508}, {1, .77f, .48f}, 18200, 560);
	}

	void Market() const
	{
		auto House = [this](const TCHAR* Name, FVector Site, double Yaw, double Chimney) {
			SetPiece(Name, Site, Yaw, FVector::OneVector, true);
			Drift(Site + FRotator(0, Yaw, 0).RotateVector({-166, 117, Chimney}), 465);
		};
		House(TEXT("Cottage"), {-3870, -971, 300}, 0, 593);
		House(TEXT("Manor"), {-3850, 1160, 300}, -90, 756);
		House(TEXT("ShutterHouse"), {-2820, 1450, 300}, -90, 639);
		House(TEXT("SmokeHouse"), {-1740, 1480, 300}, -86, 848);
		House(TEXT("HighCroft"), {-1660, -1330, 300}, 89, 599);
		House(TEXT("RidgeHall"), {-5280, 423, 515}, 12, 926);
		House(TEXT("PottersHall"), {-2710, -2460, 1110}, 75, 1051);

		SetPiece(TEXT("Stall"), {-2330, 893, 300}, 91, FVector::OneVector, true);
		SetPiece(TEXT("Greengrocer"), {-1550, -667, 300}, -71, FVector::OneVector, true);
		Lantern({-2270, 818, 395});
		// Leave the handle between the hanging bunches, clear of the tray lip.
		Lantern({-1572, -610, 395});
		SetPiece(TEXT("LogCart"), {-3200, 835, 300}, 167, FVector::OneVector, true);
		const auto* Wagon = SetPiece(TEXT("Wagon"), {-3930, 443, 300}, 8, FVector::OneVector, true);
		const auto& Bed = Wagon->GetComponentTransform();
		for (double X : {-39., 32.})
			SetPiece(X < 0 ? TEXT("Chestnut") : TEXT("Oak"), Bed.TransformPosition({X, 0, 64}),
			         Bed.Rotator().Yaw, FVector::OneVector, true, TEXT("/FierceAssets/Containers"));
		SetPiece(TEXT("Bench"), {-3700, -385, 300}, 3, FVector::OneVector, true);
		Lantern({-3750, -390, 354});
		Room.GetWorld()->SpawnActor<AVaultWell>(FVector(-2650, 255, 302), FRotator::ZeroRotator);
		SetPiece(TEXT("Bucket"), {-2551, 209, 302}, -21, FVector(.87), false,
		         TEXT("/FierceAssets/Containers"));
		Drift({-2300, -280, 370}, 249);
	}

	void Countryside() const
	{
		SetPiece(TEXT("Hills"), FVector::ZeroVector);
		SetPiece(TEXT("Meadow"), FVector::ZeroVector);
		SetPiece(TEXT("Turf"), FVector::ZeroVector)->SetCastShadow(false);
		// Continuous collision under the dressed road. The bank stops jumps past the last boulders.
		auto Bank = [this](FVector Centre, FVector Extent) {
			auto* Wall = NewObject<UBoxComponent>(&Room);
			Wall->SetBoxExtent(Extent);
			Wall->SetWorldLocation(Centre);
			Wall->SetCollisionProfileName(TEXT("BlockAll"));
			Wall->RegisterComponent();
		};
		Bank({-2800, 0, 276}, {1600, 1800, 25});
		Bank({-4460, 0, 490}, {65, 1840, 230});
		FRandomStream Field(493);
		// Draw from a separate stream so new crowns never move trees or rocks.
		FRandomStream Crowns(731);
		auto Fir = [&Crowns]() {
			static constexpr const TCHAR* Shapes[] = {TEXT("Fir"), TEXT("FirMantle"), TEXT("FirSpire")};
			return Shapes[Crowns.RandHelper(UE_ARRAY_COUNT(Shapes))];
		};
		auto Rock = [&](FVector Centre, double Size) {
			const TCHAR* Boulder = Field.RandRange(0, 1) ? TEXT("Rubble2") : TEXT("Rubble0");
			SetPiece(Boulder, Centre, Field.FRandRange(0, 360), {Size, Size, Size * 1.26}, false,
			         TEXT("Camp"));
		};
		for (double Side : {-1., 1.})
		{
			Bank({-2800, Side * 1840, 490}, {1600, 60, 230});
			Bank({-1110, Side * 1190, 490}, {95, 650, 230});
			// Group the boulders on the slope, leaving low grassy saddles
			// between outcrops. Keep the same continuous collision below them.
			for (int I = 0; I < 15; ++I)
			{
				const double Spur = FMath::Sin(I * 1.37 + Side);
				const double Knoll = FMath::Cos(I * 1.12 - Side);
				Rock({-4310. + 215 * I, Side * (1950 + 76 * Spur), 222 + 25 * Spur},
				     Field.FRandRange(3, 5) + 1.7 * Spur);
				// Leave a shallow saddle on the axis of the road at the boundary.
				Rock({-4650 - 68 * Knoll, Side * (48 + 121. * I), (I < 3 ? 14 : 198) + 20 * Knoll},
				     Field.FRandRange(3.5, 5) + 1.8 * Knoll);
				if (I > 3)
					Rock({-1060, Side * 121 * I, 302 + 57 * Spur}, Field.FRandRange(4, 6) + 1.4 * Spur);
			}
			for (int I = 0; I < 30; ++I)
			{
				const double X = Field.FRandRange(-5500, 850);
				const double Z = X > -1050 ? 950. : 280.;
				SetPiece(Fir(), {X, Side * Field.FRandRange(1910, 3170), Z}, Field.FRandRange(0, 360),
				         FVector(Field.FRandRange(.83, 1.56)));
			}
			for (int I = 0; I < 12; ++I)
				SetPiece(Fir(), {-4720 - Field.FRandRange(0, 530), Side * Field.FRandRange(50, 1960), 276},
				         Field.FRandRange(0, 360), FVector(Field.FRandRange(.72, 1.32)));
			for (int I = 0; I < 8; ++I)
				SetPiece(Fir(), {Field.FRandRange(-800, 450), Side * Field.FRandRange(280, 1800), 1120},
				         Field.FRandRange(0, 360), FVector(Field.FRandRange(.55, 1.02)));

			// Shoulder the sun wall with two uneven outcrops. The highest
			// stones break the parapet while leaving the bronze seal clear.
			for (int I = 0; I < 6; ++I)
				Rock({-1140., Side * (555 + 49. * I), 260. + I * 129}, Field.FRandRange(4, 6));
			for (int X = -4270; X < -1250; X += 163)
			{
				const bool Square = X > -3430 && X < -1880;
				const double Start = Square ? 813 : 224;
				for (double Y = Start; Y < 1190; Y += 162)
				{
					if ((Side < 0 && Square) || (Side > 0 && X >= -1950 && X <= -1430 && Y < 560))
						continue;
					FVector Position(X + Field.FRandRange(-28, 28), Side * (Y + Field.FRandRange(-39, 39)),
					                 299);
					// Preserve the rock and tree sequence after baking turf yaw and scale into the mesh.
					Field.FRand();
					Field.FRand();
					if (!Square && Field.FRand() < .42)
						Rock(Position, Field.FRandRange(.21, .63));
				}
			}
			for (FVector Site : {FVector(-4240, Side * 510, 290), FVector(-3330, Side * 1530, 290),
			                     FVector(-1310, Side * 721, 290), FVector(-1950, Side * 840, 290)})
			{
				if (Site.X == -1950. && Side < 0)
					continue;
				const double Scale = Field.FRandRange(.72, 1.04);
				// The fir behind Provisions stands 180 cm from the wall. Limit its 361 cm crown radius.
				double Width = Site.X == -3330. && Side < 0 ? .46 : Scale;
				// Keep the branches behind Bryn clear of the cottage window during the greeting.
				if (Site.X == -1950.)
					Width = .40;
				SetPiece(Fir(), Site, Field.FRandRange(0, 360), FVector(Width, Width, Scale));
				Bank(Site + FVector(0, 0, 172), {21 * Scale, 21 * Scale, 169});
			}
		}
	}

	void Barrow() const
	{
		SetPiece(TEXT("Steps"), FVector::ZeroVector, 0, FVector::OneVector, true);
		Lantern({-1110, -108, 300});
		Lantern({-1320, 243, 300});
		Lantern({-1320, -243, 300});
		Lantern({-522, 102, 120});
		Light({-640, 50, 388}, {1, .6f, .26f}, 2340, 620);
		Light({-202, 20, 222}, {.65f, .8f, 1}, 920, 490);
	}

	void Overcast() const
	{
		auto* Sun = NewObject<UDirectionalLightComponent>(&Room);
		Sun->SetMobility(EComponentMobility::Movable);
		Sun->SetWorldRotation(FRotator(-40, 18, 0));
		Sun->SetAtmosphereSunLight(true);
		Sun->SetIntensity(15);
		Sun->SetLightColor({1, .91f, .8f});
		Sun->RegisterComponent();
		auto* Sky = NewObject<USkyAtmosphereComponent>(&Room);
		Sky->SetMieScatteringScale(.04f);
		Sky->SetMieAnisotropy(.5f);
		Sky->SetSkyAndAerialPerspectiveLuminanceFactor({26.f, 32.f, 39.f});
		// The peak mesh has a 168 m radius. Start the haze beyond the square.
		Sky->SetAerialPerspectiveStartDepth(.025f);
		Sky->SetAerialPespectiveViewDistanceScale(40);
		Sky->RegisterComponent();
		// Distant mountains need aerial perspective. On long underground sightlines
		// the same white veil would cover the bridge at 25 m. Move its start
		// smoothly beyond the longest aisle as the view enters the sealed passage.
		FTimerHandle Depth;
		Room.GetWorld()->GetTimerManager().SetTimer(
		    Depth,
		    FTimerDelegate::CreateWeakLambda(
		        Sky,
		        [Sky]() {
			        const auto* Camera = UGameplayStatics::GetPlayerCameraManager(Sky, 0);
			        if (!Camera)
				        return;
			        const auto Eye = Camera->GetCameraLocation();
			        const double Underground =
			            FMath::SmoothStep(2200., 3050., FMath::Max(Eye.X, -Eye.Y + 400.));
			        Sky->SetAerialPerspectiveStartDepth(.025f + .095f * static_cast<float>(Underground));
		        }),
		    1.f / 30.f, true);
		Light({-2880, 200, 1520}, {.57f, .74f, 1}, 1800000, 2600);
		// Approximate diffuse sky under the eaves. A soft falloff keeps the grass
		// directly below each fill from lighting up like a second fire.
		auto SetSkyResponse = [](UPointLightComponent* Lamp, float Radius, float Intensity) {
			Lamp->SetMobility(EComponentMobility::Movable);
			Lamp->SetUseInverseSquaredFalloff(false);
			Lamp->SetLightFalloffExponent(2);
			Lamp->SetIntensity(Intensity);
			Lamp->SetAttenuationRadius(Radius);
			Lamp->SetLightColor({.66f, .79f, 1});
			Lamp->SetSpecularScale(.15f);
			Lamp->SetVolumetricScatteringIntensity(0);
		};
		auto SkyFill = [this, SetSkyResponse](FVector Centre, float Radius, float Intensity) {
			auto* Bounce = NewObject<UPointLightComponent>(&Room);
			SetSkyResponse(Bounce, Radius, Intensity);
			Bounce->SetWorldLocation(Centre);
			Bounce->SetCastShadows(false);
			Bounce->RegisterComponent();
		};
		SkyFill({-3570, -5, 710}, 1660, 55);
		SkyFill({-2050, -245, 680}, 1660, 55);
		// Keep a little reflected light under the eaves.
		SkyFill({-3300, 1310, 417}, 840, 10);
		// Low diffuse bounce from the open patch of turf towards the rock.
		// Keep the cone off the roots so their cast shadow survives.
		auto* Bank = NewObject<USpotLightComponent>(&Room);
		SetSkyResponse(Bank, 630, 78);
		Bank->SetWorldLocationAndRotation(FVector(-3200, 1420, 275), FRotator(8, 103, 0));
		Bank->SetInnerConeAngle(15);
		Bank->SetOuterConeAngle(32);
		Bank->SetCastShadows(false);
		Bank->RegisterComponent();
		// Daylight through the gap between the houses rakes across the roots.
		auto* Gap = NewObject<USpotLightComponent>(&Room);
		SetSkyResponse(Gap, 1050, 40);
		Gap->SetWorldLocationAndRotation(FVector(-3460, 1080, 532), FRotator(-15, 74, 0));
		Gap->SetInnerConeAngle(24);
		Gap->SetOuterConeAngle(64);
		Gap->SetSourceRadius(54);
		Gap->RegisterComponent();
		// The two bank houses are outside the falloff of the light in the square.
		SkyFill({-4520, 180, 1130}, 880, 38);
		SkyFill({-2260, -1730, 1790}, 1130, 52);
		// The opening occupies very little of the frame on the stairs. Prefer
		// edge-aware local metering here so the dark walls don't wash out the view.
		auto* Passage = NewObject<UBoxComponent>(&Room);
		Passage->SetBoxExtent({225, 160, 300});
		Passage->SetWorldLocation({-735, 0, 300});
		// UE 5.9 queries the attached shape's physics body for blend distance.
		// Keep the body available without affecting movement or interaction traces.
		Passage->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		Passage->SetCollisionResponseToAllChannels(ECR_Ignore);
		Passage->SetGenerateOverlapEvents(false);
		Passage->RegisterComponent();
		auto* Stairs = NewObject<UPostProcessComponent>(&Room);
		Stairs->SetupAttachment(Passage);
		Stairs->Priority = 3;
		Stairs->bUnbound = false;
		Stairs->BlendRadius = 470;
		Stairs->Settings.bOverride_LocalExposureBlurredLuminanceBlend = true;
		Stairs->Settings.LocalExposureBlurredLuminanceBlend = .1f;
		Stairs->Settings.bOverride_LocalExposureHighlightContrastScale = true;
		Stairs->Settings.LocalExposureHighlightContrastScale = .5f;
		Stairs->Settings.bOverride_LocalExposureShadowContrastScale = true;
		Stairs->Settings.LocalExposureShadowContrastScale = .72f;
		Stairs->Settings.bOverride_BloomIntensity = true;
		Stairs->Settings.BloomIntensity = .06f;
		Stairs->RegisterComponent();

		auto* Breeze = NewObject<UAudioComponent>(&Room);
		Breeze->SetSound(LoadObject<USoundWave>(nullptr, TEXT("/Game/Village/Breeze.Breeze")));
		Breeze->bOverrideAttenuation = true;
		Breeze->AttenuationOverrides.AttenuationShapeExtents = {1430, 0, 0};
		Breeze->AttenuationOverrides.FalloffDistance = 924;
		Breeze->SetWorldLocation({-2890, 466, 630});
		Breeze->RegisterComponent();
		Breeze->Play();
	}
};
} // namespace

void DressHollowmere(const FVaultStonework& Stonework)
{
	const FEnvirons Village{Stonework};
	Village.Countryside();
	Village.Market();
	Village.Smithy();
	Village.Barrow();
	Village.Overcast();
}
