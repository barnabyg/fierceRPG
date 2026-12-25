#pragma once
#include "CoreMinimal.h"
#include "VaultAttributes.h"

// The points a character has spent and the skills they have learned, and what those come to with a piece of
// gear. Combat, the pack and the character sheet all ask this. Plain values, so a menu can ask about a choice
// before it is made. A skill that this build does not know changes nothing.
struct FVaultBuild
{
	FVaultAttributes Attributes;
	TSet<FName> Skills;

	// How long a raised guard lasts.
	int32 GuardMs(const FVaultItem& Guard) const;
	// Damage of a quick strike made up to RiposteSeconds after a block. Both are 0 without a skill for it.
	int32 RiposteDamage(const FVaultItem& Weapon) const;
	float RiposteSeconds() const;
	// Stamina that a block gives back, in whole points. It is always less than the block cost.
	int32 BlockRefund(const FVaultItem& Guard) const;
	// How long to hold a strike before it becomes a power strike.
	int32 ChargeMs(const FVaultItem& Weapon) const;
	int32 PowerStagger(const FVaultItem& Weapon) const;
	// Damage of a power strike through a raised shield that would have turned the weapon without a skill.
	int32 ForcedDamage(const FVaultItem& Weapon) const;
	// Stamina that comes back each second, once it starts to.
	static constexpr int32 BaseRecovery = 25;
	int32 Recovery() const;

	// The same character with one more point, or one more skill.
	FVaultBuild With(EVaultAttribute Attribute) const;
	FVaultBuild With(FName Skill) const;
};
