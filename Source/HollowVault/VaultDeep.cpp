#include "VaultDeep.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "Components/DecalComponent.h"

namespace
{
struct FDeepRooms
{
	AActor& Room;
	// The dressing sits over existing blocking geometry. Keep the capsule, AI
	// and visibility traces on their original surfaces, even at a tight corner.
	void Carving(const TCHAR* Name, FVector Location = FVector::ZeroVector) const
	{
		const auto Path = FString::Printf(TEXT("/Game/Deep/%s.%s"), Name, Name);
		auto* Mesh = NewObject<UStaticMeshComponent>(&Room);
		Mesh->SetMobility(EComponentMobility::Static);
		Mesh->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, *Path));
		Mesh->SetWorldLocation(Location);
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->RegisterComponent();
	}

	void Deposit(const TCHAR* Name, FVector Centre, FVector Extent, FRotator Direction = {-90, 0, 0}) const
	{
		auto* Mark = NewObject<UDecalComponent>(&Room);
		Mark->SetDecalMaterial(LoadObject<UMaterialInterface>(nullptr, Name));
		Mark->DecalSize = Extent;
		Mark->SetWorldLocationAndRotation(Centre, Direction);
		Mark->SetFadeScreenSize(.003f);
		Mark->RegisterComponent();
	}

	// Soft bounced light in enclosed spaces. No new shadow maps or fog shafts.
	void Spill(FVector Centre, FLinearColor Tint, float Power, float Radius) const
	{
		auto* Lamp = NewObject<UPointLightComponent>(&Room);
		Lamp->SetMobility(EComponentMobility::Movable);
		Lamp->SetWorldLocation(Centre);
		Lamp->SetIntensity(Power);
		Lamp->SetLightColor(Tint);
		Lamp->SetAttenuationRadius(Radius);
		Lamp->SetCastShadows(false);
		Lamp->SetSpecularScale(.16f);
		Lamp->SetVolumetricScatteringIntensity(0);
		Lamp->RegisterComponent();
	}
	static constexpr const TCHAR* Scale = TEXT("/Game/Deep/M_Scale.M_Scale");
	static constexpr const TCHAR* Wear = TEXT("/Game/Deep/M_Wear.M_Wear");
	static constexpr const TCHAR* Seep = TEXT("/Game/Lodgings/M_Seep.M_Seep");
	static constexpr const TCHAR* Soot = TEXT("/Game/Lodgings/M_Soot.M_Soot");

	void Cistern() const
	{
		Carving(TEXT("SluiceRing"));
		Carving(TEXT("FallenStair"));
		Carving(TEXT("WatchPost"));
		// Spoke risers carry a chalk line and patches of mineral runoff.
		for (double Yaw : {0., 90., 180., 270.})
		{
			const FRotator Turn(0, Yaw, 0);
			for (double Side : {-1., 1.})
			{
				const FVector Lip = FVector(4000, 0, 0) + Turn.RotateVector({450, 113 * Side, -36});
				Deposit(Scale, Lip, {41, 311, 49}, {0, Yaw + 90 * Side, 0});
				Deposit(Seep, Lip + Turn.RotateVector({71 * Side, -34 * Side, 35}), {2, 66, 157},
				        {-90, Yaw, 0});
			}
		}
		// Runoff collects below the east stair. Carry the dark patch over the
		// submerged paving, then leave a broken lime edge on the bottom riser.
		Deposit(Seep, {4430, -297, -73}, {11, 159, 233}, {-90, 19, 0});
		Deposit(Scale, {4320, -182, -66}, {6, 116, 15}, {0, -90, 0});
		Deposit(Scale, {4577, -182, -72}, {6, 78, 19}, {0, -90, 0});
		Deposit(Seep, {4600, -109, -1}, {4, 67, 106}, {-90, -28, 0});
		for (double Yaw : {30., 120., 210., 300.})
		{
			const FRotator Turn(0, Yaw, 0);
			Deposit(Seep, FVector(4000, 0, 0) + Turn.RotateVector({990, 25, 132}), {28, 156, 182}, Turn);
		}
		Spill({3860, 143, 151}, {.36f, .68f, .87f}, 830, 473);
		Spill({4490, -451, 85}, {.35f, .69f, .76f}, 650, 439);
	}
	void Armoury() const
	{
		Carving(TEXT("Flue"));
		// Keep the heavy soot on the wall behind the forged straps.
		Deposit(Soot, {4780, 1995, 300}, {42, 175, 214}, {0, 90, 0});
		Deposit(Soot, {4780, 1860, 436}, {26, 232, 252}, {90, 0, 0});
		Deposit(Soot, {4760, 1850, 0}, {2, 156, 138});
		Spill({4640, 1804, 185}, {1, .46f, .20f}, 920, 438);
		Spill({4810, 1830, 296}, {1, .57f, .30f}, 380, 201);
	}
	void Chapel() const
	{
		Carving(TEXT("RootFall"));
		Deposit(Seep, {6060, 1980, 251}, {54, 304, 335}, {0, 90, 0});
		Deposit(Seep, {6970, 1220, 327}, {54, 273, 315}, {0, 0, 0});
		Spill({6120, 1802, 245}, {.44f, .72f, .65f}, 1670, 625);
		Spill({6860, 1521, 296}, {.43f, .70f, .57f}, 970, 491);
	}

	void Bridge() const
	{
		Carving(TEXT("BrokenTablets"));
		Deposit(Seep, {5750, -624, -192}, {21, 326, 259}, {0, -90, 0});
		Deposit(Seep, {5230, -620, -127}, {21, 133, 205}, {0, -90, 0});
		Deposit(Wear, {5130, 22, 49}, {74, 102, 166}, {-90, 1, 0});
		Deposit(Wear, {7220, -76, 56}, {79, 71, 155}, {-90, -6, 0});
		Spill({5610, -476, -108}, {.42f, .64f, .78f}, 1830, 545);
		Spill({6210, -75, 307}, {.48f, .61f, .75f}, 1620, 731);
		Spill({6730, 126, 324}, {.56f, .68f, .84f}, 1050, 561);
	}
	void Burial() const
	{
		Carving(TEXT("EclipseFacing"));
		for (double X : {7700., 8120., 8550.})
			Deposit(Wear, {X, 5, 0}, {1, 101, 289});
		// Cool grazing light breaks the silhouette against the eclipse.
		Spill({8450, -210, 240}, {.33f, .74f, .89f}, 1420, 455);
	}
	void Treasury(double EntranceX) const
	{
		Carving(TEXT("ProcessionalWay"), {EntranceX, 0, 0});
		for (double X : {185., 575., 907.})
			Deposit(Wear, {EntranceX + X, 0, 0}, {1, 124, 304});
		Deposit(Wear, {EntranceX + 821, -69, 0}, {1, 85, 126}, {-90, -28, 0});
	}
	void Tollhouse() const
	{
		Carving(TEXT("CountingDesk"));
		Deposit(Wear, {4210, -1490, 99}, {.42, 18, 48});
		Deposit(Wear, {4268, -1486, 88}, {.42, 29, 58});
		Deposit(Wear, {4201, -1392, 0}, {1, 98, 147}, {-90, 10, 0});
		Spill({4116, -1580, 101}, {.78f, .83f, .91f}, 151, 231);
		Spill({4380, -1314, 152}, {1, .69f, .43f}, 438, 344);
	}
	void Registry() const
	{
		Carving(TEXT("LedgerStone"));
		Deposit(Seep, {4081, -3050, 188}, {39, 153, 213}, {0, 0, 0});
		Deposit(Wear, {4251, -3429, 0}, {1, 116, 153}, {-90, 71, 0});
		Spill({4157, -2864, 127}, {.52f, .72f, .86f}, 378, 411);
		Spill({5190, -2452, 439}, {.56f, .76f, .88f}, 162, 231);
	}
	void Ferry() const
	{
		Carving(TEXT("Mooring"));
		Deposit(Scale, {2992, -2885, -4}, {28, 620, 81}, {0, 180, 0});
		Deposit(Scale, {3419, -3097, -4}, {9, 880, 83}, {0, 0, 0});
		Deposit(Scale, {3220, -3890, -4}, {10, 291, 85}, {0, -90, 0});
		Deposit(Scale, {2250, -3872, -22}, {18, 690, 87}, {0, -90, 0});
		for (double X : {2080., 2420.})
			Deposit(Scale, {X, -3100, -32}, {78, 632, 59}, {0, 0, 0});
		Deposit(Seep, {3170, -3540, -80}, {2, 171, 201});
		Deposit(Seep, {2400, -3170, -80}, {3, 520, 305});
		Spill({3200, -2950, 123}, {.40f, .74f, .82f}, 1670, 661);
		Spill({2610, -3070, 60}, {.35f, .68f, .79f}, 1280, 609);
		Spill({2141, -3640, 67}, {.47f, .73f, .84f}, 207, 321);
	}
	void Belfry() const
	{
		Carving(TEXT("TollingFloor"));
		Carving(TEXT("BellStair"));
		Deposit(Wear, {5985, -1730, 1}, {1.5, 173, 240}, {-90, -8, 0});
		Deposit(Wear, {5700, -1707, 0}, {1, 111, 279});
		Spill({5804, -1590, 230}, {.78f, .72f, .56f}, 852, 513);
	}
};
} // namespace

void DressDeepRoutes(AActor& Room)
{
	const FDeepRooms Rooms{Room};
	Rooms.Cistern();
	Rooms.Armoury();
	Rooms.Chapel();
	Rooms.Bridge();
	Rooms.Tollhouse();
	Rooms.Registry();
	Rooms.Ferry();
	Rooms.Belfry();
}

void DressBurial(AActor& Room)
{
	FDeepRooms{Room}.Burial();
}
void DressTreasury(AActor& Room, double EntranceX)
{
	FDeepRooms{Room}.Treasury(EntranceX);
}
