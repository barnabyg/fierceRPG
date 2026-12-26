#if WITH_DEV_AUTOMATION_TESTS
#include "VaultFareCounter.h"
#include "VaultSettings.h"
#include "VaultSheetWalk.h"
#include "VaultSmithy.h"
#include "VaultMetaHuman.h"
#include "EngineUtils.h"

using namespace VaultSaved;

namespace
{
const FName BrynsCounter(TEXT("Hollowmere.Smithy.Counter")), HalvarsCounter(TEXT("Hollowmere.Shop.Counter"));

// Works the menus with the mouse, and photographs each page. The places to click come from what the HUD has
// drawn, so this scenario always renders.
class FMenus final : public FSheetWalk
{
	using FSheetWalk::FSheetWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Wait(1);
			return false;
		case 1:
			Test.TestTrue(TEXT("Nothing can be clicked in the world"), HUD().AllTouches().IsEmpty());
			Test.TestFalse(TEXT("The cursor is hidden in the world"), Player->ShouldShowMouseCursor());
			Get<AVaultFareCounter>(BrynsCounter).Use(*Hero);
			See(TEXT("Notice"));
			return false;
		case 2:
			Test.TestTrue(TEXT("The cursor shows on a page"), Player->ShouldShowMouseCursor());
			Click(EVaultTouch::Cancel);
			Wait(.2);
			return false;
		case 3:
			Test.TestFalse(TEXT("Clicking the hint closes the page"), Hero->HasMenu());
			Test.TestFalse(TEXT("The cursor goes with the page"), Player->ShouldShowMouseCursor());
			Equip();
			Press({EKeys::Tab});
			See(TEXT("Pack"));
			return false;
		case 4:
			Test.TestEqual(TEXT("The pack opens on the sword"), Selected(),
			               FString(TEXT("Iron sword   x1   Equipped")));
			Click(EVaultTouch::Row, 1);
			Wait(.1);
			return false;
		case 5:
			Test.TestTrue(TEXT("One click only chooses"), Page().Selected == 1 &&
			                                                  Page().Pack->Item == TEXT("Hand axe") &&
			                                                  Page().Pack->MainHand == TEXT("Iron sword"));
			See(TEXT("PackCompare"));
			return false;
		case 6:
			Click(EVaultTouch::Row, 1);
			Test.TestEqual(TEXT("The next click equips"), Page().Pack->MainHand, FString(TEXT("Hand axe")));
			Press({EKeys::Down});
			return false;
		case 7:
			Test.TestEqual(TEXT("Down goes to the next row of the grid"), Page().Selected, 5);
			Press({EKeys::S, EKeys::W, EKeys::A});
			return false;
		case 8:
			Test.TestEqual(TEXT("Letters steer as well"), Page().Selected, 4);
			Click(EVaultTouch::Section, 2);
			Wait(.1);
			return false;
		case 9:
			Test.TestTrue(TEXT("A category shows only its own things"),
			              Page().Section == 2 && Page().Rows.Num() < Page().Pack->TotalStacks);
			Click(EVaultTouch::Tab, 1);
			See(TEXT("Sheet"));
			return false;
		case 10:
			OnSheet();
			Click(EVaultTouch::Row, 2);
			Test.TestEqual(TEXT("A click chooses an attribute"), Selected(), FString(TEXT("Endurance")));
			Click(EVaultTouch::Row, 2);
			See(TEXT("SheetAsks"));
			return false;
		case 11:
			Asks(TEXT("Raise Endurance to 1?"));
			Click(EVaultTouch::Cancel);
			Click(EVaultTouch::Cancel);
			Wait(.2);
			return false;
		case 12:
			Test.TestFalse(TEXT("The book closes"), Hero->HasMenu());
			for (const FName Learned :
			     {VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete, VaultSmithy::Passed})
				Hero->Discover(Learned);
			Get<AVaultFareCounter>(HalvarsCounter).Use(*Hero);
			See(TEXT("TradeBuy"));
			return false;
		case 13:
			Test.TestTrue(TEXT("The page shows what a purchase leaves"),
			              Page().Trade->Purse == TEXT("34 marks") && Page().Trade->After == TEXT("26 marks"));
			Click(EVaultTouch::Confirm);
			Test.TestEqual(TEXT("The button buys"), Page().Trade->Purse, FString(TEXT("26 marks")));
			Test.TestTrue(TEXT("A sold out item says so"),
			              Page().Trade->Refusal == TEXT("Sold out.") && Page().Trade->After.IsEmpty());
			// Something in the pack, while the choice is still among the goods.
			Click(EVaultTouch::Row, 3, 1);
			See(TEXT("TradeSell"));
			return false;
		case 14:
			Test.TestTrue(TEXT("One click turns to the pack and only chooses"),
			              Page().Section == 1 && Page().Trade->Item == TEXT("Cistern dagger") &&
			                  Page().Trade->Purse == TEXT("26 marks"));
			Click(EVaultTouch::Row, 3, 1);
			Test.TestEqual(TEXT("The next click sells"), Page().Trade->Purse, FString(TEXT("36 marks")));
			Press({EKeys::A});
			return false;
		case 15:
			Test.TestEqual(TEXT("Left turns to the goods"), Page().Section, 0);
			Press({EKeys::Escape});
			return false;
		case 16:
			Test.TestFalse(TEXT("Esc leaves at once"), Hero->HasMenu());
			Get<AVaultFareCounter>(BrynsCounter).Use(*Hero);
			See(TEXT("Materials"));
			return false;
		case 17:
			Test.TestEqual(TEXT("Bryn only sells"), Page().Sections.Num(), 1);
			Click(EVaultTouch::Cancel);
			UseStation(TEXT("Leather armour"));
			See(TEXT("CraftShort"));
			return false;
		case 18:
			Test.TestFalse(TEXT("The page says what is missing"), Page().Craft->Refusal.IsEmpty());
			Hero->CloseMenu();
			UseStation(TEXT("Iron sword"));
			See(TEXT("Craft"));
			return false;
		case 19:
			Click(EVaultTouch::Confirm);
			Test.TestEqual(TEXT("The button crafts"), Page().Body,
			               FString(TEXT("Iron sword added to pack.")));
			Click(EVaultTouch::Cancel);
			Press({EKeys::Tab, EKeys::X, EKeys::X, EKeys::X, EKeys::Enter});
			See(TEXT("Reading"));
			return false;
		case 20: {
			Test.TestTrue(TEXT("A book opens on its first page"), Page().Kind == EVaultPage::Reading);
			Press({EKeys::Escape, EKeys::Escape});
			return false;
		}
		case 21:
			TActorIterator<AVaultRuna>(World)->Use(*Hero);
			See(TEXT("Dialogue"));
			return false;
		case 22: {
			const auto Before = Page();
			Test.TestTrue(TEXT("Replies have numbers"), Before.bNumbered && Before.Rows.Num() > 1);
			Press({EKeys::One});
			Told = Before.Body;
			return false;
		}
		case 23:
			Test.TestTrue(TEXT("A number gives its reply at once"), Page().Body != Told);
			Click(EVaultTouch::Row, Page().Rows.Num() - 1);
			Test.TestFalse(TEXT("Clicking the last reply leaves"), Hero->HasMenu());
			Press({EKeys::Escape});
			See(TEXT("Pause"));
			return false;
		case 24:
			Test.TestTrue(TEXT("The menu says what to do and when the game last saved"),
			              World->IsPaused() && Page().Kind == EVaultPage::Pause && !Page().Body.IsEmpty() &&
			                  !Page().Folio.IsEmpty());
			ClickRow(TEXT("Settings"));
			See(TEXT("Settings"));
			return false;
		case 25: {
			const auto& Settings = UVaultSettings::Get();
			FVaultTouch More;
			for (const auto& Place : HUD().AllTouches())
				if (Place.Kind == EVaultTouch::Adjust && Place.Index == 1 && Place.Delta > 0)
					More = Place;
			Hero->Click(More);
			Test.TestEqual(TEXT("A click turns the mouse up"), Settings.LookSpeed, 110);
			Press({EKeys::A, EKeys::Down, EKeys::Enter});
			return false;
		}
		case 26: {
			auto& Settings = UVaultSettings::Get();
			Test.TestTrue(TEXT("Keys change the same settings"), Settings.LookSpeed == 100 &&
			                                                         Settings.bInvertLook &&
			                                                         Page().Details[2] == TEXT("On"));
			Settings.bInvertLook = false;
			Click(EVaultTouch::Cancel);
			return false;
		}
		case 27:
			Test.TestTrue(TEXT("Back to the menu, still paused"),
			              World->IsPaused() && Page().Kind == EVaultPage::Pause && Page().Selected == 2);
			Press({EKeys::Down, EKeys::E});
			See(TEXT("Controls"));
			return false;
		case 28:
			for (const auto& Key : {FVaultBinding{TEXT("WASD"), TEXT("Walk")},
			                        {TEXT("Mouse"), TEXT("Look")},
			                        {TEXT("E"), TEXT("Interact")},
			                        {TEXT("Tab"), TEXT("Open pack")},
			                        {TEXT("C"), TEXT("Character sheet")},
			                        {TEXT("J"), TEXT("Journal")}})
				Test.TestTrue(TEXT("The controls include ") + Key.Action, Page().Exploration.Contains(Key));
			for (const auto& Key : {FVaultBinding{TEXT("R"), TEXT("Draw or stow weapon")},
			                        {TEXT("Right click"), TEXT("Block just before impact")}})
				Test.TestTrue(TEXT("The controls include ") + Key.Action, Page().Combat.Contains(Key));
			Press({EKeys::Escape, EKeys::Down, EKeys::Enter});
			See(TEXT("Leave"));
			return false;
		case 29:
			Test.TestEqual(TEXT("Leaving asks first, and staying is the first answer"), Selected(),
			               FString(TEXT("Back to pause")));
			Press({EKeys::Enter});
			return false;
		case 30:
			Told = Page().Body;
			ClickRow(TEXT("Journal"));
			See(TEXT("Journal"));
			return false;
		case 31: {
			const auto Entry = Page().Journal.Get({});
			Test.TestTrue(TEXT("The journal opens in the book, and the world goes on"),
			              !World->IsPaused() && Page().Kind == EVaultPage::Journal);
			Test.TestEqual(TEXT("It gives the same objective as the pause menu"), Entry.Objective, Told);
			Test.TestTrue(TEXT("It names the adventure and keeps to what the player has done"),
			              Entry.Title == TEXT("The Namesake") &&
			                  Entry.Done.Contains(TEXT("You made your first iron sword.")) &&
			                  !Entry.Done.Contains(TEXT("You found the Namesake.")));
			Press({EKeys::One});
			return false;
		}
		case 32:
			Test.TestTrue(TEXT("One turns to the pack"), Page().Kind == EVaultPage::Pack);
			Press({EKeys::Three});
			return false;
		case 33:
			Test.TestTrue(TEXT("Three turns to the journal"), Page().Kind == EVaultPage::Journal);
			Press({EKeys::J});
			return false;
		case 34:
			Test.TestFalse(TEXT("J closes it"), Hero->HasMenu());
			Press({EKeys::Escape});
			return false;
		case 35:
			ClickRow(TEXT("Resume"));
			Test.TestFalse(TEXT("The world goes on"), World->IsPaused() || Hero->HasMenu());
			return true;
		default:
			return true;
		}
	}
	FString Told;
	void ClickRow(const TCHAR* Label) const
	{
		Click(EVaultTouch::Row, Page().Rows.IndexOfByKey(FString(Label)));
	}
	void UseStation(const TCHAR* Output) const
	{
		for (TActorIterator<AVaultWorkstation> Station(World); Station; ++Station)
		{
			Station->Use(*Hero);
			if (Page().Rows.Contains(Output))
				return;
			Hero->CloseMenu();
		}
		Test.AddError(FString(TEXT("Nowhere to make ")) + Output);
	}
	// A pack with a second row, and points to spend.
	void Equip() const
	{
		auto Record = Hero->CaptureRecord();
		Record.Name = TEXT("Wilhelmina Frances");
		Record.Experience.XP = 440;
		Record.Experience.Pending = 3;
		Record.Pack.Owned.Reset();
		for (const TCHAR* Item : {TEXT("IronSword"), TEXT("Axe"), TEXT("Shield"), TEXT("Dagger"),
		                          TEXT("Potion"), TEXT("RootDraught"), TEXT("Journal"), TEXT("LeatherArmour"),
		                          TEXT("FerryFitting"), TEXT("IronIngot")})
			Record.Pack.Owned.Add({FName(Item), Item, UVaultInventory::FindItem(Item)->bStackable ? 3 : 1});
		Record.Pack.Equipped = TEXT("IronSword");
		Record.Pack.Body = TEXT("LeatherArmour");
		Record.Pack.Selected = 0;
		Record.Pack.Marks = 34;
		Record.Health = 63;
		Hero->RestoreRecord(Record);
	}
	void See(const TCHAR* Name)
	{
		FTitleWalk::Look(TEXT("Menus"), Name);
	}
	const FVaultTouch* Find(EVaultTouch Kind, int32 Index = 0, int32 Section = INDEX_NONE) const
	{
		const auto* Place = HUD().AllTouches().FindByPredicate([&](const FVaultTouch& It) {
			return It.Kind == Kind && It.Index == Index && (Section == INDEX_NONE || It.Section == Section);
		});
		Test.TestTrue(FString::Printf(TEXT("Something to click at stage %d"), Stage),
		              Place && Place->Area.GetSize().GetMin() > 10);
		return Place;
	}
	void Click(EVaultTouch Kind, int32 Index = 0, int32 Section = INDEX_NONE) const
	{
		if (const auto* Place = Find(Kind, Index, Section))
			Hero->Click(FVaultTouch(*Place));
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMenusTest, "HollowVault.Menus",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMenusTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FMenus(*this));
	return true;
}
#endif
