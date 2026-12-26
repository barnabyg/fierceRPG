#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultChapel.h"
#include "VaultFareCounter.h"
#include "VaultMineWalk.h"
#include "VaultNamesake.h"
#include "VaultPickup.h"
#include "VaultPlace.h"
#include "VaultSmithy.h"

// One character from the title screen through the Barrow, Hollowmere and the mine. The game is quit and
// started again in each of them and once more after the end. Other scenarios walk the ground between and
// fight what lives there. These add up what a whole life earns.
namespace Journey
{
const FName Keeper(TEXT("Barrow.Burial.Keeper")), Relic(TEXT("Barrow.Treasury.Namesake"));
const FName BrynsCounter(TEXT("Hollowmere.Smithy.Counter")), HalvarsCounter(TEXT("Hollowmere.Shop.Counter"));

// What the character should own after a stage of the journey.
struct FTotal
{
	int32 XP, Marks;
	TMap<FName, int32> Items;
};

class FJourney : public MineWalk::FStory
{
public:
	using FStory::FStory;

protected:
	virtual void InBarrow() = 0;
	virtual void AtTheWell() = 0;
	virtual void InMine() = 0;
	virtual void BelowTheFall() = 0;
	virtual FName Answered() const = 0;
	virtual void TellBryn() = 0;
	virtual void After() = 0;
	virtual FTotal FromBarrow() const = 0;
	virtual FTotal FromMine() const = 0;

	void Prepare() override
	{
		switch (ThisLaunch())
		{
		case 1:
			Create();
			Lesson();
			Mural();
			Do([this] { Reach(TEXT("Barrow.Cistern")); });
			Saved(TEXT("Barrow.Cistern"));
			break;
		case 2:
			Continue(TEXT("Barrow.Cistern"));
			InBarrow();
			Slay(Keeper);
			Take(Relic);
			At(Square);
			Saved(TEXT("Hollowmere.Square"));
			At({-2650, 0, 390});
			AtTheWell();
			Owns(FromBarrow());
			Saved(TEXT("Hollowmere.Well"));
			break;
		case 3:
			Continue(TEXT("Hollowmere.Well"));
			Owns(FromBarrow());
			SeeBryn();
			Choose(TEXT("Is there more I can do?"));
			Reads(TEXT("I'll unlock it for you"));
			Dismiss();
			Objective(TEXT("Follow the west road to the old mine."));
			At({-7560, -330, 1590});
			EnterDoors();
			GetOrder();
			InMine();
			Do([this] { Reach(TEXT("Mine.Fall")); });
			Saved(AtFall());
			break;
		case 4:
			Continue(AtFall());
			Holds(VaultMine::Order, 1);
			NearHakon();
			Slay(VaultMine::Hakon);
			BelowTheFall();
			Saved(Answered());
			break;
		case 5:
			Continue(Answered());
			SeeBryn();
			TellBryn();
			Dismiss();
			Finished(FromMine().XP);
			After();
			At(BeyondArch);
			Saved(TEXT("Hollowmere.SunArch"));
			Owns(FromMine());
			break;
		default:
			Continue(TEXT("Hollowmere.SunArch"));
			Owns(FromMine());
			NothingTwice();
			Owns(FromMine());
			break;
		}
	}

	void Press(FKey Key)
	{
		Do([this, Key] {
			SendVaultViewportKey(Player, Key, IE_Pressed);
			SendVaultViewportKey(Player, Key, IE_Released);
		});
		Pause(.1);
	}
	void Titled(FString Title)
	{
		Do([this, Title] { Test.TestEqual(TEXT("The page"), HUD().MenuPage().Title, Title); });
	}
	void Create()
	{
		Titled(TEXT("The Hollow Vault"));
		Press(EKeys::Enter);
		Titled(TEXT("Name your character"));
		for (const TCHAR Letter : FString(TEXT("Signe")))
			Do([this, Letter] { SendVaultCharacter(Player, Letter); });
		// The only class, two points of Strength, the first gloves and the summary.
		for (const FKey Key : {EKeys::Enter, EKeys::Enter, EKeys::Right, EKeys::Right, EKeys::Enter,
		                       EKeys::Enter, EKeys::Enter})
			Press(Key);
		Saved(TEXT("Hollowmere.Arrival"));
		Owns({0, 10, {}});
	}
	void Continue(FName Place)
	{
		Do([this] {
			const auto Page = HUD().MenuPage();
			Test.TestEqual(TEXT("The title offers them again"), Page.Rows[Page.Selected],
			               FString(TEXT("Continue / Signe")));
		});
		Press(EKeys::Enter);
		Saved(Place);
	}
	void Saved(FName Place)
	{
		Pause(.4);
		Do([this, Place] { SavedAt(TEXT("Saved"), Place); });
	}
	void Lesson()
	{
		Do([this] { TActorIterator<AVaultBryn>(World)->Use(*Hero); });
		Do([this] { Tap(EKeys::Enter); });
		Dismiss();
		Do([this] { Get<AVaultFareCounter>(BrynsCounter).Use(*Hero); });
		Choose(TEXT("Iron ingot   x1"));
		Dismiss();
		Do([this] {
			for (TActorIterator<AVaultWorkstation> Station(World); Station; ++Station)
			{
				Station->Use(*Hero);
				if (HUD().MenuPage().Rows.Contains(TEXT("Iron sword")))
					break;
				Hero->CloseMenu();
			}
		});
		Choose(TEXT("Iron sword"));
		Dismiss();
		Holds(TEXT("IronSword"), 1);
	}
	void Mural()
	{
		for (const int32 Stone : {0, 1, 1, 1, 2})
		{
			Do([this, Stone] { Pillar(Stone).Use(*Hero); });
			Pause(.6);
		}
		Do([this] { Test.TestEqual(TEXT("XP for the mural"), Hero->Experience().XP, 100); });
	}
	void Take(FName Id)
	{
		Do([this, Id] {
			auto& Pickup = Get<AVaultPickup>(Id);
			Test.TestTrue(TEXT("Offered: ") + Id.ToString(), Pickup.Offer().bAvailable);
			Pickup.Use(*Hero);
		});
	}
	// Everything still lying about in the mine, or outside it.
	void TakeAll(bool bMine)
	{
		Do([this, bMine] {
			for (TActorIterator<AVaultPickup> Pickup(World); Pickup; ++Pickup)
				if (Pickup->Offer().bAvailable && UVaultStableId::Of(**Pickup) != Relic &&
				    !VaultPlace::IsInHouse(Pickup->GetActorLocation()) &&
				    VaultPlace::IsInMine(Pickup->GetActorLocation()) == bMine)
					Pickup->Use(*Hero);
		});
	}
	void SlayAll(TFunction<bool(const AActor&)> Wanted)
	{
		Do([this, Wanted] {
			for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
				if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
				    Life && *Actor != Hero && Life->RewardXP > 0 && Wanted(**Actor))
					while (Life->Health > 0)
						Life->Hit(1000, 0, *Hero);
		});
		Pause(1.8);
	}
	void Owns(FTotal Expected)
	{
		Do([this, Expected] {
			const auto Record = Hero->CaptureRecord();
			Test.TestEqual(TEXT("XP"), Record.Experience.XP, Expected.XP);
			Test.TestEqual(TEXT("Marks"), Record.Pack.Marks, Expected.Marks);
			TMap<FName, int32> Items;
			TSet<FName> Names;
			for (const auto& Stack : Record.Pack.Owned)
			{
				Items.FindOrAdd(Stack.Item) += Stack.Quantity;
				TArray<FName> Pickups = Stack.AdditionalInstances;
				Pickups.Add(Stack.Instance);
				for (const FName Pickup : Pickups)
				{
					bool bTwice = false;
					Names.Add(Pickup, &bTwice);
					Test.TestFalse(TEXT("Carried twice: ") + Pickup.ToString(), bTwice);
				}
			}
			auto List = [](TMap<FName, int32> Of) {
				Of.KeySort(FNameLexicalLess());
				FString Text;
				for (const auto& [Item, Count] : Of)
					Text += FString::Printf(TEXT("%s %d, "), *Item.ToString(), Count);
				return Text;
			};
			Test.TestEqual(TEXT("The pack"), List(Items), List(Expected.Items));
		});
	}
	// Try everything that has already paid, and see that it gives nothing.
	void NothingTwice()
	{
		Do([this] {
			for (const FName Id : {VaultNamesake::Id, VaultMineAdventure::Id})
				Test.TestTrue(TEXT("Complete: ") + Id.ToString(), Hero->HasCompleted(Id));
			auto& Well = **TActorIterator<AVaultWell>(World);
			Well.Use(*Hero);
			Hero->CloseMenu();
			for (TActorIterator<AVaultPickup> Pickup(World); Pickup; ++Pickup)
				if (Gone().Contains(UVaultStableId::Of(**Pickup)))
					Test.TestFalse(TEXT("Back again: ") + UVaultStableId::Of(**Pickup).ToString(),
					               Pickup->Offer().bAvailable);
			for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
				if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
				    Life && Hero->Experience().Awards.Contains(Life->RewardSource))
				{
					Test.TestEqual(TEXT("Beaten for good: ") + Life->RewardSource.ToString(), Life->Health,
					               0);
					Life->Hit(1000, 0, *Hero);
				}
		});
		SeeBryn();
		Offers({});
		Dismiss();
	}
	virtual FName AtFall() const
	{
		return TEXT("Mine.Fall");
	}
	virtual TArray<FName> Gone() const
	{
		return {Relic};
	}
};

// Everything there is to earn, the ferry's dead named, and the order read.
class FEverything final : public FJourney
{
	using FJourney::FJourney;

	void InBarrow() override
	{
		SlayAll([](const AActor& Foe) {
			return !VaultPlace::IsInMine(Foe.GetActorLocation()) &&
			       !VaultPlace::IsInHouse(Foe.GetActorLocation()) && UVaultStableId::Of(Foe) != Keeper;
		});
		TakeAll(false);
		Do([this] {
			TActorIterator<AVaultRootShrine>(World)->Use(*Hero);
			Hero->CloseMenu();
			Hero->Discover(VaultBelfry::Tally);
			Hero->Discover(VaultBelfry::Lesson);
		});
		Do([this] { TActorIterator<AVaultMourningBell>(World)->Use(*Hero); });
		Pause(13);
		Do([this] {
			Test.TestTrue(TEXT("The crossing is tolled"), Hero->HasDiscovered(VaultBelfry::Rite));
			Reach(TEXT("Barrow.Keeper"));
		});
		Saved(TEXT("Barrow.Keeper.AfterRite"));
	}
	void AtTheWell() override
	{
		Do([this] { TActorIterator<AVaultWell>(World)->Use(*Hero); });
		Titled(TEXT("Adventure complete"));
		Reads(TEXT("Ivar"));
		Dismiss();
	}
	void InMine() override
	{
		SlayAll([](const AActor& Foe) {
			return VaultPlace::IsInMine(Foe.GetActorLocation()) &&
			       UVaultStableId::Of(Foe) != VaultMine::Hakon;
		});
		GetSecond();
		TakeAll(true);
	}
	void BelowTheFall() override
	{
		// Before the answer, which is the last save down here.
		At({-8900, -3090, 92});
		Use({-8824, -3090, 120}, TEXT("Look at the scratches on the wall"));
		Dismiss();
		ReadIt();
	}
	FName AtFall() const override
	{
		return TEXT("Mine.Fall.WithSecond");
	}
	FName Answered() const override
	{
		return TEXT("Mine.Read");
	}
	void TellBryn() override
	{
		Choose(TEXT("It was Aud. The miners were alive."));
	}
	void After() override
	{
		SeeRuna();
		Choose(TEXT("She wrote a second order."));
		Choose(TEXT("Give her the second order"));
		Dismiss();
		// Runa is in the barrow and Halvar in the village. Going out again saves the sale.
		At(Square);
		Saved(TEXT("Hollowmere.Square"));
		for (const TCHAR* Find :
		     {TEXT("Drill steels   x1"), TEXT("Brass lamp   x1"), TEXT("Ore sample   x1")})
		{
			Do([this] { Get<AVaultFareCounter>(HalvarsCounter).Use(*Hero); });
			Do([this] { Get<AVaultFareCounter>(HalvarsCounter).OpenSection(1); });
			Choose(Find);
			Dismiss();
		}
	}
	FTotal FromBarrow() const override
	{
		return {490, 8, Kept(1, 2)};
	}
	// The mine adds two tonics, two draughts, the bar and the brigandine. Halvar pays 60 for the salvage.
	FTotal FromMine() const override
	{
		auto Items = Kept(3, 4);
		Items.Add(TEXT("ScalingBar"), 1);
		Items.Add(TEXT("Brigandine"), 1);
		return {940, 68, Items};
	}
	static TMap<FName, int32> Kept(int32 Tonics, int32 Draughts)
	{
		return {{TEXT("IronSword"), 1},    {TEXT("Dagger"), 1},      {TEXT("Shield"), 1},
		        {TEXT("Axe"), 1},          {TEXT("Journal"), 1},     {TEXT("PassengerRoll"), 1},
		        {TEXT("FerryFitting"), 2}, {TEXT("Potion"), Tonics}, {TEXT("RootDraught"), Draughts}};
	}
	TArray<FName> Gone() const override
	{
		return {Relic, TEXT("Barrow.Camp.Flask"), TEXT("Mine.OldWorkings.Brigandine"),
		        TEXT("Mine.Stope.ScalingBar"), TEXT("Mine.DeepHeading.Ore")};
	}
};

// The least that finishes both, with the ferry's dead left unnamed and the order burned.
class FLeast final : public FJourney
{
	using FJourney::FJourney;

	void InBarrow() override
	{
	}
	void AtTheWell() override
	{
		Do([this] { TActorIterator<AVaultWell>(World)->Use(*Hero); });
		Titled(TEXT("Adventure complete"));
		Reads(TEXT("read the names of the people they lost"));
		Dismiss();
	}
	void InMine() override
	{
	}
	void BelowTheFall() override
	{
		AskHakon();
		Dismiss();
		BurnIt();
	}
	FName Answered() const override
	{
		return TEXT("Mine.Burned");
	}
	void TellBryn() override
	{
		Choose(TEXT("Nobody had signed the order."));
	}
	void After() override
	{
	}
	FTotal FromBarrow() const override
	{
		return {250, 8, {{TEXT("IronSword"), 1}}};
	}
	FTotal FromMine() const override
	{
		return {450, 8, {{TEXT("IronSword"), 1}}};
	}
};
} // namespace Journey

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJourneyReadTest, "HollowVault.JourneyRead",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FJourneyReadTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(Journey::FEverything(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FJourneyBurnTest, "HollowVault.JourneyBurn",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FJourneyBurnTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(Journey::FLeast(*this));
	return true;
}
#endif
