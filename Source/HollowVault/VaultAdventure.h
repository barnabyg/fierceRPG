#pragma once
#include "CoreMinimal.h"

class AVaultCharacter;
struct FVaultCharacterRecord;

// Saved as a number, so never renumber these.
enum class EVaultAdventureStatus : uint8
{
	Unavailable = 0,
	Available = 1,
	Active = 2,
	Complete = 3
};

// Defines an adventure. Give each one a file of its own, such as VaultNamesake.cpp, and register it with
// AVaultGameMode::Adventures. The character's record holds their progress.
struct FVaultAdventure
{
	using FObjective = FString (*)(const AVaultCharacter&);
	using FSteps = TArray<FString> (*)(const AVaultCharacter&);

	// Goes into saves, so it is as permanent as a stable ID. See docs/persistence.md.
	FName Id;
	// The adventure to complete before this one is available, if any.
	FName Prerequisite;
	// The discovery that starts it.
	FName Start;
	// What to do next: one short line for the road, and a fuller one for the pause page.
	FObjective Road;
	FObjective Pause;
	// For the journal: its name, and what the player has done so far. Steps still ahead stay out of it.
	const TCHAR* Title = nullptr;
	FSteps Steps = nullptr;
};

namespace VaultAdventure
{
// The active adventure, or else the first available one. Of two active adventures, the one registered later
// counts. Null when nothing is left to do.
const FVaultAdventure* Current(TConstArrayView<FVaultAdventure> Adventures,
                               const FVaultCharacterRecord& Character);
} // namespace VaultAdventure
