#pragma once
#include "CoreMinimal.h"
#include "VaultAdventure.h"
#include "VaultBuild.h"

struct FVaultExperience
{
	// Total XP for level 2 and each level after it. Everything about levels follows from this table.
	static constexpr int32 Thresholds[] = {100, 200, 350, 550, 800};
	static constexpr int32 TopLevel = 1 + UE_ARRAY_COUNT(Thresholds);
	TSet<FName> Awards;
	// Counts on past the last threshold, so nothing is lost if the game gains more levels.
	int32 XP = 0;
	// Attribute points not spent yet.
	int32 Pending = 0;

	int32 Level() const;
	// 0 at the highest level.
	int32 ToNextLevel() const;
	// Points earned so far, spent or not: an attribute point for each level gained, and a skill point at
	// levels 2, 4 and 6.
	int32 AttributePoints() const;
	int32 SkillPoints() const;
	// The level that brings the next skill point, or 0 if none does.
	int32 NextSkillLevel() const;
	// Adds XP and the attribute points of every level that it reaches.
	void Gain(int32 Amount);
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
	// IDs of learned skills. One from another version of the game stays here and does nothing.
	TSet<FName> Skills;
	TSet<FName> Discoveries;
	// Active and complete adventures by ID. Ask StatusOf about the others. One from another version of the
	// game stays here and does nothing.
	TMap<FName, EVaultAdventureStatus> Adventures;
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

	FVaultBuild Build() const
	{
		return {Attributes, Skills};
	}
	EVaultAdventureStatus StatusOf(const FVaultAdventure& Adventure) const;
	// Skill points not used yet. Every learned skill uses one, even if this build does not know it.
	int32 SkillPointsLeft() const;
	// Whether the skill is for this character's class. Characters from the first saves have no class, and any
	// skill is for them.
	bool IsSkillForClass(const struct FVaultSkill& Skill) const;
	// Whether they have a point for it now.
	bool CanLearn(FName Skill) const;
	// Points that the player could use now, such as "2 attribute, 1 skill". Empty without any.
	FString PointsWaiting() const;

	bool operator==(const FVaultCharacterRecord& Other) const;
};
