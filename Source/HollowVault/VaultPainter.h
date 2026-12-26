#pragma once
#include "CoreMinimal.h"
#include "Fonts/SlateFontInfo.h"
#include "VaultMenu.h"

class AVaultHUD;
class UCanvas;
class UTexture2D;

// The colours of Hollowmere's own boards: teal planks, dark timber, bronze and parchment.
namespace VaultPaint
{
inline FLinearColor Shade(uint8 Red, uint8 Green, uint8 Blue, float Opacity = 1)
{
	return FLinearColor(FColor(Red, Green, Blue)).CopyWithNewOpacity(Opacity);
}
inline const FLinearColor Teal = Shade(17, 54, 57), DeepTeal = Shade(10, 34, 36), Tile = Shade(21, 63, 66),
                          ChosenTile = Shade(40, 88, 90), Timber = Shade(42, 29, 21),
                          DarkTimber = Shade(27, 18, 13), Bronze = Shade(178, 122, 58),
                          DullBronze = Shade(122, 82, 40), Amber = Shade(239, 189, 109),
                          Heading = Shade(247, 227, 178), Cream = Shade(240, 228, 198),
                          Muted = Shade(208, 192, 150), Parchment = Shade(220, 198, 152),
                          Ink = Shade(42, 26, 14), FadedInk = Shade(104, 78, 48), Health = Shade(184, 68, 47),
                          Stamina = Shade(111, 154, 85), Better = Shade(169, 209, 138),
                          Worse = Shade(240, 160, 131);
} // namespace VaultPaint

enum class EVaultFace : uint8
{
	Regular,
	Bold,
	// Small capitals, for headings and buttons.
	Heading
};

// Draws the interface in units that always fit 1280 by 720 of them on the screen. L and T are the left and
// top edges of what is drawn, from this painter's own corner.
struct FVaultPainter
{
	AVaultHUD& HUD;
	UCanvas& Canvas;
	float X = 0, Y = 0, S = 1;

	FVaultPainter(AVaultHUD& InHUD, UCanvas& InCanvas);
	FVaultPainter At(float L, float T) const;
	float ScreenW() const;
	float ScreenH() const;

	// The game's own typefaces. Size is in pixels at 1280 by 720.
	static FSlateFontInfo Typeface(EVaultFace Face, float Pixels);
	FSlateFontInfo Font(float Size, EVaultFace Face) const;
	float Width(const FString& Text, float Size, EVaultFace Face = EVaultFace::Regular) const;
	static constexpr float LineHeight(float Size)
	{
		return Size * 1.3f;
	}
	// A line that is too long shrinks to fit.
	void Label(const FString& Text, float L, float T, float Size, const FLinearColor& Color, float MaxWidth,
	           EVaultFace Face = EVaultFace::Regular) const;
	void LabelRight(const FString& Text, float R, float T, float Size, const FLinearColor& Color,
	                float MaxWidth, EVaultFace Face = EVaultFace::Regular) const;
	void LabelCentred(const FString& Text, float Centre, float T, float Size, const FLinearColor& Color,
	                  float MaxWidth, EVaultFace Face = EVaultFace::Regular) const;
	// Cut a line that is too long, rather than shrink it.
	FString Clip(const FString& Text, float Size, float MaxWidth,
	             EVaultFace Face = EVaultFace::Regular) const;
	TArray<FString> Wrap(const FString& Text, float Size, float MaxWidth,
	                     EVaultFace Face = EVaultFace::Regular) const;
	// Draws wrapped lines and returns the height that they take.
	float Paragraph(const FString& Text, float L, float T, float Size, const FLinearColor& Color,
	                float MaxWidth) const;

	void Box(float L, float T, float W, float H, const FLinearColor& Color) const;
	void Outline(float L, float T, float W, float H, const FLinearColor& Color, float Thickness = 1) const;
	void Line(float L, float T, float R, float B, const FLinearColor& Color, float Thickness = 1) const;
	// Points right from L, and takes 18 units.
	void Arrow(float L, float Middle) const;
	void Diamond(float CX, float CY, float Radius) const;
	void Picture(UTexture2D* Texture, float L, float T, float Size) const;
	// Darken the world behind a page.
	void Dim(float Opacity) const;
	void Planks(float L, float T, float W, float H) const;
	// Teal planks in a timber frame with a bronze stud at each corner.
	static constexpr float FrameWidth = 16;
	void Panel(float W, float H) const;
	// A small board that sits directly over the scene.
	void Plate(float L, float T, float W, float H) const;
	void Leaf(float L, float T, float W, float H) const;
	void Rule(float L, float T, float W) const;
	void Gauge(float L, float T, float W, float Value, int32 Maximum, const FLinearColor& Fill) const;

	// Something to choose from. The one under the cursor is lit a little.
	void Slot(float L, float T, float W, float H, bool bChosen) const;
	void Button(const FString& Text, float L, float T, float W, float H, bool bEnabled) const;
	float KeyWidth(const FString& Key) const;
	float Key(const FString& Key, float L, float T) const;
	float HintWidth(const FVaultBinding& Hint) const;
	// A key and what it does. A click does the same. Returns the width that it takes.
	static constexpr float HintHeight = 26;
	float Hint(const FVaultBinding& Hint, float L, float T, float MaxWidth,
	           const FLinearColor& Color = VaultPaint::Cream) const;
	void Hints(const TArray<FVaultBinding>& Hints, float L, float T, float W) const;

	// Let the mouse find what was drawn here.
	void Touch(float L, float T, float W, float H, FVaultTouch What) const;
	bool IsUnderCursor(float L, float T, float W, float H) const;
};
