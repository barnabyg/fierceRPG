#include "VaultHUD.h"
#include "VaultMenuCanvas.h"

void AVaultHUD::DrawSheet(const FVaultPage& Page)
{
	if (!Page.Sheet)
		return;
	using namespace VaultInk;
	const auto& Sheet = *Page.Sheet;
	// Three columns: what to choose from, what the choice does, and what the character and gear come to. The
	// first has room for three attributes and six skills, and the last for fifteen numbers.
	constexpr float W = 900, H = 520, Margin = 25, Measure = W - 2 * Margin;
	constexpr float ListW = 254, StudyL = 306, StudyW = 252, RightL = 585, RightW = W - Margin - RightL;
	constexpr float BodySize = 1.12f, Leading = 21, Row = 32, HeadingH = 34, Foot = H - 48;
	const float S = FMath::Min(Canvas->ClipX / (W + 60), Canvas->ClipY / (H + 60));
	const FVaultMenuCanvas Draw{*this, *Canvas, (Canvas->ClipX - W * S) / 2, (Canvas->ClipY - H * S) / 2, S};
	DrawRect(FLinearColor(.006f, .012f, .014f, .66f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Draw.Frame(W, H);

	Draw.Seal(Margin + 12, 34, 13);
	const float IdentityW = Draw.Width(Sheet.Identity, 1.25f);
	Draw.Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - IdentityW - 16);
	Draw.Label(Sheet.Identity, W - Margin - IdentityW, 24, 1.25f, Gold, IdentityW + 1);
	Draw.Box(Margin, 60, Measure, 1, Rule);
	Draw.Box((Margin + ListW + StudyL) / 2, 105, 1, Foot - 113, Rule);
	Draw.Box((StudyL + StudyW + RightL) / 2, 61, 1, Foot - 61, Rule);
	Draw.Label(Sheet.Progress, Margin, 71, 1.06f, Muted, StudyL + StudyW - Margin);

	float Top = 102;
	int32 Group = 0;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index, Top += Row)
	{
		if (Sheet.Groups.IsValidIndex(Group) && Sheet.Groups[Group].FirstRow == Index)
		{
			const auto& Heading = Sheet.Groups[Group++];
			Top += Index > 0 ? 6 : 0;
			const float WaitingW = Draw.Width(Heading.Waiting, 1.06f);
			Draw.Label(Heading.Heading, Margin, Top, 1.4f, Paper, ListW - WaitingW - 8);
			Draw.Label(Heading.Waiting, Margin + ListW - WaitingW, Top + 5, 1.06f, Gold, WaitingW + 1);
			Top += HeadingH;
		}
		const bool bSelected = Index == Page.Selected;
		if (bSelected)
			Draw.Selection(Margin - 4, Top, ListW + 8, Row - 2);
		const FString Value = Sheet.Values.IsValidIndex(Index) ? Sheet.Values[Index] : FString();
		const float ValueW = Draw.Width(Value, 1.06f);
		Draw.Label(Page.Rows[Index], Margin + 16, Top + 5, 1.2f, bSelected ? Paper : Muted,
		           ListW - 28 - ValueW);
		Draw.Label(Value, Margin + ListW - 4 - ValueW, Top + 6, 1.06f,
		           Sheet.Unlearned.Contains(Index) ? Muted : Gold, ValueW + 1);
	}

	Draw.Label(Sheet.Subject, StudyL, 102, 1.4f, Paper, StudyW);
	Top = 136;
	auto Paragraph = [&](const FString& Text, FLinearColor Ink) {
		for (const FString& Line : Draw.Wrap(Text, BodySize, StudyW))
		{
			Draw.Label(Line, StudyL, Top, BodySize, Ink, StudyW);
			Top += Leading;
		}
	};
	Paragraph(Sheet.Description, Paper);
	// Room for six lines above, so that this stays still while the description changes.
	Top = FMath::Max(Top + 10, 136 + 6 * Leading + 10);
	Draw.Box(StudyL, Top, StudyW, 1, Rule);
	Top += 10;
	Paragraph(Page.Body, Muted);

	// The world runs on while the sheet is open, so keep the character's health and stamina in view.
	const auto Vitals = Resources();
	auto Meter = [&](const TCHAR* Name, float Value, int32 Maximum, float L, FLinearColor Fill) {
		constexpr float MeterW = 135;
		const FString Number = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Maximum);
		const float NumberW = Draw.Width(Number, 1.f);
		Draw.Label(Name, L, 70, 1.f, Muted, MeterW - NumberW - 6);
		Draw.Label(Number, L + MeterW - NumberW, 70, 1.f, Paper, NumberW + 1);
		Draw.Gauge(L, 91, MeterW, Value, Maximum, Fill);
	};
	Meter(TEXT("Health"), Vitals.Health, Vitals.MaxHealth, RightL, Garnet);
	Meter(Vitals.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Vitals.Stamina, Vitals.MaxStamina,
	      RightL + RightW - 135, Vitals.bExhausted ? Gold : Sage);
	Draw.Label(TEXT("With your gear"), RightL, 110, 1.4f, Paper, RightW);
	constexpr float LabelW = 138;
	const float FigureH = FMath::Min(27.f, (Foot - 142 - 4) / FMath::Max(1, Sheet.Figures.Num()));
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
	Draw.Footer(Page.Help, Margin, Foot, Measure);
}
