#pragma once
#include "CoreMinimal.h"
#include "VaultAttributes.h"

struct FVaultExperience
{
	static constexpr int32 Threshold = 100;
	static constexpr int32 Cap = 3;
	TSet<FName> Awards;
	int32 XP = 0;
	int32 Pending = 0;

	int32 Level() const
	{
		return 1 + XP / Threshold;
	}
	FString Description() const;
	bool operator==(const FVaultExperience& Other) const;
};

struct FVaultStack
{
	FName Instance;
	FName Item;
	int32 Quantity = 1;
	// Keep pickup identities when provisions from different shelves share a row.
	TArray<FName> AdditionalInstances;

	bool operator==(const FVaultStack&) const = default;
};

struct FVaultPackSnapshot
{
	static constexpr int32 StartingMarks = 10;
	TArray<FVaultStack> Owned;
	FName Equipped, OffHand, Body;
	bool bDraw = false;
	int32 Selected = 0;
	int32 Marks = StartingMarks;

	bool operator==(const FVaultPackSnapshot&) const = default;
};

// Everything that belongs to a character, wherever they are. Hold plain values only, never actors.
// The defaults describe a new character. Add each new field to the comparison.
struct FVaultCharacterRecord
{
	FString Name;
	FName Class;
	FVaultExperience Experience;
	FVaultAttributes Attributes;
	TSet<FName> Discoveries;
	FVaultPackSnapshot Pack;
	int32 Health = FVaultAttributes::Base;
	float Stamina = FVaultAttributes::Base;
	float RecoveryDelay = 0;
	bool bExhausted = false;
	// Used something with E. Until then the first-visit hints show.
	bool bHasInteracted = false;
	// One of VaultGloves::Colours. None, or an ID from another version of the game, shows the default.
	FName GloveColour;

	// The known character that automated scenarios and practice rooms start with.
	static FVaultCharacterRecord StandardFighter();

	bool operator==(const FVaultCharacterRecord& Other) const;
};
