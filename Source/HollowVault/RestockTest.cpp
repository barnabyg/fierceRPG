#if WITH_DEV_AUTOMATION_TESTS
#include "VaultFareCounter.h"
#include "VaultNamesake.h"
#include "VaultSavedGame.h"
#include "VaultSmithy.h"

namespace
{
// Trades, returns the Namesake and trades again. Only the ending itself may fill the shelves.
class FRestock final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			for (const FName Learned :
			     {VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete, VaultSmithy::Passed})
				Hero->Discover(Learned);
			for (const TCHAR* Loot : {TEXT("Dagger"), TEXT("Dagger"), TEXT("Axe"), TEXT("Namesake")})
				Pack().Collect({FName(TEXT("Test.Loot"), ++Loots), Loot, 1});
			for (int32 Sale = 0; Sale < 3; ++Sale)
				Sell();
			Buy(Halvar, TEXT("Rowan tonic"));
			for (int32 Hide = 0; Hide < 3; ++Hide)
				Buy(Bryn, TEXT("Leather"));
			Stocks(TEXT("After trading"), 0, 3, 1);
			GoTo(BeyondArch);
			break;
		case 1:
			GoTo(Square);
			break;
		case 2:
			SavedAt(TEXT("Before the ending"), TEXT("Hollowmere.Square"));
			Before = Hero->LastSnapshot();
			Reload();
			break;
		case 3:
			Stocks(TEXT("A reload before the ending"), 0, 3, 1);
			ReturnRelic();
			// The dagger is one of Halvar's own goods and he has more than he opened with. He never sold
			// axes.
			Stocks(TEXT("The ending"), 1, 3, 4);
			SavedAt(TEXT("The ending is saved with the new stock"), TEXT("Hollowmere.Well"));
			Ended = Hero->LastSnapshot();
			Buy(Halvar, TEXT("Rowan tonic"));
			Buy(Bryn, TEXT("Leather"));
			Test.TestEqual(TEXT("Both tonics are in the pack"), Carried(TEXT("Potion")), 2);
			Test.TestEqual(TEXT("So is all the leather"), Carried(TEXT("Leather")), 4);
			Hero->CompleteAdventure(VaultNamesake::Id);
			Stocks(TEXT("An adventure is finished once"), 0, 3, 3);
			GoTo(BeyondArch);
			break;
		case 4:
			SavedAt(TEXT("After buying again"), TEXT("Hollowmere.SunArch"));
			Reload();
			break;
		case 5:
			Stocks(TEXT("A reload after the ending"), 0, 3, 3);
			Hero->Hurt(1000);
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 6:
			Stocks(TEXT("A retry after the ending"), 0, 3, 3);
			Hero->RestoreSnapshot(Before);
			Stocks(TEXT("Back before the ending"), 0, 3, 1);
			ReturnRelic();
			Test.TestTrue(TEXT("The same ending gives the same world"), Hero->LastSnapshot() == Ended);
			return true;
		}
		return false;
	}
	UVaultInventory& Pack() const
	{
		return *Hero->FindComponentByClass<UVaultInventory>();
	}
	void Open(FName Counter, bool bSell) const
	{
		auto& Pan = Get<AVaultFareCounter>(Counter);
		Pan.Use(*Hero);
		if (bSell)
			Pan.OpenSection(1);
	}
	void Buy(FName Counter, const TCHAR* Label) const
	{
		auto& Pan = Get<AVaultFareCounter>(Counter);
		Open(Counter, false);
		const int32 Row =
		    Pan.Page().Rows.IndexOfByPredicate([Label](const FString& It) { return It.StartsWith(Label); });
		const int32 Purse = Pack().Balance();
		Pan.Select(Row);
		Pan.Confirm();
		Hero->CloseMenu();
		Test.TestTrue(FString::Printf(TEXT("%s is bought"), Label), Row >= 0 && Pack().Balance() < Purse);
	}
	// Sells the first thing in the pack.
	void Sell() const
	{
		const int32 Purse = Pack().Balance();
		Open(Halvar, true);
		Get<AVaultFareCounter>(Halvar).Confirm();
		Hero->CloseMenu();
		Test.TestTrue(TEXT("The loot is sold"), Pack().Balance() > Purse);
	}
	void ReturnRelic() const
	{
		TActorIterator<AVaultWell>(World)->Use(*Hero);
		Test.TestTrue(TEXT("The Namesake is returned"), Hero->HasCompleted(VaultNamesake::Id));
		Hero->CloseMenu();
	}
	void Stocks(const TCHAR* When, int32 Tonics, int32 Daggers, int32 Leather) const
	{
		auto Has = [this, When](FName Counter, FName Item, int32 Expected) {
			Test.TestEqual(FString::Printf(TEXT("%s: %s in stock"), When, *Item.ToString()),
			               Get<AVaultFareCounter>(Counter).Snapshot().Quantities.FindRef(Item), Expected);
		};
		Has(Halvar, TEXT("Potion"), Tonics);
		Has(Halvar, TEXT("RootDraught"), 1);
		Has(Halvar, TEXT("Dagger"), Daggers);
		Has(Halvar, TEXT("Axe"), 1);
		Has(Bryn, TEXT("IronIngot"), 5);
		Has(Bryn, TEXT("Leather"), Leather);
	}

	const FName Halvar{TEXT("Hollowmere.Shop.Counter")}, Bryn{TEXT("Hollowmere.Smithy.Counter")};
	int32 Loots = 0;
	FVaultSnapshot Before, Ended;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRestockTest, "HollowVault.Restock",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRestockTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FRestock(*this));
	return true;
}

namespace
{
// Buys what the shop sells for the road and uses it.
class FShopGoods final : public VaultSaved::FSavedGame
{
	using FSavedGame::FSavedGame;

	bool Step() override
	{
		Hero->Discover(VaultSmithy::BoughtIngot);
		auto Rich = Hero->CaptureRecord();
		Rich.Pack.Marks = 100;
		Hero->RestoreRecord(Rich);
		auto& Shop = Get<AVaultFareCounter>(TEXT("Hollowmere.Shop.Counter"));
		Shop.Use(*Hero);
		const auto Goods = Shop.Page().Trade->Theirs;
		Test.TestEqual(TEXT("Halvar's goods fill the list without scrolling"), Goods.Num(), 8);
		for (const TCHAR* Label : {TEXT("Oatcake"), TEXT("Oatcake"), TEXT("Smoked trout"),
		                           TEXT("Heather ale"), TEXT("Strong rowan tonic"), TEXT("Mail shirt")})
		{
			const int32 Row =
			    Goods.IndexOfByPredicate([Label](const FVaultTile& It) { return It.Label == Label; });
			if (!Test.TestTrue(FString(Label) + TEXT(" is for sale"), Row != INDEX_NONE))
				return true;
			Shop.Select(Row - Shop.Page().Selected);
			Shop.Confirm();
		}
		Test.TestEqual(TEXT("Two oatcakes and one of each other cost 65"), Pack().Balance(), 35);
		Test.TestEqual(TEXT("One oatcake is left"), Shop.Snapshot().Quantities.FindRef(TEXT("Oatcake")), 1);
		Hero->CloseMenu();

		State(100, 100);
		Offers(TEXT("Oatcake"), TEXT(""), TEXT("Your health is full."));
		Offers(TEXT("SmokedTrout"), TEXT(""), TEXT("Your health and stamina are full."));
		UseIt(TEXT("SmokedTrout"), 100, 100, 1);
		State(50, 100);
		Offers(TEXT("Oatcake"), TEXT("Eat"), TEXT(""));
		UseIt(TEXT("Oatcake"), 65, 100, 1);
		UseIt(TEXT("StrongTonic"), 100, 100, 0);
		// Tired but unhurt is reason enough for a meal.
		State(100, 0);
		Offers(TEXT("SmokedTrout"), TEXT("Eat"), TEXT(""));
		UseIt(TEXT("SmokedTrout"), 100, 20, 0);
		State(70, 10);
		Offers(TEXT("HeatherAle"), TEXT("Drink"), TEXT(""));
		UseIt(TEXT("HeatherAle"), 70, 90, 0);

		Choose(TEXT("MailShirt"));
		Pack().Confirm();
		Test.TestEqual(TEXT("The mail is worn"), Pack().WornProtection(), 3);
		Hero->ReceiveImpact(24);
		Test.TestEqual(TEXT("It takes 3 off a blow"), Hero->Health(), 49);
		return true;
	}
	UVaultInventory& Pack() const
	{
		return *Hero->FindComponentByClass<UVaultInventory>();
	}
	void State(int32 Health, float Stamina) const
	{
		auto Record = Hero->CaptureRecord();
		Record.Health = Health;
		Record.Stamina = Stamina;
		Hero->RestoreRecord(Record);
	}
	void Choose(FName Item) const
	{
		Pack().Pick(Pack().Stacks().IndexOfByPredicate(
		    [Item](const FVaultStack& Stack) { return Stack.Item == Item; }));
	}
	void Offers(FName Item, const TCHAR* Action, const TCHAR* Words) const
	{
		Choose(Item);
		const auto Page = Pack().Page();
		Test.TestEqual(Item.ToString() + TEXT(" offers"), Page.Pack->Action, FString(Action));
		Test.TestTrue(Item.ToString() + TEXT(" explains itself"),
		              FCString::Strlen(Words) == 0 || Page.Body.Contains(Words));
	}
	void UseIt(FName Item, int32 Health, float Stamina, int32 Left) const
	{
		Choose(Item);
		Pack().Confirm();
		Test.TestEqual(Item.ToString() + TEXT(" leaves health"), Hero->Health(), Health);
		Test.TestEqual(Item.ToString() + TEXT(" leaves stamina"), Hero->Stamina(), Stamina);
		Test.TestEqual(Item.ToString() + TEXT(" left in the pack"), Pack().MaterialCount(Item), Left);
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FShopGoodsTest, "HollowVault.ShopGoods",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FShopGoodsTest::RunTest(const FString&)
{
	const auto Item = [](const TCHAR* Id) { return *UVaultInventory::FindItem(Id); };
	// A bigger dose saves time in a fight, so it never costs less for what it restores.
	const auto Tonic = Item(TEXT("Potion")), Strong = Item(TEXT("StrongTonic")), Cake = Item(TEXT("Oatcake"));
	TestTrue(TEXT("The strong tonic costs more for each point of health"),
	         Strong.Healing * Tonic.BaseValue < Tonic.Healing * Strong.BaseValue);
	TestTrue(TEXT("Food is no cheaper a cure than the tonic"),
	         Cake.Healing * Tonic.BaseValue <= Tonic.Healing * Cake.BaseValue);
	const auto Draught = Item(TEXT("RootDraught")), Ale = Item(TEXT("HeatherAle"));
	TestTrue(TEXT("The ale costs more for each point of stamina"),
	         Ale.StaminaRestore * Draught.BaseValue < Draught.StaminaRestore * Ale.BaseValue);
	const auto Leather = Item(TEXT("LeatherArmour")), Mail = Item(TEXT("MailShirt")),
	           Plates = Item(TEXT("Brigandine"));
	TestTrue(TEXT("Mail stands between leather and the brigandine"),
	         Leather.Protection < Mail.Protection && Mail.Protection < Plates.Protection &&
	             Leather.BaseValue < Mail.BaseValue && Mail.BaseValue < Plates.BaseValue);
	ADD_LATENT_AUTOMATION_COMMAND(FShopGoods(*this));
	return true;
}

// Every price is fixed and purses only grow by selling. So no cycle gains if each thing that can be bought
// returns less than it cost, both as it is and through any recipe.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeCyclesTest, "HollowVault.TradeCycles",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeCyclesTest::RunTest(const FString&)
{
	int32 Priced = 0;
	for (const auto& Item : UVaultInventory::AllItems())
		if (Item.BaseValue > 0)
		{
			++Priced;
			TestTrue(Item.Label + TEXT(" sells for less than it costs"), Item.SalePrice() < Item.BaseValue);
		}
	TestTrue(TEXT("The table has goods"), Priced > 0);
	const auto Recipes = VaultSmithy::Recipes();
	TestEqual(TEXT("The smithy's recipes"), Recipes.Num(), 2);
	for (const auto& Recipe : Recipes)
	{
		const auto* Material = UVaultInventory::FindItem(Recipe.Material);
		const auto* Output = UVaultInventory::FindItem(Recipe.Output);
		TestTrue(Output->Label + TEXT(" sells for less than its materials cost"),
		         Output->SalePrice() < Recipe.Required * Material->BaseValue);
		// Otherwise its return would depend on a second recipe.
		TestFalse(Output->Label + TEXT(" is no recipe's material"),
		          Recipes.ContainsByPredicate(
		              [&Recipe](const FVaultRecipe& Other) { return Other.Material == Recipe.Output; }));
	}
	return !HasAnyErrors();
}
#endif
