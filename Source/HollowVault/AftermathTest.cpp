#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultMineAdventure.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"

namespace
{
const TCHAR* const AskForMore = TEXT("Is there more I can do?");
const TCHAR* const BrynLead = TEXT(
    "My iron used to come from a mine at the top of the west road. It was shut in the same week as the "
    "barrow, and nobody has ever told me why. Now people say that they can hear knocking behind the "
    "doors. The lock was made at this forge, so I still have a key, and I'll unlock it for you. I'd like "
    "to know who had it shut, and what is making that noise.");
const TCHAR* const BrynWaits =
    TEXT("The mine is at the top of the west road, and I've unlocked the doors for you. Find out who had it "
         "shut, and what people are hearing in there.");
// Saved by games from before the mine opened. It means nothing now.
const FName OldEntrance(TEXT("WesternRoad.Entrance"));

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
			Asked<AVaultHalvar>(TEXT("You should talk to Bryn at the forge. There's an old road that leads "
			                         "west out of the village, and Bryn knows where it goes."));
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
			LeadFollowed();
			// Stories speak through facts that they check every frame, so Bryn has moved on by now.
			Says<AVaultBryn>(BrynWaits);
			Hero->Discover(OldEntrance);
			LeadFollowed();

			Hero->RestoreSnapshot(Carrying);
			break;
		case 5:
			Hero->Discover(VaultBelfry::Rite);
			ReturnRelic();
			Says<AVaultBryn>(TEXT("The Namesake is home, and the twelve people from the last ferry are on it "
			                      "with the rest. Runa stood at the well and read Ivar's name aloud. All I "
			                      "could do for her was bandage that arm. You did everything else."),
			                 AskForMore);
			Says<AVaultHalvar>(
			    TEXT("There are twelve more names on the rim now, for the people from the last ferry. I went "
			         "out and counted them, and then I counted them again to be sure that nobody was "
			         "missing. Bryn and I were so pleased that we've both put out fresh goods."),
			    AskForMore);
			Says<AVaultRuna>(TEXT(
			    "I read Ivar's name aloud at the well, where everyone could hear it, and then I came back "
			    "down here to tell him it was done. I think I'll sit by the fire with him for a while."));
			// What the dead say after the rite is still true.
			Says<AVaultMara>(TEXT("I heard you read out all twelve of them. Ivar had no mark of his own to "
			                      "sign with, so he drew a little boat instead. I remember his hand now. If "
			                      "you pull this rope and listen, you'll hear it answer from the far wall."));
			Says<AVaultEdda>(TEXT(
			    "I heard the last stroke from here. You gave the passengers their twelve, and one more for "
			    "the crossing, just as it should have been done at the time. I can let go of the rope now."));
			Says<AVaultTor>(
			    TEXT("I counted thirteen strokes. Twelve of them were for my passengers, and the last was "
			         "mine. It's taken us a long time, but we've made the crossing now."));
			// This player walked up to the mine before it opened, and before they asked about it.
			Hero->Discover(OldEntrance);
			Test.TestTrue(TEXT("The mine alone starts nothing"), Road() == EVaultAdventureStatus::Available);
			LeadWanted();
			Asked<AVaultBryn>(BrynLead);
			Test.TestTrue(TEXT("The lead follows either ending"), Road() == EVaultAdventureStatus::Active);
			LeadFollowed();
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
		Says<AVaultBryn>(TEXT("So the Namesake is home at last. Some of my own family are on that rim, and "
		                      "now I can go and read their names whenever I like. I promised Runa I'd send "
		                      "someone who was properly prepared, and I'm glad that I sent you."),
		                 AskForMore);
		Says<AVaultHalvar>(TEXT("I went out to the well and read the Namesake all the way round, and I found "
		                        "some of my own family on it. Bryn and I were so pleased to have it home "
		                        "that we've both put out fresh goods."),
		                   AskForMore);
		Says<AVaultRuna>(TEXT("Thank you for bringing it home. I went up to the well and read every name on "
		                      "the rim, but my brother Ivar isn't there. He died on the last ferry, down "
		                      "here in the barrow, and this fire is as near as I can sit to him."));
		Says<AVaultMara>(
		    TEXT("I was the clerk for the ferry, and I died here at this counter, still counting. I'm told "
		         "the Namesake has gone home, and I'm glad, because that's where it belongs. The twelve from "
		         "the last ferry still have the notches I cut for them, and I'll look after those."));
		Says<AVaultEdda>(
		    TEXT("I am Edda, and I looked after the bell until I died with my hand on this rope. The "
		         "Namesake rests at the well in the village now, and that's too far away for it to hear this "
		         "bell. I'll stay here and keep hold of the rope all the same."));
		Says<AVaultTor>(TEXT("I'm Tor, and I steered the ferry. I drowned when it went down, and these days "
		                     "even the crab leaves me alone. No bell will be tolled for our last crossing "
		                     "now, but the water is still, and I have my boat. That's enough for me."));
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
	void LeadFollowed() const
	{
		RoadSays(TEXT("Follow the west road to the old mine."));
		PauseSays(
		    TEXT("Bryn has unlocked the old mine at the top of the west road. Go inside and find out who "
		         "had it shut, and why."));
		Asked<AVaultHalvar>(
		    TEXT("So Bryn has told you about the mine. I'm afraid I don't know any more than that. It's been "
		         "shut for years, and nobody here likes to talk about the reason."));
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
