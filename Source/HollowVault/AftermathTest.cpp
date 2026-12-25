#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultMineAdventure.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"

namespace
{
const TCHAR* const AskForMore = TEXT("Is there more I can do?");
const TCHAR* const BrynLead =
    TEXT("My iron once came from a mine up the west road. It was shut the same week as the barrow. Nobody "
         "has said why. With the Namesake home, we've opened the road.");
const TCHAR* const BrynShut =
    TEXT("Still shut fast, then? There's nothing more to do up there for now. My forge is "
         "yours while you wait.");

// Speaks to everyone after each ending of the first adventure, and follows Bryn's lead west.
class FAftermath final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			for (const FName Learned : {VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete,
			                            VaultBelfry::Tally, VaultBelfry::Lesson})
				Hero->Discover(Learned);
			Hero->FindComponentByClass<UVaultInventory>()->Collect({TEXT("Test.Relic"), TEXT("Namesake"), 1});
			GoTo(BeyondArch);
			break;
		case 1:
			GoTo(Square);
			break;
		case 2:
			Carrying = Hero->LastSnapshot();
			Test.TestEqual(TEXT("Saved with the relic"), Carrying.ReturnPointId,
			               FName(TEXT("Hollowmere.Square")));
			ReturnRelic();
			OrdinaryLines();
			LeadWanted();
			EmptyPack();
			Asked<AVaultHalvar>(
			    TEXT("Talk to Bryn at the forge. There's an old road west of the village, and Bryn knows "
			         "where it goes."));
			Test.TestTrue(TEXT("Halvar does not start the adventure"),
			              Road() == EVaultAdventureStatus::Available);
			Asked<AVaultBryn>(BrynLead);
			Test.TestTrue(TEXT("Bryn's lead does"), Road() == EVaultAdventureStatus::Active);
			LeadFollowed();
			GoTo(BeyondArch);
			break;
		case 3:
			SavedAt(TEXT("The lead is saved"), TEXT("Hollowmere.SunArch"));
			Reload();
			break;
		case 4:
			OrdinaryLines();
			LeadFollowed();
			Asked<AVaultBryn>(BrynLead);
			Hero->Discover(VaultMineAdventure::Entrance);
			Test.TestTrue(TEXT("The shut mine leaves the adventure active"),
			              Road() == EVaultAdventureStatus::Active);
			MineSeen();
			Asked<AVaultBryn>(BrynShut);

			Hero->RestoreSnapshot(Carrying);
			Hero->Discover(VaultBelfry::Rite);
			ReturnRelic();
			Says<AVaultBryn>(
			    TEXT("The Namesake is home, with the twelve from the last ferry on it. Runa read Ivar's name "
			         "aloud at the well. I could only bind that arm. You did the rest."),
			    AskForMore);
			Says<AVaultHalvar>(TEXT("Twelve more names on the rim. I went out and counted them, and then I "
			                        "counted them again. None short. Bryn and I put out fresh goods the day "
			                        "it came home."),
			                   AskForMore);
			Says<AVaultRuna>(
			    TEXT("I read Ivar's name aloud at the well. Then I came back down to tell him it "
			         "was done. I'll sit by the fire with him a while."));
			// What the dead say after the rite is still true.
			Says<AVaultMara>(TEXT("I heard you count them. Ivar had no mark of his own, so he drew a little "
			                      "boat. I remember his hand now. Pull this rope and listen. It answers from "
			                      "the far wall."));
			Says<AVaultEdda>(TEXT("I heard the last stroke from here. Twelve for the passengers and one for "
			                      "the crossing. I can leave the rope now."));
			Says<AVaultTor>(TEXT("Thirteen strokes. Twelve for my passengers. The last was mine. We've made "
			                     "the crossing now."));
			// This player walks up to the mine before they ask about it.
			Hero->Discover(VaultMineAdventure::Entrance);
			Test.TestTrue(TEXT("The mine alone starts nothing"), Road() == EVaultAdventureStatus::Available);
			LeadWanted();
			Asked<AVaultBryn>(BrynLead);
			Test.TestTrue(TEXT("The lead follows either ending"), Road() == EVaultAdventureStatus::Active);
			MineSeen();
			Asked<AVaultBryn>(BrynShut);
			return true;
		}
		return false;
	}
	EVaultAdventureStatus Road() const
	{
		return Hero->CaptureRecord().StatusOf(VaultMineAdventure::Adventure());
	}
	void ReturnRelic() const
	{
		auto& Well = **TActorIterator<AVaultWell>(World);
		Well.Use(*Hero);
		if (!Hero->HasCompleted(TEXT("Namesake")))
		{
			Well.Select(1);
			Well.Confirm();
		}
		Test.TestEqual(TEXT("The Namesake is returned"), HUD().MenuPage().Title,
		               FString(TEXT("Adventure complete")));
		Hero->CloseMenu();
	}
	void OrdinaryLines() const
	{
		Says<AVaultBryn>(
		    TEXT("So the Namesake is home. My own dead are on that rim, and now I can read their "
		         "names. I promised Runa I'd send someone prepared. I sent the right one."),
		    AskForMore);
		Says<AVaultHalvar>(TEXT("I went out to the well and read the Namesake all the way round. My own "
		                        "people are on it. Bryn and I put out fresh goods the day it came home."),
		                   AskForMore);
		Says<AVaultRuna>(
		    TEXT("Thank you. I went up and read every name on the rim. My brother Ivar isn't there. He died "
		         "on the last ferry, and this fire is as near as I can sit to him."));
		Says<AVaultMara>(
		    TEXT("I was the ferry clerk. I died at this counter, still counting. The Namesake is "
		         "home, and that's right. The twelve from the last ferry have my notches. I'll "
		         "keep those."));
		Says<AVaultEdda>(TEXT("I am Edda, the bell tender. I died with my hand on the rope. The Namesake "
		                      "rests at the well, too far away to hear this bell. I'll keep the rope."));
		Says<AVaultTor>(
		    TEXT("I was the ferryman. I drowned with my boat, and even the crab leaves me be. No bell will "
		         "answer our last crossing. But the water's still, and I have my boat."));
	}
	void EmptyPack() const
	{
		const auto Page = Hero->FindComponentByClass<UVaultInventory>()->Page();
		Test.TestEqual(TEXT("The pack is empty"), Page.Body, FString(TEXT("Your pack is empty.")));
		Test.TestEqual(TEXT("It sends nobody to the smith"), Page.Pack->Advice, FString());
	}
	void LeadWanted() const
	{
		RoadSays(TEXT("Ask Bryn what comes next."));
		PauseSays(TEXT("Ask Bryn at the forge what comes next. The Namesake is home, and the road west of "
		               "Hollowmere is open again."));
	}
	void MineSeen() const
	{
		RoadSays(TEXT("The mine is shut. Rest in Hollowmere."));
		PauseSays(TEXT("The old mine is shut, and there is nothing more to do there for now. Rest in "
		               "Hollowmere or walk where you like."));
	}
	void LeadFollowed() const
	{
		RoadSays(TEXT("Follow the west road to the old mine."));
		PauseSays(TEXT("Follow the road west out of Hollowmere to the old mine and look at its door."));
		Asked<AVaultHalvar>(TEXT("Bryn's told you about the mine, then. I know no more than that. It's been "
		                         "shut for years, and nobody here talks about why."));
	}
	template <typename T> void Says(const TCHAR* Words, const TCHAR* Reply = nullptr) const
	{
		TActorIterator<T>(World)->Use(*Hero);
		const auto Page = HUD().MenuPage();
		Test.TestEqual(Page.Title + TEXT(" speaks of the ending"), Page.Body, FString(Words));
		Test.TestTrue(Page.Title + TEXT(" offers nothing out of date"),
		              Page.Rows ==
		                  (Reply ? TArray<FString>{Reply, TEXT("Leave")} : TArray{FString(TEXT("Leave"))}));
		Hero->CloseMenu();
	}
	template <typename T> void Asked(const TCHAR* Answer) const
	{
		TActorIterator<T>(World)->Use(*Hero);
		Hero->FindComponentByClass<UVaultDialogue>()->Confirm();
		Test.TestEqual(TEXT("The answer"), Body(), FString(Answer));
		Hero->CloseMenu();
	}
	void RoadSays(const TCHAR* Expected) const
	{
		const auto* Adventure = Hero->CurrentAdventure();
		if (Test.TestNotNull(TEXT("An adventure is left"), Adventure))
			Test.TestEqual(TEXT("The road objective"), Adventure->Road(*Hero), FString(Expected));
	}
	void PauseSays(const TCHAR* Expected) const
	{
		const auto* Adventure = Hero->CurrentAdventure();
		if (Test.TestNotNull(TEXT("An adventure is left"), Adventure))
			Test.TestEqual(TEXT("The pause objective"), Adventure->Pause(*Hero), FString(Expected));
	}
	FVaultSnapshot Carrying;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAftermathTest, "HollowVault.Aftermath",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAftermathTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FAftermath(*this));
	return true;
}
#endif
