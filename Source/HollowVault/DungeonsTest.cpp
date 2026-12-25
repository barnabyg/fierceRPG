#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultNamesake.h"
#include "VaultSavedGame.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"

// Named, because its short names would clash with other files in a unity build.
namespace DungeonsWalk
{
const FName WestDoor(TEXT("Test.West.Door"));
const FName WestHall(TEXT("Test.West.Hall"));
const FName WestIn(TEXT("Test.West.Entered"));
const FName WestOut(TEXT("Test.West.Left"));
const FName EastSquare(TEXT("Hollowmere.Square"));
const FName BarrowCistern(TEXT("Barrow.Cistern"));
const FName BarrowBelfry(TEXT("Barrow.Belfry"));
const FName BarrowKeeper(TEXT("Barrow.Keeper"));

// Every world of this scenario has a second dungeon that runs west, and a way to it out of Hollowmere.
class FTwoDungeons final : public VaultSaved::FSavedGame
{
public:
	explicit FTwoDungeons(FAutomationTestBase& InTest) : FSavedGame(InTest)
	{
		AddWest(*GEngine->GetCurrentPlayWorld());
		// Before play begins, so that a resumed character finds the west in place as a player would.
		Built = FWorldDelegates::OnWorldInitializedActors.AddLambda(
		    [](const FActorsInitializedParams& Params) { AddWest(*Params.World); });
	}
	~FTwoDungeons() override
	{
		FWorldDelegates::OnWorldInitializedActors.Remove(Built);
	}

private:
	struct FMove
	{
		FVector To;
		FName Expected;
		const TCHAR* What;
	};

	static void AddWest(UWorld& World)
	{
		auto* Mode = World.GetAuthGameMode<AVaultGameMode>();
		if (!Mode)
			return;
		Mode->Dungeons.Add({{{WestDoor, {-8000, -600, 300}, 180, TEXT("the west door")},
		                     {WestHall, {-9000, -600, 300}, 180, TEXT("the west hall")}}});
		Mode->VillageWays.Add({{WestIn, {-4200, -600, 300}, 0, TEXT("the west gate")},
		                       {WestOut, {-4300, -600, 300}, 180, TEXT("the west road")},
		                       -4250,
		                       -4700});
		auto* Floor = NewObject<UStaticMeshComponent>(World.SpawnActor<AActor>());
		Floor->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
		Floor->SetCollisionProfileName(TEXT("BlockAll"));
		Floor->SetWorldLocation({-7500, -600, 290});
		Floor->SetWorldScale3D({59, 10, .2});
		Floor->RegisterComponent();
	}
	bool Step() override
	{
		const FVector AtDoor(-8000, -600, 390), AtHall(-9000, -600, 390), WestRoad(-4900, -600, 390),
		    WestGap(-4600, -600, 390), InVillage(-4000, -600, 390), AtCistern(3100, 0, 90),
		    AtBelfry(4650, -1750, 90), AtKeeper(7500, 0, 90);
		if (IsFollowing())
			return false;
		switch (Stage++)
		{
		case 0:
			SavedAt(TEXT("A new character"), TEXT("Hollowmere.Arrival"));
			Follow({{WestGap, TEXT("Hollowmere.Arrival"), TEXT("Waiting in the west gate does not save")},
			        {WestRoad, WestOut, TEXT("Leaving by the west saves on that side")},
			        {WestGap, WestOut, TEXT("Turning back in the gate does not save")},
			        // The player comes from the east, so the far side of the door is further west.
			        {AtDoor + FVector(200, 0, 0), WestOut, TEXT("The door is still ahead")}});
			break;
		case 1:
			Player->SetControlRotation(FRotator(0, 180, 0));
			SendVaultKey(Player, EKeys::W, true);
			Wait(1);
			break;
		case 2:
			SendVaultKey(Player, EKeys::W, false);
			SavedAt(TEXT("Walking west reaches the door"), WestDoor);
			Follow({{AtHall - FVector(200, 0, 0), WestHall, TEXT("Past the hall still counts")},
			        {AtDoor, WestHall, TEXT("Checkpoints only advance in the west")},
			        {AtCistern, BarrowCistern, TEXT("The west does not block the Barrow")},
			        {AtDoor, WestDoor, TEXT("The Barrow does not block the west")},
			        {AtBelfry, BarrowBelfry, TEXT("The Barrow goes on")},
			        {AtCistern, BarrowBelfry, TEXT("Checkpoints only advance in the Barrow")},
			        {AtHall, WestHall, TEXT("The west goes on")}});
			break;
		case 3:
			Fall();
			break;
		case 4:
			StandsAt({-9000, -600, 300}, 180);
			SavedAt(TEXT("Retry in the west"), WestHall);
			Follow({{AtDoor, WestHall, TEXT("A retry keeps the progress in the west")}});
			break;
		case 5:
			Reload();
			break;
		case 6:
			SavedAt(TEXT("A loaded save in the west is not in the village"), WestHall);
			StandsAt({-9000, -600, 300}, 180);
			Follow({{AtDoor, WestHall, TEXT("A load keeps the progress in the west")},
			        {AtBelfry, BarrowBelfry, TEXT("After a load the west does not block the Barrow")}});
			break;
		case 7:
			Fall();
			break;
		case 8:
			StandsAt({4650, -1750, 0}, 0);
			SavedAt(TEXT("Retry in the Barrow"), BarrowBelfry);
			Reload();
			break;
		case 9:
			SavedAt(TEXT("Load in the Barrow"), BarrowBelfry);
			Follow({{AtCistern, BarrowBelfry, TEXT("A load keeps the progress in the Barrow")},
			        {AtHall, WestHall, TEXT("After a load the Barrow does not block the west")},
			        {InVillage, WestIn, TEXT("Home from the west")},
			        {WestRoad, WestOut, TEXT("Out to the west again")},
			        {AtDoor, WestDoor, TEXT("The village makes the west count again")},
			        {InVillage, WestIn, TEXT("Home from the west again")},
			        {BeyondArch, TEXT("Hollowmere.SunArch"), TEXT("Through the village to the Barrow")},
			        {AtCistern, BarrowCistern, TEXT("The village makes the Barrow count again")},
			        {Square, EastSquare, TEXT("Home from the Barrow")},
			        {WestRoad, WestOut, TEXT("Through the village to the west")}});
			break;
		case 10:
			Fall();
			break;
		case 11:
			StandsAt({-4300, -600, 300}, 180);
			// Both leads to the last ferry are in hand, but the Namesake is already back at the well.
			Hero->Discover(VaultBelfry::Tally);
			Hero->Discover(VaultBelfry::Lesson);
			Hero->FindComponentByClass<UVaultInventory>()->Collect(
			    {TEXT("Ferry.Roll"), TEXT("PassengerRoll"), 1});
			Test.TestTrue(TEXT("Both leads are known"), VaultBelfry::HasBothLeads(*Hero));
			Hero->CompleteAdventure(VaultNamesake::Id);
			Follow({{AtBelfry, BarrowBelfry, TEXT("No checkpoint for a toll that cannot come")},
			        {AtKeeper, BarrowKeeper, TEXT("The keeper approach still saves")},
			        {AtBelfry, BarrowKeeper, TEXT("Nor on the way back from the keeper")}});
			break;
		default:
			return true;
		}
		return false;
	}
	// Visit each place in turn and check the last save, before the next stage.
	void Follow(TArray<FMove> Route)
	{
		Moves = MoveTemp(Route);
		Moved = 0;
		GoTo(Moves[0].To);
	}
	bool IsFollowing()
	{
		if (!Moves.IsValidIndex(Moved))
			return false;
		SavedAt(Moves[Moved].What, Moves[Moved].Expected);
		if (++Moved < Moves.Num())
			GoTo(Moves[Moved].To);
		return Moved < Moves.Num();
	}
	void Fall()
	{
		Hero->Hurt(1000);
		Tap(EKeys::Enter);
		Wait(.1);
	}

	TArray<FMove> Moves;
	int32 Moved = 0;
	FDelegateHandle Built;
};
} // namespace DungeonsWalk

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDungeonsTest, "HollowVault.Dungeons",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FDungeonsTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(DungeonsWalk::FTwoDungeons(*this));
	return true;
}
#endif
