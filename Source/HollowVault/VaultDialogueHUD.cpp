#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"

void AVaultHUD::DrawDialogue(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const FVaultPainter Screen(*this, *Canvas);
	constexpr float W = 1160, Margin = 40, SpeechW = 604, RowH = 38, RowGap = 4, BodySize = 22, Top = 40;
	constexpr float RowL = Margin + SpeechW + 32, RowW = W - RowL - Margin;
	constexpr int32 MostRows = 6;
	const auto Lines = Screen.Wrap(Page.Body, BodySize, SpeechW);
	const int32 Shown = FMath::Min(MostRows, Page.Rows.Num());
	const float SpeechH = Lines.Num() * FVaultPainter::LineHeight(BodySize);
	const float H = Top + FMath::Max3(SpeechH, Shown * (RowH + RowGap), 116.f) + 32;
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, Screen.ScreenH() - H - 22);
	Draw.Panel(W, H);

	// The name sits on the top edge of the frame.
	const float NameW = Draw.Width(Page.Title, 28, EVaultFace::Heading) + 48;
	Draw.Box(Margin, -18, NameW, 44, DarkTimber);
	Draw.Outline(Margin, -18, NameW, 44, Bronze, 2);
	Draw.LabelCentred(Page.Title, Margin + NameW / 2, -16, 28, Heading, NameW - 20, EVaultFace::Heading);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Draw.Label(Lines[Index], Margin, Top + FVaultPainter::LineHeight(BodySize) * Index, BodySize, Cream,
		           SpeechW);

	const int32 First = ScrollTo(Scrolled[0], Page.Selected, Shown, Page.Rows.Num());
	for (int32 Index = First; Index < First + Shown; ++Index)
	{
		const float T = Top + (Index - First) * (RowH + RowGap);
		const bool bSelected = Index == Page.Selected;
		if (bSelected)
			Draw.Slot(RowL, T, RowW, RowH, true);
		// Leaving is always the last reply, and Esc does it too.
		const bool bLeaves = Index == Page.Rows.Num() - 1;
		const float KeyW =
		    Draw.Key(bLeaves ? FString(TEXT("Esc")) : FString::FromInt(Index + 1), RowL + 12, T + 6);
		Draw.Label(Page.Rows[Index], RowL + KeyW + 24, T + 5, 20, bSelected ? Heading : Cream,
		           RowW - KeyW - 36);
		Draw.Touch(RowL, T, RowW, RowH, {EVaultTouch::Row, Index});
	}
}

void AVaultHUD::DrawReading(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const FVaultPainter Screen(*this, *Canvas);
	constexpr float W = 660, Margin = 64, Measure = W - 2 * Margin, BodySize = 23, BodyTop = 112;
	constexpr float TurnW = 116, TurnH = 36;
	const bool bPages = !Page.Folio.IsEmpty();
	const float BodyH = Screen.Wrap(Page.Body, BodySize, Measure).Num() * FVaultPainter::LineHeight(BodySize);
	const float H = FMath::Max(BodyTop + BodyH + (bPages ? 90 : 52), 300.f);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - H - 44) / 2);
	Draw.Leaf(0, 0, W, H);
	Draw.LabelCentred(Page.Title, W / 2, 38, 34, Ink, Measure, EVaultFace::Heading);
	Draw.Box(Margin, 92, Measure, 1, FadedInk);
	Draw.Diamond(W / 2, 92, 4);
	Draw.Paragraph(Page.Body, Margin, BodyTop, BodySize, Ink, Measure);
	const float T = H - TurnH - 28;
	if (bPages)
		Draw.LabelCentred(Page.Folio, W / 2, T + 5, 19, FadedInk, Measure - 2 * TurnW);
	// A single page has nothing to turn, and says so by leaving out that hint.
	if (bPages && Page.Help.Num() > 1)
	{
		auto Turn = [&](const TCHAR* Name, float L, int32 Delta) {
			Draw.Button(Name, L, T, TurnW, TurnH, true);
			FVaultTouch What{EVaultTouch::Adjust};
			What.Delta = Delta;
			Draw.Touch(L, T, TurnW, TurnH, What);
		};
		Turn(TEXT("Back"), Margin, -1);
		Turn(TEXT("Next"), W - Margin - TurnW, 1);
	}
	float HintsW = 26.f * FMath::Max(0, Page.Help.Num() - 1);
	for (const auto& Hint : Page.Help)
		HintsW += Draw.HintWidth(Hint);
	Draw.Hints(Page.Help, (W - HintsW) / 2, H + 18, HintsW + 1);
}
