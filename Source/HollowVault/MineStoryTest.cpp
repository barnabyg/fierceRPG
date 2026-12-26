#if WITH_DEV_AUTOMATION_TESTS
#include "VaultMineWalk.h"
#include "VaultMineWords.h"

// The question below ground, and every row of the table of cases in docs/sealers-mine.md. These scenarios
// jump between places. HollowVault.MineRoutes walks them.
namespace MineStory
{
enum class ESecond
{
	Never,
	Before,
	After
};
struct FCase
{
	bool bRead;
	ESecond Second;
	const TCHAR* Runa;
};

class FStory : public MineWalk::FWalker
{
protected:
	using FWalker::FWalker;

	void At(FVector Place)
	{
		Do([this, Place] { GoTo(Place); });
		Pause(.3);
	}
	void Objective(FString Road)
	{
		Do([this, Road] {
			Test.TestEqual(TEXT("Objective"), HUD().ArrivalObjective(), Road);
			// It has to be on the screen, however deep the player is.
			Test.TestEqual(TEXT("Objective shown at ") + Where(), Body(), Road);
		});
	}
	// The offers of the open page, without Leave.
	void Offers(TArray<FString> Rows)
	{
		Do([this, Rows] {
			auto Shown = HUD().MenuPage().Rows;
			Shown.Remove(TEXT("Leave"));
			Test.TestEqual(TEXT("Offers of ") + HUD().MenuPage().Title, FString::Join(Shown, TEXT(" | ")),
			               FString::Join(Rows, TEXT(" | ")));
		});
	}
	void GetOrder()
	{
		At({-10215, 600, 1052});
		TakeOrder();
	}
	void GetSecond()
	{
		Slay(VaultMine::NorthDelver);
		Slay(VaultMine::SouthDelver);
		At({-10990, -1000, 652});
		Use({-10900, -1000, 580}, TEXT("Search the satchel"));
		Reads(TEXT("Open the doors"));
		Dismiss();
	}
	void NearHakon()
	{
		At({-9900, -3215, 92});
	}
	void NearAud()
	{
		At({-9830, -1560, 212});
	}
	void SeeRuna()
	{
		At({710, -220, 92});
		Use({795, -345, 94}, TEXT("Talk to Runa"));
	}
	void SeeHalvar()
	{
		At({-2700, -1155, 392});
		Use({-2700, -1340, 437}, TEXT("Talk to Halvar"));
	}
	void SeeBryn()
	{
		At({-1950, 220, 392});
		AskBryn();
	}
	void ReadIt()
	{
		NearHakon();
		AskHakon();
		Choose(TEXT("I have the order here."));
		Choose(TEXT("Give Hakon the order"));
		Reads(TEXT("the knocking stops"));
		Dismiss();
	}
	void BurnIt()
	{
		NearAud();
		AskAud();
		Choose(TEXT("What would you do with it?"));
		Choose(TEXT("Give Aud the order"));
		Reads(TEXT("until"));
		Dismiss();
	}
	void Holds(FName Item, int32 Count)
	{
		Do([this, Item, Count] { Test.TestEqual(TEXT("Carried ") + Item.ToString(), Carried(Item), Count); });
	}
	void Retry(FName Expected)
	{
		Do([this] { Hero->Hurt(1000); });
		Pause(.2);
		Do([this] {
			Test.TestTrue(TEXT("Retry is offered"),
			              HUD().InteractionPrompt().StartsWith(TEXT("[Enter] Retry from")));
			Tap(EKeys::Enter);
		});
		Pause(.3);
		Do([this, Expected] { SavedAt(TEXT("Retry"), Expected); });
	}
	void Knocks(bool bExpected)
	{
		Do([this, bExpected] {
			Test.TestEqual(TEXT("Knocking at ") + Where(), Story().IsKnocking(), bExpected);
		});
	}
};

// Neither offer comes before Hakon falls, and each asks once with "Not yet" first.
class FQuestion final : public FStory
{
	using FStory::FStory;
	void Prepare() override
	{
		using namespace VaultMine;
		Ready();
		Objective(TEXT("Follow the west road to the old mine."));
		At(Inside + FVector(0, 0, 92));
		Objective(TEXT("Find out who had the mine shut."));
		Knocks(false);
		At({-9400, -328, 1052});
		Knocks(true);
		GetOrder();
		Objective(TEXT("Find out who is knocking, deep in the mine."));
		Holds(Order, 1);
		Do([this] {
			// It stays with the character and opens again.
			const auto Pack = Hero->FindComponentByClass<UVaultInventory>();
			const auto Owned = Hero->CaptureRecord().Pack.Owned;
			const int32 Row = Owned.IndexOfByPredicate([](const auto& Stack) { return Stack.Item == Order; });
			Test.TestFalse(TEXT("The order cannot be sold"), Pack->SellUnit(Row));
			Test.TestEqual(TEXT("It can be read again"), UVaultInventory::FindItem(Order)->Pages.Num(), 1);
		});
		SeeBryn();
		Reads(TEXT("Finish what you have to do down there first"));
		Offers({});
		Dismiss();
		SeeRuna();
		Reads(TEXT("That paper came from the mine"));
		Offers({});
		Dismiss();
		NearAud();
		AskAud();
		Reads(TEXT("before you decide what to do with that paper"));
		Offers({TEXT("Who are you?"), TEXT("Will you take the order?")});
		Choose(TEXT("Will you take the order?"));
		Reads(TEXT("you should hear what happened from him first"));
		Offers({TEXT("Ask something else")});
		Dismiss();
		Do([this] { Test.TestFalse(TEXT("Hakon does not talk yet"), Story().Hakon->Offer().bAvailable); });

		NearHakon();
		Slay(VaultMine::Hakon);
		// Aud still takes nothing, because nobody has heard him.
		Objective(TEXT("Talk to Hakon, the foreman."));
		NearAud();
		AskAud();
		Reads(TEXT("before you decide what to do with that paper"));
		Offers({TEXT("Who are you?"), TEXT("Will you take the order?")});
		Dismiss();
		Objective(TEXT("Talk to Hakon, the foreman."));
		NearHakon();
		AskHakon();
		Reads(TEXT("We were alive"));
		Offers({TEXT("I have the order here."), TEXT("Who are you?")});
		Choose(TEXT("Who are you?"));
		Reads(TEXT("we lived for six days"));
		Choose(TEXT("Ask something else"));
		Choose(TEXT("I have the order here."));
		Reads(TEXT("You are holding the order that Aud signed"));
		Offers({TEXT("Not yet"), TEXT("Give Hakon the order")});
		Choose(TEXT("Not yet"));
		Reads(TEXT("we can wait a little longer"));
		Dismiss();
		Objective(TEXT("Give the order to Hakon or to Aud."));
		Holds(Order, 1);
		NearAud();
		AskAud();
		Choose(TEXT("What would you do with it?"));
		Reads(TEXT("a wrong done to the miners"));
		Offers({TEXT("Not yet"), TEXT("Give Aud the order")});
		Choose(TEXT("Not yet"));
		Dismiss();
		Holds(Order, 1);
		Knocks(true);
		// The answer is still open after both refusals.
		ReadIt();
		Holds(Order, 0);
		Knocks(false);
		Objective(TEXT("Ride the cage up and tell Bryn at the forge."));
		NearAud();
		AskAud();
		Reads(TEXT("It has gone quiet behind the rocks"));
		Offers({});
		Dismiss();
		At({-7560, -330, 1590});
		Knocks(false);
	}
};

class FEnding final : public FStory
{
public:
	FEnding(FAutomationTestBase& InTest, const FCase& InCase) : FStory(InTest), Case(InCase)
	{
	}

private:
	void Prepare() override
	{
		using namespace VaultMine;
		Do([this] {
			Test.AddInfo(FString::Printf(TEXT("%s, second order %s"),
			                             Case.bRead ? TEXT("Read") : TEXT("Burned"),
			                             Case.Second == ESecond::Never    ? TEXT("never found")
			                             : Case.Second == ESecond::Before ? TEXT("found before")
			                                                              : TEXT("found after")));
		});
		Ready();
		GetOrder();
		if (Case.Second == ESecond::Before)
			GetSecond();
		NearHakon();
		Slay(VaultMine::Hakon);
		if (Case.bRead)
			ReadIt();
		else
		{
			AskHakon();
			Dismiss();
			BurnIt();
		}
		Holds(Order, 0);
		// Aud burns the second order with the first.
		Holds(SecondOrder, Case.bRead && Case.Second == ESecond::Before ? 1 : 0);
		if (!Case.bRead)
		{
			Do([this] { Test.TestTrue(TEXT("Aud has gone"), Story().Aud->IsHidden()); });
			NearHakon();
			AskHakon();
			Reads(TEXT("we'll go on knocking until somebody"));
			Dismiss();
			At({-7560, -330, 1590});
			Knocks(true);
		}
		SeeBryn();
		Reads(TEXT("Who had the doors shut?"));
		if (Case.bRead)
			Choose(TEXT("It was Aud. The miners were alive."));
		else
		{
			Offers({TEXT("Nobody had signed the order."), TEXT("I burned the order.")});
			Choose(Case.Second == ESecond::Never ? TEXT("Nobody had signed the order.")
			                                     : TEXT("I burned the order."));
		}
		Dismiss();
		Pause(.3);
		Reads(Case.bRead ? TEXT("The nine miners have put down their tools")
		                 : TEXT("the mother she remembers"));
		Finished(350 + 160 + 40 + (Case.Second == ESecond::Before ? 35 + 80 : 0));
		SeeBryn();
		Reads(Case.bRead ? TEXT("iron out of that mine again") : TEXT("I'll buy no iron"));
		Dismiss();
		SeeHalvar();
		Reads(Case.bRead                      ? TEXT("My father was one of the three")
		      : Case.Second == ESecond::Never ? TEXT("nobody had signed the order")
		                                      : TEXT("you burned the order"));
		Dismiss();
		if (Case.Second == ESecond::After)
		{
			SeeRuna();
			Offers({});
			Dismiss();
			GetSecond();
		}
		SeeRuna();
		if (Holding())
		{
			Choose(TEXT("She wrote a second order."));
			Offers({TEXT("Not yet"), TEXT("Give her the second order")});
			Choose(TEXT("Not yet"));
			Dismiss();
			Holds(SecondOrder, 1);
			SeeRuna();
			Choose(TEXT("She wrote a second order."));
			Choose(TEXT("Give her the second order"));
		}
		Reads(Case.Runa);
		if (!Holding())
			Offers({});
		Dismiss();
		Holds(SecondOrder, 0);
	}
	bool Holding() const
	{
		return Case.Second == ESecond::After || (Case.bRead && Case.Second == ESecond::Before);
	}
	FCase Case;
};

// The second order can reach Runa before Bryn hears anything, and the ending has to know.
class FGivenFirst final : public FStory
{
	using FStory::FStory;
	void Prepare() override
	{
		using namespace VaultMine;
		Ready();
		GetOrder();
		NearHakon();
		Slay(VaultMine::Hakon);
		AskHakon();
		Dismiss();
		BurnIt();
		GetSecond();
		SeeRuna();
		Choose(TEXT("She wrote a second order."));
		Reads(TEXT("You are holding Aud's second order"));
		Choose(TEXT("Give her the second order"));
		Reads(TEXT("Then the first order was hers too"));
		Dismiss();
		SeeBryn();
		Choose(TEXT("I burned the order."));
		Dismiss();
		Pause(.3);
		Reads(TEXT("Runa knows what her mother did, and that she went back to put it right."));
		Do([this] {
			Test.TestFalse(TEXT("The ending says nothing untrue"),
			               Body().Contains(TEXT("the mother she remembers")));
		});
		Finished(350 + 160 + 40 + 35 + 80);
	}
};

// The answer is saved where it is given, and so is everything after it.
class FKept final : public FStory
{
public:
	FKept(FAutomationTestBase& InTest, bool bInRead) : FStory(InTest), bRead(bInRead)
	{
	}

private:
	void Saved(FName Id)
	{
		Pause(.3);
		Do([this, Id] { SavedAt(TEXT("Saved"), Id); });
	}
	void Prepare() override
	{
		using namespace VaultMine;
		const FName Here = bRead ? TEXT("Mine.Read") : TEXT("Mine.Burned");
		Ready();
		GetOrder();
		NearHakon();
		Slay(VaultMine::Hakon);
		AskHakon();
		Dismiss();
		if (bRead)
			ReadIt();
		else
			BurnIt();
		Saved(Here);
		Retry(Here);
		Holds(Order, 0);
		Objective(TEXT("Ride the cage up and tell Bryn at the forge."));
		Do([this] { Test.TestEqual(TEXT("Aud goes for good"), Story().Aud->IsHidden(), !bRead); });
		At({-11850, 490, 532});
		Saved(TEXT("Mine.OxRoad.Home"));
		At(Inside + FVector(60, 0, 92));
		Saved(TEXT("Mine.Drift.Home"));
		At({-3900, 0, 392});
		Saved(TEXT("Hollowmere.WestGate"));
		Retry(TEXT("Hollowmere.WestGate"));
		Objective(TEXT("Tell Bryn at the forge."));
	}
	const bool bRead;
};

// Retry after a defeat goes back to the last checkpoint with nothing lost or doubled.
class FRetry final : public FStory
{
	using FStory::FStory;
	void Visit(FName Id)
	{
		Do([this, Id] { Reach(Id); });
		Pause(.4);
		Do([this, Id] { SavedAt(TEXT("Checkpoint"), Id); });
	}
	void Prepare() override
	{
		using namespace VaultMine;
		Ready();
		At({-7560, -330, 1590});
		EnterDoors();
		Do([this] { SavedAt(TEXT("In through the doors"), TEXT("Mine.Drift")); });
		GetOrder();
		Retry(TEXT("Mine.Drift"));
		Holds(Order, 0);
		Do([this] {
			for (TActorIterator<AVaultMineThing> Thing(World); Thing; ++Thing)
				if (Thing->Offer().Label == TEXT("Take the order nailed to the hatch"))
					Test.TestFalse(TEXT("The order is on the hatch again"), Thing->IsHidden());
		});
		GetOrder();
		Visit(TEXT("Mine.OxRoad"));
		Retry(TEXT("Mine.OxRoad"));
		Holds(Order, 1);
		Visit(TEXT("Mine.Fall"));
		Do([this] { TheCage().Release(); });
		Retry(TEXT("Mine.Fall"));
		Do([this] { Test.TestFalse(TEXT("The cage is jammed again"), TheCage().IsReleased()); });
		// The last checkpoint comes only once Hakon has fallen.
		At({-9900, -3110, 92});
		Do([this] { SavedAt(TEXT("No checkpoint in front of Hakon"), TEXT("Mine.Fall")); });
		Slay(VaultMine::Hakon);
		At({-9700, -2700, 92});
		Visit(TEXT("Mine.DeepHeading"));
		const int32 AfterHakon = 510;
		Retry(TEXT("Mine.DeepHeading"));
		Do([this, AfterHakon] {
			Test.TestEqual(TEXT("XP after Hakon"), Hero->Experience().XP, AfterHakon);
			Test.TestTrue(TEXT("He kneels and will talk"), Story().Hakon->Offer().bAvailable);
		});
		At({-9900, -3215, 92});
		AskHakon();
		Reads(TEXT("We were alive"));
		Dismiss();
	}
};
} // namespace MineStory

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMineStoryTest, "HollowVault.MineStory",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMineStoryTest::RunTest(const FString&)
{
	// Git leaves the recordings out. With one there, all of them should be, and only Hakon's lips stay still.
	if (AVaultPosedSpeaker::Recorded(TEXT("AudGreeting")).Voice)
		for (const auto& [Name, Words] : VaultMineWords::All())
			if (Name != TEXT("RunaMineQuestion"))
			{
				const auto Speech = AVaultPosedSpeaker::Recorded(*Name.ToString());
				TestNotNull(Name.ToString() + TEXT(" is recorded"), Speech.Voice.Get());
				TestEqual(Name.ToString() + TEXT(" moves the lips"), Speech.Lips != nullptr,
				          !Name.ToString().StartsWith(TEXT("Hakon")));
			}
	using namespace MineStory;
	ADD_LATENT_AUTOMATION_COMMAND(FQuestion(*this));
	static const FCase Cases[] = {
	    {true, ESecond::Before, TEXT("I want to keep this")},
	    {true, ESecond::After, TEXT("I want to keep this")},
	    {true, ESecond::Never, TEXT("she never told me")},
	    {false, ESecond::Before, TEXT("What was she digging for?")},
	    {false, ESecond::After, TEXT("Then the first order was hers too")},
	    {false, ESecond::Never, TEXT("What was she digging for?")},
	};
	for (const auto& Case : Cases)
		ADD_LATENT_AUTOMATION_COMMAND(FEnding(*this, Case));
	ADD_LATENT_AUTOMATION_COMMAND(FGivenFirst(*this));
	ADD_LATENT_AUTOMATION_COMMAND(FKept(*this, true));
	ADD_LATENT_AUTOMATION_COMMAND(FKept(*this, false));
	ADD_LATENT_AUTOMATION_COMMAND(FRetry(*this));
	return true;
}
#endif
