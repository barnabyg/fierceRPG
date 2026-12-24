#pragma once
#include "CoreMinimal.h"
#include "VaultCharacterRecord.h"

// Everything here goes into saves. Hold plain values only and key each object by its stable ID.
// Never renumber these enums. See docs/persistence.md before adding state.
enum class EVaultDoorMotion : uint8
{
	Idle,
	Opening,
	Closing
};

enum class EFloodLevel : uint8
{
	High,
	Middle,
	Low
};

enum class EMark : uint8
{
	Pine,
	Sun,
	Waves,
	Peak
};

// A door caught in motion carries on from where it was.
struct FVaultDoorState
{
	bool bLocked = false;
	float Progress = 0;
	EVaultDoorMotion Motion = EVaultDoorMotion::Idle;
	int32 Swing = 1;

	bool operator==(const FVaultDoorState&) const = default;
};

// So does a lift.
struct FVaultLiftState
{
	float Height = 360;
	bool bReleased = false;
	bool bDescending = false;

	bool operator==(const FVaultLiftState&) const = default;
};

struct FVaultStockSnapshot
{
	TMap<FName, int32> Quantities;
	// Numbers the pack instances sold here, so it must never go back while the pack keeps them.
	int32 Purchased = 0;

	bool operator==(const FVaultStockSnapshot& Other) const;
};

// Marks run from left to right. A stone caught turning settles on the mark it was leaving.
struct FVaultMuralState
{
	bool bSolved = false;
	TArray<EMark> Marks;

	bool operator==(const FVaultMuralState&) const = default;
};

struct FVaultBody
{
	FVector Location = FVector::ZeroVector;
	float Yaw = 0;

	bool operator==(const FVaultBody&) const = default;
};

struct FVaultWorldState
{
	TSet<FName> Taken;
	TMap<FName, FVaultDoorState> Doors;
	TMap<FName, int32> EnemyHealth;
	// Where the hound fell. Other enemies vanish or lie at their posts after a restore.
	TMap<FName, FVaultBody> Bodies;
	TMap<FName, FVaultStockSnapshot> Counters;
	TMap<FName, EFloodLevel> FloodLevels;
	TMap<FName, FVaultLiftState> Lifts;
	TMap<FName, FVaultMuralState> Murals;

	bool operator==(const FVaultWorldState& Other) const;
};

// One moment of a character and their world. Retry restores it and a save stores it.
struct FVaultSnapshot
{
	// The landing where this was saved. None before the first save.
	FName ReturnPointId;
	FString ReturnPointName;
	FVector ReturnPoint = FVector::ZeroVector;
	float ReturnYaw = 0;
	FVaultCharacterRecord Character;
	FVaultWorldState World;

	bool operator==(const FVaultSnapshot& Other) const;
};

namespace VaultSnapshot
{
FVaultWorldState CaptureWorld(UWorld& World);
// Works on the running world or a newly built one, once play has begun. Objects missing from the
// snapshot keep the state they have, and IDs missing from the world are ignored.
void RestoreWorld(UWorld& World, const FVaultSnapshot& Saved);
} // namespace VaultSnapshot
