#include "VaultHouse.h"
#include "VaultShell.h"
#include "Engine/StaticMesh.h"

// The walls, floors, stairs and light of the house. Everything here is measured from the south-west corner of
// the hall floor. Scripts/House draws the same rooms from the same numbers.
namespace
{
using VaultHouse::At;
using VaultHouse::Below;
using VaultHouse::Space;
using VaultHouse::Upstairs;

struct FHouseWalls : FVaultShell
{
	void Block(FVector Min, FVector Max) const
	{
		Scenery.Box(VaultHouse::Corner + Min, VaultHouse::Corner + Max, Rock);
	}
	// A ramp under drawn steps, which run north, or west if it says so.
	void Stair(FVector Foot, FVector Head, double Width) const
	{
		const FVector Run = Head - Foot;
		const FRotator Turn = FRotationMatrix::MakeFromXZ(Run, FVector::UpVector).Rotator();
		Scenery.Piece(Scenery.Cube,
		              VaultHouse::Corner + (Foot + Head) / 2 - Turn.RotateVector({0, 0, VaultThick / 2}),
		              {Run.Size(), Width, VaultThick}, Rock, Turn);
	}
	void Ground() const
	{
		static const FVaultGap Hall[] = {{EVaultSide::East, 300, 420, Corner().Z, Corner().Z + 215},
		                                 {EVaultSide::East, 880, 1000, High(0), High(210)},
		                                 {EVaultSide::West, 880, 1000, High(0), High(210)},
		                                 {EVaultSide::North, West(160), West(290), High(0), High(210)}};
		VaultShellHall({0, 0, 0}, {900, 1170, 720}, Hall);
		// The gallery, its rail and the gap that the fire left at the head of the main stair.
		Block({0, 800, Upstairs - VaultThick}, {900, 1170, Upstairs});
		Block({140, 800, Upstairs}, {900, 812, Upstairs + 104});
		for (double X : {300., 620.})
			Block({X - 12, 808, 0}, {X + 12, 832, Upstairs - VaultThick});
		// The first steps of the main stair are all that is left of it.
		for (int32 Step = 0; Step < 5; ++Step)
			Block({14, 100. + 30 * Step, 0}, {150, 250, 18. * (Step + 1)});

		static const FVaultGap Dining[] = {
		    {EVaultSide::West, 300, 420, Corner().Z, Corner().Z + 215},
		    {EVaultSide::North, West(1200), West(1320), Corner().Z, Corner().Z + 215}};
		VaultShellHall({930, 0, 0}, {1700, 800, 300}, Dining);
		Block({1135, 275, 0}, {1495, 385, 78});
		Block({1560, 420, 0}, {1700, 640, 96});

		static const FVaultGap Kitchen[] = {
		    {EVaultSide::South, West(1200), West(1320), Corner().Z, Corner().Z + 215},
		    {EVaultSide::West, 1200, 1350, Corner().Z, Corner().Z + 215},
		    {EVaultSide::North, West(1500), West(1640), Corner().Z, Corner().Z + 215}};
		VaultShellHall({930, 830, 0}, {1700, 1500, 300}, Kitchen);
		Block({1010, 880, 0}, {1120, 1080, 80});
		// The dresser, and the cheeks of the hearth.
		Block({1150, 1455, 0}, {1400, 1500, 200});
		Block({1610, 1060, 0}, {1700, 1100, 300});
		Block({1610, 1230, 0}, {1700, 1270, 300});
		Block({1610, 1060, 170}, {1700, 1270, 300});
	}
	void ServantsStair() const
	{
		static const FVaultGap Gaps[] = {{EVaultSide::East, 1200, 1350, Corner().Z, Corner().Z + 215},
		                                 {EVaultSide::South, West(160), West(290), High(0), High(210)}};
		VaultShellHall({150, 1200, 0}, {900, 1350, 600}, Gaps);
		Block({150, 1200, 0}, {300, 1350, Upstairs});
		Stair({860, 1275, 0}, {300, 1275, Upstairs}, 150);
	}
	void Upper() const
	{
		static const FVaultGap Eira[] = {{EVaultSide::West, 880, 1000, High(0), High(210)}};
		VaultShellHall({930, 500, Upstairs}, {1600, 1170, 700}, Eira);
		Block({1470, 940, Upstairs}, {1600, 1160, Upstairs + 60});
		static const FVaultGap Study[] = {{EVaultSide::East, 880, 1000, High(0), High(210)}};
		VaultShellHall({-930, 300, Upstairs}, {-30, 1200, 700}, Study);
		// The desk and the bookcases.
		Block({-590, 340, Upstairs}, {-370, 430, Upstairs + 78});
		Block({-930, 520, Upstairs}, {-890, 980, Upstairs + 250});
		Block({-700, 1160, Upstairs}, {-260, 1200, Upstairs + 250});
	}
	void Cellar() const
	{
		static const FVaultGap Gaps[] = {
		    {EVaultSide::South, West(1500), West(1640), At(0, 0, Below).Z, At(0, 0, Below + 215).Z}};
		VaultShellHall({900, 2090, Below}, {1700, 2800, -60}, Gaps);
		// The way down from the kitchen.
		Block({1470, 1530, Below - 40}, {1500, 2060, 240});
		Block({1640, 1530, Below - 40}, {1670, 2060, 240});
		Stair({1570, 2060, Below}, {1570, 1530, 0}, 140);
		Block({1470, 1500, 215}, {1670, 1780, 245});
		Block({1470, 1780, 60}, {1670, 2090, 90});
		// Racks along the west wall and down the middle, which keep the two apart.
		// Whatever lies on the middle shelf has to be within reach.
		for (const FVector2D& Tier : {FVector2D(0, 108), FVector2D(140, 190)})
		{
			Block({900, 2200, Below + Tier.X}, {950, 2620, Below + Tier.Y});
			Block({1270, 2330, Below + Tier.X}, {1330, 2640, Below + Tier.Y});
		}
	}
	void Drawn() const
	{
		for (const TCHAR* Name :
		     {TEXT("HallStone"),     TEXT("HallTimber"),   TEXT("HallThings"),   TEXT("DiningStone"),
		      TEXT("DiningTimber"),  TEXT("DiningThings"), TEXT("KitchenStone"), TEXT("KitchenTimber"),
		      TEXT("KitchenThings"), TEXT("StairStone"),   TEXT("StairTimber"),  TEXT("EiraStone"),
		      TEXT("EiraTimber"),    TEXT("EiraThings"),   TEXT("StudyStone"),   TEXT("StudyTimber"),
		      TEXT("StudyThings"),   TEXT("CellarStone"),  TEXT("CellarTimber"), TEXT("CellarThings")})
		{
			auto* Mesh = Scenery.SetPiece(Name, VaultHouse::Corner, 0, FVector::OneVector, false,
			                              TEXT("OrmsHouse/Rooms"));
			// The rooms have no outside.
			Mesh->bCastShadowAsTwoSided = true;
			Mesh->MarkRenderStateDirty();
		}
	}
	// Wind in the roof. It is loudest upstairs and hardly reaches the cellar.
	void Wind() const
	{
		Hum(TEXT("OrmsHouse/Rooms"), TEXT("HouseWind"), VaultHouse::Corner + FVector(300, 700, 600), 800,
		    1400, .4f);
	}
	// Enough moonlight to find the next lamp by.
	void Moonlight() const
	{
		auto Dim = [this](FVector Place, float Power, float Radius) {
			// Enough moonlight to see where a wall or a skeleton is with every lamp out.
			Fill(VaultHouse::Corner + Place - FVector(0, 0, 40), 15 * Power, Radius)
			    ->SetVolumetricScatteringIntensity(0);
		};
		Dim({450, 420, 560}, 900, 1000);
		Dim({450, 980, 200}, 220, 520);
		Dim({450, 980, 600}, 260, 560);
		Dim({250, 1120, 330}, 420, 700);
		Dim({1315, 380, 230}, 420, 700);
		Dim({1530, 1000, 200}, 260, 480);
		Dim({1300, 1160, 230}, 380, 640);
		Dim({580, 1275, 420}, 200, 560);
		Dim({800, 1275, 210}, 150, 480);
		Dim({280, 1275, 420}, 130, 480);
		Dim({1570, 1800, 60}, 200, 620);
		Dim({1570, 1600, 170}, 140, 480);
		Dim({1300, 2440, Below + 200}, 420, 700);
		Dim({-480, 750, Upstairs + 270}, 480, 800);
		Dim({1265, 830, Upstairs + 280}, 150, 640);
	}

private:
	static FVector Corner()
	{
		return VaultHouse::Corner;
	}
	static double High(double Z)
	{
		return VaultHouse::Corner.Z + Upstairs + Z;
	}
	static double West(double X)
	{
		return VaultHouse::Corner.X + X;
	}
	void VaultShellHall(FVector Min, FVector Max, TConstArrayView<FVaultGap> Gaps) const
	{
		Hall(Space(Min, Max), Gaps);
	}
};
} // namespace

void VaultHouse::RaiseWalls(const FVaultScenery& Scenery)
{
	const FHouseWalls House{{Scenery}};
	House.Hidden([&House] {
		House.Ground();
		House.ServantsStair();
		House.Upper();
		House.Cellar();
	});
	House.Drawn();
	House.Moonlight();
	House.Wind();
	// The outside, against the north bank by the level rest.
	for (const TCHAR* Part : {TEXT("FrontStone"), TEXT("FrontTimber"), TEXT("FrontRoof")})
		Scenery.SetPiece(Part, FrontDoor, 0, FVector::OneVector, false, TEXT("OrmsHouse/Rooms"));
	// It faces away from the sun, so the road gives it a little light back.
	for (double Along : {-420., 420.})
		House.Fill(FrontDoor + FVector(Along, -640, 330), 260000, 2100);
}
