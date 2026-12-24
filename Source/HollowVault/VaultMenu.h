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
	Title
};

struct FVaultPage
{
	EVaultPage Kind = EVaultPage::Dialogue;
	FString Title, Body;
	TArray<FString> Rows;
	int32 Selected = 0;
	// On the title screen, a smaller line under each row and the rows that cannot be chosen.
	TArray<FString> Details;
	TArray<int32> Unavailable;
	TArray<FVaultBinding> Help;
	TArray<FVaultBinding> Exploration, Combat;
	FString Folio;
	TOptional<FVaultPackDetails> Pack;
};

class IVaultMenu
{
public:
	virtual ~IVaultMenu() = default;
	virtual FVaultPage Page() const = 0;
	virtual void Select(int32 Delta) = 0;
	virtual void Confirm() = 0;
	virtual void Cancel() = 0;
};
