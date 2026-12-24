#include "VaultHUD.h"
#include "VaultMenuCanvas.h"

void AVaultHUD::DrawTitle(const FVaultPage& Page)
{
	using namespace VaultInk;
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	constexpr float W = FVaultMenuCanvas::RoadsideW, Margin = FVaultMenuCanvas::RoadsideMargin;
	constexpr float Measure = FVaultMenuCanvas::RoadsideMeasure, Single = 34, Double = 48;
	constexpr int32 Most = 7;
	FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};

	const auto Lines = Draw.Wrap(Page.Body, FVaultMenuCanvas::RoadsideBodySize, Measure);
	const float RowsTop = Draw.RoadsideContent(Lines);
	auto Detail = [&Page](int32 Index) {
		return Page.Details.IsValidIndex(Index) ? Page.Details[Index] : FString();
	};
	const int32 Count = FMath::Min(Most, Page.Rows.Num());
	// Keep the selected row near the middle of a long list.
	const int32 First = FMath::Clamp(Page.Selected - Count / 2, 0, Page.Rows.Num() - Count);
	float RowsH = 0;
	for (int32 Index = First; Index < First + Count; ++Index)
		RowsH += Detail(Index).IsEmpty() ? Single : Double;
	const float H = RowsTop + RowsH + 62;

	Draw.Roadside(Page, Lines, H);
	const bool bScrolls = Count < Page.Rows.Num();
	const float TextW = Measure - 24 - (bScrolls ? 8 : 0);
	float Top = RowsTop;
	for (int32 Index = First; Index < First + Count; ++Index)
	{
		const FString Below = Detail(Index);
		const float RowH = Below.IsEmpty() ? Single : Double;
		const bool bSelected = Index == Page.Selected, bOff = Page.Unavailable.Contains(Index);
		if (bSelected)
			Draw.Selection(Margin - 4, Top, Measure + 8 - (bScrolls ? 10 : 0), RowH - 3);
		Draw.Label(Draw.Clip(Page.Rows[Index], 1.25f, TextW), Margin + 16, Top + 4, 1.25f,
		           bOff        ? Muted * .55f
		           : bSelected ? Paper
		                       : Muted,
		           TextW);
		Draw.Label(Draw.Clip(Below, .94f, TextW), Margin + 16, Top + 25, .94f, bOff ? Muted * .75f : Muted,
		           TextW);
		Top += RowH;
	}
	if (bScrolls)
	{
		const float Track = RowsH - 3, Share = Track / Page.Rows.Num();
		Draw.Box(W - Margin, RowsTop, 3, Track, Rule);
		Draw.Box(W - Margin, RowsTop + First * Share, 3, Count * Share, Gold);
	}
	Draw.Footer(Page.Help, Margin, H - 48, Measure);
}
