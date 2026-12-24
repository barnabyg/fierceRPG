#if WITH_DEV_AUTOMATION_TESTS
#include "VaultPickup.h"
#include "VaultSavedGame.h"
#include "UnrealClient.h"

namespace
{
using EStatus = EVaultSaveStatus;
const FName TitleFlask(TEXT("Barrow.Camp.Flask"));
const FName TitleArrival(TEXT("Hollowmere.Arrival"));
const FName TitleArch(TEXT("Hollowmere.SunArch"));

FDateTime TitleDay(int32 Day)
{
	return FDateTime(2026, 12, Day, 12, 30);
}

// These start without -StandardFighter, so the title screen opens as it does for a player.
class FTitleWalk : public VaultSaved::FSavedGame
{
public:
	using FSavedGame::FSavedGame;

protected:
	virtual bool Walk() = 0;
	bool Step() override
	{
		// The game sees one press of a key each frame.
		if (!Keys.IsEmpty())
		{
			Tap(Keys[0]);
			Keys.RemoveAt(0);
			return false;
		}
		if (bLeaving)
		{
			bLeaving = false;
			Leave();
			return false;
		}
		return Walk();
	}
	void Press(std::initializer_list<FKey> More)
	{
		Keys.Append(More);
	}
	FVaultPage Page() const
	{
		return HUD().MenuPage();
	}
	FString Selected() const
	{
		const auto Now = Page();
		return Now.Rows.IsValidIndex(Now.Selected) ? Now.Rows[Now.Selected] : FString();
	}
	FString Detail(int32 Row) const
	{
		const auto Now = Page();
		return Now.Details.IsValidIndex(Row) ? Now.Details[Row] : FString();
	}
	// Go to the row whose text or detail contains these words, then confirm it.
	void Choose(const TCHAR* Words, FKey With = EKeys::Enter)
	{
		const auto Now = Page();
		for (int32 Row = 0; Row < Now.Rows.Num(); ++Row)
			if (Now.Rows[Row].Contains(Words) || Detail(Row).Contains(Words))
			{
				const int32 Way = Row < Now.Selected ? -1 : 1;
				for (int32 At = Now.Selected; At != Row; At += Way)
					if (!Now.Unavailable.Contains(At + Way))
						Keys.Add(Way < 0 ? EKeys::Up : EKeys::Down);
				Keys.Add(With);
				return;
			}
		Test.AddError(FString::Printf(TEXT("No row says %s"), Words));
	}
	void Shows(const TCHAR* Title) const
	{
		Test.TestEqual(*FString::Printf(TEXT("The page at stage %d"), Stage), Page().Title, FString(Title));
	}
	void AtTitle() const
	{
		Shows(TEXT("The Hollow Vault"));
		Test.TestTrue(TEXT("It is the title screen"), Page().Kind == EVaultPage::Title);
		Test.TestTrue(TEXT("Nobody is being played"), LastPlace().IsNone());
		Test.TestFalse(TEXT("The world is not paused"), World->IsPaused());
	}
	void Playing(const TCHAR* What, FName Place) const
	{
		SavedAt(What, Place);
		Test.TestFalse(TEXT("No menu is open"), Hero->HasMenu());
		Test.TestFalse(TEXT("The player can move and look"),
		               Player->IsMoveInputIgnored() || Player->IsLookInputIgnored() || World->IsPaused());
	}
	// Quit to the title as a player does.
	void LeaveByKeys()
	{
		Press({EKeys::Escape, EKeys::Q, EKeys::Q});
		LeaveNext();
	}
	// The keys pressed so far leave this world.
	void LeaveNext()
	{
		bLeaving = true;
	}
	FVaultSnapshot Someone(const FString& Name, int32 Marks, const TCHAR* Place = TEXT("the sun arch")) const
	{
		FVaultSnapshot It;
		It.ReturnPointId = TitleArch;
		It.ReturnPointName = Place;
		It.ReturnPoint = {-1350, 0, 392};
		It.Character.Name = Name;
		It.Character.Class = TEXT("Fighter");
		It.Character.Pack.Marks = Marks;
		return It;
	}
	FGuid Add(const FString& Name, int32 Day, int32 Marks = 10,
	          const TCHAR* Place = TEXT("the sun arch")) const
	{
		const FGuid Id = FGuid::NewGuid();
		Test.TestTrue(
		    TEXT("Add a character"),
		    FFileHelper::SaveArrayToFile(VaultSave::Encode(Someone(Name, Marks, Place), TitleDay(Day)),
		                                 *Store.CurrentPath(Id)));
		return Id;
	}
	void Date(const FGuid& Id, int32 Day) const
	{
		Test.TestTrue(TEXT("Date a file"),
		              IFileManager::Get().SetTimeStamp(*Store.CurrentPath(Id), TitleDay(Day)));
	}
	bool Exists(const FGuid& Id) const
	{
		return Store.Read(Id).Status != EStatus::None;
	}
	int32 Marks() const
	{
		return Hero->CaptureRecord().Pack.Marks;
	}

private:
	TArray<FKey> Keys;
	bool bLeaving = false;
};

// The first launch, with nobody to play.
class FTitleStart final : public FTitleWalk
{
	using FTitleWalk::FTitleWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			AtTitle();
			Test.TestTrue(TEXT("The choices"),
			              Page().Rows == TArray<FString>{TEXT("Continue"), TEXT("New character"),
			                                             TEXT("Load"), TEXT("Delete"), TEXT("Quit")});
			Test.TestTrue(TEXT("Three need a character"), Page().Unavailable == TArray<int32>{0, 2, 3});
			for (const int32 Row : Page().Unavailable)
				Test.TestTrue(TEXT("Each says why"), Detail(Row).Contains(TEXT("no characters")));
			Test.TestEqual(TEXT("The first that works is selected"), Selected(),
			               FString(TEXT("New character")));
			// Let the waiting character reach the ground.
			Wait(1);
			return false;
		case 1:
			Before = Hero->CaptureRecord();
			Spot = Hero->GetActorLocation();
			Press({EKeys::Up});
			return false;
		case 2:
			Test.TestEqual(TEXT("Up passes over Continue"), Selected(), FString(TEXT("New character")));
			Press({EKeys::Down});
			return false;
		case 3:
			Test.TestEqual(TEXT("Down passes over Load and Delete"), Selected(), FString(TEXT("Quit")));
			Press({EKeys::Down, EKeys::Up});
			return false;
		case 4:
			Test.TestEqual(TEXT("And back"), Selected(), FString(TEXT("New character")));
			// Keys for play, and Esc, which must not quit.
			Press({EKeys::Tab, EKeys::Q, EKeys::Q, EKeys::R, EKeys::One, EKeys::Two, EKeys::Three,
			       EKeys::Left, EKeys::Right, EKeys::SpaceBar, EKeys::LeftControl, EKeys::LeftMouseButton,
			       EKeys::RightMouseButton, EKeys::Escape, EKeys::Q, EKeys::Q});
			return false;
		case 5:
			SendVaultKey(Player, EKeys::W, true);
			SendVaultKey(Player, EKeys::LeftShift, true);
			Hero->ReceiveImpact(40);
			Hero->Hurt(1000);
			Wait(1);
			return false;
		case 6:
			SendVaultKey(Player, EKeys::W, false);
			SendVaultKey(Player, EKeys::LeftShift, false);
			AtTitle();
			Test.TestEqual(TEXT("Nothing moved the selection"), Selected(), FString(TEXT("New character")));
			Test.TestTrue(TEXT("The waiting character is unchanged"), Hero->CaptureRecord() == Before);
			Test.TestTrue(TEXT("They have not moved"), Hero->GetActorLocation().Equals(Spot, .1));
			Test.TestTrue(TEXT("The HUD offers nothing"),
			              HUD().InteractionPrompt().IsEmpty() && HUD().CombatPrompt().IsEmpty() &&
			                  HUD().LevelNotice().IsEmpty() && !HUD().FocusedFoe());
			Test.TestTrue(TEXT("Nothing is saved"), Files(TEXT("*")).IsEmpty());
			Press({EKeys::E});
			return false;
		case 7:
			Playing(TEXT("E starts a new character"), TitleArrival);
			StandsAt({-4000, 0, 300}, 0);
			Test.TestTrue(TEXT("They are untouched"), Hero->CaptureRecord() == Before);
			GoTo(BeyondArch);
			return false;
		case 8:
			SavedAt(TEXT("They save"), TitleArch);
			LeaveByKeys();
			return false;
		case 9:
			AtTitle();
			Test.TestTrue(TEXT("Every choice works"), Page().Unavailable.IsEmpty());
			Test.TestEqual(TEXT("Continue comes first"), Page().Selected, 0);
			Test.TestTrue(TEXT("It says who, though they have no name"),
			              Selected() == TEXT("Continue / Unnamed character") &&
			                  Detail(0).StartsWith(TEXT("Level 1")) &&
			                  Detail(0).EndsWith(TEXT("at the sun arch")));
			Press({EKeys::Enter});
			return false;
		case 10:
			Playing(TEXT("Continue carries on"), TitleArch);
			StandsAt({-1350, 0, 300}, 0);
			Test.TestEqual(TEXT("There is one character"), Files(TEXT("*.save")).Num(), 1);
			Spot = Hero->GetActorLocation();
			SendVaultKey(Player, EKeys::W, true);
			Wait(.5);
			return false;
		default:
			SendVaultKey(Player, EKeys::W, false);
			Test.TestTrue(TEXT("They can walk"), Hero->GetActorLocation().X > Spot.X + 50);
			return true;
		}
	}
	FVaultCharacterRecord Before;
	FVector Spot;
};

// A long list, with every kind of trouble in it. -CaptureTitle takes pictures on the way.
class FTitleLoad final : public FTitleWalk
{
	using FTitleWalk::FTitleWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			// Give the first frames time to draw.
			Wait(bCapture ? 8 : .1);
			return false;
		case 1:
			Capture(TEXT("Empty"));
			return false;
		case 2:
			Late = Add(TEXT("Asta"), 20, 21);
			Early = Add(TEXT("Asta"), 3, 7, TEXT("the Mourning Belfry"));
			Long = Add(TEXT("Wilhelmina Featherstonehaugh-Ravenscroft of the Upper Hollowmere Water Meadows"),
			           18, 30,
			           TEXT("the flooded lock below the old registry stair on the far side of the Bridge of "
			                "Names"));
			Add(TEXT(""), 17, 5);
			Ruined = Add(TEXT("Ruined"), 16);
			Spoil(Store.CurrentPath(Ruined));
			Date(Ruined, 16);
			Later = Add(TEXT("Later"), 15);
			MakeLater(Store.CurrentPath(Later));
			Date(Later, 15);
			Busy = Add(TEXT("Busy"), 14);
			Date(Busy, 14);
			for (int32 Day = 13; Day > 9; --Day)
				Add(FString::Printf(TEXT("Hero %d"), Day), Day);
			Test.TestTrue(TEXT("Record the latest"), Store.SetLastPlayed(Late));
			Reload();
			return false;
		case 3:
			AtTitle();
			if (Settles())
				return false;
			Test.TestTrue(TEXT("Continue names the last played, not ") + Detail(0),
			              Selected() == TEXT("Continue / Asta") &&
			                  Detail(0).StartsWith(TEXT("Level 1 Fighter, played 20 Dec 2026")) &&
			                  Detail(0).EndsWith(TEXT("at the sun arch")));
			Capture(TEXT("Main"));
			return false;
		case 4:
			Held = VaultSaved::Hold(Store.CurrentPath(Busy));
			Choose(TEXT("Load"));
			return false;
		case 5: {
			Shows(TEXT("Load a character"));
			const auto Rows = Page().Rows;
			Test.TestEqual(TEXT("Everyone is listed"), Rows.Num(), 11);
			Test.TestEqual(TEXT("The page counts them"), Page().Folio, FString(TEXT("1 / 11")));
			if (Rows.Num() < 11)
				return true;
			Test.TestTrue(TEXT("Trouble has a plain label"),
			              Rows[2] == TEXT("Unnamed character") && Rows[3] == TEXT("Damaged save") &&
			                  Rows[4] == TEXT("Save from a later version") &&
			                  Rows[5] == TEXT("Save that cannot be read"));
			Test.TestTrue(TEXT("The two with one name differ"),
			              Rows[0] == Rows[10] && Detail(0).Contains(TEXT("20 Dec 2026")) &&
			                  Detail(10).Contains(TEXT("3 Dec 2026")) &&
			                  Detail(10).Contains(TEXT("the Mourning Belfry")));
			Test.TestTrue(TEXT("A damaged save has a date"),
			              Detail(3).StartsWith(TEXT("Last written 16 Dec 2026")));
			Capture(TEXT("Load"));
			return false;
		}
		case 6:
			Before = Bytes(Store.CurrentPath(Ruined));
			Choose(TEXT("Damaged save"));
			return false;
		case 7:
			Shows(TEXT("Your save cannot be opened"));
			Test.TestTrue(TEXT("The page says why"), Body().Contains(TEXT("is damaged")));
			Capture(TEXT("Damaged"));
			return false;
		case 8:
			Press({EKeys::Enter});
			return false;
		case 9:
			Shows(TEXT("Load a character"));
			Test.TestEqual(TEXT("Back where the player was"), Selected(), FString(TEXT("Damaged save")));
			Test.TestTrue(TEXT("The file is untouched"), Bytes(Store.CurrentPath(Ruined)) == Before);
			Choose(TEXT("later version"));
			return false;
		case 10:
			Shows(TEXT("Your save cannot be opened"));
			Test.TestTrue(TEXT("The page says why"), Body().Contains(TEXT("Use that version")));
			Press({EKeys::Escape});
			return false;
		case 11:
			Test.TestEqual(TEXT("Back again"), Selected(), FString(TEXT("Save from a later version")));
			Choose(TEXT("cannot be read"));
			return false;
		case 12:
			Shows(TEXT("Your save cannot be read"));
			Press({EKeys::Enter});
			return false;
		case 13:
			Shows(TEXT("Your save cannot be read"));
			Press({EKeys::Escape});
			return false;
		case 14:
			Shows(TEXT("Load a character"));
			Held.Reset();
			Test.TestTrue(TEXT("Nothing is loaded or recorded yet"),
			              LastPlace().IsNone() && LastId() == Late);
			Press({EKeys::Escape});
			return false;
		case 15:
			AtTitle();
			Test.TestEqual(TEXT("Esc returns to the same row"), Selected(), FString(TEXT("Load")));
			Choose(TEXT("Load"));
			return false;
		case 16:
			Test.TestEqual(TEXT("The list is read again"), Page().Rows[5], FString(TEXT("Busy")));
			Press({EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down, EKeys::Down});
			return false;
		case 17:
			Capture(TEXT("Scrolled"));
			return false;
		case 18:
			Press({EKeys::Escape});
			return false;
		case 19:
			// Pictures of the longest name and place, in each view that shows them.
			Test.TestTrue(TEXT("Record the long name"), Store.SetLastPlayed(Long));
			Reload();
			return false;
		case 20:
			if (Settles())
				return false;
			Test.TestTrue(TEXT("Continue follows the record"),
			              Selected().StartsWith(TEXT("Continue / Wilhelmina")));
			Capture(TEXT("MainLong"));
			return false;
		case 21:
			Choose(TEXT("Delete"));
			return false;
		case 22:
			Choose(TEXT("Wilhelmina"));
			return false;
		case 23:
			Shows(TEXT("Delete this character?"));
			Capture(TEXT("DeleteLong"));
			return false;
		case 24:
			Press({EKeys::Escape, EKeys::Escape});
			return false;
		case 25:
			Choose(TEXT("Load"));
			return false;
		case 26:
			// The older of the two with one name.
			Choose(TEXT("the Mourning Belfry"), EKeys::E);
			return false;
		case 27:
			Playing(TEXT("The older one is played"), TitleArch);
			Test.TestEqual(TEXT("The right one"), Marks(), 7);
			Test.TestEqual(TEXT("They are now the last played"), LastId(), Early);
			StandsAt({-1350, 0, 300}, 0);
			Press({EKeys::Escape, EKeys::Q});
			return false;
		case 28:
			Shows(TEXT("Leave the vault?"));
			Capture(TEXT("Quit"));
			return false;
		case 29:
			Press({EKeys::Escape, EKeys::Escape});
			return false;
		case 30:
			LeaveByKeys();
			return false;
		case 31:
			AtTitle();
			Test.TestTrue(TEXT("Continue now names them"), Detail(0).Contains(TEXT("3 Dec 2026")));
			// Their save goes bad, but the backup is good.
			Test.TestTrue(TEXT("Keep a backup"),
			              IFileManager::Get().Copy(*Store.BackupPath(Early), *Store.CurrentPath(Early)) ==
			                  COPY_OK);
			Spoil(Store.CurrentPath(Early));
			Press({EKeys::Enter});
			return false;
		case 32:
			Shows(TEXT("An earlier save was used"));
			Test.TestEqual(TEXT("The earlier save is loaded"), Marks(), 7);
			Press({EKeys::Escape});
			return false;
		default:
			Test.TestFalse(TEXT("They carry on"), Hero->HasMenu() || Player->IsMoveInputIgnored());
			return true;
		}
	}
	// Give a new world time to draw before its picture, then repeat the stage.
	bool Settles()
	{
		if (!bCapture || World->GetTimeSeconds() > 6)
			return false;
		Wait(6);
		--Stage;
		return true;
	}
	void Capture(const TCHAR* Name)
	{
		if (!bCapture)
			return;
		FIntPoint Size(0, 0);
		if (GEngine->GameViewport && GEngine->GameViewport->Viewport)
			Size = GEngine->GameViewport->Viewport->GetSizeXY();
		FScreenshotRequest::RequestScreenshot(FString::Printf(TEXT("Title%d-%s.png"), Size.Y, Name), false,
		                                      false);
		// World time stands still while the game is paused.
		if (!World->IsPaused())
			Wait(1);
	}
	const bool bCapture = FParse::Param(FCommandLine::Get(), TEXT("CaptureTitle"));
	FGuid Late, Early, Long, Ruined, Later, Busy;
	TArray<uint8> Before;
	TUniquePtr<IFileHandle> Held;
};

class FTitleDelete final : public FTitleWalk
{
	using FTitleWalk::FTitleWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			First = Add(TEXT("Asta"), 9, 21);
			Twin = Add(TEXT("Asta"), 8, 7, TEXT("the Mourning Belfry"));
			Ruined = Add(TEXT("Ruined"), 7);
			Spoil(Store.CurrentPath(Ruined));
			Date(Ruined, 7);
			Test.TestTrue(TEXT("Record the twin"), Store.SetLastPlayed(Twin));
			Before = Bytes(Store.CurrentPath(First));
			Reload();
			return false;
		case 1:
			Choose(TEXT("Delete"));
			return false;
		case 2:
			Shows(TEXT("Delete a character"));
			Choose(TEXT("the Mourning Belfry"));
			return false;
		case 3:
			Asks();
			for (const TCHAR* Words : {TEXT("Asta"), TEXT("Level 1 Fighter"), TEXT("8 Dec 2026"),
			                           TEXT("the Mourning Belfry"), TEXT("cannot be undone")})
				Test.TestTrue(FString::Printf(TEXT("The question says %s, not %s"), Words, *Body()),
				              Body().Contains(Words));
			Press({EKeys::Enter});
			return false;
		case 4:
			Shows(TEXT("Delete a character"));
			Test.TestTrue(TEXT("Enter means No"), Exists(Twin) && Page().Rows.Num() == 3);
			Press({EKeys::Enter});
			return false;
		case 5:
			// The last answer must not be remembered.
			Asks();
			Press({EKeys::Down, EKeys::Escape});
			return false;
		case 6:
			Test.TestTrue(TEXT("Esc means No, even on Yes"), Exists(Twin) && Page().Rows.Num() == 3);
			Press({EKeys::Enter});
			return false;
		case 7:
			Asks();
			Held = VaultSaved::Hold(Store.CurrentPath(Twin));
			Press({EKeys::Down, EKeys::Enter});
			return false;
		case 8:
			Shows(TEXT("Not deleted"));
			Test.TestTrue(TEXT("The page names them"), Body().Contains(TEXT("Asta")));
			Held.Reset();
			Press({EKeys::Enter});
			return false;
		case 9:
			Shows(TEXT("Delete a character"));
			Test.TestEqual(TEXT("They are still listed"), Page().Rows.Num(), 3);
			Test.TestTrue(TEXT("And still selected"),
			              Detail(Page().Selected).Contains(TEXT("the Mourning Belfry")));
			Press({EKeys::Enter});
			return false;
		case 10:
			Asks();
			Press({EKeys::Down, EKeys::E});
			return false;
		case 11:
			Shows(TEXT("Delete a character"));
			Test.TestFalse(TEXT("They are gone"), Exists(Twin));
			Test.TestEqual(TEXT("The list shows it"), Page().Rows.Num(), 2);
			Test.TestTrue(TEXT("The one with the same name is untouched"),
			              Bytes(Store.CurrentPath(First)) == Before);
			Choose(TEXT("Damaged save"));
			return false;
		case 12:
			Asks();
			Test.TestTrue(TEXT("A damaged save has a date"), Body().Contains(TEXT("7 Dec 2026")));
			Press({EKeys::Down, EKeys::Enter});
			return false;
		case 13:
			Test.TestFalse(TEXT("The damaged save is gone"), Exists(Ruined));
			Press({EKeys::Escape});
			return false;
		case 14:
			AtTitle();
			Test.TestTrue(TEXT("Continue names who is left"), Detail(0).Contains(TEXT("9 Dec 2026")));
			Choose(TEXT("Delete"));
			return false;
		case 15:
			Press({EKeys::Enter, EKeys::Down, EKeys::Enter});
			return false;
		default:
			AtTitle();
			Test.TestTrue(TEXT("Nobody is left"), Files(TEXT("*")).IsEmpty());
			Test.TestTrue(TEXT("So there is nobody to choose"), Page().Unavailable == TArray<int32>{0, 2, 3});
			Test.TestEqual(TEXT("A row that works is selected"), Selected(), FString(TEXT("New character")));
			return true;
		}
	}
	void Asks() const
	{
		Shows(TEXT("Delete this character?"));
		Test.TestEqual(TEXT("No comes first"), Selected(), FString(TEXT("No")));
	}
	FGuid First, Twin, Ruined;
	TArray<uint8> Before;
	TUniquePtr<IFileHandle> Held;
};

// Launched with -NewGame. One character after another, and saves that fail before leaving.
class FTitleSwitch final : public FTitleWalk
{
	using FTitleWalk::FTitleWalk;

	bool Walk() override
	{
		switch (Stage++)
		{
		case 0:
			Playing(TEXT("The launch option skips the title"), TitleArrival);
			Fresh = Hero->CaptureRecord();
			Opening = VaultSnapshot::CaptureWorld(*World);
			First = LastId();
			Get<AVaultPickup>(TitleFlask).Use(*Hero);
			Hero->Discover(TEXT("Test.First"));
			Hero->AwardExperience(TEXT("Test.First"), 60);
			Hero->Hurt(30);
			Tap(EKeys::E);
			BlockSaves();
			GoTo({3100, 0, 90});
			return false;
		case 1:
			Test.TestEqual(TEXT("The save fails"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			Press({EKeys::Escape, EKeys::Q});
			return false;
		case 2:
			Shows(TEXT("Leave the vault?"));
			Test.TestTrue(TEXT("The prompt says so"), Body().Contains(TEXT("could not be saved")) &&
			                                              Body().Contains(TEXT("will be lost")));
			Press({EKeys::Q});
			return false;
		case 3:
			Shows(TEXT("Leave without saving?"));
			Test.TestEqual(TEXT("Still in the world"), LastPlace(), FName(TEXT("Barrow.Cistern")));
			Press({EKeys::Escape});
			return false;
		case 4:
			Shows(TEXT("Paused"));
			Press({EKeys::Q, EKeys::Q});
			return false;
		case 5:
			Shows(TEXT("Leave without saving?"));
			Test.TestTrue(TEXT("The disk works again"), IFileManager::Get().DeleteDirectory(*Obstacle()));
			Press({EKeys::Q});
			LeaveNext();
			return false;
		case 6:
			// Even though the command line still says -NewGame.
			AtTitle();
			Test.TestEqual(TEXT("Nobody was added"), Files(TEXT("*.save")).Num(), 1);
			Test.TestTrue(TEXT("The failed save was written"),
			              Store.Read(First).Snapshot.ReturnPointId == FName(TEXT("Barrow.Cistern")));
			Choose(TEXT("New character"));
			return false;
		case 7:
			Playing(TEXT("Someone else starts"), TitleArrival);
			Test.TestTrue(TEXT("They have nothing of the first"), Hero->CaptureRecord() == Fresh);
			Test.TestTrue(TEXT("Their world is untouched"), VaultSnapshot::CaptureWorld(*World) == Opening);
			Test.TestTrue(TEXT("The tonic is on the table"),
			              Get<AVaultPickup>(TitleFlask).Offer().bAvailable);
			Second = LastId();
			Test.TestNotEqual(TEXT("They have an ID of their own"), Second, First);
			GoTo(BeyondArch);
			return false;
		case 8:
			SavedAt(TEXT("They save"), TitleArch);
			LeaveByKeys();
			return false;
		case 9:
			AtTitle();
			Choose(TEXT("Load"));
			return false;
		case 10:
			Test.TestEqual(TEXT("Both are listed"), Page().Rows.Num(), 2);
			Choose(TEXT("Bell Cistern"));
			return false;
		case 11:
			Playing(TEXT("The first carries on"), TEXT("Barrow.Cistern"));
			Test.TestEqual(TEXT("They are the last played"), LastId(), First);
			Test.TestEqual(TEXT("With their tonic"), Carried(TEXT("Potion")), 1);
			Test.TestFalse(TEXT("Which is not on the table"),
			               Get<AVaultPickup>(TitleFlask).Offer().bAvailable);
			Test.TestTrue(TEXT("Their health, award and story"), Hero->Health() == 70 &&
			                                                         Hero->Experience().XP == 60 &&
			                                                         Hero->HasDiscovered(TEXT("Test.First")));
			// This time the disk never recovers.
			Kept = Bytes(Store.CurrentPath(First));
			BlockSaves();
			GoTo(Square);
			return false;
		case 12:
			Press({EKeys::Escape, EKeys::Q, EKeys::Q, EKeys::Q});
			LeaveNext();
			return false;
		case 13:
			AtTitle();
			UnblockSaves();
			// Longer than the game waits between attempts.
			Wait(11);
			return false;
		case 14:
			Test.TestTrue(TEXT("Nothing is written at the title"), Bytes(Store.CurrentPath(First)) == Kept);
			Test.TestTrue(TEXT("The last good save is offered"), Detail(0).EndsWith(TEXT("Bell Cistern")));
			Press({EKeys::Enter});
			return false;
		default:
			Playing(TEXT("The first carries on from it"), TEXT("Barrow.Cistern"));
			return true;
		}
	}
	FVaultCharacterRecord Fresh;
	FVaultWorldState Opening;
	FGuid First, Second;
	TArray<uint8> Kept;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTitleStartTest, "HollowVault.TitleStart",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTitleStartTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FTitleStart(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTitleLoadTest, "HollowVault.TitleLoad",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTitleLoadTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FTitleLoad(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTitleDeleteTest, "HollowVault.TitleDelete",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTitleDeleteTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FTitleDelete(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTitleSwitchTest, "HollowVault.TitleSwitch",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTitleSwitchTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FTitleSwitch(*this));
	return true;
}
#endif
