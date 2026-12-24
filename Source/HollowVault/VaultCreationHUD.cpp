#include "VaultHUD.h"
#include "VaultMenuCanvas.h"

void AVaultHUD::DrawCreation(const FVaultPage& Page)
{
	if (!Page.Creation)
		return;
	using namespace VaultInk;
	const auto& Details = *Page.Creation;
	const float S = FMath::Min(Canvas->ClipX / 720.f, Canvas->ClipY / 540.f);
	constexpr float W = FVaultMenuCanvas::RoadsideW, Margin = FVaultMenuCanvas::RoadsideMargin;
	constexpr float Measure = FVaultMenuCanvas::RoadsideMeasure;
	constexpr float BodySize = FVaultMenuCanvas::RoadsideBodySize, Row = 48, FactH = 25, FactLabelW = 120;
	FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};

	const auto Lines = Draw.Wrap(Page.Body, BodySize, Measure);
	const float ContentTop = Draw.RoadsideContent(Lines);
	const float FieldH = Details.Typed ? 66 : 0;
	const float RowsH = Page.Rows.Num() * Row;
	const float FactsGap = !Page.Rows.IsEmpty() && !Details.Facts.IsEmpty() ? 14 : 0;
	const float ContentH = FieldH + RowsH + FactsGap + Details.Facts.Num() * FactH;
	// Keep a line for the refusal, so the frame stays still when one appears.
	const float RefusalTop = ContentTop + ContentH + 6;
	const float H = RefusalTop + 24 + 58;

	Draw.Roadside(Page, Lines, H);

	float Top = ContentTop;
	if (Details.Typed)
	{
		constexpr float TextSize = 1.25f;
		Draw.Box(Margin, Top, Measure, 36, Gold);
		Draw.Box(Margin + 1, Top + 1, Measure - 2, 34, Inset);
		Draw.Label(*Details.Typed, Margin + 12, Top + 7, TextSize, Paper, Measure - 28);
		const float TextW = FMath::Min(Draw.Width(*Details.Typed, TextSize), Measure - 28);
		Draw.Box(Margin + 13 + TextW, Top + 7, 2, 22, Gold);
		const float CountW = Draw.Width(Details.Count, 1.f);
		Draw.Label(Details.Count, W - Margin - CountW, Top + 41, 1.f, Muted, CountW);
	}
	Top += FieldH;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index, Top += Row)
	{
		const bool bSelected = Index == Page.Selected;
		if (bSelected)
			Draw.Selection(Margin - 4, Top, Measure + 8, Row - 3);
		const FString Value = Details.Values.IsValidIndex(Index) ? Details.Values[Index] : FString();
		const float ValueW = Draw.Width(Value, 1.25f);
		const float TextW = Measure - 28 - ValueW;
		Draw.Label(Page.Rows[Index], Margin + 16, Top + 4, 1.25f, bSelected ? Paper : Muted, TextW);
		Draw.Label(Value, W - Margin - 8 - ValueW, Top + 11, 1.25f, Gold, ValueW + 1);
		if (Page.Details.IsValidIndex(Index))
			Draw.Label(Page.Details[Index], Margin + 16, Top + 25, .94f, Muted, TextW);
	}
	if (FactsGap > 0)
		Draw.Box(Margin, Top + 4, Measure, 1, Rule);
	Top += FactsGap;
	for (const auto& Fact : Details.Facts)
	{
		Draw.Label(Fact.Label, Margin, Top + 2, BodySize, Muted, FactLabelW - 8);
		Draw.Label(Fact.Value, Margin + FactLabelW, Top + 2, BodySize, Paper, Measure - FactLabelW);
		Top += FactH;
	}
	Draw.Label(Details.Refusal, Margin, RefusalTop, BodySize, Gold, Measure);
	Draw.Footer(Page.Help, Margin, H - 48, Measure);
}
