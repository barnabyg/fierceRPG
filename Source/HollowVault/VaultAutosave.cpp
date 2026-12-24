#include "VaultAutosave.h"
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/KismetSystemLibrary.h"

namespace
{
// Never rename or reuse these IDs.
const FVaultLanding VillageArrival{TEXT("Hollowmere.Arrival"),
                                   {-4000, 0, 300},
                                   TEXT("the edge of Hollowmere"),
                                   EVaultLandingWhen::Always,
                                   0,
                                   true};
// Where the home gate comes out, clear of the arch.
const FVaultLanding VillageSquare{TEXT("Hollowmere.Square"),
                                  {-1570, 0, 300},
                                  TEXT("the Hollowmere square"),
                                  EVaultLandingWhen::Always,
                                  180,
                                  true};
// On the village side, because the stairs begin beyond the arch. The character is on the way out.
const FVaultLanding VillageArch{TEXT("Hollowmere.SunArch"), {-1350, 0, 300}, TEXT("the sun arch")};
const FVaultLanding VillageWell{TEXT("Hollowmere.Well"),
                                {-2650, 0, 300},
                                TEXT("the Hollowmere well"),
                                EVaultLandingWhen::Always,
                                90,
                                true};

// The arch stands between these lines. They are far enough apart that a player who waits in the opening
// cannot save over and over.
constexpr double EnterHollowmereX = -1550;
constexpr double LeaveHollowmereX = -1100;

constexpr double RetrySeconds = 10;

const FVaultLanding* FindVillage(FName Id)
{
	return FVaultAutosave::Village().FindByPredicate(
	    [Id](const FVaultLanding& Landing) { return Landing.Id == Id; });
}
FString SaveAge(FDateTime Time)
{
	const FTimespan Age = FDateTime::UtcNow() - Time;
	auto Count = [](int32 Number, const TCHAR* Unit) {
		return FString::Printf(TEXT("%d %s%s ago"), Number, Unit, Number == 1 ? TEXT("") : TEXT("s"));
	};
	if (Age.GetTotalMinutes() < 1)
		return TEXT("less than a minute ago");
	if (Age.GetTotalHours() < 1)
		return Count(Age.GetMinutes(), TEXT("minute"));
	if (Age.GetTotalDays() < 1)
		return Count(Age.GetHours(), TEXT("hour"));
	return Count(Age.GetDays(), TEXT("day"));
}
} // namespace

TConstArrayView<FVaultLanding> FVaultAutosave::Village()
{
	static const FVaultLanding Places[] = {VillageArrival, VillageSquare, VillageArch, VillageWell};
	return Places;
}
bool FVaultAutosave::UsesStandardFighter(const TCHAR* CommandLine, bool bTesting)
{
	return FParse::Param(CommandLine, TEXT("StandardFighter")) &&
	       VaultSave::IsAutomated(CommandLine, bTesting);
}
void FVaultAutosave::UseDisk()
{
	Store.Emplace();
}
void FVaultAutosave::Begin(AVaultCharacter& Hero)
{
	if (!Store)
	{
		auto Fighter = FVaultCharacterRecord::StandardFighter();
		// The room may have filled the pack already.
		Fighter.Pack.Owned = Hero.CaptureRecord().Pack.Owned;
		Hero.RestoreRecord(Fighter);
		return;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("NewGame")))
		Start(Hero);
	else
		Load(Hero);
}
void FVaultAutosave::Load(AVaultCharacter& Hero)
{
	const FVaultLoad Last = Store->ReadLatest();
	Id = Last.Id;
	Found = Last.Status;
	if (Found == EVaultSaveStatus::None)
	{
		Start(Hero);
		return;
	}
	if (Found == EVaultSaveStatus::Loaded || Found == EVaultSaveStatus::Recovered)
	{
		Place = Last.Snapshot.ReturnPointName;
		Time = Last.Played;
		Hero.RestoreSnapshot(Last.Snapshot);
		bUnrecorded = !Last.bRecorded;
		WriteOrWarn(Hero);
	}
	if (Found != EVaultSaveStatus::Loaded)
	{
		Player = &Hero;
		Hero.OpenMenu(*this);
	}
}
void FVaultAutosave::Start(AVaultCharacter& Hero)
{
	if (UsesStandardFighter())
		Hero.RestoreRecord(FVaultCharacterRecord::StandardFighter());
	// A new ID leaves every other character's files alone.
	Id = FGuid::NewGuid();
	bUnrecorded = true;
	Save(Hero, VillageArrival);
}
void FVaultAutosave::AvoidPlayerFiles()
{
	// Tests can start from the console after the player's character has loaded. The new folder stays in use
	// until the world closes, because the tests change the character.
	if (Store && GIsAutomationTesting && Store->Directory() != VaultSave::Directory())
	{
		Store.Emplace();
		bUnrecorded = true;
	}
}
void FVaultAutosave::Update(AVaultCharacter& Hero)
{
	AvoidPlayerFiles();
	const double Now = Hero.GetWorld()->GetTimeSeconds();
	if (Store && HasFailed() && Now >= NextAttempt)
	{
		NextAttempt = Now + RetrySeconds;
		if (Write())
			Hero.Announce(TEXT("Game saved"), 4);
	}
	if (!Hero.GetController() || Hero.IsDefeated() || Hero.IsMenuOpen(*this))
		return;
	if (const auto* Landing = Reached(Hero))
	{
		Save(Hero, *Landing);
		return;
	}
	if (!Store)
		return;
	// The last save says which side of the arch the character was on, so a retry needs no other state.
	const auto* Last = FindVillage(Hero.LastSnapshot().ReturnPointId);
	const bool bInside = Last && Last->bInHollowmere;
	const double X = Hero.GetActorLocation().X;
	if (!bInside && X < EnterHollowmereX)
		Save(Hero, VillageSquare);
	else if (bInside && X > LeaveHollowmereX)
		Save(Hero, VillageArch);
}
void FVaultAutosave::Finish(AVaultCharacter& Hero)
{
	AvoidPlayerFiles();
	if (Store)
		Save(Hero, VillageWell);
}
const FVaultLanding* FVaultAutosave::Reached(const AVaultCharacter& Hero) const
{
	const auto* Mode = Hero.GetWorld()->GetAuthGameMode<AVaultGameMode>();
	if (!Mode)
		return nullptr;
	// Checkpoints only advance within a dungeon. A save in the village, or a checkpoint that has gone since
	// the save, counts as none, so the next one reached takes over.
	const int32 Current = Mode->Checkpoints.IndexOfByPredicate(
	    [&Hero](const FVaultLanding& Landing) { return Landing.Id == Hero.LastSnapshot().ReturnPointId; });
	const FVector Feet = Hero.GetCharacterMovement()->GetActorFeetLocation();
	for (int32 Index = Mode->Checkpoints.Num() - 1; Index > Current; --Index)
	{
		const FVaultLanding& Landing = Mode->Checkpoints[Index];
		// Crossing the doorway in a jump saves the same standing return point as walking through it.
		const FVector Offset = Feet - Landing.Floor;
		if (Offset.X >= -55 && Offset.X <= 260 && FMath::Abs(Offset.Y) <= 260 && Offset.Z >= -12 &&
		    Offset.Z <= 180)
		{
			const bool bReturn = Landing.When == EVaultLandingWhen::ReturnWithLeads;
			if ((bReturn || Landing.When == EVaultLandingWhen::WithLeads) &&
			    (Hero.HasDiscovered(VaultBelfry::Rite) || !VaultBelfry::HasBothLeads(Hero)))
				continue;
			if (bReturn && Current != Index - 1)
				continue;
			if (Landing.When == EVaultLandingWhen::AfterRite && !Hero.HasDiscovered(VaultBelfry::Rite))
				continue;
			return &Landing;
		}
	}
	return nullptr;
}
void FVaultAutosave::Save(AVaultCharacter& Hero, const FVaultLanding& Landing)
{
	Hero.CaptureSnapshot(Landing);
	if (Store)
	{
		Unsaved = Hero.LastSnapshot();
		WriteOrWarn(Hero);
		if (HasFailed())
			return;
	}
	if (!FindVillage(Landing.Id))
		Hero.Announce(TEXT("Checkpoint   /   ") + Landing.Name, 4);
	else if (Landing.Id != VillageArrival.Id)
		Hero.Announce(TEXT("Game saved"), 4);
}
void FVaultAutosave::WriteOrWarn(AVaultCharacter& Hero)
{
	if (Write())
		return;
	NextAttempt = Hero.GetWorld()->GetTimeSeconds() + RetrySeconds;
	Hero.Announce(TEXT("The game could not be saved"), 8);
}
bool FVaultAutosave::Write()
{
	if (Unsaved && Store->Write(Id, *Unsaved))
	{
		Place = Unsaved->ReturnPointName;
		Time = FDateTime::UtcNow();
		Unsaved.Reset();
	}
	// Record a new character only once they have a save, because one without cannot carry on.
	if (bUnrecorded && !Unsaved)
		bUnrecorded = !Store->SetLastPlayed(Id);
	return !HasFailed();
}
void FVaultAutosave::Flush()
{
	if (Store && HasFailed())
		Write();
}
FString FVaultAutosave::Report() const
{
	if (!Store)
		return TEXT("Practice rooms are not saved. Your next visit starts afresh.");
	const FString Failure =
	    HasFailed() ? TEXT("The game could not be saved at the last attempt. ") : TEXT("");
	if (Place.IsEmpty())
		return Failure + TEXT("Nothing has been saved yet, so your next game starts afresh.");
	if (bUnrecorded)
		return Failure + TEXT("Your next launch may carry on with another character.");
	return Failure + FString::Printf(TEXT("The game last saved %s, at %s. You can carry on from there."),
	                                 *SaveAge(Time), *Place);
}
FVaultPage FVaultAutosave::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Notice;
	if (Found == EVaultSaveStatus::Recovered)
	{
		Page.Title = TEXT("An earlier save was used");
		Page.Body = FString::Printf(TEXT("Your latest save was damaged, so you will carry on from the one "
		                                 "before it. That was saved %s, at %s."),
		                            *SaveAge(Time), *Place);
		Page.Help = {{TEXT("Enter"), TEXT("Continue")}};
		return Page;
	}
	if (Found == EVaultSaveStatus::Unread)
	{
		Page.Title = TEXT("Your save cannot be read");
		Page.Body = TEXT("Another program may have it open. Nothing has been changed. Wait a moment or close "
		                 "that program, then try again.");
		Page.Help = {{TEXT("Enter"), TEXT("Try again")}, {TEXT("Esc"), TEXT("Quit game")}};
		return Page;
	}
	Page.Title = TEXT("Your save cannot be opened");
	Page.Body = Found == EVaultSaveStatus::TooNew
	                ? TEXT("A later version of the game saved your last character. Use that version to play "
	                       "them again.")
	                : TEXT("The save for your last character is damaged.");
	Page.Body += TEXT(" You can start a new character. The old files will stay as they are.");
	Page.Help = {{TEXT("Enter"), TEXT("New character")}, {TEXT("Esc"), TEXT("Quit game")}};
	return Page;
}
void FVaultAutosave::Confirm()
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	Hero->CloseMenu();
	if (Found == EVaultSaveStatus::Unread)
		Load(*Hero);
	else if (Found != EVaultSaveStatus::Recovered)
		Start(*Hero);
}
void FVaultAutosave::Cancel()
{
	if (Found == EVaultSaveStatus::Recovered)
		Confirm();
	else if (const auto* Hero = Player.Get())
		UKismetSystemLibrary::QuitGame(Hero, Hero->GetController<APlayerController>(), EQuitPreference::Quit,
		                               false);
}
