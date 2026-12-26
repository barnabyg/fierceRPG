#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"

namespace
{
constexpr float RoadsideW = 552, RoadsideMargin = 36, RoadsideMeasure = RoadsideW - 2 * RoadsideMargin,
                RoadsideBodySize = 20, RoadsideFoot = 62;
}

FVaultPainter AVaultHUD::DrawRoadside(const FVaultPage& Page, float ContentH, float& Top)
{
	using namespace VaultPaint;
	const FVaultPainter Screen(*this, *Canvas);
	const auto Lines = Screen.Wrap(Page.Body, RoadsideBodySize, RoadsideMeasure);
	Top = 96 + (Lines.IsEmpty() ? 0 : Lines.Num() * FVaultPainter::LineHeight(RoadsideBodySize) + 12);
	const float H = Top + ContentH + RoadsideFoot;
	Screen.Dim(.25f);
	const auto Draw = Screen.At(FMath::Min(48.f, (Screen.ScreenW() - RoadsideW) / 2),
	                            FMath::Max(8.f, (Screen.ScreenH() - H) / 2));
	Draw.Panel(RoadsideW, H);
	const float FolioW = Page.Folio.IsEmpty() ? 0 : Draw.Width(Page.Folio, 19) + 16;
	Draw.Label(Page.Title, RoadsideMargin, 28, 34, Heading, RoadsideMeasure - FolioW, EVaultFace::Heading);
	Draw.LabelRight(Page.Folio, RoadsideW - RoadsideMargin, 42, 19, Amber, FolioW);
	Draw.Rule(RoadsideMargin, 82, RoadsideMeasure);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Draw.Label(Lines[Index], RoadsideMargin, 94 + FVaultPainter::LineHeight(RoadsideBodySize) * Index,
		           RoadsideBodySize, Cream, RoadsideMeasure);
	// A button on the page already offers these two.
	const auto Hints = Page.Help.FilterByPredicate([&Page](const FVaultBinding& Hint) {
		const auto Kind = FVaultTouch::Of(Hint).Kind;
		return Kind != EVaultTouch::Discard && !(Page.Creation && Kind == EVaultTouch::Confirm);
	});
	Draw.Hints(Hints, RoadsideMargin, H - RoadsideFoot + 12, RoadsideMeasure);
	return Draw;
}

void AVaultHUD::DrawTitle(const FVaultPage& Page)
{
	using namespace VaultPaint;
	constexpr float Single = 42, Double = 56, Gap = 5, NameSize = 23, DetailSize = 16;
	constexpr int32 Most = 7;
	auto Detail = [&Page](int32 Index) {
		return Page.Details.IsValidIndex(Index) ? Page.Details[Index] : FString();
	};
	const int32 Count = FMath::Min(Most, Page.Rows.Num());
	const int32 First = ScrollTo(Scrolled[0], Page.Selected, Count, Page.Rows.Num());
	float RowsH = 0;
	for (int32 Index = First; Index < First + Count; ++Index)
		RowsH += (Detail(Index).IsEmpty() ? Single : Double) + Gap;
	float Top = 0;
	const auto Draw = DrawRoadside(Page, RowsH, Top);
	const float RowsTop = Top;
	const bool bScrolls = Count < Page.Rows.Num();
	const float RowW = RoadsideMeasure - (bScrolls ? 12 : 0), TextW = RowW - 32;
	for (int32 Index = First; Index < First + Count; ++Index)
	{
		const FString Below = Detail(Index);
		const float RowH = Below.IsEmpty() ? Single : Double;
		const bool bSelected = Index == Page.Selected, bOff = Page.Unavailable.Contains(Index);
		const bool bDiscard = bSelected && Page.bCanDiscard;
		if (bOff)
			Draw.Box(RoadsideMargin, Top, RowW, RowH, DeepTeal.CopyWithNewOpacity(.6f));
		else
		{
			Draw.Slot(RoadsideMargin, Top, RowW, RowH, bSelected);
			Draw.Touch(RoadsideMargin, Top, RowW, RowH, {EVaultTouch::Row, Index});
		}
		constexpr float DiscardW = 84;
		const float NameW = TextW - (bDiscard ? DiscardW : 0);
		Draw.Label(Draw.Clip(Page.Rows[Index], NameSize, NameW), RoadsideMargin + 16, Top + 4, NameSize,
		           bOff        ? Muted.CopyWithNewOpacity(.6f)
		           : bSelected ? Heading
		                       : Cream,
		           NameW);
		Draw.Label(Draw.Clip(Below, DetailSize, TextW), RoadsideMargin + 16, Top + 32, DetailSize, Muted,
		           TextW);
		if (bDiscard)
		{
			const float L = RoadsideMargin + RowW - DiscardW - 6;
			Draw.Button(TEXT("Delete"), L, Top + 6, DiscardW, 26, true);
			Draw.Touch(L, Top + 6, DiscardW, 26, {EVaultTouch::Discard, Index});
		}
		Top += RowH + Gap;
	}
	if (bScrolls)
	{
		const float Track = RowsH - Gap, Share = Track / Page.Rows.Num();
		Draw.Box(RoadsideW - RoadsideMargin - 5, RowsTop, 5, Track, DeepTeal);
		Draw.Box(RoadsideW - RoadsideMargin - 5, RowsTop + First * Share, 5, Count * Share, Bronze);
	}
}

void AVaultHUD::DrawCreation(const FVaultPage& Page)
{
	if (!Page.Creation)
		return;
	using namespace VaultPaint;
	const auto& Details = *Page.Creation;
	constexpr float RowH = 54, Gap = 5, FactH = 25, FactLabelW = 170, NameSize = 23, ButtonH = 42;
	const float FieldH = Details.Typed ? 78 : 0;
	const float FactsGap = !Page.Rows.IsEmpty() && !Details.Facts.IsEmpty() ? 12 : 0;
	const float BodyH = FieldH + Page.Rows.Num() * (RowH + Gap) + FactsGap + Details.Facts.Num() * FactH;
	// Keep a line for the refusal, so the frame stays still when one appears.
	float Top = 0;
	const auto Draw = DrawRoadside(Page, BodyH + 28 + ButtonH + 6, Top);
	const float RefusalTop = Top + BodyH + 2;
	if (Details.Typed)
	{
		Draw.Box(RoadsideMargin, Top, RoadsideMeasure, 42, DeepTeal);
		Draw.Outline(RoadsideMargin, Top, RoadsideMeasure, 42, Amber, 2);
		Draw.Label(*Details.Typed, RoadsideMargin + 14, Top + 5, NameSize, Heading, RoadsideMeasure - 32);
		const float TextW = FMath::Min(Draw.Width(*Details.Typed, NameSize), RoadsideMeasure - 32);
		Draw.Box(RoadsideMargin + 16 + TextW, Top + 9, 2, 24, Amber);
		Draw.LabelRight(Details.Count, RoadsideW - RoadsideMargin, Top + 47, 17, Muted, 120);
	}
	Top += FieldH;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index, Top += RowH + Gap)
	{
		const bool bSelected = Index == Page.Selected, bPoints = Details.Values.IsValidIndex(Index);
		Draw.Slot(RoadsideMargin, Top, RoadsideMeasure, RowH, bSelected);
		Draw.Touch(RoadsideMargin, Top, RoadsideMeasure, RowH, {EVaultTouch::Row, Index});
		constexpr float PointsW = 124, StepW = 34;
		const float TextW = RoadsideMeasure - 30 - (bPoints ? PointsW : 0);
		Draw.Label(Page.Rows[Index], RoadsideMargin + 16, Top + 3, NameSize, bSelected ? Heading : Cream,
		           TextW);
		if (Page.Details.IsValidIndex(Index))
			Draw.Label(Page.Details[Index], RoadsideMargin + 16, Top + 30, 16, Muted, TextW);
		if (!bPoints)
			continue;
		const float L = RoadsideW - RoadsideMargin - PointsW - 10;
		auto Step = [&](const TCHAR* Sign, float Left, int32 Delta) {
			Draw.Button(Sign, Left, Top + 10, StepW, StepW, true);
			FVaultTouch What{EVaultTouch::Adjust, Index};
			What.Delta = Delta;
			Draw.Touch(Left, Top + 10, StepW, StepW, What);
		};
		Step(TEXT("-"), L, -1);
		Draw.LabelCentred(Details.Values[Index], L + PointsW / 2, Top + 11, 23, Amber, 40);
		Step(TEXT("+"), L + PointsW - StepW, 1);
	}
	if (FactsGap > 0)
		Draw.Rule(RoadsideMargin, Top + 4, RoadsideMeasure);
	Top += FactsGap;
	for (const auto& Fact : Details.Facts)
	{
		Draw.Label(Fact.Label, RoadsideMargin, Top, 18, Muted, FactLabelW - 8);
		Draw.Label(Fact.Value, RoadsideMargin + FactLabelW, Top, 18, Cream, RoadsideMeasure - FactLabelW);
		Top += FactH;
	}
	Draw.Label(Details.Refusal, RoadsideMargin, RefusalTop, 18, Worse, RoadsideMeasure);
	for (const auto& Hint : Page.Help)
		if (FVaultTouch::Of(Hint).Kind == EVaultTouch::Confirm)
		{
			Draw.Button(Hint.Action, RoadsideMargin, RefusalTop + 28, RoadsideMeasure, ButtonH, true);
			Draw.Touch(RoadsideMargin, RefusalTop + 28, RoadsideMeasure, ButtonH, {EVaultTouch::Confirm});
		}
}
