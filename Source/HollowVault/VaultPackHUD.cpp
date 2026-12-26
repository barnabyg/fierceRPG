#include "VaultHUD.h"
#include "VaultPainter.h"
#include "Engine/Canvas.h"
#include "Engine/Texture2D.h"

UTexture2D* AVaultHUD::ResolvePackPortrait(const FString& Path)
{
	if (Path.IsEmpty())
		return nullptr;
	auto* Found = Portraits.Find(Path);
	return Found ? *Found : Portraits.Add(Path, LoadObject<UTexture2D>(nullptr, *Path));
}
int32 AVaultHUD::ScrollTo(int32& First, int32 Selected, int32 Shown, int32 Total)
{
	First = FMath::Clamp(First, Selected - Shown + 1, FMath::Max(0, Selected));
	First = FMath::Clamp(First, 0, FMath::Max(0, Total - Shown));
	return First;
}

FVaultPainter AVaultHUD::DrawBook(int32 Tab, const FString& Heading, const FString& Side)
{
	using namespace VaultPaint;
	const FVaultPainter Screen(*this, *Canvas);
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - BookW) / 2, (Screen.ScreenH() - BookH) / 2);
	Draw.Panel(BookW, BookH);
	const FVaultBinding Tabs[] = {
	    {TEXT("Tab"), TEXT("Pack")}, {TEXT("C"), TEXT("Character")}, {TEXT("J"), TEXT("Journal")}};
	constexpr float Top = 32, H = 40;
	float L = BookMargin;
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Tabs); ++Index)
	{
		const float KeyW = Draw.KeyWidth(Tabs[Index].Key);
		const float W = KeyW + Draw.Width(Tabs[Index].Action, 23, EVaultFace::Heading) + 38;
		Draw.Slot(L, Top, W, H, Index == Tab);
		Draw.Key(Tabs[Index].Key, L + 12, Top + 7);
		Draw.Label(Tabs[Index].Action, L + KeyW + 24, Top + 4, 23, Index == Tab ? VaultPaint::Heading : Muted,
		           W - KeyW - 34, EVaultFace::Heading);
		Draw.Touch(L, Top, W, H, {EVaultTouch::Tab, Index});
		L += W + 8;
	}
	const float SideW = Draw.Width(Side, 20);
	Draw.LabelRight(Side, BookW - BookMargin, Top + 7, 20, Amber, 360);
	Draw.LabelRight(Heading, BookW - BookMargin - (SideW > 0 ? SideW + 26 : 0), Top + 4, 24,
	                VaultPaint::Heading, BookW - 2 * BookMargin - SideW - L, EVaultFace::Heading);
	Draw.Rule(BookMargin, 80, BookW - 2 * BookMargin);
	return Draw;
}

namespace
{
constexpr float WornW = 214, GridL = 280, TileW = 112, TileH = 130, TileGap = 8;
constexpr float GridW = FVaultPackDetails::Columns * (TileW + TileGap) - TileGap;
constexpr float StudyL = GridL + GridW + 34;
constexpr int32 GridRows = 3;

void DrawTile(const FVaultPainter& Draw, UTexture2D* Picture, const FVaultTile& Tile, float L, float T,
              bool bChosen)
{
	using namespace VaultPaint;
	Draw.Slot(L, T, TileW, TileH, bChosen);
	constexpr float Size = 78;
	Draw.Picture(Picture, L + (TileW - Size) / 2, T + 6, Size);
	constexpr float NameSize = 16;
	const auto Lines = Draw.Wrap(Tile.Label, NameSize, TileW - 10);
	const float NameTop = T + (Lines.Num() > 1 ? 84 : 94);
	for (int32 Index = 0; Index < FMath::Min(2, Lines.Num()); ++Index)
		Draw.LabelCentred(Lines[Index], L + TileW / 2, NameTop + 20 * Index, NameSize,
		                  bChosen ? Heading : Cream, TileW - 8);
	if (Tile.Count > 1)
	{
		const FString Count = FString::Printf(TEXT("x%d"), Tile.Count);
		Draw.LabelRight(Count, L + TileW - 8, T + 3, 18, Amber, 50, EVaultFace::Bold);
	}
	if (Tile.bInUse)
		Draw.Diamond(L + 13, T + 13, 7);
}
} // namespace

void AVaultHUD::DrawPack(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const FVaultPackDetails& Pack = *Page.Pack;
	const auto Draw = DrawBook(0, Pack.Progress, Pack.Purse);

	// What the character wears and holds, over how they are.
	float Top = BookTop;
	auto Worn = [&](const TCHAR* Place, const FString& Item, const FString& Portrait) {
		constexpr float H = 94, Size = 70;
		Draw.Box(BookMargin, Top, WornW, H, DeepTeal.CopyWithNewOpacity(.7f));
		Draw.Outline(BookMargin, Top, WornW, H, DullBronze);
		if (!Portrait.IsEmpty())
			Draw.Picture(ResolvePackPortrait(Portrait), BookMargin + 8, Top + 12, Size);
		else
			Draw.Diamond(BookMargin + 8 + Size / 2, Top + H / 2, 6);
		constexpr float TextL = BookMargin + Size + 16, TextW = WornW - Size - 22;
		Draw.Label(Place, TextL, Top + 12, 17, Amber, TextW);
		const auto Lines = Draw.Wrap(Item, 19, TextW);
		for (int32 Index = 0; Index < FMath::Min(2, Lines.Num()); ++Index)
			Draw.Label(Lines[Index], TextL, Top + 34 + 23 * Index, 19, Portrait.IsEmpty() ? Muted : Cream,
			           TextW);
		Top += H + 10;
	};
	Worn(TEXT("Main hand"), Pack.MainHand, Pack.MainHandPortrait);
	Worn(TEXT("Off hand"), Pack.OffHand, Pack.OffHandPortrait);
	Worn(TEXT("Body"), Pack.Body, Pack.BodyPortrait);
	const auto Vitals = Resources();
	Top += 14;
	auto Meter = [&](const TCHAR* Name, float Value, int32 Maximum, const FLinearColor& Fill) {
		Draw.Label(Name, BookMargin, Top, 19, Cream, 120);
		Draw.LabelRight(FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Maximum),
		                BookMargin + WornW, Top, 19, Cream, 100);
		Draw.Gauge(BookMargin, Top + 28, WornW, Value, Maximum, Fill);
		Top += 52;
	};
	Meter(TEXT("Health"), Vitals.Health, Vitals.MaxHealth, VaultPaint::Health);
	Meter(Vitals.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Vitals.Stamina, Vitals.MaxStamina,
	      Vitals.StaminaInk());
	Draw.Paragraph(Pack.Waiting, BookMargin, Top + 2, 18, Amber, WornW);

	float Chip = GridL;
	for (int32 Index = 0; Index < Page.Sections.Num() && Page.Sections.Num() > 1; ++Index)
	{
		const float W = Draw.Width(Page.Sections[Index], 18) + 22;
		Draw.Slot(Chip, BookTop, W, 32, Index == Page.Section);
		Draw.LabelCentred(Page.Sections[Index], Chip + W / 2, BookTop + 3, 18,
		                  Index == Page.Section ? Heading : Muted, W - 10);
		Draw.Touch(Chip, BookTop, W, 32, {EVaultTouch::Section, Index});
		Chip += W + 6;
	}
	constexpr float GridTop = BookTop + 46;
	constexpr int32 Columns = FVaultPackDetails::Columns;
	const int32 Rows = FMath::DivideAndRoundUp(Pack.Tiles.Num(), Columns);
	const int32 First = ScrollTo(Scrolled[0], Page.Selected / Columns, GridRows, Rows);
	for (int32 Place = 0; Place < GridRows * Columns; ++Place)
	{
		const int32 Index = First * Columns + Place;
		const float L = GridL + (Place % Columns) * (TileW + TileGap);
		const float T = GridTop + (Place / Columns) * (TileH + TileGap);
		if (!Pack.Tiles.IsValidIndex(Index))
		{
			Draw.Box(L, T, TileW, TileH, DeepTeal.CopyWithNewOpacity(.4f));
			Draw.Outline(L, T, TileW, TileH, DeepTeal);
			continue;
		}
		DrawTile(Draw, ResolvePackPortrait(Pack.Tiles[Index].Portrait), Pack.Tiles[Index], L, T,
		         Index == Page.Selected);
		Draw.Touch(L, T, TileW, TileH, {EVaultTouch::Row, Index});
	}
	if (Rows > GridRows)
	{
		constexpr float Track = GridRows * (TileH + TileGap) - TileGap;
		Draw.Box(GridL + GridW + 8, GridTop, 5, Track, DeepTeal);
		Draw.Box(GridL + GridW + 8, GridTop + Track * First / Rows, 5, Track * GridRows / Rows, Bronze);
	}

	constexpr float StudyW = BookW - BookMargin - StudyL;
	Draw.Hints(Page.Help, BookMargin, BookFoot, BookW - 2 * BookMargin);
	if (Pack.TotalStacks == 0)
	{
		Draw.Label(Page.Body, StudyL, BookTop + 46, 22, Cream, StudyW);
		Draw.Label(Pack.Advice, StudyL, BookTop + 80, 22, Amber, StudyW);
		return;
	}
	constexpr float ButtonH = 44, ButtonTop = BookFoot - ButtonH - 20;
	DrawStudy(Draw, Pack, Pack.Appraisal, Page.Body, StudyL, StudyW, ButtonTop - 6);
	if (!Pack.Action.IsEmpty())
	{
		Draw.Button(Pack.Action, StudyL, ButtonTop, StudyW, ButtonH, true);
		Draw.Touch(StudyL, ButtonTop, StudyW, ButtonH, {EVaultTouch::Confirm});
	}
}

void AVaultHUD::DrawStudy(const FVaultPainter& Draw, const FVaultStudy& Study, const FString& Worth,
                          const FString& Description, float L, float W, float Bottom, float PictureSize)
{
	using namespace VaultPaint;
	const float TextL = L + PictureSize + 14, TextW = W - PictureSize - 14;
	Draw.Box(L, BookTop, PictureSize, PictureSize, DeepTeal.CopyWithNewOpacity(.7f));
	Draw.Outline(L, BookTop, PictureSize, PictureSize, DullBronze);
	Draw.Picture(ResolvePackPortrait(Study.Portrait), L + 4, BookTop + 4, PictureSize - 8);
	float Top = BookTop - 2;
	const auto Name = Draw.Wrap(Study.Item, 27, TextW, EVaultFace::Heading);
	for (int32 Index = 0; Index < FMath::Min(2, Name.Num()); ++Index, Top += 31)
		Draw.Label(Name[Index], TextL, Top, 27, Heading, TextW, EVaultFace::Heading);
	Draw.Label(Study.Category, TextL, Top + 6, 18, Muted, TextW);
	Draw.Label(Worth, TextL, Top + 30, 18, Amber, TextW);

	Top = FMath::Max(BookTop + PictureSize, Top + 54) + 12;
	for (const auto& Measure : Study.Measures)
	{
		constexpr float ChangeW = 104;
		Draw.Label(Measure.Label, L, Top, 18, Muted, 160);
		Draw.LabelRight(Measure.Value, L + W - ChangeW, Top, 18, Cream, 110);
		Draw.LabelRight(Measure.Change, L + W, Top, 18, Measure.bBetter ? Better : Worse, ChangeW - 10);
		Top += 25;
		Draw.Box(L, Top - 1, W, 1, DeepTeal);
	}
	if (!Study.Against.IsEmpty())
	{
		Draw.LabelRight(TEXT("Compared with ") + Study.Against, L + W, Top + 2, 16, Muted, W);
		Top += 24;
	}
	// The longest description still fits at a smaller size.
	float BodySize = 19;
	while (BodySize > 14 &&
	       Draw.Wrap(Description, BodySize, W).Num() * FVaultPainter::LineHeight(BodySize) > Bottom - Top - 8)
		BodySize -= 1;
	Draw.Paragraph(Description, L, Top + 8, BodySize, Cream, W);
}
