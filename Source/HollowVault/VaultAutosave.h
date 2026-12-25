#pragma once
#include "CoreMinimal.h"
#include "VaultSave.h"

class AVaultCharacter;

// Somewhere that saves: a checkpoint in a dungeon, or a place in Hollowmere. It gives the save its return
// point. The character stands on its floor, facing along its yaw.
struct FVaultLanding
{
	using FCondition = bool (*)(const AVaultCharacter&);

	// Goes into saves, so it is as permanent as a stable ID. See docs/persistence.md.
	FName Id;
	FVector Floor;
	// The player approaches a checkpoint facing this way, so it also turns the area that saves.
	float Yaw;
	FString Name;
	// What the story must allow before a checkpoint saves, if anything. It belongs to the dungeon.
	FCondition When = nullptr;
};
// A dungeon owns its checkpoints, in the order that the player reaches them.
struct FVaultDungeon
{
	TArray<FVaultLanding> Checkpoints;
};
// A way in and out of Hollowmere, with a landing for each direction. It crosses the x axis. The village is on
// the side of EnterX, so a way in the east has the lower EnterX and one in the west the higher.
struct FVaultWay
{
	FVaultLanding Entered;
	FVaultLanding Left;
	// Keep these lines far enough apart that a player who waits between them cannot save over and over.
	double EnterX;
	double LeaveX;

	bool IsInside(double X) const
	{
		return EnterX < LeaveX ? X < EnterX : X > EnterX;
	}
	bool IsOutside(double X) const
	{
		return EnterX < LeaveX ? X > LeaveX : X < LeaveX;
	}
};

// Decides when to save the character being played. FVaultTitle decides who that is. Practice rooms have one
// too. It keeps their checkpoints for a retry and never touches the disk.
class FVaultAutosave final
{
public:
	// The places that save inside Hollowmere. The game mode lists its ways in and out, and the dungeons.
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
	// Play a new character and save them at the edge of Hollowmere, or somewhere else if given.
	void Start(AVaultCharacter& Hero, const FVaultCharacterRecord& Record);
	void Start(AVaultCharacter& Hero, const FVaultCharacterRecord& Record, const FVaultLanding& At);
	// Play a character whose save is good. That makes them the last one played.
	void Resume(AVaultCharacter& Hero, const FVaultLoad& Save);
	// Save if the character has reached a checkpoint or taken a way in or out of Hollowmere. In the
	// normal world this does nothing until a character is being played.
	void Update(AVaultCharacter& Hero);
	// Save something that the story has just decided, at a place that is safe to return to.
	void SaveAt(AVaultCharacter& Hero, const FVaultLanding& Landing);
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
	// Tell the player with the notice, if any, once the save works.
	void Save(AVaultCharacter& Hero, const FVaultLanding& Landing, const FString& Notice);
	// Write whatever has yet to reach the disk. Tell the player if that fails.
	void WriteOrWarn(AVaultCharacter& Hero);
	bool Write();
	// Leave the player's files alone once tests run.
	void AvoidPlayerFiles();

	TOptional<FVaultSaveStore> Store;
	// Invalid until a character is played.
	FGuid Id;
	// The disk has yet to record who is playing, so the title screen may put someone else first.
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
