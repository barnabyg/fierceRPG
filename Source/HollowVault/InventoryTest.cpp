#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHUD.h"
#include "VaultCharacter.h"
#include "VaultFrameTimes.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VaultTake.h"
#include "VaultTestInput.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "UnrealClient.h"

namespace
{
// Keep the ordinary pickup route intact. Show each real item at both pack sizes.
class FPortraitReview final : public IAutomationLatentCommand
{
public:
	FPortraitReview(FAutomationTestBase& InTest, FString& InTonic) : Test(InTest), Tonic(InTonic)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		auto* Inventory = Hero ? Hero->FindComponentByClass<UVaultInventory>() : nullptr;
		if (!Inventory || !HUD)
		{
			Test.AddError(TEXT("No playable pack"));
			return true;
		}
		static const FName Items[] = {TEXT("IronIngot"),    TEXT("Leather"),       TEXT("LeatherArmour"),
		                              TEXT("FerryFitting"), TEXT("PassengerRoll"), TEXT("Journal"),
		                              TEXT("Potion"),       TEXT("IronSword"),     TEXT("Sword"),
		                              TEXT("Namesake"),     TEXT("Dagger"),        TEXT("RootDraught"),
		                              TEXT("Axe"),          TEXT("Shield")};
		auto Tap = [Player](FKey Key) {
			SendVaultKey(Player, Key, true);
			SendVaultKey(Player, Key, false);
		};
		if (Phase <= EPhase::FinishReview)
			Frames.Sample(Phase <= EPhase::Collect ? 1 : 2);
		Take.Sample(Player);
		Reading.Sample(Player);
		if (World->TimeSeconds < Next)
			return false;
		Next = World->TimeSeconds + .3;
		auto Capture = [this](const FString& Name) {
			if (bStills)
				FScreenshotRequest::RequestScreenshot(Name + TEXT(".png"), false, false);
		};
		switch (Phase)
		{
		case EPhase::Open:
			if (FParse::Param(FCommandLine::Get(), TEXT("CompactPack")))
				Hero->AwardExperience(TEXT("Review"), FVaultExperience::Threshold);
			Take.Begin(TEXT("Pack"), 5);
			Tap(EKeys::Tab);
			Phase = EPhase::Empty;
			break;
		case EPhase::Empty: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Empty pack uses the compass"), Page.Pack && Page.Pack->Portrait.IsEmpty());
			Capture(TEXT("EmptyPack"));
			Phase = EPhase::Collect;
			break;
		}
		case EPhase::Collect:
			Tap(EKeys::Tab);
			for (FName Id : Items)
				Test.TestTrue(TEXT("Collect portrait sample"), Inventory->Collect({Id, Id, 1}));
			Tap(EKeys::Tab);
			Phase = EPhase::Inspect;
			break;
		case EPhase::Inspect: {
			const auto Page = HUD->MenuPage();
			const bool bCompact = FParse::Param(FCommandLine::Get(), TEXT("CompactPack"));
			Test.TestTrue(TEXT("Expected pack size"),
			              Page.Pack && (Page.Pack->UnspentPoints > 0) == bCompact);
			const auto* Item = UVaultInventory::FindItem(Items[Index]);
			if (!Item || !Page.Pack || Page.Pack->Item != Item->Label)
			{
				Test.AddError(FString::Printf(TEXT("Expected pack selection %s"), *Items[Index].ToString()));
				return true;
			}
			const FString& Path = Page.Pack->Portrait;
			const FString Check = FString::Printf(TEXT("%s has a distinct loadable portrait"), *Item->Label);
			Test.TestTrue(*Check,
			              !Path.IsEmpty() && !Seen.Contains(Path) && LoadObject<UTexture2D>(nullptr, *Path));
			Seen.Add(Path);
			if (Items[Index] == TEXT("Journal"))
				BookPath = Path;
			if (Items[Index] == TEXT("IronSword"))
				SwordPath = Path;

			Capture(TEXT("Pack") + Items[Index].ToString());
			Phase = EPhase::Advance;
			break;
		}
		case EPhase::Advance:
			Tap(EKeys::Down);
			if (Index + 1 == UE_ARRAY_COUNT(Items))
				Phase = EPhase::FinishReview;
			else
			{
				++Index;
				Phase = EPhase::Inspect;
			}
			break;
		case EPhase::FinishReview:
			Frames.Report(Test, TEXT("PackFrame"));
			if (FParse::Param(FCommandLine::Get(), TEXT("ProfileVault")))
			{
				Tap(EKeys::Escape);
				return true;
			}
			Phase = EPhase::Seek;
			break;
		case EPhase::Seek:
			if (Index < 2)
			{
				Test.AddError(TEXT("Expected the journal and tonic before the iron sword"));
				return true;
			}
			if (Items[Index] == TEXT("IronSword"))
			{
				const auto Page = HUD->MenuPage();
				if (!Test.TestTrue(TEXT("Sword portrait before fallback"),
				                   Page.Pack && Page.Pack->Item == TEXT("Iron sword") &&
				                       Page.Pack->Portrait == SwordPath &&
				                       HUD->ResolvePackPortrait(Page.Pack->Portrait)))
					return true;
				// The isolated test restores the tonic even on early exit.
				Unassigned.Emplace(Tonic, FString());
				if (bTransitions)
					Reading.Begin(TEXT("Reading"), 3);
				Phase = EPhase::Fallback;
			}
			Tap(EKeys::Up);
			--Index;
			break;
		case EPhase::Fallback: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Unillustrated tonic replaces the sword with the compass"),
			              Page.Pack && Page.Pack->Item == TEXT("Rowan tonic") &&
			                  Page.Pack->Portrait.IsEmpty() &&
			                  !HUD->ResolvePackPortrait(Page.Pack->Portrait));
			if (bTransitions)
				Capture(TEXT("PackFallback"));
			Phase = EPhase::SelectBook;
			break;
		}
		case EPhase::SelectBook:
			Tap(EKeys::Up);
			--Index;
			Phase = EPhase::Read;
			break;
		case EPhase::Read: {
			Unassigned.Reset();
			const auto Page = HUD->MenuPage();
			if (!Test.TestTrue(
			        TEXT("Journal selected after compass"),
			        Page.Pack && Page.Selected == Index && Page.Pack->Item == TEXT("Field journal") &&
			            Page.Pack->Portrait == BookPath && HUD->ResolvePackPortrait(Page.Pack->Portrait)))
				return true;
			Tap(EKeys::Enter);
			Phase = EPhase::Reading;
			break;
		}
		case EPhase::Reading: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Reading replaces the pack"), !Page.Pack && Page.Kind == EVaultPage::Reading &&
			                                                     Page.Title == TEXT("Field journal") &&
			                                                     Page.Body.Contains(TEXT("left to right")));
			if (bTransitions)
				Capture(TEXT("PackReading"));
			Phase = EPhase::Back;
			break;
		}
		case EPhase::Back:
			Tap(EKeys::Escape);
			Phase = EPhase::Returned;
			break;
		case EPhase::Returned: {
			const auto Page = HUD->MenuPage();
			Test.TestTrue(TEXT("Back restores the selected journal and portrait"),
			              Page.Pack && Page.Selected == Index && Page.Pack->Item == TEXT("Field journal") &&
			                  Page.Pack->Portrait == BookPath &&
			                  HUD->ResolvePackPortrait(Page.Pack->Portrait));
			if (bTransitions)
				Capture(TEXT("PackReturned"));
			Phase = EPhase::Close;
			break;
		}
		case EPhase::Close:
			if (Reading.Recording())
				return false;
			Tap(EKeys::Escape);
			return true;
		}
		return false;
	}

private:
	FAutomationTestBase& Test;
	FString& Tonic;
	TOptional<TGuardValue<FString>> Unassigned;
	FString BookPath, SwordPath;
	FVaultFrameTimes Frames;
	TSet<FString> Seen;
	FVaultTake Take;
	enum class EPhase
	{
		Open,
		Empty,
		Collect,
		Inspect,
		Advance,
		FinishReview,
		Seek,
		Fallback,
		SelectBook,
		Read,
		Reading,
		Back,
		Returned,
		Close
	};
	EPhase Phase = EPhase::Open;
	int32 Index = 0;
	FVaultTake Reading;
	const bool bTransitions = FParse::Param(FCommandLine::Get(), TEXT("PackTransitions"));
	double Next = 0;
	const bool bStills = FParse::Param(FCommandLine::Get(), TEXT("CaptureInventory"));
};

class FCollectSupplies final : public IAutomationLatentCommand
{
public:
	explicit FCollectSupplies(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		auto* World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		auto* HUD = Player ? Cast<AVaultHUD>(Player->GetHUD()) : nullptr;
		if (!HUD || !Player->GetPawn())
		{
			Test.AddError(TEXT("No playable HUD"));
			return true;
		}
		Take.Sample(Player);
		if (World->GetTimeSeconds() < Next)
		{
			// Sample both sides of the reversal for visual review without asserting exact poses.
			if ((Stage == 55 || Stage == 56) && World->GetTimeSeconds() >= NextFrame &&
			    FParse::Param(FCommandLine::Get(), TEXT("CaptureInventory")))
			{
				FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Reverse%02d.png"), Frame++),
				                                      false, false);
				NextFrame = World->GetTimeSeconds() + .08;
			}
			return false;
		}
		Next = World->GetTimeSeconds() + .15;
		auto Key = [Player](FKey Button, bool Down) { SendVaultKey(Player, Button, Down); };
		auto Tap = [&](FKey Button) {
			Key(Button, true);
			Key(Button, false);
		};
		const auto Page = HUD->MenuPage();
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		auto Aim = [&](FVector Point) { Player->SetControlRotation((Point - Eye).Rotation()); };
		auto Mouse = [&]() {
			Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, EKeys::MouseX, 60.f,
			                                    World->DeltaTimeSeconds, 1, FPlatformTime::Cycles64()));
		};
		auto Capture = [](const TCHAR* Name) {
			if (FParse::Param(FCommandLine::Get(), TEXT("CaptureInventory")))
				FScreenshotRequest::RequestScreenshot(Name, false, false);
		};
		const FString Prompt = HUD->InteractionPrompt();
		Test.AddInfo(FString::Printf(TEXT("Stage %d eye %s prompt '%s' body '%s'"), Stage, *Eye.ToString(),
		                             *Prompt, *Page.Body));
		switch (Stage++)
		{
		case 0:
			Tap(EKeys::R); // Empty pack.
			Tap(EKeys::Tab);
			break;
		case 1:
			Test.TestEqual(TEXT("Tab opens inventory"), Page.Title, FString(TEXT("Inventory")));
			Test.TestTrue(TEXT("Fresh pack carries ten marks"),
			              Page.Pack && Page.Pack->Purse == TEXT("10 marks"));
			Test.TestTrue(TEXT("Empty pack explains itself"),
			              Page.Rows.IsEmpty() && Page.Body.Contains(TEXT("empty")));
			Tap(EKeys::Down);
			Tap(EKeys::E);
			Tap(EKeys::Escape);
			break;
		case 2:
			Take.Begin(TEXT("Supplies"), 11);
			Test.TestTrue(TEXT("Escape dismisses"), Page.Title.IsEmpty());
			Key(EKeys::W, true);
			Next += 2.04;
			break;
		case 3:
			Key(EKeys::W, false);
			Key(EKeys::A, true);
			Next += .27;
			break;
		case 4:
			Key(EKeys::A, false);
			break;
		case 5:
			Aim({572, -220, 81});
			Next += .8;
			break;
		case 6:
			Test.TestEqual(TEXT("Journal in reach"), Prompt, FString(TEXT("[E] Take Field journal")));
			Capture(TEXT("Supplies.png"));
			break;
		case 7:
			Tap(EKeys::Tab);
			break;
		case 8:
			Start = Eye;
			Facing = Look;
			Test.TestTrue(TEXT("Menu hides prompt"), Prompt.IsEmpty());
			Key(EKeys::W, true);
			Mouse();
			Tap(EKeys::SpaceBar);
			Tap(EKeys::E);
			break;
		case 9:
			Test.TestTrue(TEXT("Menu blocks movement and look"),
			              Eye.Equals(Start, 1) && Look.Equals(Facing, .1));
			Key(EKeys::W, false);
			Tap(EKeys::Escape);
			break;
		case 10:
			Test.TestTrue(TEXT("Journal still available"), Prompt.Contains(TEXT("Field journal")));
			Tap(EKeys::E);
			break;
		case 11:
			Test.TestTrue(TEXT("Taken journal disappears"), Prompt.IsEmpty());
			Tap(EKeys::E);
			break;
		case 12:
			Tap(EKeys::Tab);
			break;
		case 13:
			Test.TestTrue(TEXT("Reopening the pack preserves ten marks"),
			              Page.Pack && Page.Pack->Purse == TEXT("10 marks"));
			Test.TestTrue(TEXT("Repeated use collected one readable journal"),
			              Page.Rows.Num() == 1 && Page.Rows[0] == TEXT("Field journal   x1") &&
			                  Page.Body.Contains(TEXT("mural")));
			Tap(EKeys::Escape);
			break;
		case 14:
			Aim({629, -220, 86});
			break;
		case 15:
			Test.TestTrue(TEXT("Tonic in reach"), Prompt.Contains(TEXT("Rowan tonic")));
			Tap(EKeys::Tab);
			break;
		case 16:
			Test.TestTrue(TEXT("Pack offers reading"),
			              Page.Help.Contains(FVaultBinding{TEXT("E / Enter"), TEXT("Read")}));
			Tap(EKeys::Enter);
			break;
		case 17:
			Test.TestTrue(TEXT("Journal explains mural order"),
			              Page.Title == TEXT("Field journal") && Page.Body.Contains(TEXT("left to right")) &&
			                  Page.Body.Contains(TEXT("stone")));
			Capture(TEXT("Journal.png"));
			break;
		case 18:
			Tap(EKeys::E);
			Tap(EKeys::Escape);
			break;
		case 19:
			Test.TestTrue(TEXT("Back keeps one copy"), Page.Title == TEXT("Inventory") &&
			                                               Page.Rows.Num() == 1 &&
			                                               Page.Rows[0] == TEXT("Field journal   x1"));
			Tap(EKeys::E);
			break;
		case 20:
			Test.TestEqual(TEXT("Can reread"), Page.Title, FString(TEXT("Field journal")));
			Tap(EKeys::Escape);
			Tap(EKeys::Tab);
			break;
		case 21:
			Test.TestTrue(TEXT("Reading left tonic untouched"), Prompt.Contains(TEXT("Rowan tonic")));
			Tap(EKeys::E);
			break;
		case 22:
			Aim({610, -254, 81});
			break;
		case 23:
			Test.TestTrue(TEXT("Sword in reach"), Prompt.Contains(TEXT("Sunbrand")));
			Tap(EKeys::E);
			break;
		case 24:
			Tap(EKeys::Tab);
			break;
		case 25:
			Test.TestEqual(TEXT("Three distinct pickups"), Page.Rows.Num(), 3);
			Capture(TEXT("Inventory.png"));
			break;
		case 26:
			Capture(TEXT("TonicPack.png"));
			Tap(EKeys::Down);
			break;
		case 27:
			Test.TestTrue(TEXT("Inspect tonic"), Page.Selected == 1 && Page.Rows.IsValidIndex(1) &&
			                                         Page.Rows[1] == TEXT("Rowan tonic   x1") &&
			                                         Page.Body.Contains(TEXT("berries")));
			Tap(EKeys::Down);
			break;
		case 28:
			Test.TestTrue(TEXT("Inspect sword"), Page.Selected == 2 && Page.Rows.IsValidIndex(2) &&
			                                         Page.Rows[2] == TEXT("Sunbrand   x1") &&
			                                         Page.Body.Contains(TEXT("silvered")));
			Tap(EKeys::Up);
			break;
		case 29:
			Test.TestEqual(TEXT("Up selects previous item"), Page.Selected, 1);
			Tap(EKeys::Tab);
			break;
		case 30:
			Test.TestTrue(TEXT("Tab dismisses"), Page.Title.IsEmpty());
			Aim({665, -220, 81});
			break;
		case 31:
			Test.TestTrue(TEXT("Second book in reach"), Prompt.Contains(TEXT("Watch ledger")));
			Tap(EKeys::E);
			break;
		case 32:
			Tap(EKeys::Tab);
			break;
		case 33:
			Tap(EKeys::Down);
			break;
		case 34:
			Tap(EKeys::Down);
			break;
		case 35:
			Tap(EKeys::Enter);
			break;
		case 36:
			Test.TestTrue(TEXT("Ledger opens at first entry"), Page.Body.Contains(TEXT("First bell")));
			Tap(EKeys::Down);
			break;
		case 37:
			Test.TestTrue(TEXT("Long middle entry"), Page.Body.Contains(TEXT("under the floor")));
			Capture(TEXT("Ledger.png"));
			break;
		case 38:
			Tap(EKeys::Down);
			break;
		case 39:
			Test.TestTrue(TEXT("Final entry"), Page.Body.Contains(TEXT("Last bell")));
			Tap(EKeys::Up);
			break;
		case 40:
			Test.TestTrue(TEXT("Turn back"), Page.Body.Contains(TEXT("Second bell")));
			Tap(EKeys::Tab);
			break;
		case 41:
			Test.TestTrue(TEXT("Tab restores same selection"),
			              Page.Title == TEXT("Inventory") && Page.Selected == 3);
			Tap(EKeys::Tab);
			break;
		case 42:
			Start = Eye;
			Facing = Look;
			Mouse();
			Key(EKeys::S, true);
			Next += .3;
			break;
		case 43:
			Key(EKeys::S, false);
			Test.TestTrue(TEXT("Movement resumes"), FVector::Dist(Eye, Start) > 30);
			Test.TestTrue(TEXT("Look resumes"), !Facing.Equals(Look, .1));
			Tap(EKeys::Tab);
			break;
		case 44:
			Tap(EKeys::Up);
			break;
		case 45:
			Test.TestTrue(TEXT("Owned equipment offers selection"),
			              Page.Help.Contains(FVaultBinding{TEXT("E / Enter"), TEXT("Equip")}));
			Tap(EKeys::Enter);
			break;
		case 46:
			Test.TestTrue(TEXT("Equipped and stowed"), Page.Body.Contains(TEXT("Stowed")));
			Tap(EKeys::R);
			Next += .8;
			break;
		case 47:
			Test.TestTrue(TEXT("Pack blocks draw"), Page.Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Escape);
			break;
		case 48:
			Aim({850, -145, 116});
			Tap(EKeys::R);
			Next += .25;
			break;
		case 49:
			Capture(TEXT("Rising.png"));
			Next += .85;
			break;
		case 50:
			Capture(TEXT("Ready.png"));
			break;
		case 51:
			Tap(EKeys::Tab);
			break;
		case 52:
			Test.TestTrue(TEXT("R draws selected item"), Page.Body.Contains(TEXT("Drawn")));
			Tap(EKeys::Escape);
			break;
		case 53:
			Key(EKeys::W, true);
			Next += .3;
			break;
		case 54:
			Capture(TEXT("Stride.png"));
			Key(EKeys::W, false);
			Tap(EKeys::R);
			Next += .15;
			break;
		case 55:
			Tap(EKeys::R);
			Next += .8;
			break;
		case 56:
			Tap(EKeys::Tab);
			break;
		case 57:
			Test.TestTrue(TEXT("Reversing a stow returns to drawn"), Page.Body.Contains(TEXT("Drawn")));
			Tap(EKeys::Escape);
			break;
		case 58:
			Player->SetControlRotation(FRotator::ZeroRotator);
			Key(EKeys::D, true);
			Next += .11;
			break;
		case 59:
			Key(EKeys::D, false);
			Key(EKeys::W, true);
			Next += 4;
			break;
		case 60:
			Key(EKeys::W, false);
			Capture(TEXT("Close.png"));
			break;
		case 61:
			Tap(EKeys::R);
			Next += .8;
			break;
		case 62:
			Capture(TEXT("Stowed.png"));
			break;
		case 63:
			Tap(EKeys::Tab);
			break;
		case 64:
			Test.TestTrue(TEXT("Stowed item stays equipped"), Page.Body.Contains(TEXT("Stowed")));
			Tap(EKeys::Left);
			break;
		case 65:
			Test.TestTrue(TEXT("Previous category wraps to equipped sword"),
			              Page.Pack && Page.Pack->Filter == TEXT("Equipment") && Page.Rows.Num() == 1 &&
			                  Page.Pack->Item == TEXT("Sunbrand") &&
			                  Page.Pack->Attribute.Contains(TEXT("20")));
			Capture(TEXT("PackEquipment.png"));
			Tap(EKeys::Right);
			break;
		case 66:
			Test.TestTrue(TEXT("All items preserves selected stack"),
			              Page.Pack && Page.Rows.Num() == 4 && Page.Selected == 2);
			Tap(EKeys::Right);
			break;
		case 67:
			Test.TestTrue(TEXT("Writing category lists both books"),
			              Page.Pack && Page.Pack->Filter == TEXT("Writings") && Page.Rows.Num() == 2);
			Tap(EKeys::Down);
			break;
		case 68:
			Tap(EKeys::Enter);
			break;
		case 69:
			Test.TestTrue(TEXT("Filtered row opens the selected ledger"),
			              Page.Body.Contains(TEXT("First bell")));
			Tap(EKeys::Tab);
			break;
		default:
			Test.TestTrue(TEXT("Reader returns to the same filtered row"),
			              Page.Pack && Page.Pack->Item == TEXT("Watch ledger") && Page.Selected == 1);
			Tap(EKeys::Escape);
			return true;
		}
		return false;
	}

private:
	FVaultTake Take;
	FAutomationTestBase& Test;
	FVector Start = FVector::ZeroVector;
	FRotator Facing = FRotator::ZeroRotator;
	int Stage = 0;
	double Next = 0;
	double NextFrame = 0;
	int32 Frame = 0;
};
} // namespace
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FInventoryTest, "HollowVault.Inventory",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FInventoryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FCollectSupplies(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FPackArtTest, "HollowVault.PackArt",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FPackArtTest::RunTest(const FString&)
{
	auto* Tonic = GetMutableDefault<UVaultInventory>()->Items.FindByPredicate(
	    [](const FVaultItem& Item) { return Item.Id == TEXT("Potion"); });
	if (!TestNotNull(TEXT("Tonic fixture"), Tonic))
		return false;
	ADD_LATENT_AUTOMATION_COMMAND(FPortraitReview(*this, Tonic->Portrait));
	return true;
}
#endif
