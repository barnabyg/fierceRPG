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
		if (Counter == Halvar)
		{
			Pan.Select(bSell ? 1 : 0);
			Pan.Confirm();
		}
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
