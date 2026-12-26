#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"

void AVaultHUD::DrawEntry(const FVaultPainter& Draw, const FVaultJournalEntry& Entry, float L, float T,
                          float W, float Bottom)
{
	using namespace VaultPaint;
	constexpr float StepSize = 19, Bullet = 22;
	Draw.Label(Entry.Title, L, T, 28, Ink, W, EVaultFace::Heading);
	T += 44;
	T += Draw.Paragraph(Entry.Objective, L, T, 20, Ink, W) + 18;
	const float StepH = FVaultPainter::LineHeight(StepSize);
	// Drop the oldest steps when they do not all fit.
	TArray<TArray<FString>> Steps;
	float Left = Bottom - T - 34;
	for (int32 Index = Entry.Done.Num() - 1; Index >= 0; --Index)
	{
		auto Lines = Draw.Wrap(Entry.Done[Index], StepSize, W - Bullet);
		Left -= Lines.Num() * StepH + 4;
		if (Left < 0)
			break;
		Steps.Insert(MoveTemp(Lines), 0);
	}
	if (Steps.IsEmpty())
		return;
	Draw.Label(TEXT("Done so far"), L, T, 22, FadedInk, W, EVaultFace::Heading);
	T += 34;
	for (const auto& Lines : Steps)
	{
		Draw.Diamond(L + 7, T + StepH / 2, 5);
		for (const auto& Line : Lines)
		{
			Draw.Label(Line, L + Bullet, T, StepSize, FadedInk, W - Bullet);
			Draw.Box(L + Bullet, T + StepH / 2 + 1, FMath::Min(W - Bullet, Draw.Width(Line, StepSize)), 1,
			         FadedInk);
			T += StepH;
		}
		T += 4;
	}
}

void AVaultHUD::DrawJournal(const FVaultPage& Page)
{
	if (!Page.Journal)
		return;
	using namespace VaultPaint;
	const auto Draw = DrawBook(2, FString(), FString());
	constexpr float ListW = 340, RowH = 60, LeafL = BookMargin + ListW + 34,
	                LeafW = BookW - BookMargin - LeafL;
	constexpr float LeafH = BookFoot - 18 - BookTop, Inset = 44;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index)
	{
		const float T = BookTop + Index * RowH;
		const bool bSelected = Index == Page.Selected;
		const FString& State = Page.Details[Index];
		const float StateW = Draw.Width(State, 18);
		Draw.Slot(BookMargin, T, ListW, RowH - 8, bSelected);
		Draw.Touch(BookMargin, T, ListW, RowH - 8, {EVaultTouch::Row, Index});
		Draw.Label(Page.Rows[Index], BookMargin + 14, T + 11, 22, bSelected ? Heading : Cream,
		           ListW - 38 - StateW);
		Draw.LabelRight(State, BookMargin + ListW - 14, T + 14, 18, Muted, StateW + 1);
	}
	Draw.Leaf(LeafL, BookTop, LeafW, LeafH);
	DrawEntry(Draw, *Page.Journal, LeafL + Inset, BookTop + 34, LeafW - 2 * Inset, BookTop + LeafH - 30);
	Draw.Hints(Page.Help, BookMargin, BookFoot, BookW - 2 * BookMargin);
}

void AVaultHUD::DrawPause(const FVaultPage& Page)
{
	using namespace VaultPaint;
	constexpr float W = 940, H = 600, Margin = 40, ListW = 290, RowH = 50, Gap = 8, Top = 104;
	constexpr float LeafL = Margin + ListW + 34, LeafW = W - LeafL - Margin, LeafH = H - Top - 84;
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - H) / 2);
	Draw.Panel(W, H);
	Draw.Label(Page.Title, Margin, 30, 38, Heading, W - 2 * Margin, EVaultFace::Heading);
	Draw.Rule(Margin, 88, W - 2 * Margin);
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index)
	{
		const float T = Top + Index * (RowH + Gap);
		const bool bSelected = Index == Page.Selected;
		Draw.Slot(Margin, T, ListW, RowH, bSelected);
		Draw.Label(Page.Rows[Index], Margin + 18, T + 8, 23, bSelected ? Heading : Cream, ListW - 36,
		           EVaultFace::Heading);
		Draw.Touch(Margin, T, ListW, RowH, {EVaultTouch::Row, Index});
	}
	constexpr float Inset = 34, TextL = LeafL + Inset, Measure = LeafW - 2 * Inset, SavedSize = 17;
	Draw.Leaf(LeafL, Top, LeafW, LeafH);
	const float SavedH =
	    Draw.Wrap(Page.Folio, SavedSize, Measure).Num() * FVaultPainter::LineHeight(SavedSize);
	const float SavedTop = Top + LeafH - SavedH - 22;
	if (Page.Journal)
		DrawEntry(Draw, *Page.Journal, TextL, Top + 24, Measure, SavedTop - 20);
	Draw.Box(TextL, SavedTop - 10, Measure, 1, FadedInk);
	Draw.Paragraph(Page.Folio, TextL, SavedTop, SavedSize, FadedInk, Measure);
	Draw.Hints(Page.Help, Margin, H - 58, W - 2 * Margin);
}

void AVaultHUD::DrawSettings(const FVaultPage& Page)
{
	using namespace VaultPaint;
	constexpr float W = 720, Margin = 40, Measure = W - 2 * Margin, RowH = 54, Gap = 8, Top = 104;
	constexpr float StepW = 38, ValueW = 260;
	const float H = Top + Page.Rows.Num() * (RowH + Gap) + 74;
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - H) / 2);
	Draw.Panel(W, H);
	Draw.Label(Page.Title, Margin, 30, 38, Heading, Measure, EVaultFace::Heading);
	Draw.Rule(Margin, 88, Measure);
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index)
	{
		const float T = Top + Index * (RowH + Gap), L = W - Margin - ValueW - 8, StepT = T + 8;
		const bool bSelected = Index == Page.Selected;
		Draw.Slot(Margin, T, Measure, RowH, bSelected);
		Draw.Touch(Margin, T, Measure, RowH, {EVaultTouch::Row, Index});
		Draw.Label(Page.Rows[Index], Margin + 18, T + 11, 22, bSelected ? Heading : Cream,
		           Measure - ValueW - 40);
		auto Step = [&](const TCHAR* Sign, float Left, int32 Delta) {
			Draw.Button(Sign, Left, StepT, StepW, StepW, true);
			FVaultTouch What{EVaultTouch::Adjust, Index};
			What.Delta = Delta;
			Draw.Touch(Left, StepT, StepW, StepW, What);
		};
		Step(TEXT("<"), L, -1);
		Draw.LabelCentred(Page.Details[Index], L + ValueW / 2, T + 12, 21, Amber, ValueW - 2 * StepW - 12);
		Step(TEXT(">"), L + ValueW - StepW, 1);
	}
	Draw.Hints(Page.Help, Margin, H - 58, Measure);
}

void AVaultHUD::DrawControls(const FVaultPage& Page)
{
	using namespace VaultPaint;
	constexpr float W = 940, Margin = 40, Gap = 44, ColW = (W - 2 * Margin - Gap) / 2, RowH = 36, Top = 104;
	const float H = Top + 44 + FMath::Max(Page.Exploration.Num(), Page.Combat.Num()) * RowH + 78;
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - H) / 2);
	Draw.Panel(W, H);
	Draw.Label(Page.Title, Margin, 30, 38, Heading, W - 2 * Margin, EVaultFace::Heading);
	Draw.Rule(Margin, 88, W - 2 * Margin);
	auto Column = [&](const TCHAR* Name, float L, const TArray<FVaultBinding>& Keys) {
		Draw.Label(Name, L, Top, 26, Heading, ColW, EVaultFace::Heading);
		float KeysW = 0;
		for (const auto& Key : Keys)
			KeysW = FMath::Max(KeysW, Draw.KeyWidth(Key.Key));
		for (int32 Index = 0; Index < Keys.Num(); ++Index)
		{
			const float T = Top + 44 + Index * RowH;
			Draw.Key(Keys[Index].Key, L, T);
			Draw.Label(Keys[Index].Action, L + KeysW + 18, T - 1, 20, Cream, ColW - KeysW - 18);
		}
	};
	Column(TEXT("Exploration"), Margin, Page.Exploration);
	Column(TEXT("Combat"), Margin + ColW + Gap, Page.Combat);
	Draw.Hints(Page.Help, Margin, H - 58, W - 2 * Margin);
}
