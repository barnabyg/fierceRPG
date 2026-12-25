#include "VaultGameMode.h"
#include "VaultDeep.h"
#include "VaultStonework.h"
#include "VaultSpeaker.h"
#include "Components/TextRenderComponent.h"
#include "VaultDoor.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultMetaHuman.h"
#include "VaultFerry.h"
#include "VaultHound.h"
#include "VaultSentinel.h"
#include "VaultChapel.h"
#include "VaultPickup.h"
#include "VaultStableId.h"
#include "VaultWisp.h"
#include "VaultVitality.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"

namespace
{
// Dimensions are centimetres. The causeways meet the mural and burial hall at floor level.
struct FRouteStonework : FVaultStonework
{
	void Cistern() const
	{
		const FVector Centre(4000, 0, 0);
		auto Place = [this](const TCHAR* Name, FVector Location, double Yaw = 0.) {
			auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
			Mesh->SetMobility(EComponentMobility::Static);
			Mesh->SetStaticMesh(
			    LoadObject<UStaticMesh>(nullptr, *FString::Printf(TEXT("/Game/Cistern/%s.%s"), Name, Name)));
			Mesh->SetWorldRotation(FRotator(0, Yaw, 0));
			Mesh->SetWorldLocation(Location);
			Mesh->SetCollisionProfileName(TEXT("BlockAll"));
			Mesh->RegisterComponent();
			return Mesh;
		};
		for (int Bay = 0; Bay < 12; ++Bay)
		{
			const double Yaw = Bay * 30.;
			Place(TEXT("DrumBay"), Centre, Yaw);
			if (Bay % 3 == 0)
				Place(TEXT("Causeway"), Centre, Yaw);
			else
				Place(TEXT("BlindWall"), Centre, Yaw);
		}
		auto* Water = Place(TEXT("BasinWater"), Centre);
		Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Water->SetCastShadow(false);
		Water->SetMaterial(0, LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Cistern/M_Basin.M_Basin")));
		Place(TEXT("Crossing"), Centre);
		Place(TEXT("FoundersBell"), {3990, -195, 0});
		Place(TEXT("BladeRest"), {3260, -95, 0});
		Light({3670, -310, 320}, {1, .65f, .32f}, 3800, 930);
		Light({4100, -420, 481}, {.47f, .72f, .82f}, 6300, 1070);
		Light({4390, 245, 355}, {.52f, .68f, 1}, 3800, 870);
		Light({4740, -160, 240}, {.50f, .71f, .88f}, 1850, 575);
		Light({3250, -170, 168}, {1, .67f, .33f}, 570, 325);
	}

	// The direct stair has fallen in, so the way on runs through the ferry rooms.
	void CollapsedStair() const
	{
		Guard({4890, -200, 0}, {5010, 200, 110});
		// The heap leaves the bridge in view above it. Nobody can climb through the gap.
		Guard({4950, -310, 0}, {4970, 310, 500});
	}

	// The watch left its shield beside the blade, where everyone passes before the harder fights.
	void WatchPost() const
	{
		Guard({3339, -122, 0}, {3401, -66, 78});
		for (double X : {3402., 3472.})
			Guard({X - 5, -117, 0}, {X + 5, -107, 150});
		Inscription({3437, -110, 114}, {60, 5, 48}, Timber, TEXT("watch orders"),
		            TEXT("Standing orders for the barrow watch. The hound keeps the crossing, the Oathbound "
		                 "keep the forge and the bridge, and the Warden keeps the bell. Everyone must hold "
		                 "their post until they are relieved. Somebody has scratched underneath: 'They have "
		                 "sealed the doors. No relief is coming.'"));
		Sign({3437, -106.8, 121}, TEXT("WATCH\nORDERS"), 11);
	}

	void Tollhouse() const
	{
		// The fourth spoke ends in a 10 m fare hall. Two short doorways run south from its far wall.
		Box({3500, -2310, -34}, {4500, -985, 0}, Floor);
		Box({3480, -2310, 0}, {3500, -2258, 410}, Stone);
		Box({3480, -2062, 0}, {3500, -990, 410}, Stone);
		Box({3480, -2258, 260}, {3500, -2062, 410}, Timber);
		Box({4500, -2310, 0}, {4520, -1880, 410}, Stone);
		Box({4500, -1620, 0}, {4520, -990, 410}, Stone);
		Box({4500, -1880, 260}, {4520, -1620, 410}, Timber);
		Box({3500, -1015, 0}, {3830, -990, 410}, Stone);
		Box({4170, -1015, 0}, {4500, -990, 410}, Stone);
		Box({3830, -1015, 300}, {4170, -990, 410}, Timber);
		Sign({4000, -987, 317}, TEXT("TOLLHOUSE"), 25);
		Box({3480, -2310, 410}, {4520, -990, 435}, Timber);
		Box({3500, -2310, 0}, {3620, -2290, 410}, Stone);
		Box({3880, -2310, 0}, {4140, -2290, 410}, Stone);
		Box({3620, -2310, 270}, {3880, -2290, 410}, Timber);
		Box({4360, -2310, 0}, {4500, -2290, 410}, Stone);
		Box({3950, -2290, 0}, {4050, -1980, 410}, Stone);
		Box({3500, -2000, 0}, {3640, -1985, 410}, Stone);
		Box({3860, -2000, 0}, {4140, -1985, 410}, Stone);
		Box({4360, -2000, 0}, {4500, -1985, 410}, Stone);
		Box({3500, -2000, 245}, {4500, -1985, 310}, Timber);
		Sign({3750, -1979, 262}, TEXT("FLOODED LOCK"), 19);
		Sign({4250, -1979, 262}, TEXT("REGISTRY"), 19);
		Inscription({3580, -1980, 150}, {94, 13, 57}, Timber, TEXT("Flooded Lock sign"),
		            TEXT("This is the water gate. The Flooded Lock is through here, and the wreck of the "
		                 "last ferry lies beyond it."));
		Inscription({4090, -1980, 150}, {91, 13, 57}, Timber, TEXT("Registry sign"),
		            TEXT("This is the Registry. Take your boarding tally to the tablet keepers, and they "
		                 "will make an entry for the burial."));
		// Numbered receipt slots face the clerk. Hanging beams follow the old ferry hall bays.
		auto* Shelves =
		    Piece(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Belfry/ClerkShelves.ClerkShelves")),
		          {4482, -1410, 190}, {100, 100, 100}, nullptr);
		Shelves->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		for (double Y : {-1160., -1600., -1940.})
		{
			Box({3500, Y - 12, 381}, {4500, Y + 12, 410}, Timber);
			for (double X : {3520., 4480.})
				Box({X - 10, Y - 15, 299}, {X + 10, Y + 15, 390}, Timber);
		}
		// An oak fare counter with a bronze rail and the clerk's notched board.
		Box({4140, -1520, 76}, {4470, -1465, 88}, Timber);
		for (double X : {4150., 4450.})
			Box({X, -1514, 0}, {X + 12, -1473, 76}, Timber);
		Box({4140, -1466, 72}, {4470, -1461, 77}, Bronze);
		Inscription({4210, -1490, 94}, {80, 39, 10}, Timber, TEXT("boarding tally"),
		            TEXT("This is Mara's tally for the last ferry. Twelve strokes are cut into it, one for "
		                 "each passenger who paid a fare. There is no room on the strip for names, because "
		                 "those were written on the passenger roll."),
		            TEXT("Tollhouse.Tally"));
		for (int Mark = 0; Mark < 12; ++Mark)
		{
			const double X = 4178. + Mark * 5. + (Mark / 4) * 3.;
			Piece(Cube, {X, -1490, 99.1}, {1.7, 17, .25}, Bronze)
			    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
		auto* Lantern = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Lantern.Lantern"));
		Piece(Lantern, {4430, -1495, 88}, {85, 85, 85}, nullptr)
		    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Light({4430, -1495, 125}, {1, .64f, .30f}, 350, 260);
		Light({4000, -930, 221}, {1, .70f, .36f}, 2000, 690);
		Light({4165, -1390, 267}, {1, .66f, .32f}, 4400, 750);
		Light({3750, -2040, 199}, {.36f, .68f, .84f}, 1950, 600);
		Light({4250, -2040, 199}, {.91f, .70f, .42f}, 1750, 600);
	}

	void Bridge() const
	{
		// The 24 m span climbs eight 15 cm risers, crosses the ravine, then descends.
		Box({4980, -299, -80}, {5020, 299, 0}, Floor);
		for (int Step = 0; Step < 8; ++Step)
		{
			const double Height = 15. * (Step + 1);
			Box({5000. + 50 * Step, -300, -110}, {5050. + 50 * Step, 300, Height}, Floor);
			Box({7350. - 50 * Step, -300, -110}, {7400. - 50 * Step, 300, Height}, Floor);
		}
		Box({5400, -300, 48}, {7000, 300, 120}, Floor);
		Box({4980, -650, -540}, {7410, 720, -500}, Stone);
		Box({4985, -660, -540}, {5010, -630, 690}, Stone);
		Box({5190, -660, -540}, {7410, -630, 690}, Stone);
		Box({5010, -660, 310}, {5190, -630, 690}, Stone);
		// Close the ravine below the Belfry landing.
		Box({5010, -660, -540}, {5190, -630, -145}, Stone);
		Box({4985, 695, -540}, {6125, 720, 690}, Stone);
		Box({6375, 695, -540}, {7410, 720, 690}, Stone);
		Box({6125, 695, 610}, {6375, 720, 690}, Stone);
		Box({4985, -660, 680}, {7410, 720, 710}, Stone);
		for (double X : {5000., 7390.})
		{
			Box({X, -655, -530}, {X + 20, -270, 680}, Stone);
			Box({X, 270, -530}, {X + 20, 715, 680}, Stone);
			Box({X, -275, -530}, {X + 20, 275, -10}, Stone);
		}
		auto* Masonry = NewObject<UStaticMeshComponent>(&Room);
		Masonry->SetMobility(EComponentMobility::Static);
		Masonry->SetStaticMesh(
		    LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/NamesBridge.NamesBridge")));
		Masonry->SetWorldLocation({6200, 0, 0});
		Masonry->SetCollisionProfileName(TEXT("BlockAll"));
		Masonry->RegisterComponent();
		// Match the Belfry landing at (5190, -375, 60) to the ravine floor at -500.
		// The top step clears the open end of the rail. Keep CarveDeep.span in sync.
		for (int Tread = 0; Tread < 25; ++Tread)
		{
			const double X = 5190. + Tread * 25;
			Box({X, -490, -525}, {X + 25, -292, 60. - (Tread + 1) * 22.4}, Floor);
		}
		for (double X : {5500., 6000., 6500., 7000.})
			Light({X, -390, 240}, {.38f, .59f, .83f}, 1950, 800);
		Light({5580, 50, 430}, {.48f, .61f, .77f}, 4100, 850);
		Light({7200, 125, 390}, {1, .57f, .24f}, 3400, 880);
	}
	void Armoury() const
	{
		// Two perpendicular aisles leave the armoury exit out of sight from the fork.
		Box({3600, 990, -40}, {4400, 2020, 0}, Floor);
		Box({4400, 1450, -40}, {5410, 2020, 0}, Floor);
		Box({3580, 990, -20}, {3600, 2030, 450}, Stone);
		Box({3600, 2010, -20}, {5410, 2030, 450}, Stone);
		Box({3700, 990, 440}, {4300, 1020, 690}, Stone);
		Box({3600, 990, -20}, {3830, 1010, 450}, Stone);
		Box({4170, 990, -20}, {4400, 1010, 450}, Stone);
		Box({4380, 990, -20}, {4400, 1450, 450}, Stone);
		Box({4380, 1430, -20}, {5410, 1450, 450}, Stone);
		Box({3580, 990, 440}, {4400, 2030, 470}, Stone);
		Box({4400, 1430, 440}, {5410, 2030, 470}, Stone);
		for (double Y : {1200., 1560.})
		{
			Box({3650, Y - 65, 0}, {3680, Y + 65, 30}, Timber);
			Piece(Cube, {3660, Y - 50, 115}, {20, 18, 205}, Timber, FRotator(0, 0, -10));
			Piece(Cube, {3660, Y + 55, 93}, {20, 18, 165}, Timber, FRotator(0, 0, 19));
			Piece(Cube, {3660, Y, 126}, {20, 157, 18}, Iron, FRotator(0, 0, 8));
		}
		auto* Forge = NewObject<UStaticMeshComponent>(&Room);
		Forge->SetMobility(EComponentMobility::Static);
		Forge->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Armoury/Forge.Forge")));
		Forge->SetWorldLocation({4790, 1935, 0});
		Forge->RegisterComponent();
		Box({4690, 1880, 0}, {4890, 1985, 76}, Stone);
		auto* Embers = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Camp/M_Ember.M_Ember"));
		for (int Coal = 0; Coal < 6; ++Coal)
			Piece(Cube, {4730. + 23 * Coal, 1930. + 12 * (Coal % 2), 99}, {25, 26, 15}, Embers,
			      FRotator(0, Coal * 17., 8));
		Piece(Cube, {4880, 1940, 250}, {48, 84, 440}, Timber, FRotator(0, 0, 18));
		auto* Lantern = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Camp/Lantern.Lantern"));
		auto* Marker = NewObject<UStaticMeshComponent>(&Room);
		Marker->SetMobility(EComponentMobility::Static);
		Marker->SetStaticMesh(Lantern);
		Marker->SetWorldLocation({3820, 962, 113});
		Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Marker->RegisterComponent();
		Light({3835, 927, 143}, {1, .57f, .22f}, 1350, 520);
		Light({4100, 1550, 308}, {.45f, .55f, .73f}, 3800, 830);
		Light({4790, 1890, 135}, {1, .29f, .075f}, 3100, 760);
		// Grazing cool light separates the raised mace and visor from the forge shadow.
		Light({4940, 1530, 218}, {.55f, .68f, .84f}, 720, 365);
	}

	void Rack(const FVector& Sill, const FRotator& Facing, TConstArrayView<double> Rests) const
	{
		// The rear wall closes the fourth side. Players can walk inside after the grille rises.
		Box({4985, 1795, 0}, {5010, 2010, 275}, Timber);
		Box({5290, 1795, 0}, {5315, 2010, 275}, Timber);
		Box({4985, 1824, 235}, {5315, 2010, 265}, Timber);
		Piece(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Armoury/RackGuides.RackGuides")), Sill,
		      {100, 100, 100}, nullptr, Facing)
		    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Light({5245, 1555, 195}, {.58f, .75f, 1.f}, 1450, 450);
		Box({5020, 1910, 70}, {5280, 1980, 80}, Timber);
		// Tilt the two rests towards the approach. Only the pickups take focus.
		for (double X : Rests)
		{
			Piece(Cube, {X, 1942, 97}, {66, 55, 4}, Timber, FRotator(0, 0, -42))
			    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Piece(Cube, {X, 1921, 82}, {68, 4, 5}, Iron)->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			Piece(Cube, {X, 1956, 94}, {46, 6, 28}, Timber)
			    ->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
		for (double X : {5032., 5268.})
			Box({X - 7, 1920, 0}, {X + 7, 1970, 74}, Iron);
		Light({5150, 1850, 208}, {1, .70f, .37f}, 690, 345);
		// A fallen lintel slopes towards the forge, clear of the standing approach.
		Piece(Cube, {4640, 1695, 345}, {52, 585, 45}, Timber, FRotator(0, 9, -13));
		Box({3860, 1105, 69}, {3940, 1155, 81}, Timber);
		for (double X : {3870., 3930.})
			Box({X - 5, 1110, 0}, {X + 5, 1150, 69}, Iron);
	}

	void Chapel() const
	{
		Box({5400, 1400, -45}, {7000, 2020, 0}, Floor);
		for (int Tread = 0; Tread < 16; ++Tread)
		{
			const double Y = 1375. - 25 * Tread;
			Box({5400, Y, -45}, {7000, Y + 25, (Tread + 1) * 20.}, Floor);
		}
		Box({5400, 695, -510}, {7000, 1000, 320}, Floor);
		Box({5380, 700, -20}, {5400, 1560, 700}, Stone);
		Box({5380, 1920, -20}, {5400, 2030, 700}, Stone);
		Box({5380, 2010, -20}, {7020, 2030, 700}, Stone);
		Box({7000, 700, -20}, {7020, 2030, 700}, Stone);
		Box({5380, 695, 680}, {7020, 2030, 710}, Stone);
		for (double X : {5740., 6730.})
			for (double Y : {920., 1510.})
			{
				const double Z = Y < 1000 ? 320 : 0;
				Piece(Cylinder, {X, Y, (680 + Z) / 2}, {74, 74, 680 - Z}, Stone);
				Piece(Cylinder, {X, Y, Z + 15}, {110, 110, 30}, Floor);
				Piece(Cylinder, {X, Y, Z + 35}, {89, 89, 14}, Stone);
				Piece(Cylinder, {X, Y, 632}, {92, 92, 20}, Bronze);
				Piece(Cylinder, {X, Y, 658}, {124, 124, 38}, Stone);
			}
		// The shallow transverse ribs crown the stairs and stop above the standing eye line.
		for (double X : {5550., 6030., 6520., 6930.})
		{
			FVector Previous(X, 1985, 523);
			for (int Joint = 1; Joint <= 14; ++Joint)
			{
				const double Angle = UE_DOUBLE_PI * Joint / 14;
				const FVector End(X, 1355 + 630 * FMath::Cos(Angle), 523 + 143 * FMath::Sin(Angle));
				const FVector Span = End - Previous;
				Piece(Cube, (Previous + End) / 2, {32, Span.Size() + 3, 24}, Joint == 7 ? Bronze : Floor,
				      FRotationMatrix::MakeFromYX(Span, FVector::ForwardVector).Rotator());
				Previous = End;
			}
		}
		auto* Roots = NewObject<UStaticMeshComponent>(&Room);
		Roots->SetMobility(EComponentMobility::Static);
		Roots->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Supplies/ApseRoots.ApseRoots")));
		Roots->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Roots->SetWorldLocation({6960, 980, 320});
		Roots->RegisterComponent();
		// A small offering shelf stands at the foot of the shrine.
		Box({6734, 775, 320}, {6780, 847, 381}, Stone);
		Box({6730, 771, 381}, {6784, 851, 387}, Bronze);
		Light({6662, 813, 459}, {.72f, .86f, .91f}, 650, 280);
		Light({6100, 1570, 285}, {.54f, .69f, .64f}, 3900, 750);
		Light({5550, 1730, 330}, {.39f, .64f, .71f}, 3600, 850);
		Light({6700, 1120, 500}, {.58f, .83f, .54f}, 5600, 970);
		Light({6250, 876, 555}, {1, .78f, .48f}, 2400, 675);
	}

	void Overlook() const
	{
		for (int Tread = 0; Tread < 16; ++Tread)
		{
			const double Y = 100. + 25 * Tread;
			Box({6090, Y, 30}, {6410, Y + 25, 120 + (Tread + 1) * 12.5}, Floor);
		}
		Box({6030, 500, 252}, {6470, 710, 320}, Floor);
		for (double X : {6030., 6440.})
			Box({X, 502, 320}, {X + 30, 695, 415}, Stone);
		Light({6300, 510, 560}, {.54f, .78f, .73f}, 4100, 830);
	}
};

// The story conditions of the Barrow's checkpoints. HasBothLeads is false once the Namesake is returned, so
// nothing sends the player back to the Belfry after that.
bool CanStillToll(const AVaultCharacter& Hero)
{
	return VaultBelfry::HasBothLeads(Hero) && !Hero.HasDiscovered(VaultBelfry::Rite);
}
bool HasTolled(const AVaultCharacter& Hero)
{
	return Hero.HasDiscovered(VaultBelfry::Rite);
}
TArray<FVaultLanding> BarrowCheckpoints()
{
	static const FName KeeperId(TEXT("Barrow.Keeper"));
	const FVaultLanding Belfry{TEXT("Barrow.Belfry"), {4650, -1750, 0}, 0, TEXT("the Mourning Belfry")};
	const FVaultLanding Keeper{KeeperId, {7500, 0, 0}, 0, TEXT("the keeper approach")};
	// The return to the Belfry counts only straight from the keeper.
	const auto ReturnToToll = [](const AVaultCharacter& Hero) {
		return Hero.LastSnapshot().ReturnPointId == KeeperId && CanStillToll(Hero);
	};
	// Edda's stair usually brings the player here before the roll. Bank again once both leads are
	// in hand, and once more on a return from the keeper, with or without the relic.
	// Crossing the keeper threshold after the rite saves the restored story in either order.
	return {{TEXT("Barrow.Cistern"), {3100, 0, 0}, 0, TEXT("Bell Cistern")},
	        Belfry,
	        {TEXT("Barrow.Belfry.WithLeads"), Belfry.Floor, Belfry.Yaw, Belfry.Name, &CanStillToll},
	        Keeper,
	        {TEXT("Barrow.Belfry.Return"), Belfry.Floor, Belfry.Yaw, Belfry.Name, ReturnToToll},
	        {TEXT("Barrow.Keeper.AfterRite"), Keeper.Floor, Keeper.Yaw, Keeper.Name, &HasTolled}};
}
} // namespace

void AVaultGameMode::BuildRoutes()
{
	auto* Room = GetWorld()->SpawnActor<AActor>();
	const FRouteStonework Rooms{
	    {*Room, Block, Kit.FindChecked(TEXT("Cylinder")), Kit.FindChecked(TEXT("Cone"))}};
	Rooms.Cistern();
	DressDeepRoutes(*Room);
	Rooms.CollapsedStair();
	Rooms.WatchPost();
	Rooms.Tollhouse();
	VaultBelfry::Build(Rooms);
	BuildFerryRoute(Rooms);
	BuildRegistry();
	GetWorld()->SpawnActor<AVaultMara>(FVector(4210, -1600, 0), FRotator(0, 90, 0));
	auto* Hound = GetWorld()->SpawnActor<AVaultHound>(FVector(4055, 0, 43), FRotator(0, 180, 0));
	Hound->Life->RewardSource = TEXT("Cistern.Hound");
	UVaultStableId::Assign(*Hound, TEXT("Barrow.Cistern.Hound"));
	Rooms.Bridge();
	Rooms.Sign({5500, -250, 224}, TEXT("LAST FERRY"), 13);
	Rooms.Armoury();
	const FVector Sill(5150, 1812, 0);
	const FRotator Facing(0, -90, 0);
	// The practice room keeps a second rest so the shield can be compared in one place.
	const bool bPractice = FParse::Param(FCommandLine::Get(), TEXT("ArmouryRoom"));
	static constexpr double Rests[] = {5104., 5190.};
	Rooms.Rack(Sill, Facing, MakeArrayView(Rests, bPractice ? 2 : 1));
	const FRotator Display(0, 0, -42);
	auto* Axe = GetWorld()->SpawnActor<AVaultPickup>(FVector(5090, 1940, 98.5), Display);
	Axe->Configure({TEXT("Armoury.HandAxe"), TEXT("Axe"), 1});
	UVaultStableId::Assign(*Axe, TEXT("Barrow.Armoury.HandAxe"));
	const FTransform ShieldRest = bPractice ? FTransform(Display, FVector(5190, 1940, 99.5))
	                                        : FTransform(FRotator(0, 180, -42), FVector(3370, -95, 99.5));
	auto* Shield = GetWorld()->SpawnActor<AVaultPickup>(ShieldRest.GetLocation(), ShieldRest.Rotator());
	Shield->Configure({TEXT("Watch.RoundShield"), TEXT("Shield"), 1});
	UVaultStableId::Assign(*Shield, TEXT("Barrow.Watch.RoundShield"));
	auto* Grille = GetWorld()->SpawnActor<AVaultDoor>(Sill, Facing);
	Grille->Configure(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Armoury/RackGrille.RackGrille")), 216,
	                  TEXT("Defeat the Oathbound sentinel"));
	Grille->ConfigureLiftSounds(LoadObject<USoundWave>(nullptr, TEXT("/Game/Armoury/RackChain.RackChain")),
	                            LoadObject<USoundWave>(nullptr, TEXT("/Game/Armoury/RackStop.RackStop")));
	UVaultStableId::Assign(*Grille, TEXT("Barrow.Armoury.Grille"));
	auto* Sentinel = GetWorld()->SpawnActor<AVaultSentinel>(FVector(4770, 1620, 96), FRotator(0, 180, 0));
	Sentinel->RackGate = Grille;
	Sentinel->Life->RewardSource = TEXT("Armoury.Sentinel");
	UVaultStableId::Assign(*Sentinel, TEXT("Barrow.Armoury.Sentinel"));
	Rooms.Chapel();
	auto* Wisp = GetWorld()->SpawnActor<AVaultWisp>(FVector(6150, 1100, 400), FRotator::ZeroRotator);
	Wisp->Life->RewardSource = TEXT("Chapel.Wisp");
	UVaultStableId::Assign(*Wisp, TEXT("Barrow.Chapel.Wisp"));
	GetWorld()->SpawnActor<AVaultRootShrine>(FVector(6830, 850, 320), FRotator::ZeroRotator);
	for (int Vial = 0; Vial < 2; ++Vial)
	{
		auto* Pickup =
		    GetWorld()->SpawnActor<AVaultPickup>(FVector(6756, 795 + 35 * Vial, 387), FRotator::ZeroRotator);
		Pickup->Configure({FName(*FString::Printf(TEXT("Chapel.Phial%d"), Vial)), TEXT("RootDraught"), 1});
		UVaultStableId::Assign(*Pickup, Vial ? TEXT("Barrow.Chapel.Phial1") : TEXT("Barrow.Chapel.Phial0"));
	}
	Rooms.Overlook();
	// One of the Oathbound keeps the road to the keeper.
	auto* Guard = GetWorld()->SpawnActor<AVaultSentinel>(FVector(6730, -108, 218), FRotator(0, 180, 0));
	Guard->Life->RewardSource = TEXT("Bridge.Sentinel");
	Guard->Life->RewardXP = 25;
	UVaultStableId::Assign(*Guard, TEXT("Barrow.Bridge.Sentinel"));
	Dungeons = {{BarrowCheckpoints()}};
	auto* Bar = GetWorld()->SpawnActor<AVaultChapelGate>(FVector(6250, 700, 320), FRotator(0, -90, 0));
	Bar->Configure(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/ChapelLeaf.ChapelLeaf")), 290);
	UVaultStableId::Assign(*Bar, TEXT("Barrow.Chapel.Gate"));
	auto* Beam = NewObject<UStaticMeshComponent>(Bar);
	Beam->SetupAttachment(Bar->GetRootComponent());
	Beam->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Puzzle/ChapelBar.ChapelBar")));
	Beam->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Beam->RegisterComponent();
}
