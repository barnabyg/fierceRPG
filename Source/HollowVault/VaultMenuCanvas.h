#pragma once
#include "GameFramework/HUD.h"
#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "EngineFontServices.h"
#include "Fonts/FontMeasure.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "VaultMenu.h"

// Colours and measurements for the vault's engraved interface, in design units.
namespace VaultInk
{
inline const FLinearColor Panel(.014f, .029f, .033f), Inset(.008f, .018f, .021f), Paper(.94f, .88f, .72f),
    Gold(.86f, .56f, .23f), Muted(.62f, .70f, .65f), Rule(.19f, .22f, .19f), Etching(.08f, .13f, .12f),
    Garnet(.71f, .24f, .18f), Sage(.43f, .64f, .41f);
}

struct FVaultMenuCanvas
{
	AHUD& HUD;
	UCanvas& Canvas;
	float X, Y, S;

	// Pixels in a design unit, so that 720 by 540 units always fit. The pack has a larger page of its own.
	static float Scale(const UCanvas& Canvas)
	{
		return FMath::Min(Canvas.ClipX / 720.f, Canvas.ClipY / 540.f);
	}

	void Box(float L, float T, float W, float H, FLinearColor Color) const
	{
		HUD.DrawRect(Color, X + L * S, Y + T * S, W * S, H * S);
	}
	void Line(float L, float T, float R, float B, FLinearColor Color) const
	{
		HUD.DrawLine(X + L * S, Y + T * S, X + R * S, Y + B * S, Color, S);
	}
	// Rasterize each face at its displayed size so that large titles and high-DPI text stay sharp.
	FSlateFontInfo Font(float Size) const
	{
		return FSlateFontInfo(UEngine::GetMediumFont(), 10.5f * Size * S,
		                      Size >= 1.4f ? TEXT("Bold") : TEXT("Regular"));
	}
	float Width(const FString& Text, float Size) const
	{
		const auto Measure = FEngineFontServices::Get().GetFontMeasure();
		return Measure ? Measure->Measure(Text, Font(Size)).X / S : 0.f;
	}
	void Label(const FString& Text, float L, float T, float Size, FLinearColor Color, float MaxWidth) const
	{
		if (Text.IsEmpty() || MaxWidth <= 0)
			return;
		const float Fit = FMath::Min(1.f, MaxWidth / FMath::Max(1.f, Width(Text, Size)));
		auto Face = Font(Size);
		Face.Size *= Fit;
		FCanvasTextItem Item(FVector2D(FMath::RoundToFloat(X + L * S), FMath::RoundToFloat(Y + T * S)),
		                     FText::FromString(Text), Face, Color);
		Canvas.DrawItem(Item);
	}
	// Cut a line that is too long, rather than shrink it.
	FString Clip(const FString& Text, float Size, float MaxWidth) const
	{
		if (Width(Text, Size) <= MaxWidth)
			return Text;
		FString Short = Text;
		while (!Short.IsEmpty() && Width(Short + TEXT("..."), Size) > MaxWidth)
			Short.LeftChopInline(1);
		return Short.TrimEnd() + TEXT("...");
	}
	TArray<FString> Wrap(const FString& Text, float Size, float MaxWidth) const
	{
		TArray<FString> Words, Lines;
		Text.ParseIntoArrayWS(Words);
		FString Current;
		for (const FString& Word : Words)
		{
			const FString Candidate = Current.IsEmpty() ? Word : Current + TEXT(" ") + Word;
			if (!Current.IsEmpty() && Width(Candidate, Size) > MaxWidth)
			{
				Lines.Add(Current);
				Current = Word;
			}
			else
				Current = Candidate;
		}
		if (!Current.IsEmpty())
			Lines.Add(Current);
		return Lines;
	}
	void Frame(float W, float H) const
	{
		using namespace VaultInk;
		Box(3, 5, W, H, FLinearColor(0, 0, 0, .48f));
		Box(0, 0, W, H, Panel);
		Box(0, 0, W, 2, Gold);
		Box(0, H - 1, W, 1, Rule);
		for (float Edge : {0.f, W})
		{
			const float Inward = Edge == 0 ? 1 : -1;
			Line(Edge, 2, Edge + 12 * Inward, 14, Gold);
			Line(Edge, H - 2, Edge + 12 * Inward, H - 14, Gold);
		}
	}
	// The title screen and character creation share a panel beside the road into Hollowmere, which leaves the
	// village in view. Its header stays in one place from page to page, unless a long list needs the height.
	static constexpr float RoadsideW = 580, RoadsideMargin = 25,
	                       RoadsideMeasure = RoadsideW - 2 * RoadsideMargin;
	static constexpr float RoadsideHeaderH = 76, RoadsideBodySize = 1.12f, RoadsideLeading = 22;
	// Where the content below the body starts.
	float RoadsideContent(const TArray<FString>& Lines) const
	{
		return RoadsideHeaderH + (Lines.IsEmpty() ? 0 : Lines.Num() * RoadsideLeading + 12);
	}
	void Roadside(const FVaultPage& Page, const TArray<FString>& Lines, float H)
	{
		using namespace VaultInk;
		constexpr float Margin = RoadsideMargin, Measure = RoadsideMeasure;
		HUD.DrawRect(FLinearColor(.003f, .009f, .01f, .35f), 0, 0, Canvas.ClipX, Canvas.ClipY);
		X = FMath::Min(48.f * S, (Canvas.ClipX - RoadsideW * S) / 2);
		Y = FMath::Min(44.f * S, (Canvas.ClipY - H * S) / 2);
		Frame(RoadsideW, H);
		Seal(Margin + 12, 34, 13);
		const float FolioW = Page.Folio.IsEmpty() ? 0 : Width(Page.Folio, 1.f) + 16;
		Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - FolioW);
		Label(Page.Folio, RoadsideW - Margin - FolioW + 16, 27, 1.f, Gold, FolioW);
		Box(Margin, 60, Measure, 1, Rule);
		for (int32 Index = 0; Index < Lines.Num(); ++Index)
			Label(Lines[Index], Margin, RoadsideHeaderH + RoadsideLeading * Index, RoadsideBodySize, Paper,
			      Measure);
	}
	// A lighter binding for small overlays that sit directly over the scene.
	void Plate(float L, float T, float W, float H) const
	{
		using namespace VaultInk;
		Box(L, T, W, H, Panel.CopyWithNewOpacity(.94f));
		Box(L, T, W, 1, Rule);
		Box(L, T + H - 1, W, 1, Rule);
		for (float Edge : {L, L + W - 9})
			Box(Edge, T, 9, 1, Gold);
	}
	void Gauge(float L, float T, float W, float Value, int32 Maximum, FLinearColor Fill) const
	{
		Box(L, T, W, 5, VaultInk::Rule);
		const float Fraction = Maximum > 0 ? FMath::Clamp(Value / Maximum, 0.f, 1.f) : 0.f;
		Box(L, T, W * Fraction, 5, Fill);
		Box(L, T, W * Fraction, 1, FLinearColor::LerpUsingHSV(Fill, VaultInk::Paper, .35f));
	}
	// The pointed gate and keystone echo the silhouette of the vault entrance.
	void Seal(float CX, float CY, float R) const
	{
		using namespace VaultInk;
		for (float Side : {-1.f, 1.f})
		{
			Line(CX, CY - R, CX + R * Side, CY, Gold);
			Line(CX + R * Side, CY, CX, CY + R, Gold);
			Line(CX, CY - .58f * R, CX + .38f * R * Side, CY - .15f * R, Gold);
			Line(CX + .38f * R * Side, CY - .15f * R, CX + .38f * R * Side, CY + .35f * R, Gold);
		}
		Box(CX - 1, CY - .12f * R, 2, .48f * R, Gold);
	}
	void Selection(float L, float T, float W, float H) const
	{
		using namespace VaultInk;
		Box(L, T, W, H, FLinearColor(.085f, .13f, .12f));
		Box(L, T, 3, H, Gold);
		Line(L + 10, T + H / 2 - 3, L + 13, T + H / 2, Gold);
		Line(L + 13, T + H / 2, L + 10, T + H / 2 + 3, Gold);
	}
	float BindingWidth(const FVaultBinding& Hint) const
	{
		return Width(Hint.Key, .94f) + 21 + Width(Hint.Action, 1.f);
	}
	float Binding(float L, float T, const FVaultBinding& Hint, FLinearColor Tint, float Available) const
	{
		using namespace VaultInk;
		const float W = Width(Hint.Key, .94f) + 14;
		Box(L, T, W, 25, Rule);
		Box(L + 1, T + 1, W - 2, 22, Inset);
		Label(Hint.Key, L + 7, T + 4, .94f, Tint, W - 13);
		Label(Hint.Action, L + W + 7, T + 3, 1.f, Paper, Available - W - 7);
		return W + 7 + Width(Hint.Action, 1.f);
	}
	void Footer(const TArray<FVaultBinding>& Hints, float L, float T, float W) const
	{
		using namespace VaultInk;
		Box(L, T, W, 1, Rule);
		float Used = 0;
		for (const auto& Hint : Hints)
			Used += Binding(L + Used, T + 11, Hint, Gold, W - Used) + 20;
	}
};
