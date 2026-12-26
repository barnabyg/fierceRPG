#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"

namespace
{
constexpr float TradeButtonH = 44;
}

void AVaultHUD::DrawGoods(const FVaultPainter& Draw, const FVaultPage& Page, int32 Side, float L, float W)
{
	using namespace VaultPaint;
	const auto& Tiles = Side == 0 ? Page.Trade->Theirs : Page.Trade->Yours;
	const bool bActive = Side == Page.Section;
	Draw.Label(Page.Sections[Side], L, BookTop, 25, bActive ? Heading : Muted, W, EVaultFace::Heading);
	if (Page.Sections.Num() > 1)
		Draw.Touch(L, BookTop, W, 34, {EVaultTouch::Section, Side});
	constexpr float ListTop = BookTop + 40, RowH = 52, RowGap = 5;
	constexpr int32 Shown = 8;
	const int32 First =
	    ScrollTo(Scrolled[Side], bActive ? Page.Selected : Scrolled[Side], Shown, Tiles.Num());
	for (int32 Index = First; Index < FMath::Min(First + Shown, Tiles.Num()); ++Index)
	{
		const auto& Goods = Tiles[Index];
		const float T = ListTop + (Index - First) * (RowH + RowGap);
		const bool bChosen = bActive && Index == Page.Selected;
		const FLinearColor Words = bChosen ? Heading : Goods.Count == 0 ? Muted : Cream;
		Draw.Slot(L, T, W, RowH, bChosen);
		Draw.Picture(ResolvePackPortrait(Goods.Portrait), L + 6, T + 4, RowH - 8);
		if (Goods.bInUse)
			Draw.Diamond(L + 9, T + 9, 5);
		const float PriceW = Draw.Width(Goods.Price, 18);
		Draw.LabelRight(Goods.Price, L + W - 12, T + 13, 18, Amber, 90);
		const FString Name =
		    Goods.Count == 1 ? Goods.Label : FString::Printf(TEXT("%s   x%d"), *Goods.Label, Goods.Count);
		Draw.Label(Name, L + RowH + 8, T + 12, 19, Words, W - RowH - PriceW - 30);
		Draw.Touch(L, T, W, RowH, {EVaultTouch::Row, Index, Side});
	}
	if (Tiles.IsEmpty())
		Draw.Label(TEXT("Your pack is empty."), L, ListTop + 4, 19, Muted, W);
	if (Tiles.Num() > Shown)
	{
		constexpr float Track = Shown * (RowH + RowGap) - RowGap;
		Draw.Box(L + W + 6, ListTop, 5, Track, DeepTeal);
		Draw.Box(L + W + 6, ListTop + Track * First / Tiles.Num(), 5, Track * Shown / Tiles.Num(), Bronze);
	}
}

void AVaultHUD::DrawTrade(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const auto& Trade = *Page.Trade;
	constexpr float ListW = 336, ListGap = 26, StudyW = BookW - 2 * BookMargin - 2 * (ListW + ListGap);
	const int32 Lists = Page.Sections.Num();
	const float W = BookW - (2 - Lists) * (ListW + ListGap);
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - BookH) / 2);
	Draw.Panel(W, BookH);
	const float PurseW = Draw.Width(Trade.Purse, 22);
	Draw.LabelRight(Trade.Purse, W - BookMargin, 38, 22, Amber, PurseW + 1);
	Draw.Label(Page.Title, BookMargin, 32, 32, Heading, W - 2 * BookMargin - PurseW - 20,
	           EVaultFace::Heading);
	Draw.Rule(BookMargin, 80, W - 2 * BookMargin);
	for (int32 Side = 0; Side < Lists; ++Side)
		DrawGoods(Draw, Page, Side, BookMargin + Side * (ListW + ListGap), ListW);

	const float L = W - BookMargin - StudyW;
	constexpr float ButtonTop = BookFoot - TradeButtonH - 20, TermsTop = ButtonTop - 66;
	if (!Trade.Item.IsEmpty())
		DrawStudy(Draw, Trade, Trade.Price, Page.Body, L, StudyW, TermsTop - 8, 100);
	Draw.Rule(L, TermsTop, StudyW);
	Draw.Label(Trade.Stock, L, TermsTop + 8, 18, Muted, StudyW);
	if (!Trade.Refusal.IsEmpty())
		Draw.Label(Trade.Refusal, L, TermsTop + 33, 18, Worse, StudyW);
	else
	{
		Draw.Label(TEXT("Your purse"), L, TermsTop + 33, 18, Muted, 120);
		const float AfterW = Draw.Width(Trade.After, 18);
		Draw.LabelRight(Trade.After, L + StudyW, TermsTop + 33, 18, Heading, AfterW + 1);
		Draw.Arrow(L + StudyW - AfterW - 30, TermsTop + 46);
		Draw.LabelRight(Trade.Purse, L + StudyW - AfterW - 40, TermsTop + 33, 18, Cream, 110);
	}
	Draw.Button(Trade.Action, L, ButtonTop, StudyW, TradeButtonH, Trade.Refusal.IsEmpty());
	if (Trade.Refusal.IsEmpty())
		Draw.Touch(L, ButtonTop, StudyW, TradeButtonH, {EVaultTouch::Confirm});
	const float ReserveW = Draw.Width(Trade.Reserve, 17);
	Draw.LabelRight(Trade.Reserve, W - BookMargin, BookFoot + 3, 17, Muted, ReserveW + 1);
	Draw.Hints(Page.Help, BookMargin, BookFoot, W - 2 * BookMargin - ReserveW - 20);
}

void AVaultHUD::DrawCraft(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const auto& Craft = *Page.Craft;
	constexpr float StudyW = 380, NeedW = 320, Gap = 40, W = 2 * BookMargin + StudyW + NeedW + Gap;
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - BookH) / 2);
	Draw.Panel(W, BookH);
	Draw.Label(Page.Title, BookMargin, 32, 32, Heading, W - 2 * BookMargin, EVaultFace::Heading);
	Draw.Rule(BookMargin, 80, W - 2 * BookMargin);
	DrawStudy(Draw, Craft, {}, Page.Body, BookMargin, StudyW, BookFoot - 16);

	constexpr float L = BookMargin + StudyW + Gap, RowH = 84, RowTop = BookTop + 42;
	const bool bEnough = Craft.Refusal.IsEmpty();
	Draw.Label(TEXT("Materials"), L, BookTop, 25, Heading, NeedW, EVaultFace::Heading);
	Draw.Box(L, RowTop, NeedW, RowH, DeepTeal.CopyWithNewOpacity(.7f));
	Draw.Outline(L, RowTop, NeedW, RowH, DullBronze);
	Draw.Picture(ResolvePackPortrait(Craft.Material.Portrait), L + 8, RowTop + 8, RowH - 16);
	Draw.Label(Craft.Material.Label, L + RowH + 6, RowTop + 14, 21, Cream, NeedW - RowH - 16);
	Draw.Label(FString::Printf(TEXT("%d owned / %d required"), Craft.Material.Count, Craft.Required),
	           L + RowH + 6, RowTop + 44, 18, bEnough ? Better : Worse, NeedW - RowH - 16);
	Draw.Paragraph(Craft.Refusal, L, RowTop + RowH + 14, 19, Worse, NeedW);
	constexpr float ButtonTop = BookFoot - TradeButtonH - 20;
	Draw.Button(TEXT("Craft"), L, ButtonTop, NeedW, TradeButtonH, bEnough);
	if (bEnough)
		Draw.Touch(L, ButtonTop, NeedW, TradeButtonH, {EVaultTouch::Confirm});
	Draw.Hints(Page.Help, BookMargin, BookFoot, W - 2 * BookMargin);
}
