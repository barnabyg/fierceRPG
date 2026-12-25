#include "VaultAutosave.h"
#include "VaultCharacter.h"
#include "VaultGameMode.h"
#include "GameFramework/CharacterMovementComponent.h"

namespace
{
// Never rename or reuse these IDs.
const FVaultLanding VillageArrival{
    TEXT("Hollowmere.Arrival"), {-4000, 0, 300}, 0, TEXT("the edge of Hollowmere")};
const FVaultLanding VillageWell{TEXT("Hollowmere.Well"), {-2650, 0, 300}, 90, TEXT("the Hollowmere well")};

constexpr double RetrySeconds = 10;

AVaultGameMode& ModeOf(const AVaultCharacter& Hero)
{
	return *Hero.GetWorld()->GetAuthGameMode<AVaultGameMode>();
}
bool IsSavedInVillage(FName Place, TConstArrayView<FVaultWay> Ways)
{
	return FVaultAutosave::Village().ContainsByPredicate([Place](const FVaultLanding& Landing) {
		return Landing.Id == Place;
	}) || Ways.ContainsByPredicate([Place](const FVaultWay& Way) { return Way.Entered.Id == Place; });
}
// The way that the character has just come in by, or null while they are outside any of them.
const FVaultWay* EntryAt(double X, TConstArrayView<FVaultWay> Ways)
{
	const FVaultWay* Nearest = nullptr;
	for (const auto& Way : Ways)
	{
		if (!Way.IsInside(X))
			return nullptr;
		if (!Nearest || FMath::Abs(X - Way.EnterX) < FMath::Abs(X - Nearest->EnterX))
			Nearest = &Way;
	}
	return Nearest;
}
// Whether the character is at the checkpoint or just past it. They approach it the way that it faces.
bool IsAt(const FVaultLanding& Checkpoint, const FVector& Feet)
{
	// Crossing the doorway in a jump saves the same standing return point as walking through it.
	const FVector Offset = FRotator(0, Checkpoint.Yaw, 0).UnrotateVector(Feet - Checkpoint.Floor);
	return Offset.X >= -55 && Offset.X <= 260 && FMath::Abs(Offset.Y) <= 260 && Offset.Z >= -12 &&
	       Offset.Z <= 180;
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
	static const FVaultLanding Places[] = {VillageArrival, VillageWell};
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
void FVaultAutosave::Practise(AVaultCharacter& Hero)
{
	auto Fighter = FVaultCharacterRecord::StandardFighter();
	// The room may have filled the pack already.
	Fighter.Pack.Owned = Hero.CaptureRecord().Pack.Owned;
	Hero.RestoreRecord(Fighter);
}
void FVaultAutosave::Resume(AVaultCharacter& Hero, const FVaultLoad& Save)
{
	AvoidPlayerFiles();
	Id = Save.Id;
	Place = Save.Snapshot.ReturnPointName;
	Time = Save.Played;
	Hero.RestoreSnapshot(Save.Snapshot);
	Unrenewed = Save.Snapshot;
	bUnrecorded = !Save.bRecorded;
	WriteOrWarn(Hero);
}
void FVaultAutosave::Start(AVaultCharacter& Hero, const FVaultCharacterRecord& Record)
{
	Start(Hero, Record, VillageArrival);
}
void FVaultAutosave::Start(AVaultCharacter& Hero, const FVaultCharacterRecord& Record,
                           const FVaultLanding& At)
{
	AvoidPlayerFiles();
	Hero.RestoreRecord(Record);
	// A new ID leaves every other character's files alone.
	Id = FGuid::NewGuid();
	bUnrecorded = true;
	Save(Hero, At, {});
}
void FVaultAutosave::AvoidPlayerFiles()
{
	// Tests can start from the console after the player's character has loaded. The new folder stays in use
	// until the world closes, because the tests change the character.
	if (Store && GIsAutomationTesting && Store->Directory() != VaultSave::Directory())
	{
		Store.Emplace();
		Unrenewed.Reset();
		bUnrecorded = Id.IsValid();
	}
}
void FVaultAutosave::Update(AVaultCharacter& Hero)
{
	if (Store && !Id.IsValid())
		return;
	AvoidPlayerFiles();
	const double Now = Hero.GetWorld()->GetTimeSeconds();
	if (Store && HasFailed() && Now >= NextAttempt)
	{
		NextAttempt = Now + RetrySeconds;
		if (Write())
			Hero.Announce(TEXT("Game saved"), 4);
	}
	if (!Hero.GetController() || Hero.IsDefeated())
		return;
	if (const auto* Landing = Reached(Hero))
	{
		Save(Hero, *Landing, TEXT("Checkpoint   /   ") + Landing->Name);
		return;
	}
	if (!Store)
		return;
	// The last save says whether the character was in Hollowmere, so a retry needs no other state.
	const TConstArrayView<FVaultWay> Ways = ModeOf(Hero).VillageWays;
	const double X = Hero.GetActorLocation().X;
	const FVaultLanding* Crossed = nullptr;
	if (!IsSavedInVillage(Hero.LastSnapshot().ReturnPointId, Ways))
	{
		if (const auto* Way = EntryAt(X, Ways))
			Crossed = &Way->Entered;
	}
	else if (const auto* Way = Ways.FindByPredicate([X](const FVaultWay& It) { return It.IsOutside(X); }))
		Crossed = &Way->Left;
	if (Crossed)
		Save(Hero, *Crossed, TEXT("Game saved"));
}
void FVaultAutosave::SaveAt(AVaultCharacter& Hero, const FVaultLanding& Landing)
{
	AvoidPlayerFiles();
	if (Store)
		Save(Hero, Landing, TEXT("Game saved"));
}
void FVaultAutosave::Finish(AVaultCharacter& Hero)
{
	SaveAt(Hero, VillageWell);
}
const FVaultLanding* FVaultAutosave::Reached(const AVaultCharacter& Hero) const
{
	const FVector Feet = Hero.GetCharacterMovement()->GetActorFeetLocation();
	for (const auto& Dungeon : ModeOf(Hero).Dungeons)
	{
		// Checkpoints only advance within their own dungeon. A save anywhere else, or at a checkpoint that
		// has gone since, counts as none, so the next one reached takes over.
		const auto& Checkpoints = Dungeon.Checkpoints;
		const int32 Current = Checkpoints.IndexOfByPredicate([&Hero](const FVaultLanding& Landing) {
			return Landing.Id == Hero.LastSnapshot().ReturnPointId;
		});
		for (int32 Index = Checkpoints.Num() - 1; Index > Current; --Index)
		{
			const auto& Landing = Checkpoints[Index];
			if (IsAt(Landing, Feet) && (!Landing.When || Landing.When(Hero)))
				return &Landing;
		}
	}
	return nullptr;
}
void FVaultAutosave::Save(AVaultCharacter& Hero, const FVaultLanding& Landing, const FString& Notice)
{
	Hero.CaptureSnapshot(Landing);
	if (Store)
	{
		Unsaved = Hero.LastSnapshot();
		WriteOrWarn(Hero);
		if (HasFailed())
			return;
	}
	if (!Notice.IsEmpty())
		Hero.Announce(Notice, 4);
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
		Unrenewed.Reset();
	}
	// The place and time stay as they were, because the player has made no progress since.
	if (Unrenewed && !Unsaved && Store->Write(Id, *Unrenewed))
		Unrenewed.Reset();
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
		return Failure + TEXT("Nothing has been saved yet, so this character will be lost if you leave.");
	if (WouldLose())
		return FString::Printf(TEXT("%sAnything since the save %s will be lost if you leave."), *Failure,
		                       *LastSave());
	if (HasFailed())
		return Failure +
		       TEXT("The title screen may name another character first, but you can still load this one.");
	return Failure +
	       FString::Printf(TEXT("The game last saved %s. You can carry on from there."), *LastSave());
}
FString FVaultAutosave::LastSave() const
{
	return FString::Printf(TEXT("%s, at %s"), *SaveAge(Time), *Place);
}
