#pragma once
#include "CoreMinimal.h"
#include "VaultSave.h"

class AVaultCharacter;

enum class EVaultLandingWhen : uint8
{
	Always,
	WithLeads,
	ReturnWithLeads,
	AfterRite
};
// Somewhere that saves: a checkpoint in a dungeon, or a place in Hollowmere. It gives the save its return
// point. The character stands on its floor, facing along its yaw.
struct FVaultLanding
{
	// Goes into saves, so it is as permanent as a stable ID. See docs/persistence.md.
	FName Id;
	FVector Floor;
	FString Name;
	EVaultLandingWhen When = EVaultLandingWhen::Always;
	float Yaw = 0;
	// A character who saved here is in Hollowmere, so the next save there is for leaving it.
	bool bInHollowmere = false;
};

// Decides when to save the character being played. FVaultTitle decides who that is. Practice rooms have one
// too. It keeps their checkpoints for a retry and never touches the disk.
class FVaultAutosave final
{
public:
	// The places that save in Hollowmere. The game mode lists the checkpoints of the dungeons.
	static TConstArrayView<FVaultLanding> Village();

	// Whether a new character is the standard fighter. Only an automated launch can ask for that, with
	// -StandardFighter, so a player never gets one.
	static bool UsesStandardFighter(const TCHAR* CommandLine = FCommandLine::Get(),
	                                bool bTesting = GIsAutomationTesting);

	// The normal world calls this before play begins. Without it, nothing is loaded or written.
	void UseDisk();
	bool UsesDisk() const
	{
		return Store.IsSet();
	}
	// Play the standard fighter in a practice room.
	void Practise(AVaultCharacter& Hero);
	// Play a new character and save them.
	void Start(AVaultCharacter& Hero, const FVaultCharacterRecord& Record);
	// Play a character whose save is good. That makes them the last one played.
	void Resume(AVaultCharacter& Hero, const FVaultLoad& Save);
	// Save if the character has reached a checkpoint or crossed the edge of Hollowmere. In the normal world
	// this does nothing until a character is being played.
	void Update(AVaultCharacter& Hero);
	// Save the ending of an adventure at the well.
	void Finish(AVaultCharacter& Hero);
	// Try again at once with a save that failed. The game mode does so as the world closes, whichever way the
	// player quits.
	void Flush();

	// The latest save, or the record of who is playing and when, has yet to reach the disk.
	bool HasFailed() const
	{
		return Unsaved.IsSet() || Unrenewed.IsSet() || bUnrecorded;
	}
	// Leaving now would lose the latest save.
	bool WouldLose() const
	{
		return Unsaved.IsSet();
	}
	// When and where the game last saved, for the quit prompt.
	FString Report() const;
	// How long ago and where the last good save was.
	FString LastSave() const;

private:
	const FVaultLanding* Reached(const AVaultCharacter& Hero) const;
	void Save(AVaultCharacter& Hero, const FVaultLanding& Landing);
	// Write whatever has yet to reach the disk. Tell the player if that fails.
	void WriteOrWarn(AVaultCharacter& Hero);
	bool Write();
	// Leave the player's files alone once tests run.
	void AvoidPlayerFiles();

	TOptional<FVaultSaveStore> Store;
	// Invalid until a character is played.
	FGuid Id;
	// The next launch may carry on with someone else, because the disk has yet to record who is playing.
	bool bUnrecorded = false;
	// The save that the character was loaded from. It is written again as it was, so that its time says when
	// they were last played.
	TOptional<FVaultSnapshot> Unrenewed;
	// The last save that took their progress further. The time is UTC.
	FString Place;
	FDateTime Time = FDateTime(0);
	// The save that the disk refused. It is written as it was, because the player may have moved on to
	// somewhere that a character cannot safely return to.
	TOptional<FVaultSnapshot> Unsaved;
	// World time.
	double NextAttempt = 0;
};
