#pragma once
#include "CoreMinimal.h"

struct FVaultBinding
{
	FString Key, Action;
	bool operator==(const FVaultBinding& Other) const = default;
};

// An attribute that a level point can raise.
struct FVaultIncrease
{
	FVaultBinding Choice;
	FString Effect;
};

struct FVaultPackDetails
{
	FString Filter, Category, Item, Portrait, Attribute, Action;
	FString MainHand, OffHand, Body, Comparison;
	FString Progress, Purse, Appraisal;
	int32 UnspentPoints = 0;
	// Empty without a point to spend.
	TArray<FVaultIncrease> Increases;
	int32 TotalStacks = 0;
};

enum class EVaultPage
{
	Dialogue,
	Pack,
	Reading,
	Pause,
	Notice,
	Ending,
	Title,
	Creation
};

struct FVaultFact
{
	FString Label, Value;
	bool operator==(const FVaultFact& Other) const = default;
};

struct FVaultCreationDetails
{
	// The name so far, drawn with a caret after it. Unset on the steps that take no typing.
	TOptional<FString> Typed;
	// How much of the longest name is used.
	FString Count;
	// Beside each row.
	TArray<FString> Values;
	// What the choices so far come to.
	TArray<FVaultFact> Facts;
	// Why the player cannot go on.
	FString Refusal;
};

struct FVaultPage
{
	EVaultPage Kind = EVaultPage::Dialogue;
	FString Title, Body;
	TArray<FString> Rows;
	int32 Selected = 0;
	// On the title screen and in character creation, a smaller line under each row. The title screen also has
	// rows that cannot be chosen.
	TArray<FString> Details;
	TArray<int32> Unavailable;
	TArray<FVaultBinding> Help;
	TArray<FVaultBinding> Exploration, Combat;
	FString Folio;
	TOptional<FVaultPackDetails> Pack;
	TOptional<FVaultCreationDetails> Creation;
};

class IVaultMenu
{
public:
	virtual ~IVaultMenu() = default;
	virtual FVaultPage Page() const = 0;
	virtual void Select(int32 Delta) = 0;
	// Left and right.
	virtual void Adjust(int32 Delta)
	{
	}
	// While this is true, letters and Space are only typed. E does not confirm.
	virtual bool IsTyping() const
	{
		return false;
	}
	virtual void Type(TCHAR Character)
	{
	}
	virtual void Confirm() = 0;
	virtual void Cancel() = 0;
};
