#if WITH_DEV_AUTOMATION_TESTS
#include "VaultMineAdventure.h"
#include "VaultPickup.h"
#include "VaultPlace.h"
#include "VaultSavedGame.h"
#include "VaultWalkSteps.h"
#include "VaultWestRoad.h"
#include "Components/AudioComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Sound/SoundBase.h"
#include "UnrealClient.h"

namespace
{
// Walks the road with the keys that a player has. The flank passes lean into one side and jump all the way.
class FWestRoadWalk final : public VaultSaved::FSavedGame
{
public:
	FWestRoadWalk(FAutomationTestBase& InTest, bool bInUphill, double InFlank)
	    : FSavedGame(InTest), bUphill(bInUphill), Flank(InFlank)
	{
	}

private:
	struct FSpot
	{
		double Along = 0;
		double Across = 0;
		FVector Centre = FVector::ZeroVector;
		double HalfWidth = 0;
	};
	static FSpot Nearest(const FVector& Point)
	{
		const auto Route = VaultWestRoad::Route();
		FSpot Best;
		double Distance = UE_BIG_NUMBER, Walked = 0;
		for (int32 I = 1; I < Route.Num(); ++I)
		{
			const FVector A = Route[I - 1].Centre, B = Route[I].Centre;
			const FVector2D Leg(B - A), From(Point - A);
			const double Length = Leg.Size();
			const double T = FMath::Clamp((From | Leg) / FMath::Square(Length), 0., 1.);
			const FVector Centre = FMath::Lerp(A, B, T);
			if (const double Here = FVector::Dist2D(Point, Centre); Here < Distance)
			{
				Distance = Here;
				Best = {Walked + T * Length, (Leg.X * From.Y - Leg.Y * From.X) / -Length, Centre,
				        FMath::Lerp(Route[I - 1].HalfWidth, Route[I].HalfWidth, T)};
			}
			Walked += Length;
		}
		return Best;
	}
	static FVector Ahead(double Along)
	{
		const auto Route = VaultWestRoad::Route();
		for (int32 I = 1; I < Route.Num(); ++I)
		{
			const FVector Leg = Route[I].Centre - Route[I - 1].Centre;
			const double Length = Leg.Size2D();
			if (Along <= Length || I == Route.Num() - 1)
				return Route[I - 1].Centre + Leg * (Along / Length);
			Along -= Length;
		}
		return {};
	}
	bool Step() override
	{
		const FVector Feet = Hero->GetActorLocation() - FVector(0, 0, 90);
		const auto Spot = Nearest(Feet);
		const double Now = World->GetTimeSeconds();
		if (!Stage++)
		{
			Checked = Now;
			SendVaultKey(Player, EKeys::W, true);
		}
		const double Length = Nearest(VaultWestRoad::Route().Last().Centre).Along;
		const double Progress = bUphill ? Spot.Along : Length - Spot.Along;
		const double Goal = FMath::Clamp(Spot.Along + (bUphill ? 130 : -130), -200., Length);
		FVector Way = Ahead(Goal) - Feet;
		if (Flank)
		{
			// About 35 degrees off the line of the road, into its north or south side.
			const FVector Along = (Ahead(Goal) - Spot.Centre).GetSafeNormal2D();
			Way = Along + FVector(-Along.Y, Along.X, 0) * (bUphill ? -.7 : .7) * Flank;
		}
		Player->SetControlRotation({0, Way.Rotation().Yaw, 0});
		if (Flank && Now > NextJump)
		{
			Tap(EKeys::SpaceBar);
			NextJump = Now + .9;
		}
		bool bGood = Test.TestTrue(
		    FString::Printf(TEXT("Feet %s stay on the road, at %.0f"), *Feet.ToCompactString(), Spot.Along),
		    Feet.Z > Spot.Centre.Z - 25 && FMath::Abs(Spot.Across) < Spot.HalfWidth);
		if (Now > Checked + 1.5)
		{
			bGood &=
			    Test.TestTrue(FString::Printf(TEXT("Nothing traps the hero at %s"), *Feet.ToCompactString()),
			                  Progress > Reached + 60);
			Reached = Progress;
			Checked = Now;
		}
		if (bGood && Progress < Length - (bUphill ? 150 : 20))
			return false;
		SendVaultKey(Player, EKeys::W, false);
		return true;
	}

	const bool bUphill;
	const double Flank;
	double Checked = 0, Reached = 0, NextJump = 0;
};

// Leans on the shut gate and the walls beside it, jumping all the while.
class FWestRoadSiege final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		static constexpr double Places[] = {-1740, -1250, -800, -330, -205, -120,
		                                    -58,   20,    90,   300,  800,  1740};
		if (Beat == 0)
		{
			GoTo({-4300, Places[Stage], 392});
			Player->SetControlRotation({0, 180, 0});
			SendVaultKey(Player, EKeys::W, true);
		}
		else
			Tap(EKeys::SpaceBar);
		Wait(.5);
		Test.TestTrue(FString::Printf(TEXT("Nobody gets past the closed way west, %s"),
		                              *Hero->GetActorLocation().ToCompactString()),
		              Hero->GetActorLocation().X > -4396 && Hero->GetActorLocation().Z > 380);
		if (++Beat < 6)
			return false;
		Beat = 0;
		SendVaultKey(Player, EKeys::W, false);
		Test.TestEqual(TEXT("Trying to leave does not save"), LastPlace(), FName(TEXT("Hollowmere.Arrival")));
		if (++Stage < UE_ARRAY_COUNT(Places))
			return false;
		GoTo({-4000, 0, 392});
		return true;
	}
	int32 Beat = 0;
};

// Returns the Namesake at the well and follows the gate through the ending page, a load and a retry.
class FWestRoadGate final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		const auto IsOpen = [this](const TCHAR* When, bool bExpected) {
			Test.TestEqual(When, TActorIterator<AVaultWestGate>(World)->IsOpen(), bExpected);
			FHitResult Hit;
			Test.TestEqual(FString(When) + TEXT(", for anyone walking up to it"),
			               World->SweepSingleByChannel(Hit, {-4300, -58, 420}, {-4460, -70, 460},
			                                           FQuat::Identity, ECC_Pawn,
			                                           FCollisionShape::MakeCapsule(35, 85),
			                                           FCollisionQueryParams(NAME_None, false, Hero)),
			               !bExpected);
		};
		switch (Stage++)
		{
		case 0:
			IsOpen(TEXT("Shut for a new character"), false);
			Before = Hero->LastSnapshot();
			Get<AVaultPickup>(TEXT("Barrow.Treasury.Namesake")).Use(*Hero);
			GoTo({-2650, 0, 390});
			break;
		case 1:
			IsOpen(TEXT("Shut while the hero carries the Namesake"), false);
			LookAt({-2650, 180, 369});
			Wait(.1);
			break;
		case 2:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 3:
			// Nobody has told this hero about the last ferry, so the well asks nothing first.
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			IsOpen(TEXT("Open behind the ending page"), true);
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 4:
			Test.TestFalse(TEXT("Control returns"), Hero->HasMenu());
			IsOpen(TEXT("Open after the ending, without a load"), true);
			SavedAt(TEXT("The ending saves"), TEXT("Hollowmere.Well"));
			After = Hero->LastSnapshot();
			Hero->RestoreSnapshot(Before);
			Wait(.1);
			break;
		case 5:
			IsOpen(TEXT("Shut again after a return to a save from before the ending"), false);
			Hero->RestoreSnapshot(After);
			Wait(.1);
			break;
		case 6:
			IsOpen(TEXT("Open after a return to the ending"), true);
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 7:
			IsOpen(TEXT("Open after a retry"), true);
			Reload();
			break;
		case 8:
			IsOpen(TEXT("Open after a load"), true);
			SavedAt(TEXT("The load keeps the return point"), TEXT("Hollowmere.Well"));
			return true;
		}
		return false;
	}
	FVaultSnapshot Before, After;
};

// What the world makes of someone who stands on the road or at the mine.
class FWestRoadPlace final : public VaultSaved::FSavedGame
{
public:
	FWestRoadPlace(FAutomationTestBase& InTest, FName InSaved, bool bInSeen)
	    : FSavedGame(InTest), Saved(InSaved), bSeen(bInSeen)
	{
	}

private:
	bool Step() override
	{
		SavedAt(TEXT("The last way taken"), Saved);
		Test.TestEqual(TEXT("The hero has seen that the mine is shut"),
		               Hero->HasDiscovered(VaultMineAdventure::Entrance), bSeen);
		Test.TestEqual(TEXT("The objective shows out here"), Body(),
		               FString(bSeen ? TEXT("The mine is shut. Rest in Hollowmere.")
		                             : TEXT("Ask Bryn what comes next.")));
		Test.TestFalse(TEXT("The road is outdoors"), VaultPlace::IsUnderground(Hero->GetActorLocation()));
		for (TObjectIterator<UExponentialHeightFogComponent> Fog; Fog; ++Fog)
			if (Fog->GetWorld() == World)
				Test.TestEqual(TEXT("The sky lights the haze"),
				               Fog->SkyAtmosphereAmbientContributionColorScale, FLinearColor::White);
		for (TObjectIterator<USkyAtmosphereComponent> Sky; Sky; ++Sky)
			if (Sky->GetWorld() == World)
				Test.TestEqual(TEXT("The distance has its daylight haze"), Sky->AerialPerspectiveStartDepth,
				               .025f, .0001f);
		// Tests run without a sound device, so this checks only that the wind reaches here.
		bool bWind = false;
		for (TObjectIterator<UAudioComponent> Wind; Wind; ++Wind)
			bWind |= Wind->GetWorld() == World && GetNameSafe(Wind->Sound) == TEXT("Breeze") &&
			         FVector::Dist(Wind->GetComponentLocation(), Hero->GetActorLocation()) <
			             Wind->AttenuationOverrides.AttenuationShapeExtents.X +
			                 Wind->AttenuationOverrides.FalloffDistance;
		Test.TestTrue(TEXT("The wind is in earshot"), bWind);
		return true;
	}
	const FName Saved;
	const bool bSeen;
};

// Loads and retries on the road, then goes back to the mine for the walk home.
class FWestRoadReturn final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		const FName Road(TEXT("Hollowmere.WestRoad"));
		const FVector Rest(-5600, -549, 874);
		switch (Stage++)
		{
		case 0:
			Reload();
			break;
		case 1:
			// Let the capsule settle.
			Wait(.5);
			break;
		case 2:
			StandsAt(Rest, 180);
			SavedAt(TEXT("A load on the road"), Road);
			Test.TestTrue(TEXT("The way home is open"), TActorIterator<AVaultWestGate>(World)->IsOpen());
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.5);
			break;
		case 3:
			StandsAt(Rest, 180);
			SavedAt(TEXT("A retry on the road"), Road);
			GoTo({-7560, -340, 1590});
			break;
		default:
			SavedAt(TEXT("Going on up does not save again"), Road);
			return true;
		}
		return false;
	}
};

// Plays someone new after the ending, as the title screen does.
class FWestRoadNewcomer final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			World->GetAuthGameMode<AVaultGameMode>()->Autosave.Start(
			    *Hero, FVaultCharacterRecord::StandardFighter());
			Reload();
			break;
		case 1:
			Wait(.1);
			break;
		default:
			StandsAt({-4000, 0, 300}, 0);
			Test.TestFalse(TEXT("Shut for the next character"),
			               TActorIterator<AVaultWestGate>(World)->IsOpen());
			return true;
		}
		return false;
	}
};

// Stills for the review, from the places where a player stops to look.
class FWestRoadViews final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		struct FView
		{
			const TCHAR* Name;
			FVector Feet;
			FVector Aim;
		};
		static const FView Views[] = {
		    {TEXT("WestStart"), {-4000, 0, 302}, {-4400, 0, 440}},
		    {TEXT("WestGate"), {-4230, -40, 302}, {-4430, -60, 420}},
		    {TEXT("WestWell"), {-2760, 40, 302}, {-4400, -58, 420}},
		    {TEXT("WestPitch"), {-4560, -122, 412}, {-5100, -463, 830}},
		    {TEXT("WestHalfway"), {-5500, -548, 876}, {-6100, -520, 1060}},
		    {TEXT("WestRest"), {-5740, -500, 880}, {-4400, -160, 520}},
		    {TEXT("WestUpper"), {-6700, -481, 1112}, {-7600, -340, 1640}},
		    {TEXT("WestMine"), {-7380, -385, 1384}, {-7690, -328, 1640}},
		    {TEXT("WestTablet"), {-7520, -210, 1468}, {-7650, -142, 1640}},
		    {TEXT("WestDown"), {-7580, -330, 1500}, {-6500, -497, 1200}},
		    {TEXT("WestHome"), {-5000, -430, 640}, {-3000, 100, 420}},
		    {TEXT("WestVillage"), {-4520, -97, 385}, {-2600, 100, 420}},
		};
		static const FView Shut[] = {Views[0], Views[1], Views[2]};
		if (!FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
			return true;
		const bool bOpen = TActorIterator<AVaultWestGate>(World)->IsOpen();
		const auto List = bOpen ? TConstArrayView<FView>(Views) : TConstArrayView<FView>(Shut);
		const int32 Index = Stage / 2;
		if (Index == List.Num())
		{
			GoTo(Square);
			return true;
		}
		if (Stage++ % 2)
		{
			FScreenshotRequest::RequestScreenshot(
			    FString(List[Index].Name) + (bOpen ? TEXT("Open.png") : TEXT("Shut.png")), false, false);
			Wait(.3);
		}
		else
		{
			GoTo(List[Index].Feet + FVector(0, 0, 92));
			const FVector Eye = List[Index].Feet + FVector(0, 0, 154);
			Player->SetControlRotation((List[Index].Aim - Eye).Rotation());
			// Let the exposure settle and the save notice go.
			Wait(7);
		}
		return false;
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FWestRoadTest, "HollowVault.WestRoad",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FWestRoadTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	// The Barrow, as it was before the west had a place of its own, and a mine that nobody has dug yet.
	struct FPoint
	{
		FVector At;
		bool bUnderground;
	};
	static const FPoint Points[] = {{{-160, 0, 90}, false},       {{-140, 0, 90}, true},
	                                {{3500, -2400, 90}, true},    {{-2800, -1850, 390}, false},
	                                {{-7600, -330, 1590}, false}, {{-7900, -330, 1590}, true}};
	for (const FPoint& Point : Points)
		TestEqual(TEXT("Underground at ") + Point.At.ToCompactString(), VaultPlace::IsUnderground(Point.At),
		          Point.bUnderground);
	static const FStep Arrive[] = {
	    {S::View}, {S::Wait, 6}, {S::Capture, 0, TEXT("WestFirstView.png")}, {S::EyeHeight, 455}};
	static const FStep Shut[] = {{S::View},
	                             {S::Y, -58},
	                             {S::Turn, 180},
	                             {S::ForwardToX, -4190},
	                             {S::Blocked, -4355},
	                             {S::AimAt, 0, TEXT(""), {-4380, -58, 383}},
	                             {S::Prompt, 0, TEXT("[E] Read notice")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("until the Namesake comes home")},
	                             {S::Dismiss},
	                             {S::View},
	                             {S::X, -4000}};
	static const FStep Closed[] = {{S::Turn, 180},
	                               {S::Blocked, -7610},
	                               {S::View},
	                               {S::Y, -160},
	                               {S::Turn, 180},
	                               {S::Blocked, -7610},
	                               {S::AimAt, 0, TEXT(""), {-7645, -142, 1640}},
	                               {S::Prompt, 0, TEXT("[E] Read stone tablet")},
	                               {S::Use},
	                               {S::ReadText, 0, TEXT("same week as the barrow")},
	                               {S::Dismiss},
	                               {S::View},
	                               {S::Y, -340}};
	static const FStep Gateway[] = {{S::View}, {S::Y, 0},   {S::Turn, 180}, {S::ForwardToX, -4000},
	                                {S::View}, {S::Y, -58}, {S::Turn, 180}, {S::ForwardToX, -4400}};
	static const FStep Well[] = {{S::View}, {S::X, -4100}, {S::Y, 0}, {S::X, -2650}, {S::EyeHeight, 455}};
	QueueSteps(*this, Arrive);
	QueueSteps(*this, Shut);
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadViews(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadSiege(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadGate(*this));
	// From the well to the mine and back on foot, in one world.
	QueueSteps(*this, Gateway);
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadPlace(*this, TEXT("Hollowmere.Well"), false));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, true, 0));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadPlace(*this, TEXT("Hollowmere.WestRoad"), true));
	QueueSteps(*this, Closed);
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, false, 0));
	QueueSteps(*this, Well);
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadPlace(*this, TEXT("Hollowmere.WestGate"), true));
	QueueSteps(*this, Gateway);
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, true, -1));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadReturn(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, false, -1));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, true, 1));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadWalk(*this, false, 1));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadViews(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FWestRoadNewcomer(*this));
	return true;
}
#endif
