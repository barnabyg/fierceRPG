#pragma once
#include "CoreMinimal.h"

struct FVaultBinding
{
	FString Key, Action;
	bool operator==(const FVaultBinding& Other) const = default;
};

struct FVaultPackDetails
{
	FString Filter, Category, Item, Portrait, Attribute, Action;
	FString MainHand, OffHand, Body, Comparison;
	FString Progress, Purse, Appraisal;
	// Says how to spend the attribute points that are waiting. Empty without any.
	FString Waiting;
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
	Creation,
	Sheet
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

// A number on the character sheet, and what it would become if the chosen attribute were raised.
struct FVaultFigure
{
	// Next is empty if nothing changes.
	FString Label, Now, Next;
};

struct FVaultSheetDetails
{
	// Level and class, then XP.
	FString Identity, Progress;
	// Above the rows, which are the attributes or the answers to a question.
	FString Heading;
	// Beside each row.
	TArray<FString> Values;
	TArray<FVaultFigure> Figures;
	// A line each.
	TArray<FString> Skills;
};

struct FVaultPage
{
	EVaultPage Kind = EVaultPage::Dialogue;
	FString Title, Body;
	TArray<FString> Rows;
	int32 Selected = 0;
	// On the title screen, in character creation and on the character sheet, a smaller line under each row.
	// The title screen also has rows that cannot be chosen.
	TArray<FString> Details;
	TArray<int32> Unavailable;
	TArray<FVaultBinding> Help;
	TArray<FVaultBinding> Exploration, Combat;
	FString Folio;
	TOptional<FVaultPackDetails> Pack;
	TOptional<FVaultCreationDetails> Creation;
	TOptional<FVaultSheetDetails> Sheet;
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
