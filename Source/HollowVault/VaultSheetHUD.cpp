#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"

void AVaultHUD::DrawSheet(const FVaultPage& Page)
{
	if (!Page.Sheet)
		return;
	using namespace VaultPaint;
	const auto& Sheet = *Page.Sheet;
	const auto Draw = DrawBook(1, Page.Title, Sheet.Identity);
	// Three columns: what to choose from, what the choice does, and what the character and gear come to. The
	// first has room for three attributes and six skills, and the last for fourteen numbers.
	constexpr float ListW = 340, StudyL = BookMargin + ListW + 34, StudyW = 322;
	constexpr float RightL = StudyL + StudyW + 34, RightW = BookW - BookMargin - RightL;
	constexpr float RowH = 40, HeadingH = 38;
	Draw.Hints(Page.Help, BookMargin, BookFoot, BookW - 2 * BookMargin);

	float Top = BookTop;
	int32 Group = 0;
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index, Top += RowH)
	{
		if (Sheet.Groups.IsValidIndex(Group) && Sheet.Groups[Group].FirstRow == Index)
		{
			const auto& Under = Sheet.Groups[Group++];
			Top += Index > 0 ? 12 : 0;
			const float WaitingW = Draw.Width(Under.Waiting, 19);
			Draw.Label(Under.Heading, BookMargin, Top, 25, Heading, ListW - WaitingW - 10,
			           EVaultFace::Heading);
			Draw.LabelRight(Under.Waiting, BookMargin + ListW, Top + 6, 19, Amber, WaitingW + 1);
			Top += HeadingH;
		}
		const bool bSelected = Index == Page.Selected;
		Draw.Slot(BookMargin, Top, ListW, RowH - 5, bSelected);
		Draw.Touch(BookMargin, Top, ListW, RowH - 5, {EVaultTouch::Row, Index});
		const FString Value = Sheet.Values.IsValidIndex(Index) ? Sheet.Values[Index] : FString();
		const float ValueW = Draw.Width(Value, 19);
		Draw.Label(Page.Rows[Index], BookMargin + 14, Top + 3, 21, bSelected ? Heading : Cream,
		           ListW - 40 - ValueW);
		Draw.LabelRight(Value, BookMargin + ListW - 14, Top + 4, 19,
		                Sheet.Unlearned.Contains(Index) ? Muted : Amber, ValueW + 1);
	}

	Draw.Label(Sheet.Subject, StudyL, BookTop, 25, Heading, StudyW, EVaultFace::Heading);
	Top =
	    BookTop + HeadingH + Draw.Paragraph(Sheet.Description, StudyL, BookTop + HeadingH, 20, Cream, StudyW);
	// Room for six lines above, so that this stays still while the description changes.
	Top = FMath::Max(Top + 14, BookTop + HeadingH + 6 * FVaultPainter::LineHeight(20) + 14);
	Draw.Rule(StudyL, Top, StudyW);
	Draw.Paragraph(Page.Body, StudyL, Top + 14, 20, Muted, StudyW);
	Draw.Paragraph(Sheet.Progress, StudyL, BookFoot - 52, 18, Muted, StudyW);

	// The world runs on while the sheet is open, so keep the character's health and stamina in view.
	const auto Vitals = Resources();
	constexpr float MeterW = (RightW - 24) / 2;
	auto Meter = [&](const TCHAR* Name, float Value, int32 Maximum, float L, const FLinearColor& Fill) {
		const FString Number = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Maximum);
		const float NumberW = Draw.Width(Number, 18);
		Draw.Label(Name, L, BookTop + 2, 18, Cream, MeterW - NumberW - 8);
		Draw.LabelRight(Number, L + MeterW, BookTop + 2, 18, Cream, NumberW + 1);
		Draw.Gauge(L, BookTop + 28, MeterW, Value, Maximum, Fill);
	};
	Meter(TEXT("Health"), Vitals.Health, Vitals.MaxHealth, RightL, VaultPaint::Health);
	Meter(Vitals.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Vitals.Stamina, Vitals.MaxStamina,
	      RightL + RightW - MeterW, Vitals.StaminaInk());
	Draw.Label(TEXT("With your gear"), RightL, BookTop + 50, 25, Heading, RightW, EVaultFace::Heading);
	constexpr float LabelW = 158, ValueW = RightW - LabelW;
	Top = BookTop + 50 + HeadingH;
	const float FigureH = FMath::Min(30.f, (BookFoot - 14 - Top) / FMath::Max(1, Sheet.Figures.Num()));
	for (const auto& Figure : Sheet.Figures)
	{
		const float L = RightL + LabelW;
		Draw.Label(Figure.Label, RightL, Top, 18, Muted, LabelW - 8);
		if (Figure.Next.IsEmpty())
			Draw.Label(Figure.Now, L, Top, 18, Cream, ValueW);
		else
		{
			const float NowW = FMath::Min(Draw.Width(Figure.Now, 18), ValueW / 2 - 20);
			Draw.Label(Figure.Now, L, Top, 18, Cream, NowW + 1);
			const float Arrow = L + NowW + 9, Middle = Top + 13;
			Draw.Line(Arrow, Middle, Arrow + 18, Middle, Amber, 1.5f);
			Draw.Line(Arrow + 12, Middle - 5, Arrow + 18, Middle, Amber, 1.5f);
			Draw.Line(Arrow + 12, Middle + 5, Arrow + 18, Middle, Amber, 1.5f);
			Draw.Label(Figure.Next, Arrow + 27, Top, 18, Better, ValueW - NowW - 36);
		}
		Top += FigureH;
		Draw.Box(RightL, Top - 2, RightW, 1, DeepTeal);
	}
}
