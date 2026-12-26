#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultDeparture.h"
#include "VaultGameMode.h"
#include "VaultHUD.h"
#include "VaultPickup.h"
#include "VaultSave.h"
#include "VaultSavedGame.h"
#include "VaultStableId.h"
#include "VaultTestInput.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/FileManager.h"
#include "Containers/Ticker.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Paths.h"

namespace
{
using EStatus = EVaultSaveStatus;
const FName AutosaveFlask(TEXT("Barrow.Camp.Flask"));
const FName AutosaveJournal(TEXT("Barrow.Camp.Journal"));
const FName AutosaveRelic(TEXT("Barrow.Treasury.Namesake"));

using VaultSaved::FSavedGame;

class FAutosaveWalk final : public FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			Test.TestEqual(TEXT("A new character saves at once"), Files(TEXT("*.save")).Num(), 1);
			SavedAt(TEXT("New character"), TEXT("Hollowmere.Arrival"));
			First = LastId();
			StandsAt({-4000, 0, 300}, 0);
			Test.TestFalse(TEXT("A new character sees the hints"), HUD().MenuPage().Exploration.IsEmpty());
			Tap(EKeys::Escape);
			break;
		case 1:
			Tap(EKeys::Q);
			break;
		case 2:
			Test.TestTrue(TEXT("The quit prompt says when and where the game last saved"),
			              Body().Contains(TEXT("last saved less than a minute ago")) &&
			                  Body().Contains(TEXT("the edge of Hollowmere")));
			Test.TestFalse(TEXT("The quit prompt no longer warns of lost progress"),
			               Body().Contains(TEXT("lost")));
			Tap(EKeys::Escape);
			break;
		case 3:
			Tap(EKeys::Escape);
			break;
		case 4:
			GoTo(InArch);
			break;
		case 5:
			Test.TestEqual(TEXT("Standing in the arch does not save"), LastPlace(),
			               FName(TEXT("Hollowmere.Arrival")));
			GoTo(BeyondArch);
			break;
		case 6:
			SavedAt(TEXT("Leaving Hollowmere"), TEXT("Hollowmere.SunArch"));
			Before = Bytes(Store.CurrentPath(First));
			break;
		case 7:
			// Step back and forth across the sill.
			GoTo((Loiter % 2) != 0 ? BeyondArch : InArch);
			if (++Loiter < 8)
				--Stage;
			break;
		case 8:
			Test.TestTrue(TEXT("Loitering at the arch does not save again"),
			              Bytes(Store.CurrentPath(First)) == Before);
			// Stand at the camp table to take the tonic with E.
			GoTo({629, -120, 90});
			break;
		case 9:
			Test.TestFalse(TEXT("The hints stay until the first use of E"), Hero->HasInteracted());
			LookAt(Get<AVaultPickup>(AutosaveFlask).GetActorLocation() + FVector(0, 0, 8));
			Wait(.1);
			break;
		case 10:
			Tap(EKeys::E);
			Wait(.1);
			break;
		case 11:
			Test.TestTrue(TEXT("The first use of E ends the hints"), Hero->HasInteracted());
			Hero->AwardExperience(TEXT("Test.Award"), 60);
			break;
		case 12:
			// Come and go. Every return saves, and nothing multiplies.
			GoTo((Crossing % 2) != 0 ? BeyondArch : Square);
			if (++Crossing < 7)
				--Stage;
			break;
		case 13:
			SavedAt(TEXT("Entering Hollowmere"), TEXT("Hollowmere.Square"));
			CheckGoods();
			Hero->Discover(TEXT("Test.Unsaved"));
			Hero->Hurt(1000);
			Wait(.1);
			break;
		case 14:
			Test.TestEqual(TEXT("Defeat offers the village save"), HUD().InteractionPrompt(),
			               FString(TEXT("[Enter] Retry from the Hollowmere square")));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 15:
			StandsAt({-1570, 0, 300}, 180);
			SavedAt(TEXT("Retry in Hollowmere"), TEXT("Hollowmere.Square"));
			Test.TestFalse(TEXT("Retry forgets what came after the save"),
			               Hero->HasDiscovered(TEXT("Test.Unsaved")));
			CheckGoods();
			Hero->AwardExperience(TEXT("Test.Award"), 60);
			Test.TestEqual(TEXT("An award is given once"), Hero->Experience().XP, 60);
			GoTo(BeyondArch);
			break;
		case 16:
			Reach(TEXT("Barrow.Cistern"));
			break;
		case 17:
			SavedAt(TEXT("First checkpoint"), TEXT("Barrow.Cistern"));
			GoTo(Square);
			break;
		case 18:
			SavedAt(TEXT("Home from the dungeon"), TEXT("Hollowmere.Square"));
			Reach(TEXT("Barrow.Cistern"));
			break;
		case 19:
			SavedAt(TEXT("The checkpoint counts again after the village"), TEXT("Barrow.Cistern"));
			Hero->Hurt(1000);
			Wait(.1);
			break;
		case 20:
			Test.TestEqual(TEXT("Defeat offers the checkpoint again"), HUD().InteractionPrompt(),
			               FString(TEXT("[Enter] Retry from Bell Cistern")));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 21:
			if (Visit == 0)
				StandsAt({3100, 0, 0}, 0);
			Follow();
			break;
		case 22:
			// The relic home, with the last ferry unfinished.
			Get<AVaultPickup>(AutosaveRelic).Use(*Hero);
			GoTo({10030, 0, 100});
			break;
		case 23:
			SavedAt(TEXT("Home through the double gate"), TEXT("Hollowmere.Square"));
			StandsAt({-1570, 0, 300}, 180);
			Well().Use(*Hero);
			Test.TestEqual(TEXT("The well's question does not save"), LastPlace(),
			               FName(TEXT("Hollowmere.Square")));
			Well().Select(1);
			Well().Confirm();
			SavedAt(TEXT("The ending"), TEXT("Hollowmere.Well"));
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Saved = Hero->LastSnapshot();
			Reload();
			break;
		case 24:
			Test.TestTrue(TEXT("The last character carries on"), Hero->LastSnapshot() == Saved);
			StandsAt({-2650, 0, 300}, 90);
			Test.TestEqual(TEXT("The relic has left the pack"), Carried(TEXT("Namesake")), 0);
			Test.TestFalse(TEXT("The relic is not back on its seat"),
			               Get<AVaultPickup>(AutosaveRelic).Offer().bAvailable);
			CheckGoods(110);
			Test.TestTrue(TEXT("The hints stay away"), HUD().MenuPage().Exploration.IsEmpty());
			Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
			Test.TestEqual(TEXT("Resuming makes no new character"), Files(TEXT("*.save")).Num(), 1);
			GoTo(BeyondArch);
			break;
		case 25:
			SavedAt(TEXT("Leaving after the ending"), TEXT("Hollowmere.SunArch"));
			Saved = Hero->LastSnapshot();
			BlockSaves();
			GoTo(Square);
			break;
		case 26:
			Test.TestEqual(TEXT("A failed save still moves the return point"), LastPlace(),
			               FName(TEXT("Hollowmere.Square")));
			Test.TestTrue(TEXT("The earlier save is still good"), Store.Read(First).Snapshot == Saved);
			Test.TestEqual(TEXT("The player is told"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			Hero->Discover(TEXT("Test.Later"));
			Tap(EKeys::Escape);
			break;
		case 27:
			Tap(EKeys::Q);
			break;
		case 28:
			Test.TestTrue(TEXT("The quit prompt admits the failure and gives the last good save"),
			              Body().Contains(TEXT("could not be saved")) &&
			                  Body().Contains(TEXT("at the sun arch")));
			Tap(EKeys::Escape);
			break;
		case 29:
			Tap(EKeys::Escape);
			// Long enough to try again, and fail again.
			Wait(12);
			break;
		case 30:
			Test.TestEqual(TEXT("Failing again does not repeat the message"), HUD().CombatPrompt(),
			               FString());
			Test.TestTrue(TEXT("The earlier save is still there"), Store.Read(First).Snapshot == Saved);
			UnblockSaves();
			break;
		case 31:
			// Stand still until the game tries again.
			if (HUD().CombatPrompt() != TEXT("Game saved") && ++Tries < 150)
			{
				Wait(.1);
				--Stage;
				break;
			}
			Test.TestEqual(TEXT("The player learns that it worked"), HUD().CombatPrompt(),
			               FString(TEXT("Game saved")));
			SavedAt(TEXT("The same save reaches the disk"), TEXT("Hollowmere.Square"));
			Test.TestFalse(TEXT("With nothing newer in it"),
			               Hero->LastSnapshot().Character.Discoveries.Contains(TEXT("Test.Later")));
			BlockSaves();
			GoTo(BeyondArch);
			break;
		case 32:
			UnblockSaves();
			Tap(EKeys::Escape);
			break;
		case 33:
			Tap(EKeys::Q);
			break;
		case 34:
			Test.TestTrue(TEXT("Asking to quit tries again"), !Body().Contains(TEXT("could not be saved")) &&
			                                                      Body().Contains(TEXT("at the sun arch")));
			SavedAt(TEXT("Before quitting"), TEXT("Hollowmere.SunArch"));
			Tap(EKeys::Escape);
			break;
		case 35:
			Tap(EKeys::Escape);
			BlockSaves();
			break;
		case 36:
			GoTo(Square);
			break;
		case 37:
			Test.TestEqual(TEXT("This save fails too"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			UnblockSaves();
			Reload();
			break;
		case 38:
			SavedAt(TEXT("Closing the world tries one last time"), TEXT("Hollowmere.Square"));
			GoTo(BeyondArch);
			break;
		case 39:
			SavedAt(TEXT("The next save works"), TEXT("Hollowmere.SunArch"));
			Test.TestEqual(TEXT("The game says so"), HUD().CombatPrompt(), FString(TEXT("Game saved")));
			// Another program holds the latest save open.
			Saved = Hero->LastSnapshot();
			Before = Bytes(Store.CurrentPath(First));
			Held = VaultSaved::Hold(Store.CurrentPath(First));
			Reload();
			break;
		case 40:
			Test.TestEqual(TEXT("The player learns that the save cannot be read"), HUD().MenuPage().Title,
			               FString(TEXT("Your save cannot be read")));
			Test.TestTrue(TEXT("Nothing is loaded in its place"), LastPlace().IsNone());
			Tap(EKeys::Enter);
			break;
		case 41:
			Test.TestEqual(TEXT("Trying too soon asks again"), HUD().MenuPage().Title,
			               FString(TEXT("Your save cannot be read")));
			Held.Reset();
			Test.TestTrue(TEXT("The save is untouched"), Bytes(Store.CurrentPath(First)) == Before);
			Tap(EKeys::Enter);
			break;
		case 42:
			Test.TestFalse(TEXT("Trying again carries on"), Hero->HasMenu());
			Test.TestTrue(TEXT("The latest save is loaded"), Hero->LastSnapshot() == Saved);
			StandsAt({-1350, 0, 300}, 0);
			// Damage the latest save.
			Saved = Backup(First);
			Spoil(Store.CurrentPath(First));
			Reload();
			break;
		case 43:
			Test.TestEqual(TEXT("The player learns that an earlier save was used"), HUD().MenuPage().Title,
			               FString(TEXT("An earlier save was used")));
			Test.TestTrue(TEXT("The earlier save is loaded"), Hero->LastSnapshot() == Saved);
			Tap(EKeys::Enter);
			break;
		case 44:
			Test.TestFalse(TEXT("The player can carry on"), Hero->HasMenu());
			// Carrying on wrote a good save in place of the damaged one.
			Test.TestTrue(TEXT("The save is good again"), Store.Read(First).Snapshot == Saved);
			Spoil(Store.CurrentPath(First));
			Spoil(Store.BackupPath(First));
			Before = Bytes(Store.CurrentPath(First));
			Reload();
			break;
		case 45:
			if (!Refused(TEXT("damaged"), First))
			{
				--Stage;
				break;
			}
			Test.TestTrue(TEXT("The damaged file is kept"), Bytes(Store.CurrentPath(First)) == Before);
			Second = LastId();
			// A wrong clock must not bring back the character who cannot be opened.
			for (const FString& Path : {Store.CurrentPath(First), Store.BackupPath(First)})
				Test.TestTrue(TEXT("Date a file in the future"),
				              IFileManager::Get().SetTimeStamp(*Path, Future));
			MakeLater(Store.CurrentPath(Second));
			Before = Bytes(Store.CurrentPath(Second));
			Reload();
			break;
		case 46:
			if (!Refused(TEXT("later version"), Second))
			{
				--Stage;
				break;
			}
			Test.TestTrue(TEXT("The later file is kept"), Bytes(Store.CurrentPath(Second)) == Before);
			// Nor one who can.
			Test.TestTrue(
			    TEXT("Save the first character in the future"),
			    FFileHelper::SaveArrayToFile(VaultSave::Encode(Saved, Future), *Store.CurrentPath(First)));
			Second = LastId();
			Before = Bytes(Store.CurrentPath(Second));
			Reload();
			break;
		case 47:
			Test.TestEqual(TEXT("The new character carries on"), LastId(), Second);
			Test.TestEqual(TEXT("Three characters so far"), Files(TEXT("*.save")).Num(), 3);
			FCommandLine::Append(TEXT(" -NewGame"));
			// Carrying on wrote their save again.
			Before = Bytes(Store.CurrentPath(Second));
			// The record of who was played last cannot be replaced.
			Held = VaultSaved::Hold(Store.LastPlayedPath());
			Reload();
			break;
		case 48:
			Held.Reset();
			Test.TestEqual(TEXT("The launch option starts a new character"), LastPlace(),
			               FName(TEXT("Hollowmere.Arrival")));
			Test.TestEqual(TEXT("The next launch would still choose the other character"), LastId(), Second);
			Test.TestEqual(TEXT("The player is told"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			GoTo(BeyondArch);
			break;
		default:
			SavedAt(TEXT("The next save records the new character"), TEXT("Hollowmere.SunArch"));
			Test.TestNotEqual(TEXT("The new character has a new ID"), LastId(), Second);
			Test.TestEqual(TEXT("Every character keeps their files"), Files(TEXT("*.save")).Num(), 4);
			Test.TestTrue(TEXT("The other save is untouched"), Bytes(Store.CurrentPath(Second)) == Before);
			Test.TestEqual(TEXT("The new character has nothing"), Carried(TEXT("Potion")), 0);
			Test.TestFalse(TEXT("The new character sees the hints"), HUD().MenuPage().Exploration.IsEmpty());
			return true;
		}
		return false;
	}
	// Both quest orders, with trips home between the checkpoints. Repeats its stage until it is done.
	void Follow()
	{
		struct FVisit
		{
			const TCHAR* Go;
			const TCHAR* Expected;
			const TCHAR* Learn = nullptr;
		};
		static const FVisit Visits[] = {
		    // The keeper first. The Belfry has nothing new to save until both leads are known.
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry")},
		    {TEXT("Barrow.Keeper"), TEXT("Barrow.Keeper")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Keeper"), TEXT("Leads")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.Return")},
		    {TEXT("Home"), TEXT("Hollowmere.Square")},
		    // Then the Belfry first, with the leads in hand.
		    {TEXT("Barrow.Cistern"), TEXT("Barrow.Cistern")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.WithLeads")},
		    {TEXT("Barrow.Keeper"), TEXT("Barrow.Keeper")},
		    {TEXT("Barrow.Cistern"), TEXT("Barrow.Keeper")},
		    {TEXT("Home"), TEXT("Hollowmere.Square")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.WithLeads")},
		};
		if (Visit > 0)
		{
			const auto& Last = Visits[Visit - 1];
			SavedAt(*FString::Printf(TEXT("Visit %d"), Visit), Last.Expected);
			if (Last.Learn)
			{
				Hero->Discover(VaultBelfry::Tally);
				Hero->Discover(VaultBelfry::Lesson);
				Hero->FindComponentByClass<UVaultInventory>()->Collect(
				    {TEXT("Ferry.Roll"), TEXT("PassengerRoll"), 1});
			}
		}
		if (Visit == UE_ARRAY_COUNT(Visits))
			return;
		const FString Go = Visits[Visit++].Go;
		if (Go == TEXT("Home"))
			GoTo(Square);
		else
			Reach(FName(*Go));
		--Stage;
	}
	// The save cannot be opened. Read the page, then start again under a new ID.
	// True once that is done. Until then its stage repeats.
	bool Refused(const TCHAR* Reason, const FGuid& Old)
	{
		if (!bAnswered)
		{
			const auto Page = HUD().MenuPage();
			Test.TestEqual(TEXT("The player learns that the save cannot be opened"), Page.Title,
			               FString(TEXT("Your save cannot be opened")));
			Test.TestTrue(FString(TEXT("The page explains: ")) + Reason, Page.Body.Contains(Reason));
			Characters = Files(TEXT("*.save")).Num();
			Test.TestTrue(TEXT("Nothing is saved before the player decides"),
			              LastPlace().IsNone() && LastId() == Old);
			bAnswered = true;
			Tap(EKeys::Enter);
			return false;
		}
		// Back at the title screen, choose a new character.
		if (HUD().MenuPage().Kind == EVaultPage::Title)
		{
			const auto Page = HUD().MenuPage();
			Tap(Page.Rows[Page.Selected] == TEXT("New character") ? EKeys::Enter : EKeys::Down);
			return false;
		}
		bAnswered = false;
		Test.TestFalse(TEXT("The page closes"), Hero->HasMenu());
		Test.TestEqual(TEXT("A new character is added"), Files(TEXT("*.save")).Num(), Characters + 1);
		Test.TestNotEqual(TEXT("They have an ID of their own"), LastId(), Old);
		SavedAt(TEXT("The new character starts"), TEXT("Hollowmere.Arrival"));
		Test.TestEqual(TEXT("They start with nothing"), Carried(TEXT("Potion")), 0);
		return true;
	}
	void CheckGoods(int32 XP = 60) const
	{
		Test.TestEqual(TEXT("One tonic"), Carried(TEXT("Potion")), 1);
		Test.TestFalse(TEXT("The tonic is not back on the table"),
		               Get<AVaultPickup>(AutosaveFlask).Offer().bAvailable);
		Test.TestEqual(TEXT("The purse is unchanged"), Hero->CaptureRecord().Pack.Marks, 10);
		Test.TestEqual(TEXT("The awards are unchanged"), Hero->Experience().XP, XP);
	}
	AVaultWell& Well() const
	{
		return **TActorIterator<AVaultWell>(World);
	}
	int32 Tries = 0, Loiter = 0, Crossing = 0, Visit = 0, Characters = 0;
	bool bAnswered = false;
	FGuid First, Second;
	TArray<uint8> Before;
	TUniquePtr<IFileHandle> Held;
	const FDateTime Future = FDateTime::UtcNow() + FTimespan::FromDays(400);
	FVaultSnapshot Saved;
};

// Game.ps1 launches the game three times with the same save folder. -Visit= says which launch this is. The
// player closes the window the first time, and leaves through the title screen the second.
class FRelaunch final : public FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		const bool bDone = ThisLaunch() == 1 ? Fail() : ThisLaunch() == 2 ? Resume() : Again();
		if (bDone || Test.HasAnyErrors())
			QuitAfterReport();
		return bDone;
	}
	// Quit as the player would, once the test has reported. Game.ps1 leaves that to this scenario.
	void QuitAfterReport() const
	{
		FTSTicker::GetCoreTicker().AddTicker(
		    FTickerDelegate::CreateLambda([Path = bObstructed ? Obstacle() : FString(),
		                                   bChosen = bChoseQuit && !Test.HasAnyErrors()](float) {
			    // Too late for the game to try again before it closes.
			    if (!Path.IsEmpty())
				    IFileManager::Get().DeleteDirectory(*Path);
			    if (bChosen)
			    {
				    auto* Now = GEngine->GetCurrentPlayWorld();
				    if (auto* Keys = Now ? Now->GetFirstPlayerController() : nullptr)
					    SendVaultKey(Keys, EKeys::Enter, true);
				    return false;
			    }
			    UKismetSystemLibrary::QuitGame(GEngine->GetCurrentPlayWorld(), nullptr, EQuitPreference::Quit,
			                                   false);
			    return false;
		    }),
		    2);
	}
	bool Fail()
	{
		switch (Stage++)
		{
		case 0:
			SavedAt(TEXT("First launch"), TEXT("Hollowmere.Arrival"));
			Get<AVaultPickup>(AutosaveFlask).Use(*Hero);
			BlockSaves();
			bObstructed = true;
			GoTo({3100, 0, 90});
			return false;
		default:
			Test.TestEqual(TEXT("Reach the cistern"), LastPlace(), FName(TEXT("Barrow.Cistern")));
			Test.TestEqual(TEXT("That save fails"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			// This comes after the save, so quitting forgets it.
			Get<AVaultPickup>(AutosaveJournal).Use(*Hero);
			Test.TestEqual(TEXT("Take the journal"), Carried(TEXT("Journal")), 1);
			return true;
		}
	}
	bool Resume()
	{
		switch (Stage++)
		{
		case 0:
			// Quitting made a last attempt at the save that failed.
			SavedAt(TEXT("The second launch carries on"), TEXT("Barrow.Cistern"));
			StandsAt({3100, 0, 0}, 0);
			Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
			Test.TestTrue(TEXT("A character who has yet to press E still sees the hints"),
			              HUD().MenuPage().Help.Contains(FVaultBinding{TEXT("Tab"), TEXT("Pack")}));
			Test.TestEqual(TEXT("The tonic is kept"), Carried(TEXT("Potion")), 1);
			Test.TestFalse(TEXT("The tonic is not back on the table"),
			               Get<AVaultPickup>(AutosaveFlask).Offer().bAvailable);
			Test.TestEqual(TEXT("The journal came after the save"), Carried(TEXT("Journal")), 0);
			Test.TestTrue(TEXT("The journal is back on the table"),
			              Get<AVaultPickup>(AutosaveJournal).Offer().bAvailable);
			SendVaultKey(Player, EKeys::W, true);
			Wait(1);
			return false;
		case 1:
			SendVaultKey(Player, EKeys::W, false);
			Test.TestTrue(TEXT("The player can walk on"), Hero->GetActorLocation().X > 3250);
			GoTo({-1600, 0, 400});
			return false;
		case 2:
			SavedAt(TEXT("The game goes on saving"), TEXT("Hollowmere.Square"));
			Tap(EKeys::Escape);
			return false;
		case 3:
			Tap(EKeys::Q);
			return false;
		case 4:
			Tap(EKeys::Q);
			Leave();
			return false;
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
			// Down to the last row.
			Test.TestEqual(TEXT("Quitting returns to the title"), HUD().MenuPage().Title,
			               FString(TEXT("The Hollow Vault")));
			Tap(EKeys::Down);
			return false;
		default: {
			const auto Page = HUD().MenuPage();
			bChoseQuit = Page.Rows.IsValidIndex(Page.Selected) && Page.Rows[Page.Selected] == TEXT("Quit");
			Test.TestTrue(TEXT("Quit is selected"), bChoseQuit);
			return true;
		}
		}
	}
	bool Again()
	{
		SavedAt(TEXT("The third launch carries on"), TEXT("Hollowmere.Square"));
		Test.TestEqual(TEXT("With the tonic"), Carried(TEXT("Potion")), 1);
		return true;
	}

	bool bObstructed = false, bChoseQuit = false;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAutosaveTest, "HollowVault.Autosave",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAutosaveTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FAutosaveWalk(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRelaunchTest, "HollowVault.Relaunch",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRelaunchTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FRelaunch(*this));
	return true;
}
#endif
