#include "VaultMine.h"
#include "VaultVillageArt.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"

// The rock, stairs and light of the mine. The mine runs west and down from its doors. North is +Y, as
// in the village. docs/sealers-mine/layout.md has the map.
namespace
{
enum class EMineSide : uint8
{
	East,
	West,
	North,
	South
};
// An opening in one wall, measured along the wall and up it.
struct FMineGap
{
	EMineSide Side;
	double Start, End, Sill, Head;
};
constexpr double MineThick = 30;

struct FMineRock
{
	const FVaultScenery& Scenery;
	UMaterialInterface* Rock = FVaultStonework::Finish(TEXT("Granite"));

	// Walls round a space, all outside it. Leave one side out where another room begins.
	void Walls(const FBox& Space, TConstArrayView<FMineGap> Gaps, TOptional<EMineSide> Open = {}) const
	{
		const FVector Min = Space.Min, Max = Space.Max;
		for (EMineSide Side : {EMineSide::East, EMineSide::West, EMineSide::North, EMineSide::South})
		{
			if (Open == Side)
				continue;
			const bool bAlongY = Side == EMineSide::East || Side == EMineSide::West;
			const double Face = Side == EMineSide::East    ? Max.X
			                    : Side == EMineSide::West  ? Min.X - MineThick
			                    : Side == EMineSide::North ? Max.Y
			                                               : Min.Y - MineThick;
			auto Slab = [&](double From, double To, double Low, double High) {
				if (To - From < 1 || High - Low < 1)
					return;
				if (bAlongY)
					Scenery.Box({Face, From, Low}, {Face + MineThick, To, High}, Rock);
				else
					Scenery.Box({From, Face, Low}, {To, Face + MineThick, High}, Rock);
			};
			double From = bAlongY ? Min.Y - MineThick : Min.X;
			// List the gaps of a wall in order along it.
			for (const FMineGap& Gap : Gaps)
			{
				if (Gap.Side != Side)
					continue;
				Slab(From, Gap.Start, Min.Z - MineThick, Max.Z + MineThick);
				// Just under the floor where the gap is a doorway, so that the two do not flicker.
				Slab(Gap.Start, Gap.End, Min.Z - MineThick, Gap.Sill > Min.Z ? Gap.Sill : Min.Z - 2);
				Slab(Gap.Start, Gap.End, Gap.Head, Max.Z + MineThick);
				From = Gap.End;
			}
			Slab(From, bAlongY ? Max.Y + MineThick : Max.X, Min.Z - MineThick, Max.Z + MineThick);
		}
	}
	// A floor or ceiling, with a square hole if one is given.
	void Slab(const FBox2D& Plan, double Low, double High, UMaterialInterface* Finish,
	          FBox2D Hole = FBox2D(ForceInit)) const
	{
		if (!Hole.bIsValid)
			Hole = {Plan.Max, Plan.Max};
		auto Piece = [&](double X0, double Y0, double X1, double Y1) {
			if (X1 - X0 > 1 && Y1 - Y0 > 1)
				Scenery.Box({X0, Y0, Low}, {X1, Y1, High}, Finish);
		};
		Piece(Plan.Min.X, Plan.Min.Y, Hole.Min.X, Plan.Max.Y);
		Piece(Hole.Max.X, Plan.Min.Y, Plan.Max.X, Plan.Max.Y);
		Piece(Hole.Min.X, Plan.Min.Y, Hole.Max.X, Hole.Min.Y);
		Piece(Hole.Min.X, Hole.Max.Y, Hole.Max.X, Plan.Max.Y);
	}
	void Hall(const FBox& Space, TConstArrayView<FMineGap> Gaps) const
	{
		Walls(Space, Gaps);
		const FBox2D Plan(FVector2D(Space.Min) - MineThick, FVector2D(Space.Max) + MineThick);
		Slab(Plan, Space.Min.Z - MineThick, Space.Min.Z, Rock);
		Slab(Plan, Space.Max.Z, Space.Max.Z + MineThick, Rock);
	}
	// A slope whose upper face, or lower face for a roof, runs between two points.
	void Slope(FVector From, FVector To, double Width, UMaterialInterface* Finish, bool bRoof = false) const
	{
		const FRotator Turn = FRotationMatrix::MakeFromXZ(To - From, FVector::UpVector).Rotator();
		const FVector Out = Turn.RotateVector(FVector::UpVector) * (bRoof ? 15 : -15);
		Scenery.Piece(Scenery.Cube, (From + To) / 2 + Out, {FVector::Dist(From, To), Width, MineThick},
		              Finish, Turn);
	}
	// A sloping passage along one axis, with walls and a roof.
	void Passage(FVector From, FVector To, double Width, double Height) const
	{
		Slope(From, To, Width, Rock);
		Slope(From + FVector(0, 0, Height), To + FVector(0, 0, Height), Width, Rock, true);
		const FVector Across = (To - From).GetSafeNormal2D().Cross(FVector::UpVector);
		const FVector Low(FMath::Min(From.X, To.X), FMath::Min(From.Y, To.Y), FMath::Min(From.Z, To.Z) - 40);
		const FVector High(FMath::Max(From.X, To.X), FMath::Max(From.Y, To.Y),
		                   FMath::Max(From.Z, To.Z) + Height + 40);
		for (double Side : {-1., 1.})
		{
			const FVector Shift = Across * Side * (Width / 2 + MineThick / 2);
			const FVector Half = Across.GetAbs() * MineThick / 2;
			Scenery.Box(Low + Shift - Half, High + Shift + Half, Rock);
		}
	}
	// Two posts and a cap across a passage that runs east and west, or north and south.
	void Frame(FVector Foot, double Width, double Height, bool bAcrossX = false) const
	{
		const FVector Across = bAcrossX ? FVector(1, 0, 0) : FVector(0, 1, 0);
		for (double Side : {-1., 1.})
			Scenery.Piece(Scenery.Cube, Foot + Across * Side * (Width / 2 - 9) + FVector(0, 0, Height / 2),
			              {18, 18, Height}, Scenery.Timber);
		Scenery.Piece(Scenery.Cube, Foot + FVector(0, 0, Height - 10),
		              Across * (Width - 18) + FVector(18, 18, 20), Scenery.Timber);
	}
	void Prop(FVector Foot, double Height) const
	{
		Scenery.Piece(Scenery.Cylinder, Foot + FVector(0, 0, Height / 2), {32, 32, Height}, Scenery.Timber);
		Scenery.Box(Foot + FVector(-32, -20, Height - 12), Foot + FVector(32, 20, Height), Scenery.Timber);
	}
	void Heap(FVector Foot, double Size, double Yaw) const
	{
		Scenery.SetPiece(Size > 2 ? TEXT("Rubble2") : TEXT("Rubble0"), Foot, Yaw, {Size, Size, Size}, true,
		                 TEXT("Camp"));
	}
	// A lamp with enough light round it to walk by.
	void Lamp(FVector Base, float Power = 3200, float Radius = 900) const
	{
		Scenery.Lantern(Base);
		Scenery.Light(Base + FVector(0, 0, 60), {1, .62f, .3f}, Power, Radius);
	}
	void Fill(FVector Centre, float Power, float Radius) const
	{
		auto* Bounce = Scenery.Light(Centre, {.62f, .72f, .9f}, Power, Radius);
		Bounce->SetCastShadows(false);
		Bounce->SetSpecularScale(0);
	}

	// Draws a room over its rock and timber, which stay as hidden collision. Scripts/Mine makes the meshes in
	// world positions.
	void Drawn(TConstArrayView<const TCHAR*> Meshes) const
	{
		for (const TCHAR* Name : Meshes)
		{
			auto* Mesh =
			    Scenery.SetPiece(Name, FVector::ZeroVector, 0, FVector::OneVector, false, TEXT("Mine/Rooms"));
			// The rock has no outside, and the sun would shine in through it.
			Mesh->bCastShadowAsTwoSided = true;
			Mesh->MarkRenderStateDirty();
		}
	}
	// Builds collision that nobody sees.
	void Hidden(TFunctionRef<void()> Build) const
	{
		TInlineComponentArray<UStaticMeshComponent*> Before(&Scenery.Room);
		Build();
		TInlineComponentArray<UStaticMeshComponent*> After(&Scenery.Room);
		for (auto* Mesh : After)
			if (!Before.Contains(Mesh))
				Mesh->SetVisibility(false);
	}
	// A lamp on a post. Its light stands a little way out from the wall, so that the timber throws shadows.
	void PostLamp(FVector Hook, double Side, float Power = 3600) const
	{
		Scenery.Lantern(Hook - FVector(0, 0, 47));
		Scenery.Light(Hook + FVector(0, -Side * 34, -24), {1, .62f, .3f}, Power, 900);
	}

	// A lamp on a pole of its own, with its arm toward the room.
	void PoleLamp(FVector Foot, double Yaw, float Power, float Radius) const
	{
		Scenery.SetPiece(TEXT("LampPole"), Foot, Yaw, FVector::OneVector, false, TEXT("Mine/Rooms"));
		const FVector Arm = FRotator(0, Yaw, 0).Vector();
		Scenery.Lantern(Foot + Arm * 25 + FVector(0, 0, 139));
		Scenery.Light(Foot + Arm * 52 + FVector(0, 0, 164), {1, .62f, .3f}, Power, Radius);
	}

	// A loop that is heard in one part of the mine. Start sets it apart from others of the same sound.
	void Hum(const TCHAR* Name, FVector Centre, float Radius, float Falloff, float Volume,
	         float Start = 0) const
	{
		auto* Source = NewObject<UAudioComponent>(&Scenery.Room);
		Source->bAutoActivate = false;
		Source->SetSound(
		    LoadObject<USoundBase>(nullptr, *FString::Printf(TEXT("/Game/Mine/Rooms/%s.%s"), Name, Name)));
		Source->SetWorldLocation(Centre);
		Source->bOverrideAttenuation = true;
		Source->AttenuationOverrides.AttenuationShapeExtents = FVector(Radius, 0, 0);
		Source->AttenuationOverrides.FalloffDistance = Falloff;
		Source->SetVolumeMultiplier(Volume);
		Source->RegisterComponent();
		Source->Play(Start);
	}
	// Air moves through all of it. Water is loudest where the hill moved, and timber where it bears most.
	void Sounds() const
	{
		static const TCHAR *Air = TEXT("MineAir"), *Drips = TEXT("MineDrips"), *Timbers = TEXT("MineTimbers");
		Hum(Air, {-9850, -330, 900}, 700, 1100, .5f);
		Hum(Air, {-12080, -700, 600}, 1000, 1100, .4f, 9);
		Hum(Air, {-10900, -1000, 1000}, 350, 700, .7f, 17);
		Hum(Air, {-9900, -3200, 250}, 700, 900, .45f, 24);
		Hum(Timbers, {-8700, -328, 1250}, 300, 700, .35f);
		Hum(Timbers, {-11050, 500, 900}, 400, 700, .5f, 11);
		Hum(Timbers, {-12080, -900, 700}, 500, 900, .5f, 22);
		Hum(Timbers, {-10700, -1755, 420}, 300, 600, .5f, 29);
		Hum(Timbers, {-9900, -3300, 400}, 400, 800, .35f, 6);
		Hum(Drips, {-8600, -328, 1150}, 150, 700, .4f, 4);
		Hum(Drips, {-10900, -1000, 620}, 200, 700, .7f, 13);
		Hum(Drips, {-9850, -500, 200}, 350, 900, .8f);
		Hum(Drips, {-9610, -2250, 80}, 200, 600, .8f, 8);
		Hum(Drips, {-12200, -1600, 480}, 200, 700, .5f, 17);
	}

	void Drift() const
	{
		Hidden([this] { DriftShell(); });
		static const TCHAR* Meshes[] = {TEXT("DriftRock"),    TEXT("DriftFloor"), TEXT("DriftTimber"),
		                                TEXT("DriftTrack"),   TEXT("DriftIron"),  TEXT("DriftBench"),
		                                TEXT("DriftDoorway"), TEXT("DriftTally")};
		Drawn(Meshes);
		PostLamp({-8172, -195, 1419}, 1, 7000);
		PostLamp({-8658, -461, 1293}, -1);
		PostLamp({-9098, -195, 1155}, 1);
		// Three lamps are left on the twelve pegs.
		for (int32 Peg : {1, 2, 10})
			Scenery.SetPiece(TEXT("BrassLamp"), {-8161.5 + 13 * Peg, -459, 1368}, 90, FVector::OneVector,
			                 false, TEXT("Mine/Gear"));
		// A little light from the side, for the brass tags to catch.
		Scenery.Light({-8050, -385, 1428}, {1, .74f, .46f}, 420, 320)->SetCastShadows(false);
		// Daylight comes in round the doors.
		Fill({-7960, -328, 1420}, 110, 420);
	}
	void DriftShell() const
	{
		const FBox Space(FVector(-9300, -478, 960), FVector(-7900, -178, 1500));
		Walls(Space, {}, EMineSide::West);
		Slab({{-8250, -508}, {-7870, -148}}, 1210, 1240, Rock);
		Slab({{-8250, -508}, {-7870, -148}}, 1500, 1530, Rock);
		Slope({-8250, -328, 1240}, {-9150, -328, 960}, 300, Rock);
		Slope({-8250, -328, 1500}, {-9150, -328, 1220}, 300, Rock, true);
		Slab({{-9300, -508}, {-9150, -148}}, 930, 960, Rock);
		Slab({{-9300, -508}, {-9150, -148}}, 1220, 1250, Rock);
		for (double X : {-7990., -8210., -8420., -8640., -8860., -9080.})
			Frame({X, -328, 1240 - FMath::Max(0., -8250 - X) * 280 / 900}, 298, 256);
	}
	void WindingHall() const
	{
		Hidden([this] { WindingHallShell(); });
		static const TCHAR* Meshes[] = {TEXT("HallRock"),  TEXT("HallStone"), TEXT("ShaftRock"),
		                                TEXT("HallShaft"), TEXT("HallFrame"), TEXT("HallGear")};
		Drawn(Meshes);
		auto* Wheel = Scenery.SetPiece(TEXT("CageSheave"), {-9850, -328, 1360}, 0, FVector(1.4), false,
		                               TEXT("Registry"));
		Wheel->SetCastShadow(false);
		PoleLamp({-9332, -620, 960}, 180, 9000, 1300);
		PoleLamp({-10220, 144, 960}, -90, 9000, 1300);
		PoleLamp({-10272, -700, 960}, 0, 5000, 1000);
		Fill({-9800, -300, 1330}, 1300, 1000);
		Fill({-9850, -540, 760}, 900, 420);
	}
	void WindingHallShell() const
	{
		const FBox Space(FVector(-10300, -828, 960), FVector(-9300, 172, 1430));
		static const FMineGap Gaps[] = {{EMineSide::East, -478, -178, 960, 1220},
		                                {EMineSide::North, -9900, -9760, 960, 1180}};
		Walls(Space, Gaps);
		const FBox2D Plan({-10330, -858}, {-9270, 202}), Pit({-10110, -588}, {-9590, -68});
		Slab(Plan, 930, 960, Rock, Pit);
		Slab(Plan, 1430, 1460, Rock);
		// The head of the shaft. Its stair goes down to the staging at the level where the cage is jammed.
		Slab({{-10140, -618}, {-9560, -38}}, 600, 930, Rock, Pit);
		Slab({{-10280, -730}, {-9470, -30}}, 570, 600, Rock, {{-9980, -458}, {-9720, -198}});
		auto Tread = [this](double X0, double Y0, double X1, double Y1, double Top) {
			Scenery.Box({X0, Y0, 600}, {X1, Y1, Top}, Scenery.Timber);
		};
		for (int32 Step = 0; Step < 4; ++Step)
		{
			Tread(-9785 - 65 * Step, -588, -9720 - 65 * Step, -458, 630 + 30 * Step);
			Tread(-10110, -458 + 65 * Step, -9980, -393 + 65 * Step, 750 + 30 * Step);
			Tread(-9980 + 65 * Step, -198, -9915 + 65 * Step, -68, 870 + 30 * Step);
		}
		Tread(-10110, -588, -9980, -458, 720);
		Tread(-10110, -198, -9980, -68, 840);
		Tread(-9720, -228, -9590, -68, 960);
		// The bridge to the cage.
		Scenery.Box({-9720, -428, 948}, {-9590, -228, 960}, Scenery.Timber);
		// Rails on the sides that nobody needs to cross.
		for (double Y : {-596., -60.})
			Scenery.Box({-10118, Y - 5, 1040}, {Y < -100 ? -9582. : -9722., Y + 5, 1050}, Scenery.Timber);
		Scenery.Box({-10123, -596, 1040}, {-10113, -60, 1050}, Scenery.Timber);
		for (const FVector2D Post : {FVector2D(-10118, -596), FVector2D(-10118, -60), FVector2D(-9582, -596),
		                             FVector2D(-9850, -596), FVector2D(-9722, -60), FVector2D(-10118, -328)})
			Scenery.Box({Post.X - 6, Post.Y - 6, 960}, {Post.X + 6, Post.Y + 6, 1052}, Scenery.Timber);
		// The headgear, which marks the shaft from every door.
		for (double X : {-10140., -9560.})
			for (double Y : {-628., -28.})
				Scenery.Box({X - 12, Y - 12, 960}, {X + 12, Y + 12, 1400}, Scenery.Timber);
		for (double X : {-10140., -9560.})
			Scenery.Box({X - 14, -640, 1376}, {X + 14, -16, 1404}, Scenery.Timber);
		Scenery.Box({-10150, -340, 1385}, {-9550, -316, 1411}, Scenery.Iron);
		// The winding drum.
		Scenery.Piece(Scenery.Cylinder, {-9700, -740, 1040}, {110, 110, 150}, Scenery.Timber, {90, 0, 0});
		for (double X : {-9785., -9615.})
			Scenery.Box({X - 8, -765, 960}, {X + 8, -715, 1050}, Scenery.Iron);
	}
	void CountHouse() const
	{
		Hidden([this] { CountHouseShell(); });
		static const TCHAR* Meshes[] = {TEXT("CountRock"), TEXT("CountTimber"), TEXT("CountShelves"),
		                                TEXT("CountGear")};
		Drawn(Meshes);
		Lamp({-10086, 400, 1046}, 2800, 700);
		PoleLamp({-9722, 262, 963}, 180, 3600, 800);
		Fill({-9900, 450, 1200}, 500, 600);
	}
	void CountHouseShell() const
	{
		static const FMineGap Gaps[] = {{EMineSide::South, -9900, -9760, 960, 1180},
		                                {EMineSide::West, 480, 660, 960, 1180}};
		Hall(FBox(FVector(-10300, 202, 960), FVector(-9700, 702, 1240)), Gaps);
		// Planked, so that it reads as an office and not as rock.
		Scenery.Box({-10300, 202, 960}, {-9700, 702, 963}, Scenery.Timber);
		Scenery.Box({-9900, 690, 963}, {-9700, 702, 1240}, Scenery.Timber);
		for (double X : {-10200., -10060., -9920.})
			Scenery.Box({X - 9, 684, 963}, {X + 9, 702, 1240}, Scenery.Timber);
		// Desk and shelves. The way down is behind the desk.
		Scenery.Box({-10130, 380, 1036}, {-10060, 580, 1044}, Scenery.Timber);
		for (double Y : {392., 568.})
			Scenery.Box({-10126, Y - 6, 963}, {-10064, Y + 6, 1036}, Scenery.Timber);
		for (double Z : {1010., 1060., 1110.})
			Scenery.Box({-9728, 330, Z}, {-9700, 640, Z + 5}, Scenery.Timber);
	}
	void Stope() const
	{
		Hidden([this] { StopeShell(); });
		static const TCHAR* Meshes[] = {TEXT("StopeRock"), TEXT("StopeStone"), TEXT("StopeStages"),
		                                TEXT("StopeGear")};
		Drawn(Meshes);
		PoleLamp({-10560, 886, 760}, -90, 9000, 1200);
		PoleLamp({-11130, 116, 690}, 90, 8000, 1200);
		PoleLamp({-11680, 886, 482}, -90, 7000, 1000);
		// Light on the stair, which is the only way down.
		Fill({-10560, 570, 1060}, 1500, 700);
		Fill({-11200, 550, 900}, 1400, 1100);
	}
	void StopeShell() const
	{
		const FBox Space(FVector(-11800, 100, 440), FVector(-10330, 900, 1230));
		static const FMineGap Gaps[] = {{EMineSide::East, 480, 660, 960, 1180},
		                                {EMineSide::West, 380, 600, 440, 680}};
		Walls(Space, Gaps);
		auto Ground = [this](double X0, double X1, double Top) {
			Slab({{X0, 70}, {X1, 930}}, Top - MineThick, Top, Rock);
		};
		Ground(-10730, -10300, 760);
		Slope({-10730, 500, 760}, {-11050, 500, 600}, 860, Rock);
		Ground(-11450, -11050, 600);
		Slope({-11450, 500, 600}, {-11770, 500, 440}, 860, Rock);
		Ground(-11830, -11770, 440);
		Slope({-10300, 500, 1240}, {-11830, 500, 860}, 860, Rock, true);
		// The way down from the Count House. It stands in for the ladders.
		Scenery.Box({-10390, 480, 940}, {-10300, 660, 960}, Scenery.Timber);
		for (int32 Step = 0; Step < 7; ++Step)
			Scenery.Box({-10440. - 50 * Step, 480, 760}, {-10390. - 50 * Step, 660, 935. - 25 * Step},
			            Scenery.Timber);
		// Timber stages along the south wall, over the spoil.
		Scenery.Box({-11450, 130, 676}, {-10868, 330, 690}, Scenery.Timber);
		for (double X : {-10950., -11150., -11350., -11440.})
			for (double Y : {140., 320.})
				Scenery.Box({X - 9, Y - 9, 560}, {X + 9, Y + 9, 676}, Scenery.Timber);
		for (int32 Step = 0; Step < 6; ++Step)
			Scenery.Box({-11500. - 50 * Step, 130, 420}, {-11450. - 50 * Step, 330, 652. - 38 * Step},
			            Scenery.Timber);
		// Slanting stulls, wedged between floor and roof.
		for (const FVector2D Foot : {FVector2D(-10800, 760), FVector2D(-11120, 790), FVector2D(-11520, 760)})
			Scenery.Piece(Scenery.Cylinder, {Foot.X, Foot.Y, 800}, {30, 30, 620}, Scenery.Timber, {14, 0, 0});
		Heap({-11380, 830, 590}, 1.6, 40);
		Heap({-10820, 850, 690}, 1.8, 190);
	}
	void OxRoad() const
	{
		Hidden([this] { OxRoadShell(); });
		static const TCHAR* Meshes[] = {TEXT("RoadRock"),   TEXT("StallRock"), TEXT("RoadStone"),
		                                TEXT("RoadTimber"), TEXT("RoadTrack"), TEXT("RoadTubs"),
		                                TEXT("RoadGear")};
		Drawn(Meshes);
		PoleLamp({-11842, 330, 440}, 180, 6000, 1100);
		PoleLamp({-12318, -400, 440}, 0, 6000, 1100);
		PoleLamp({-11842, -1300, 440}, 180, 6000, 1100);
		// Koll's lamp was left burning for the other ox to come back to.
		PostLamp({-12560, 406, 620}, 1, 1800);
		Fill({-12480, -25, 600}, 160, 400);
		Fill({-12080, -200, 700}, 900, 900);
		Fill({-12080, -1500, 700}, 900, 900);
	}
	void OxRoadShell() const
	{
		static const FMineGap Gaps[] = {{EMineSide::East, -1880, -1630, 440, 700},
		                                {EMineSide::East, -1080, -920, 440, 740},
		                                {EMineSide::East, 380, 600, 440, 680},
		                                {EMineSide::West, -160, 110, 440, 680},
		                                {EMineSide::West, 150, 420, 440, 680}};
		Hall(FBox(FVector(-12330, -1900, 440), FVector(-11830, 620, 760)), Gaps);
		static const FMineGap Stall[] = {{EMineSide::East, -160, 110, 440, 680}};
		static const FMineGap FarStall[] = {{EMineSide::East, 150, 420, 440, 680}};
		Hall(FBox(FVector(-12630, -160, 440), FVector(-12360, 110, 680)), Stall);
		Hall(FBox(FVector(-12630, 150, 440), FVector(-12360, 420, 680)), FarStall);
		// The rails run the length of the road. The ox keeps to them.
		for (double X : {-12120., -12040.})
			Scenery.Box({X - 4, -1840, 440}, {X + 4, 560, 448}, Scenery.Iron);
		for (double Y = -1810; Y < 560; Y += 90)
			Scenery.Box({-12150, Y - 10, 440}, {-12010, Y + 10, 443}, Scenery.Timber);
		for (double Y : {-1500., -1180., -560., -240., 240.})
			Frame({-12080, Y, 440}, 498, 318, true);
		// The roof has come down round one prop. The way past is close enough to the rails for the ox to
		// reach.
		Prop({-11946, -700, 440}, 320);
		Heap({-11850, -760, 430}, 1.9, 70);
		Heap({-11850, -640, 430}, 1.7, 210);
		Scenery.Box({-11934, -830, 430}, {-11820, -580, 560}, Rock);
		Prop({-12200, -1040, 440}, 320);
		auto Tub = [this](double Y) {
			Scenery.Box({-12135, Y - 60, 462}, {-12025, Y + 60, 540}, Scenery.Iron);
			Scenery.Box({-12125, Y - 50, 540}, {-12035, Y + 50, 552}, Rock);
			for (double Wheel : {-40., 40.})
				Scenery.Box({-12128, Y + Wheel - 12, 448}, {-12032, Y + Wheel + 12, 466}, Scenery.Iron);
		};
		Tub(-1420);
		Tub(330);
		// Mangers and straw.
		for (double Y : {-25., 285.})
			Scenery.Box({-12630, Y - 80, 440}, {-12580, Y + 80, 520}, Scenery.Timber);
	}
	void OldWorkings() const
	{
		Hidden([this] { OldWorkingsShell(); });
		static const TCHAR* Meshes[] = {TEXT("OldRock"),    TEXT("OldStone"),  TEXT("AirRock"),
		                                TEXT("OldPassage"), TEXT("OldTimber"), TEXT("OldGear")};
		Drawn(Meshes);
		// Nothing outdoors reaches down here, so the daylight is a lamp at the head of the air shaft.
		Scenery.Light({-10900, -1000, 1180}, {.72f, .86f, 1}, 60000, 1200);
		Scenery.Light({-10900, -1000, 740}, {.72f, .86f, 1}, 7000, 900);
		PoleLamp({-11436, -850, 560}, 0, 3600, 900);
		PoleLamp({-11100, -1468, 560}, 90, 3000, 800);
		PoleLamp({-10364, -650, 560}, 180, 2400, 700);
		PoleLamp({-10364, -1160, 560}, 180, 2400, 700);
		// The lamp that Aud climbed down with.
		Scenery.SetPiece(TEXT("BrassLamp"), {-10938, -950, 566}, 40, FVector::OneVector, false,
		                 TEXT("Mine/Gear"));
	}
	void OldWorkingsShell() const
	{
		// Up from the Ox Road. These steps stand in for a ladder.
		Slab({{-11800, -1110}, {-11480, -890}}, 410, 440, Rock);
		Slab({{-11830, -1110}, {-11450, -890}}, 790, 820, Rock);
		for (double Y : {-1110., -920.})
			Scenery.Box({-11800, Y, 410}, {-11480, Y + 30, 820}, Rock);
		Scenery.Box({-11830, -1080, 740}, {-11800, -920, 790}, Rock);
		for (int32 Step = 0; Step < 6; ++Step)
			Scenery.Box({-11750. + 45 * Step, -1080, 440}, {-11450, -920, 460. + 20 * Step}, Scenery.Timber);
		const FBox Space(FVector(-11450, -1480, 560), FVector(-10350, -520, 780));
		static const FMineGap Gaps[] = {{EMineSide::West, -1080, -920, 560, 780},
		                                {EMineSide::East, -1380, -1200, 560, 780}};
		Walls(Space, Gaps);
		const FBox2D Plan({-11480, -1510}, {-10320, -490});
		const FBox2D Air({-10980, -1080}, {-10820, -920});
		Slab(Plan, 530, 560, Rock);
		Slab(Plan, 780, 810, Rock, Air);
		for (double X : {-11250., -10750.})
			for (double Y : {-1280., -900.})
				Scenery.Box({X, Y, 560}, {X + 200, Y + 180, 780}, Rock);
		// The air shaft.
		Slab({{-11010, -1110}, {-10790, -890}}, 810, 1400, Rock, Air);
		Slab({{-11010, -1110}, {-10790, -890}}, 1400, 1430, FVaultStonework::Finish(TEXT("Bronze")));
		// The parted rope. One end still hangs from above.
		Scenery.Box({-10903, -1003, 800}, {-10897, -997, 1400}, Scenery.Timber);
		// Out over the Fall.
		Scenery.Box({-10320, -1410, 530}, {-10280, -1170, 560}, Rock);
		Scenery.Box({-10320, -1410, 780}, {-10280, -1170, 830}, Rock);
		for (double Y : {-1410., -1200.})
			Scenery.Box({-10320, Y, 530}, {-10280, Y + 30, 830}, Rock);
		Frame({-10420, -1290, 560}, 180, 219);
	}
	void Fall() const
	{
		Hidden([this] { FallShell(); });
		static const TCHAR* Meshes[] = {TEXT("SlopeRock"), TEXT("SlopeTimber"), TEXT("FallRock"),
		                                TEXT("FallStone"), TEXT("FallChoke"),   TEXT("FallGear")};
		Drawn(Meshes);
		PostLamp({-11172, -1647, 490}, 1);
		PostLamp({-10822, -1863, 416}, -1);
		// The lamp that Aud digs by.
		Lamp({-9990, -1640, 122}, 3400, 800);
		// The lamp that shows down the shaft.
		PoleLamp({-9516, -160, 120}, 180, 11000, 1300);
		Scenery.Light({-9850, -328, 250}, {1, .62f, .3f}, 5200, 700);
		PoleLamp({-10236, -720, 120}, 0, 7000, 1100);
		PoleLamp({-9516, -1480, 120}, 180, 7500, 1100);
		Fill({-9870, -1200, 640}, 1600, 1000);
	}
	void FallShell() const
	{
		Passage({-11800, -1755, 440}, {-10280, -1755, 120}, 250, 260);
		for (double X : {-11500., -11150., -10800., -10450.})
			Frame({X, -1755, 440 + (X + 11800) * -320 / 1520}, 248, 256);
		// The foot of the shaft is lower than the heading, where the roof came down.
		Walls(FBox(FVector(-10250, -700, 120), FVector(-9500, -60, 570)), {}, EMineSide::South);
		static const FMineGap Gaps[] = {{EMineSide::West, -1880, -1630, 120, 380},
		                                {EMineSide::West, -1380, -1200, 560, 780},
		                                {EMineSide::North, -10250, -9500, 120, 570},
		                                {EMineSide::South, -9690, -9530, 120, 330}};
		Walls(FBox(FVector(-10250, -1900, 120), FVector(-9500, -700, 800)), Gaps);
		Slab({{-10280, -1930}, {-9470, -30}}, 90, 120, Rock);
		Slab({{-10280, -1930}, {-9470, -670}}, 800, 830, Rock);
		// The choke, with the drain beside it.
		Heap({-9960, -1870, 110}, 3.4, 20);
		Heap({-9850, -1840, 110}, 2.6, 130);
		Heap({-9900, -1880, 250}, 3.0, 250);
		Heap({-9980, -1890, 380}, 2.4, 80);
		Heap({-9820, -1890, 400}, 2.2, 310);
		Scenery.Piece(Scenery.Cylinder, {-9790, -1780, 260}, {26, 26, 330}, Scenery.Timber, {58, 70, 0});
		Heap({-10180, -1050, 110}, 1.5, 70);
	}
	void DeepHeading() const
	{
		Hidden([this] { DeepHeadingShell(); });
		static const TCHAR* Meshes[] = {
		    TEXT("DrainRock"), TEXT("DrainStone"), TEXT("DeepRock"), TEXT("DeepStone"),  TEXT("DeepChoke"),
		    TEXT("DeepVein"),  TEXT("DeepTimber"), TEXT("DeepGear"), TEXT("RefugeRock"), TEXT("RefugeGear")};
		Drawn(Meshes);
		Scenery.Light({-9610, -2080, 230}, {1, .62f, .3f}, 1500, 600);
		// Three lamps, which the fight puts out.
		PoleLamp({-10586, -3100, 0}, 0, 10000, 1400);
		PoleLamp({-9900, -3886, 0}, 90, 10000, 1400);
		PoleLamp({-9214, -2650, 0}, 180, 10000, 1400);
		Fill({-9900, -3200, 400}, 2000, 1300);
		// The Refuge.
		Lamp({-8850, -2980, 2}, 1800, 500);
		Scenery.SetPiece(TEXT("Bucket"), {-8880, -3240, 0}, 20, FVector::OneVector, false,
		                 TEXT("/FierceAssets/Containers"));
	}
	void DeepHeadingShell() const
	{
		Passage({-9610, -1930, 120}, {-9610, -2500, 0}, 160, 210);
		static const FMineGap Gaps[] = {{EMineSide::East, -3230, -3080, 0, 200},
		                                {EMineSide::North, -9690, -9530, 0, 210}};
		Hall(FBox(FVector(-10600, -3900, 0), FVector(-9200, -2530, 450)), Gaps);
		static const FMineGap Hole[] = {{EMineSide::West, -3230, -3080, 0, 200}};
		Hall(FBox(FVector(-9170, -3300, 0), FVector(-8820, -2950, 220)), Hole);
		// The other side of the choke, dug at from here.
		Heap({-9960, -2550, -10}, 3.2, 200);
		Heap({-9860, -2570, -10}, 2.4, 320);
		Heap({-9910, -2550, 130}, 2.8, 100);
		for (const FVector2D Post :
		     {FVector2D(-10340, -2850), FVector2D(-10340, -3560), FVector2D(-9900, -3700),
		      FVector2D(-9460, -3560), FVector2D(-9460, -2850), FVector2D(-10120, -3180)})
			Prop({Post.X, Post.Y, 0}, 450);
		// The vein that they were following.
		Scenery.Piece(Scenery.Cube, {-9900, -3896, 230}, {1300, 14, 60}, Scenery.Bronze, {12, 0, 0});
		// The Refuge.
		Scenery.Box({-9000, -3300, 0}, {-8830, -3250, 40}, Scenery.Timber);
	}
};
} // namespace

void VaultMine::DigRooms(const FVaultScenery& Scenery)
{
	const FMineRock Dig{Scenery};
	Dig.Drift();
	Dig.WindingHall();
	Dig.CountHouse();
	Dig.Stope();
	Dig.OxRoad();
	Dig.OldWorkings();
	Dig.Fall();
	Dig.DeepHeading();
	Dig.Sounds();
}
