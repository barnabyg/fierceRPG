#include "VaultHUD.h"
#include "VaultMenuCanvas.h"

// The title screen stands beside the road into Hollowmere and leaves the village in view.
void AVaultHUD::DrawTitle(const FVaultPage& Page)
{
	using namespace VaultInk;
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	const float VW = Canvas->ClipX / S, VH = Canvas->ClipY / S;
	constexpr float W = 480, Margin = 25, Measure = W - 2 * Margin, HeaderH = 76;
	constexpr float BodySize = 1.12f, Leading = 22, Single = 34, Double = 48;
	constexpr int32 Most = 7;
	FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};

	const auto Lines = Draw.Wrap(Page.Body, BodySize, Measure);
	const float RowsTop = HeaderH + (Lines.IsEmpty() ? 0 : Lines.Num() * Leading + 12);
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

	DrawRect(FLinearColor(.003f, .009f, .01f, .35f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Draw.X = FMath::Min(48.f, (VW - W) / 2) * S;
	Draw.Y = (VH - H) / 2 * S;
	Draw.Frame(W, H);
	Draw.Seal(Margin + 12, 34, 13);
	const float FolioW = Page.Folio.IsEmpty() ? 0 : Draw.Width(Page.Folio, 1.f) + 16;
	Draw.Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - FolioW);
	Draw.Label(Page.Folio, W - Margin - FolioW + 16, 27, 1.f, Gold, FolioW);
	Draw.Box(Margin, 60, Measure, 1, Rule);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Draw.Label(Lines[Index], Margin, HeaderH + Leading * Index, BodySize, Paper, Measure);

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
