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
	// Says how to spend the points that are waiting. Empty without any.
	FString Waiting;
	// Where to find the first things to carry. Empty once the pack holds anything.
	FString Advice;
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

// A number on the character sheet, and what it would become with the chosen point or skill.
struct FVaultFigure
{
	// Next is empty if nothing changes.
	FString Label, Now, Next;
};

// A heading over some of the rows, with the points that wait beside it.
struct FVaultSheetGroup
{
	FString Heading, Waiting;
	int32 FirstRow = 0;
};

struct FVaultSheetDetails
{
	// Level and class, then XP.
	FString Identity, Progress;
	// The attributes and the skills, or the answers to a question.
	TArray<FVaultSheetGroup> Groups;
	// Beside each row.
	TArray<FString> Values;
	// Rows of skills not learned yet, whose values are fainter.
	TArray<int32> Unlearned;
	// The chosen attribute or skill and what it does. A question is about the same one.
	FString Subject, Description;
	TArray<FVaultFigure> Figures;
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
