#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHouseAdventure.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"

namespace
{
using EProgress = EVaultAdventureStatus;

// Follows the Namesake from its opening status to completion, then two adventures that only this test
// registers. Each reload plays the same character again from the disk.
class FAdventureLife final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			Register(Second);
			Is(VaultNamesake::Id, EProgress::Available);
			Is(Second.Id, EProgress::Unavailable);
			Hero->Discover(Second.Start);
			Is(Second.Id, EProgress::Unavailable);
			RoadSays(TEXT("Speak to the blacksmith by the well."));
			Tap(EKeys::Escape);
			break;
		case 1:
			PauseSays(TEXT("Speak to the blacksmith by the well. Follow the road from Hollowmere to Runa's "
			               "fire and bring the Namesake home."));
			break;
		case 2:
			TActorIterator<AVaultBryn>(World)->Use(*Hero);
			Hero->FindComponentByClass<UVaultDialogue>()->Confirm();
			Hero->CloseMenu();
			Is(VaultNamesake::Id, EProgress::Active);
			RoadSays(TEXT("Buy an iron ingot at the smith's counter."));
			GoTo(BeyondArch);
			break;
		case 3:
			SavedAt(TEXT("Leaving saves"), TEXT("Hollowmere.SunArch"));
			Reload();
			break;
		case 4:
			Is(VaultNamesake::Id, EProgress::Active);
			RoadSays(TEXT("Buy an iron ingot at the smith's counter."));
			Hero->FindComponentByClass<UVaultInventory>()->Collect({TEXT("Test.Relic"), TEXT("Namesake"), 1});
			RoadSays(TEXT("Return the Namesake at the well."));
			Tap(EKeys::Escape);
			break;
		case 5:
			PauseSays(TEXT("Return the Namesake at the well in Hollowmere. The double gate by the shrine "
			               "leads home."));
			break;
		case 6:
			// Its lead was found before it became available, so it starts at once.
			Register(Second);
			Hero->CompleteAdventure(VaultNamesake::Id);
			Is(VaultNamesake::Id, EProgress::Complete);
			Is(Second.Id, EProgress::Active);
			Hero->Discover(VaultSmithy::Lesson);
			Is(VaultNamesake::Id, EProgress::Complete);
			RoadSays(TEXT("Take the second road."));
			Tap(EKeys::Escape);
			break;
		case 7:
			PauseSays(TEXT("The second road leads on."));
			break;
		case 8:
			GoTo(Square);
			break;
		case 9:
			SavedAt(TEXT("Entering saves"), TEXT("Hollowmere.Square"));
			Reload();
			break;
		case 10:
			// This world does not know the second adventure. The game's own two are next, and then nothing
			// is left.
			Is(VaultNamesake::Id, EProgress::Complete);
			RoadSays(TEXT("Ask Bryn what comes next."));
			Hero->CompleteAdventure(VaultMineAdventure::Id);
			RoadSays(TEXT("Talk to Halvar at the provisions shop."));
			Hero->CompleteAdventure(VaultHouseAdventure::Id);
			RoadSays(TEXT("Hollowmere has no errand for you now."));
			Tap(EKeys::Escape);
			break;
		case 11:
			PauseSays(
			    TEXT("You have nothing left to do for now. Rest in Hollowmere or walk where you like."));
			break;
		case 12:
			GoTo(BeyondArch);
			break;
		case 13:
			SavedAt(TEXT("Leaving saves again"), TEXT("Hollowmere.SunArch"));
			Test.TestTrue(TEXT("The save keeps the adventure that this world does not know"),
			              Store.ReadLatest().Snapshot.Character.Adventures.FindRef(Second.Id) ==
			                  EProgress::Active);
			Register(Second);
			Register(Third);
			Is(Second.Id, EProgress::Active);
			Is(Third.Id, EProgress::Available);
			RoadSays(TEXT("Take the second road."));
			Hero->Discover(Third.Start);
			Is(Third.Id, EProgress::Active);
			RoadSays(TEXT("Take the third road."));
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 14:
			Is(Third.Id, EProgress::Available);
			Is(Second.Id, EProgress::Active);
			RoadSays(TEXT("Take the second road."));
			Hero->CompleteAdventure(Second.Id);
			RoadSays(TEXT("Take the third road."));
			return true;
		}
		return false;
	}
	void Register(const FVaultAdventure& Adventure) const
	{
		World->GetAuthGameMode<AVaultGameMode>()->Adventures.Add(Adventure);
	}
	void Is(FName Id, EProgress Expected) const
	{
		const auto* Adventure = World->GetAuthGameMode<AVaultGameMode>()->Adventures.FindByPredicate(
		    [Id](const FVaultAdventure& It) { return It.Id == Id; });
		if (Test.TestNotNull(*FString::Printf(TEXT("%s is registered"), *Id.ToString()), Adventure))
			Test.TestEqual(FString::Printf(TEXT("After stage %d the status of %s"), Stage, *Id.ToString()),
			               static_cast<int32>(Hero->CaptureRecord().StatusOf(*Adventure)),
			               static_cast<int32>(Expected));
	}
	void RoadSays(const TCHAR* Expected) const
	{
		Test.TestEqual(TEXT("The road says what to do next"), Body(), FString(Expected));
	}
	// The page closes before the next stage, not at once.
	void PauseSays(const TCHAR* Expected) const
	{
		Test.TestEqual(TEXT("The game is paused"), HUD().MenuPage().Title, FString(TEXT("Paused")));
		Test.TestEqual(TEXT("So does the pause page"), Body(), FString(Expected));
		Tap(EKeys::Escape);
	}

	const FVaultAdventure Second{
	    TEXT("Test.Second"), VaultNamesake::Id, TEXT("Test.SecondLead"),
	    [](const AVaultCharacter&) { return FString(TEXT("Take the second road.")); },
	    [](const AVaultCharacter&) { return FString(TEXT("The second road leads on.")); }};
	const FVaultAdventure Third{
	    TEXT("Test.Third"), NAME_None, TEXT("Test.ThirdLead"),
	    [](const AVaultCharacter&) { return FString(TEXT("Take the third road.")); },
	    [](const AVaultCharacter&) { return FString(TEXT("The third road leads on.")); }};
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FObjectivesTest, "HollowVault.Objectives",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FObjectivesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FAdventureLife(*this));
	return true;
}
#endif
