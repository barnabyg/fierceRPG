#include "VaultHUD.h"
#include "VaultMenuCanvas.h"

void AVaultHUD::DrawSheet(const FVaultPage& Page)
{
	if (!Page.Sheet)
		return;
	using namespace VaultInk;
	const auto& Sheet = *Page.Sheet;
	const float S = FVaultMenuCanvas::Scale(*Canvas);
	constexpr float W = 690, H = 470, Margin = 25, Measure = W - 2 * Margin;
	constexpr float LeftW = 306, RightL = 359, RightW = W - Margin - RightL;
	constexpr float BodySize = 1.06f, Leading = 20, Row = 48;
	const FVaultMenuCanvas Draw{*this, *Canvas, (Canvas->ClipX - W * S) / 2, (Canvas->ClipY - H * S) / 2, S};
	DrawRect(FLinearColor(.006f, .012f, .014f, .66f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Draw.Frame(W, H);

	Draw.Seal(Margin + 12, 34, 13);
	const float IdentityW = Draw.Width(Sheet.Identity, 1.25f);
	Draw.Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - IdentityW - 16);
	Draw.Label(Sheet.Identity, W - Margin - IdentityW, 24, 1.25f, Gold, IdentityW + 1);
	Draw.Box(Margin, 60, Measure, 1, Rule);
	Draw.Box((Margin + LeftW + RightL) / 2, 61, 1, H - 48 - 61, Rule);

	Draw.Label(Sheet.Progress, Margin, 70, 1.f, Muted, LeftW);
	Draw.Label(Sheet.Heading, Margin, 97, 1.4f, Paper, LeftW);
	// Room for three lines, so the rows stay still while the text changes.
	const auto Lines = Draw.Wrap(Page.Body, BodySize, LeftW);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Draw.Label(Lines[Index], Margin, 124 + Leading * Index, BodySize, Paper, LeftW);
	float Top = 192;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index, Top += Row)
	{
		const bool bSelected = Index == Page.Selected;
		if (bSelected)
			Draw.Selection(Margin - 4, Top, LeftW + 8, Row - 3);
		const bool bDetail = Page.Details.IsValidIndex(Index);
		const FString Value = Sheet.Values.IsValidIndex(Index) ? Sheet.Values[Index] : FString();
		const float ValueW = Draw.Width(Value, 1.25f);
		const float TextW = LeftW - 32 - ValueW;
		Draw.Label(Page.Rows[Index], Margin + 16, Top + (bDetail ? 4 : 12), 1.25f, bSelected ? Paper : Muted,
		           TextW);
		Draw.Label(Value, Margin + LeftW - 8 - ValueW, Top + 11, 1.25f, Gold, ValueW + 1);
		if (bDetail)
			Draw.Label(Page.Details[Index], Margin + 16, Top + 25, .94f, Muted, TextW);
	}
	Draw.Box(Margin, 345, LeftW, 1, Rule);
	Draw.Label(TEXT("Skills"), Margin, 352, 1.4f, Paper, LeftW);
	for (int32 Index = 0; Index < Sheet.Skills.Num(); ++Index)
		Draw.Label(Sheet.Skills[Index], Margin, 380 + Leading * Index, BodySize, Muted, LeftW);

	// The world runs on while the sheet is open, so keep the character's health and stamina in view.
	const auto Vitals = Resources();
	auto Meter = [&](const TCHAR* Name, float Value, int32 Maximum, float L, FLinearColor Fill) {
		constexpr float MeterW = 143;
		const FString Number = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Maximum);
		const float NumberW = Draw.Width(Number, 1.f);
		Draw.Label(Name, L, 70, 1.f, Muted, MeterW - NumberW - 6);
		Draw.Label(Number, L + MeterW - NumberW, 70, 1.f, Paper, NumberW + 1);
		Draw.Gauge(L, 91, MeterW, Value, Maximum, Fill);
	};
	Meter(TEXT("Health"), Vitals.Health, Vitals.MaxHealth, RightL, Garnet);
	Meter(Vitals.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Vitals.Stamina, Vitals.MaxStamina,
	      RightL + RightW - 143, Vitals.bExhausted ? Gold : Sage);
	Draw.Label(TEXT("With your gear"), RightL, 110, 1.4f, Paper, RightW);
	constexpr float LabelW = 138, FigureH = 29;
	Top = 142;
	for (const auto& Figure : Sheet.Figures)
	{
		const float L = RightL + LabelW, ValueW = RightW - LabelW;
		Draw.Label(Figure.Label, RightL, Top, 1.12f, Muted, LabelW - 8);
		if (Figure.Next.IsEmpty())
			Draw.Label(Figure.Now, L, Top, 1.12f, Paper, ValueW);
		else
		{
			const float NowW = FMath::Min(Draw.Width(Figure.Now, 1.12f), ValueW / 2 - 26);
			Draw.Label(Figure.Now, L, Top, 1.12f, Paper, NowW + 1);
			const float Arrow = L + NowW + 10, Middle = Top + 10;
			Draw.Line(Arrow, Middle, Arrow + 16, Middle, Gold);
			Draw.Line(Arrow + 11, Middle - 4, Arrow + 16, Middle, Gold);
			Draw.Line(Arrow + 11, Middle + 4, Arrow + 16, Middle, Gold);
			Draw.Label(Figure.Next, Arrow + 26, Top, 1.12f, Gold, ValueW - NowW - 36);
		}
		Top += FigureH;
	}
	Draw.Footer(Page.Help, Margin, H - 48, Measure);
}
