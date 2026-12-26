#include "VaultPainter.h"
#include "VaultHUD.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/Texture2D.h"
#include "EngineFontServices.h"
#include "Fonts/CompositeFont.h"
#include "Fonts/FontMeasure.h"
#include "Misc/Paths.h"

FVaultPainter::FVaultPainter(AVaultHUD& InHUD, UCanvas& InCanvas)
    : HUD(InHUD), Canvas(InCanvas), S(FMath::Min(InCanvas.ClipX / 1280.f, InCanvas.ClipY / 720.f))
{
}
FVaultPainter FVaultPainter::At(float L, float T) const
{
	FVaultPainter Moved = *this;
	Moved.X += L * S;
	Moved.Y += T * S;
	return Moved;
}
float FVaultPainter::ScreenW() const
{
	return Canvas.ClipX / S;
}
float FVaultPainter::ScreenH() const
{
	return Canvas.ClipY / S;
}

FSlateFontInfo FVaultPainter::Typeface(EVaultFace Face, float Pixels)
{
	auto Load = [](const TCHAR* Name, const TCHAR* File) {
		auto Font =
		    MakeShared<FStandaloneCompositeFont>(Name, FPaths::ProjectContentDir() / TEXT("Fonts") / File,
		                                         EFontHinting::Default, EFontLoadingPolicy::LazyLoad);
		// Characters from before these typefaces can have names in letters that only this one has.
		Font->FallbackTypeface.Typeface.AppendFont(
		    Name, FPaths::EngineContentDir() / TEXT("Slate/Fonts/Roboto-Regular.ttf"), EFontHinting::Default,
		    EFontLoadingPolicy::LazyLoad);
		return Font;
	};
	static const TSharedPtr<const FCompositeFont> Faces[] = {
	    Load(TEXT("Regular"), TEXT("Alegreya-Regular.ttf")), Load(TEXT("Bold"), TEXT("Alegreya-Bold.ttf")),
	    Load(TEXT("Heading"), TEXT("AlegreyaSC-Bold.ttf"))};
	constexpr float PointsPerPixel = .75f;
	return FSlateFontInfo(Faces[static_cast<int32>(Face)], Pixels * PointsPerPixel);
}
FSlateFontInfo FVaultPainter::Font(float Size, EVaultFace Face) const
{
	// Rasterize each face at its displayed size so that text stays sharp at every resolution.
	return Typeface(Face, Size * S);
}
float FVaultPainter::Width(const FString& Text, float Size, EVaultFace Face) const
{
	const auto Measure = FEngineFontServices::Get().GetFontMeasure();
	return Measure ? static_cast<float>(Measure->Measure(Text, Font(Size, Face)).X) / S : 0.f;
}
void FVaultPainter::Label(const FString& Text, float L, float T, float Size, const FLinearColor& Color,
                          float MaxWidth, EVaultFace Face) const
{
	if (Text.IsEmpty() || MaxWidth <= 0)
		return;
	const float Fit = FMath::Min(1.f, MaxWidth / FMath::Max(1.f, Width(Text, Size, Face)));
	// Keep a shrunken line on the same baseline.
	const float Drop = (1 - Fit) * Size;
	FCanvasTextItem Item(FVector2D(FMath::RoundToFloat(X + L * S), FMath::RoundToFloat(Y + (T + Drop) * S)),
	                     FText::FromString(Text), Font(Size * Fit, Face), Color);
	// The typeface above does the drawing, but the canvas skips text that names no font asset as well.
	Item.Font = UEngine::GetMediumFont();
	Canvas.DrawItem(Item);
}
void FVaultPainter::LabelRight(const FString& Text, float R, float T, float Size, const FLinearColor& Color,
                               float MaxWidth, EVaultFace Face) const
{
	const float W = FMath::Min(MaxWidth, Width(Text, Size, Face));
	Label(Text, R - W, T, Size, Color, W + 1, Face);
}
void FVaultPainter::LabelCentred(const FString& Text, float Centre, float T, float Size,
                                 const FLinearColor& Color, float MaxWidth, EVaultFace Face) const
{
	const float W = FMath::Min(MaxWidth, Width(Text, Size, Face));
	Label(Text, Centre - W / 2, T, Size, Color, W + 1, Face);
}
FString FVaultPainter::Clip(const FString& Text, float Size, float MaxWidth, EVaultFace Face) const
{
	if (Width(Text, Size, Face) <= MaxWidth)
		return Text;
	FString Short = Text;
	while (!Short.IsEmpty() && Width(Short + TEXT("..."), Size, Face) > MaxWidth)
		Short.LeftChopInline(1);
	return Short.TrimEnd() + TEXT("...");
}
TArray<FString> FVaultPainter::Wrap(const FString& Text, float Size, float MaxWidth, EVaultFace Face) const
{
	TArray<FString> Blocks, Lines;
	Text.ParseIntoArrayLines(Blocks);
	for (const FString& Block : Blocks)
	{
		TArray<FString> Words;
		Block.ParseIntoArrayWS(Words);
		FString Current;
		for (const FString& Word : Words)
		{
			const FString Longer = Current.IsEmpty() ? Word : Current + TEXT(" ") + Word;
			if (!Current.IsEmpty() && Width(Longer, Size, Face) > MaxWidth)
			{
				Lines.Add(Current);
				Current = Word;
			}
			else
				Current = Longer;
		}
		if (!Current.IsEmpty())
			Lines.Add(Current);
	}
	return Lines;
}
float FVaultPainter::Paragraph(const FString& Text, float L, float T, float Size, const FLinearColor& Color,
                               float MaxWidth) const
{
	const auto Lines = Wrap(Text, Size, MaxWidth);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Label(Lines[Index], L, T + LineHeight(Size) * Index, Size, Color, MaxWidth);
	return LineHeight(Size) * Lines.Num();
}

void FVaultPainter::Box(float L, float T, float W, float H, const FLinearColor& Color) const
{
	HUD.DrawRect(Color, X + L * S, Y + T * S, W * S, H * S);
}
void FVaultPainter::Outline(float L, float T, float W, float H, const FLinearColor& Color,
                            float Thickness) const
{
	Box(L, T, W, Thickness, Color);
	Box(L, T + H - Thickness, W, Thickness, Color);
	Box(L, T + Thickness, Thickness, H - 2 * Thickness, Color);
	Box(L + W - Thickness, T + Thickness, Thickness, H - 2 * Thickness, Color);
}
void FVaultPainter::Line(float L, float T, float R, float B, const FLinearColor& Color, float Thickness) const
{
	HUD.DrawLine(X + L * S, Y + T * S, X + R * S, Y + B * S, Color, Thickness * S);
}
void FVaultPainter::Arrow(float L, float Middle) const
{
	Line(L, Middle, L + 18, Middle, VaultPaint::Amber, 1.5f);
	Line(L + 12, Middle - 5, L + 18, Middle, VaultPaint::Amber, 1.5f);
	Line(L + 12, Middle + 5, L + 18, Middle, VaultPaint::Amber, 1.5f);
}
void FVaultPainter::Diamond(float CX, float CY, float Radius) const
{
	auto Fill = [&](float R, const FLinearColor& Color) {
		const FVector2D Centre(X + CX * S, Y + CY * S), Across(R * S, 0), Down(0, R * S);
		for (const FVector2D& Tip : {Centre - Down, Centre + Down})
		{
			FCanvasTriangleItem Half(Centre - Across, Centre + Across, Tip, GWhiteTexture);
			Half.SetColor(Color);
			Canvas.DrawItem(Half);
		}
	};
	Fill(Radius, VaultPaint::DarkTimber);
	Fill(Radius - 1.5f, VaultPaint::Bronze);
}
void FVaultPainter::Picture(UTexture2D* Texture, float L, float T, float Size) const
{
	if (Texture)
		HUD.DrawTexture(Texture, X + L * S, Y + T * S, Size * S, Size * S, 0, 0, 1, 1, FLinearColor::White,
		                BLEND_Translucent);
	else
		Diamond(L + Size / 2, T + Size / 2, Size / 6);
}
void FVaultPainter::Dim(float Opacity) const
{
	HUD.DrawRect(VaultPaint::Shade(4, 12, 13, Opacity), 0, 0, Canvas.ClipX, Canvas.ClipY);
}
void FVaultPainter::Planks(float L, float T, float W, float H) const
{
	using namespace VaultPaint;
	Box(L, T, W, H, Teal);
	const int32 Count = FMath::Max(1, FMath::RoundToInt(W / 116));
	const float Board = W / Count;
	for (int32 Index = 0; Index < Count; ++Index)
	{
		const float Left = L + Board * Index;
		// Neighbouring boards never took the paint alike.
		if (Index % 3 == 1)
			Box(Left, T, Board, H, DeepTeal.CopyWithNewOpacity(.24f));
		else if (Index % 3 == 2)
			Box(Left, T, Board, H, ChosenTile.CopyWithNewOpacity(.07f));
		if (Index > 0)
		{
			Box(Left - 1, T, 2, H, DeepTeal.CopyWithNewOpacity(.75f));
			Box(Left + 1, T, 1, H, ChosenTile.CopyWithNewOpacity(.28f));
		}
	}
}
void FVaultPainter::Panel(float W, float H) const
{
	using namespace VaultPaint;
	Box(5, 8, W, H, FLinearColor(0, 0, 0, .45f));
	Box(0, 0, W, H, Timber);
	// The grain runs along each beam.
	for (const float Grain : {5.f, 10.f})
	{
		for (const float Beam : {Grain, H - FrameWidth + Grain})
			Box(2, Beam, W - 4, 1, DarkTimber);
		for (const float Post : {Grain, W - FrameWidth + Grain})
			Box(Post, FrameWidth, 1, H - 2 * FrameWidth, DarkTimber);
	}
	Outline(0, 0, W, H, DullBronze);
	Planks(FrameWidth, FrameWidth, W - 2 * FrameWidth, H - 2 * FrameWidth);
	Outline(FrameWidth, FrameWidth, W - 2 * FrameWidth, H - 2 * FrameWidth, DarkTimber, 3);
	Outline(FrameWidth + 3, FrameWidth + 3, W - 2 * FrameWidth - 6, H - 2 * FrameWidth - 6, Bronze);
	constexpr float Middle = FrameWidth / 2;
	for (const float Across : {Middle, W - Middle})
		for (const float Down : {Middle, H - Middle})
			Diamond(Across, Down, 7);
}
void FVaultPainter::Plate(float L, float T, float W, float H) const
{
	using namespace VaultPaint;
	Box(L, T, W, H, DeepTeal.CopyWithNewOpacity(.9f));
	Outline(L, T, W, H, DarkTimber, 2);
	Outline(L + 2, T + 2, W - 4, H - 4, DullBronze);
}
void FVaultPainter::Leaf(float L, float T, float W, float H) const
{
	using namespace VaultPaint;
	Box(L + 2, T + 4, W, H, FLinearColor(0, 0, 0, .35f));
	Box(L, T, W, H, Parchment);
	// Handling has darkened the edges.
	for (const float Edge : {0.f, 4.f, 9.f})
		Outline(L + Edge, T + Edge, W - 2 * Edge, H - 2 * Edge, FadedInk.CopyWithNewOpacity(.16f), 5);
	Outline(L, T, W, H, FadedInk);
}
void FVaultPainter::Rule(float L, float T, float W) const
{
	Box(L, T, W, 1, VaultPaint::DullBronze);
	Diamond(L + W / 2, T + .5f, 4);
}
void FVaultPainter::Gauge(float L, float T, float W, float Value, int32 Maximum,
                          const FLinearColor& Fill) const
{
	using namespace VaultPaint;
	constexpr float H = 9;
	const float Share = Maximum > 0 ? FMath::Clamp(Value / Maximum, 0.f, 1.f) : 0.f;
	Box(L, T, W, H, DarkTimber);
	Box(L + 1, T + 1, (W - 2) * Share, H - 2, Fill);
	Box(L + 1, T + 1, (W - 2) * Share, 2, FMath::Lerp(Fill, Cream, .3f));
	Outline(L, T, W, H, DullBronze);
}

void FVaultPainter::Slot(float L, float T, float W, float H, bool bChosen) const
{
	using namespace VaultPaint;
	Box(L, T, W, H, bChosen ? ChosenTile : Tile);
	if (!bChosen && IsUnderCursor(L, T, W, H))
		Box(L, T, W, H, ChosenTile.CopyWithNewOpacity(.5f));
	Outline(L, T, W, H, bChosen ? Amber : DeepTeal, bChosen ? 2 : 1);
}
void FVaultPainter::Button(const FString& Text, float L, float T, float W, float H, bool bEnabled) const
{
	using namespace VaultPaint;
	const FLinearColor Face = Shade(217, 160, 85), Edge = Shade(138, 90, 38), Words = Shade(36, 22, 11);
	if (bEnabled)
	{
		Box(L, T, W, H, IsUnderCursor(L, T, W, H) ? FMath::Lerp(Face, Heading, .35f) : Face);
		Box(L, T + H - 4, W, 4, Edge);
	}
	else
		Box(L, T, W, H, DeepTeal);
	Outline(L, T, W, H, bEnabled ? DarkTimber : DullBronze);
	constexpr float Size = 21;
	LabelCentred(Text, L + W / 2, T + (H - LineHeight(Size)) / 2 - 2, Size, bEnabled ? Words : Muted, W - 20,
	             EVaultFace::Heading);
}
float FVaultPainter::KeyWidth(const FString& Key) const
{
	return Width(Key, 16, EVaultFace::Bold) + 16;
}
float FVaultPainter::Key(const FString& Key, float L, float T) const
{
	using namespace VaultPaint;
	const float W = KeyWidth(Key);
	Box(L, T, W, HintHeight, Shade(146, 118, 74));
	Box(L, T, W, HintHeight - 3, Shade(230, 211, 168));
	Outline(L, T, W, HintHeight, DarkTimber);
	Label(Key, L + 8, T + 1, 16, Ink, W - 14, EVaultFace::Bold);
	return W;
}
float FVaultPainter::HintWidth(const FVaultBinding& Hint) const
{
	return KeyWidth(Hint.Key) + 8 + Width(Hint.Action, 18);
}
float FVaultPainter::Hint(const FVaultBinding& Hint, float L, float T, float MaxWidth,
                          const FLinearColor& Color) const
{
	const float W = FMath::Min(MaxWidth, HintWidth(Hint));
	const FVaultTouch Does = FVaultTouch::Of(Hint);
	const bool bLit = Does.Kind != EVaultTouch::None && IsUnderCursor(L, T, W, HintHeight);
	const float KeyW = Key(Hint.Key, L, T);
	Label(Hint.Action, L + KeyW + 8, T, 18, bLit ? VaultPaint::Amber : Color, W - KeyW - 7);
	if (Does.Kind != EVaultTouch::None)
		Touch(L, T, W, HintHeight, Does);
	return W;
}
void FVaultPainter::Hints(const TArray<FVaultBinding>& Hints, float L, float T, float W) const
{
	float Needed = 0, Used = 0;
	for (const auto& It : Hints)
		Needed += HintWidth(It);
	// Close the gaps up when the line is full.
	const float Gap = FMath::Clamp((W - Needed) / FMath::Max(1, Hints.Num() - 1), 8.f, 26.f);
	for (const auto& It : Hints)
		Used += Hint(It, L + Used, T, W - Used) + Gap;
}

void FVaultPainter::Touch(float L, float T, float W, float H, FVaultTouch What) const
{
	What.Area = FBox2D(FVector2D(X + L * S, Y + T * S), FVector2D(X + (L + W) * S, Y + (T + H) * S));
	HUD.AddTouch(What);
}
bool FVaultPainter::IsUnderCursor(float L, float T, float W, float H) const
{
	return HUD.IsUnderCursor(
	    FBox2D(FVector2D(X + L * S, Y + T * S), FVector2D(X + (L + W) * S, Y + (T + H) * S)));
}
