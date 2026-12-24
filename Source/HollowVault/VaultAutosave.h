#pragma once
#include "CoreMinimal.h"
#include "VaultMenu.h"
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

// Decides which character to play and when to save them. Practice rooms have one too. It keeps their
// checkpoints for a retry and never touches the disk.
class FVaultAutosave final : public IVaultMenu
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
	// Continue with the last character played, or start a new one. A practice room always gets the standard
	// fighter. Call it once play has begun.
	void Begin(AVaultCharacter& Hero);
	// Save if the character has reached a checkpoint or crossed the edge of Hollowmere.
	void Update(AVaultCharacter& Hero);
	// Save the ending of an adventure at the well.
	void Finish(AVaultCharacter& Hero);
	// Try again at once with a save that failed. The game mode does so as the world closes, whichever way the
	// player quits.
	void Flush();

	// The latest save, or the record of who is playing, has yet to reach the disk.
	bool HasFailed() const
	{
		return Unsaved.IsSet() || bUnrecorded;
	}
	// When and where the game last saved, for the quit prompt.
	FString Report() const;

	// What the player must know about their save before they play.
	FVaultPage Page() const override;
	void Select(int32 Delta) override
	{
	}
	void Confirm() override;
	void Cancel() override;

private:
	const FVaultLanding* Reached(const AVaultCharacter& Hero) const;
	void Save(AVaultCharacter& Hero, const FVaultLanding& Landing);
	// Write whatever has yet to reach the disk. Tell the player if that fails.
	void WriteOrWarn(AVaultCharacter& Hero);
	bool Write();
	void Load(AVaultCharacter& Hero);
	void Start(AVaultCharacter& Hero);
	// Leave the player's files alone once tests run.
	void AvoidPlayerFiles();

	TOptional<FVaultSaveStore> Store;
	FGuid Id;
	// The next launch may carry on with someone else, because the disk has yet to record who is playing.
	bool bUnrecorded = false;
	// The result of reading the last character's save. Only a menu needs it after play begins.
	EVaultSaveStatus Found = EVaultSaveStatus::None;
	TWeakObjectPtr<AVaultCharacter> Player;
	// The last good save. The time is UTC.
	FString Place;
	FDateTime Time = FDateTime(0);
	// The save that the disk refused. It is written as it was, because the player may have moved on to
	// somewhere that a character cannot safely return to.
	TOptional<FVaultSnapshot> Unsaved;
	// World time.
	double NextAttempt = 0;
};
