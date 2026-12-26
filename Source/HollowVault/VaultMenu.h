#pragma once
#include "CoreMinimal.h"

struct FVaultBinding
{
	FString Key, Action;
	bool operator==(const FVaultBinding& Other) const = default;
};

// What a click does.
enum class EVaultTouch : uint8
{
	None,
	Row,
	// Left or right on a row.
	Adjust,
	Section,
	// A tab of the book that holds the pack and the character sheet.
	Tab,
	Confirm,
	Cancel,
	Quit,
	// Delete a row.
	Discard
};

// A place on the screen that answers the mouse. The HUD notes each one as it draws.
struct FVaultTouch
{
	EVaultTouch Kind = EVaultTouch::None;
	// The row or section.
	int32 Index = 0;
	// The section that a row belongs to, where a page shows several at once.
	int32 Section = INDEX_NONE;
	int32 Delta = 0;
	FBox2D Area = FBox2D(ForceInit);

	// A click on a hint does what its key does.
	static FVaultTouch Of(const FVaultBinding& Hint);
};

// An item in a grid or a list of goods.
struct FVaultTile
{
	FString Label, Portrait;
	int32 Count = 1;
	// In hand or worn.
	bool bInUse = false;
	// What a merchant asks or offers for one. Empty if there is no price.
	FString Price;
};

// A number about an item, and how it differs from what the character uses now.
struct FVaultMeasure
{
	FString Label, Value;
	// Empty if nothing would change.
	FString Change;
	bool bBetter = false;
	bool operator==(const FVaultMeasure& Other) const = default;
};

// What a page tells about one item, beside the page's own text.
struct FVaultStudy
{
	FString Category, Item, Portrait;
	TArray<FVaultMeasure> Measures;
	// What the measures are compared with. Empty if there is nothing to compare.
	FString Against;
};

struct FVaultPackDetails : FVaultStudy
{
	// Up and down move by a row of the grid.
	static constexpr int32 Columns = 4;
	TArray<FVaultTile> Tiles;
	// What the chosen item is worth, and what the player can do with it.
	FString Appraisal, Action;
	// What the character wears and holds.
	FString MainHand, OffHand, Body;
	FString MainHandPortrait, OffHandPortrait, BodyPortrait;
	FString Progress, Purse;
	// Says how to spend the points that are waiting. Empty without any.
	FString Waiting;
	// Where to find the first things to carry. Empty once the pack holds anything.
	FString Advice;
	int32 TotalStacks = 0;
};

// A merchant's goods beside the player's own. The page's section is the side that the player trades from.
struct FVaultTradeDetails : FVaultStudy
{
	TArray<FVaultTile> Theirs, Yours;
	FString Price, Stock, Purse;
	// What the purse would hold after the trade, or why there can be none.
	FString After, Refusal;
	// Marks that the player must keep, and what for.
	FString Reserve;
	FString Action;
};

struct FVaultCraftDetails : FVaultStudy
{
	FVaultTile Material;
	int32 Required = 0;
	FString Refusal;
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
	Sheet,
	Trade,
	Craft,
	Settings,
	Controls,
	Journal
};

// One adventure in the journal. The pause menu shows the current one.
struct FVaultJournalEntry
{
	FString Title, Objective;
	// What the player has done, oldest first.
	TArray<FString> Done;
	bool bComplete = false;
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
	// Parts of the page that the player can turn between, such as the categories in the pack.
	TArray<FString> Sections;
	int32 Section = 0;
	// The number keys pick a row at once.
	bool bNumbered = false;
	// On the title screen and in character creation, a smaller line under each row. In the settings, what
	// each row is set to. The title screen also has rows that cannot be chosen.
	TArray<FString> Details;
	TArray<int32> Unavailable;
	// The player can delete the chosen row.
	bool bCanDiscard = false;
	TArray<FVaultBinding> Help;
	TArray<FVaultBinding> Exploration, Combat;
	FString Folio;
	TOptional<FVaultPackDetails> Pack;
	TOptional<FVaultCreationDetails> Creation;
	TOptional<FVaultSheetDetails> Sheet;
	TOptional<FVaultJournalEntry> Journal;
	TOptional<FVaultTradeDetails> Trade;
	TOptional<FVaultCraftDetails> Craft;
};

class IVaultMenu
{
public:
	virtual ~IVaultMenu() = default;
	// The player has turned to this page of the book.
	virtual void Opened()
	{
	}
	virtual FVaultPage Page() const = 0;
	// Up and down.
	virtual void Select(int32 Delta) = 0;
	// Go straight to a row.
	virtual void Pick(int32 Row)
	{
		if (const int32 Delta = Row - Page().Selected)
			Select(Delta);
	}
	virtual void OpenSection(int32 Section)
	{
	}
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
	// Delete the chosen row.
	virtual void Discard()
	{
	}
	virtual void Confirm() = 0;
	virtual void Cancel() = 0;
};
