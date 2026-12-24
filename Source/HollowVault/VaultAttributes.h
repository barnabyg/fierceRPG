#pragma once
#include "CoreMinimal.h"

struct FVaultItem;

enum class EVaultAttribute : uint8
{
	Strength,
	Vigour,
	Endurance
};

// The points a character has spent, and every value that follows from them. Plain values, so a menu can ask
// about a point before it is spent: compare With(Attribute) to the current points, or show Effect.
struct FVaultAttributes
{
	static constexpr int32 Base = 100, PerPoint = 10;
	int32 Strength = 0, Vigour = 0, Endurance = 0;

	int32 MaxHealth() const;
	int32 MaxStamina() const;
	int32 QuickDamage(const FVaultItem& Weapon) const;
	int32 PowerDamage(const FVaultItem& Weapon) const;
	int32 Points(EVaultAttribute Attribute) const;
	// The same character with one more point.
	FVaultAttributes With(EVaultAttribute Attribute) const;
	// What one more point adds, such as "+3 quick, +1 power damage". Without a weapon, assume an ordinary
	// sword.
	FString Effect(EVaultAttribute Attribute, const FVaultItem* Weapon) const;

	bool operator==(const FVaultAttributes&) const = default;
};

struct FVaultAttributeRow
{
	EVaultAttribute Attribute;
	const TCHAR* Label;
	int32 FVaultAttributes::* Points;
};
// In the order of the enum, which is also the order to offer them.
inline constexpr FVaultAttributeRow VaultAttributeRows[] = {
    {EVaultAttribute::Strength, TEXT("Strength"), &FVaultAttributes::Strength},
    {EVaultAttribute::Vigour, TEXT("Vigour"), &FVaultAttributes::Vigour},
    {EVaultAttribute::Endurance, TEXT("Endurance"), &FVaultAttributes::Endurance}};
