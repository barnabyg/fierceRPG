#include "VaultHUD.h"
#include "VaultInteraction.h"
#include "VaultSpeaker.h"
#include "VaultPuzzle.h"
#include "VaultMenuCanvas.h"
#include "VaultPainter.h"
#include "VaultPlace.h"
#include "VaultGameMode.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "VaultCharacter.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"

FVaultPage AVaultHUD::MenuPage() const
{
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	if (!Hero || Hero->HasMenu())
		return Hero ? Hero->MenuPage() : FVaultPage{};
	FVaultPage Page;
	const auto* Mode = GetWorld()->GetAuthGameMode<AVaultGameMode>();
	const FVector Place = Hero->GetActorLocation();
	// The Barrow leaves the player to explore. The mine asks for more, so its objective stays in view.
	if (Mode && !Mode->Adventures.IsEmpty() &&
	    (VaultPlace::DepthUnderground(Place) < 500 || VaultPlace::IsInMine(Place)))
	{
		Page.Body = ArrivalObjective();
		if (!Hero->HasInteracted())
			Page.Exploration = {
			    {TEXT("WASD"), TEXT("Walk")}, {TEXT("Mouse"), TEXT("Look")}, {TEXT("E"), TEXT("Interact")}};
	}
	if (!Hero->HasInteracted())
		Page.Help.Add({TEXT("Tab"), TEXT("Pack")});
	Page.Help.Add({TEXT("Esc"), TEXT("Controls")});
	return Page;
}
FLinearColor FVaultMeters::StaminaInk() const
{
	const FLinearColor Ink = bExhausted ? VaultPaint::Bronze : VaultPaint::Stamina;
	return bRecoveringFast ? FMath::Lerp(Ink, VaultPaint::Cream, .5f) : Ink;
}
FVaultMeters AVaultHUD::Resources() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()))
		return {Hero->Health(),
		        Hero->Stamina(),
		        Hero->IsExhausted(),
		        Hero->Attributes().MaxHealth(),
		        Hero->Attributes().MaxStamina(),
		        Hero->IsRecoveringFast()};
	return {};
}
AVaultHUD::FInteractionHint AVaultHUD::InteractionHint() const
{
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->CanRetry())
		return {{TEXT("Enter"), TEXT("Retry from ") + Hero->ReturnPointName()}};
	if (Resources().Health == 0)
		return {{{}, TEXT("You have fallen")}};
	if (auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn()); Hero && Hero->HasMenu())
		return {};
	if (auto* Target = IVaultInteraction::Focus(*PlayerOwner))
	{
		const auto Offer = Target->Offer();
		FInteractionHint Hint{{Offer.bAvailable ? TEXT("E") : TEXT(""), Offer.Label}};
		// Keep hands, held details and the lower rays of the Sun clear.
		if (Cast<AVaultPosedSpeaker>(Target) || Cast<AVaultPillar>(Target))
			Hint.TopFraction = .8f;
		return Hint;
	}
	return {};
}

FString AVaultHUD::InteractionPrompt() const
{
	const auto Hint = InteractionHint().Binding;
	return Hint.Key.IsEmpty() ? Hint.Action : TEXT("[") + Hint.Key + TEXT("] ") + Hint.Action;
}
FString AVaultHUD::ArrivalObjective() const
{
	const auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	if (!Hero)
		return {};
	const auto* Adventure = Hero->CurrentAdventure();
	return Adventure ? Adventure->Road(*Hero) : TEXT("Hollowmere has no errand for you now.");
}
FString AVaultHUD::LevelNotice() const
{
	const auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero && !Hero->HasMenu() && !Hero->IsDefeated() ? Hero->LevelNotice() : FString();
}
FString AVaultHUD::CombatPrompt() const
{
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	return Hero && !Hero->HasMenu() && !Hero->IsDefeated() ? Hero->CombatPrompt() : FString();
}
const UVaultVitality* AVaultHUD::FocusedFoe() const
{
	const auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	if (!Hero || Hero->HasMenu() || Hero->IsDefeated())
		return nullptr;
	FVector Eye;
	FRotator Look;
	PlayerOwner->GetPlayerViewPoint(Eye, Look);
	FHitResult Hit;
	GetWorld()->LineTraceSingleByChannel(
	    Hit, Eye, Eye + Look.Vector() * 2000., ECC_Visibility,
	    FCollisionQueryParams(SCENE_QUERY_STAT(VaultFoeHealth), false, Hero));
	const auto* Actor = Hit.GetActor();
	const auto* Life = Actor && !Actor->IsHidden() ? Actor->FindComponentByClass<UVaultVitality>() : nullptr;
	return Life && Life->Health > 0 && Life->MaxHealth() > 0 ? Life : nullptr;
}
namespace
{
constexpr float HudEdge = 24;

void DrawMeters(const FVaultPainter& Draw, const FVaultMeters& Bars)
{
	const int32 Count = int32(Bars.Health < Bars.MaxHealth) + int32(Bars.Stamina < Bars.MaxStamina);
	if (!Count)
		return;
	constexpr float W = 236, RowH = 42;
	const float L = Draw.ScreenW() - W - HudEdge, T = Draw.ScreenH() - HudEdge - Count * RowH - 12;
	Draw.Plate(L, T, W, Count * RowH + 12);
	float Y = T + 7;
	auto Meter = [&](const FString& Label, float Value, int32 Max, const FLinearColor& Fill) {
		if (Value >= Max)
			return;
		const FString Amount = FString::Printf(TEXT("%d / %d"), FMath::CeilToInt(Value), Max);
		Draw.Label(Label, L + 14, Y, 18, VaultPaint::Cream, 110);
		Draw.LabelRight(Amount, L + W - 14, Y, 18, VaultPaint::Cream, 90);
		Draw.Gauge(L + 14, Y + 27, W - 28, Value, Max, Fill);
		Y += RowH;
	};
	Meter(TEXT("Health"), Bars.Health, Bars.MaxHealth, VaultPaint::Health);
	Meter(Bars.bExhausted ? TEXT("Exhausted") : TEXT("Stamina"), Bars.Stamina, Bars.MaxStamina,
	      Bars.StaminaInk());
}

constexpr float FoeW = 400;
void DrawFoeHealth(const FVaultPainter& Draw, const UVaultVitality& Foe)
{
	const float L = (Draw.ScreenW() - FoeW) / 2;
	Draw.Plate(L, 18, FoeW, 58);
	const FString Amount = FString::Printf(TEXT("%d / %d"), Foe.Health, Foe.MaxHealth());
	Draw.Label(Foe.Label, L + 16, 22, 23, VaultPaint::Heading, FoeW - 120, EVaultFace::Heading);
	Draw.LabelRight(Amount, L + FoeW - 16, 26, 18, VaultPaint::Cream, 90);
	Draw.Gauge(L + 16, 57, FoeW - 32, Foe.Health, Foe.MaxHealth(), VaultPaint::Health);
}

float DrawArrival(const FVaultPainter& Draw, float Top, const FVaultPage& Page)
{
	constexpr float L = HudEdge, Most = 470;
	if (Page.Exploration.IsEmpty())
	{
		const float W = FMath::Min(Most, Draw.Width(Page.Body, 20) + 60);
		Draw.Plate(L, Top, W, 42);
		Draw.Diamond(L + 23, Top + 21, 7);
		Draw.Label(Page.Body, L + 42, Top + 7, 20, VaultPaint::Cream, W - 58);
		return Top + 42;
	}
	constexpr float H = 132;
	Draw.Plate(L, Top, Most, H);
	Draw.Label(TEXT("The Hollow Vault"), L + 18, Top + 8, 27, VaultPaint::Heading, Most - 36,
	           EVaultFace::Heading);
	Draw.Label(Page.Body, L + 18, Top + 46, 20, VaultPaint::Cream, Most - 36);
	Draw.Rule(L + 18, Top + 82, Most - 36);
	Draw.Hints(Page.Exploration, L + 18, Top + 94, Most - 36);
	return Top + H;
}

void DrawPrompt(const FVaultPainter& Draw, const FVaultBinding& Hint, float Top)
{
	if (Hint.Action.IsEmpty())
		return;
	const float ContentW = Hint.Key.IsEmpty() ? Draw.Width(Hint.Action, 20) : Draw.HintWidth(Hint);
	const float W = FMath::Min(Draw.ScreenW() - 2 * HudEdge, ContentW + 36);
	const float L = (Draw.ScreenW() - W) / 2;
	Draw.Plate(L, Top, W, 44);
	if (Hint.Key.IsEmpty())
		Draw.Label(Hint.Action, L + 18, Top + 8, 20, VaultPaint::Cream, W - 35);
	else
		Draw.Hint(Hint, L + 18, Top + 9, W - 35);
}

void DrawLevelNotice(const FVaultPainter& Draw, const FString& Notice, const FString& Points, float Top)
{
	if (Notice.IsEmpty())
		return;
	const FVaultBinding Spend{TEXT("C"), TEXT("Points to spend: ") + Points};
	const float W =
	    FMath::Clamp(Points.IsEmpty() ? 0 : Draw.HintWidth(Spend) + 40, 300.f, Draw.ScreenW() - 2 * HudEdge);
	const float Centre = Draw.ScreenW() / 2, L = Centre - W / 2;
	Draw.Plate(L, Top, W, Points.IsEmpty() ? 50 : 88);
	const float NoticeW = Draw.Width(Notice, 26, EVaultFace::Heading);
	Draw.LabelCentred(Notice, Centre, Top + 7, 26, VaultPaint::Heading, W - 80, EVaultFace::Heading);
	for (const float Side : {-1.f, 1.f})
		Draw.Diamond(Centre + Side * (NoticeW / 2 + 20), Top + 26, 6);
	if (!Points.IsEmpty())
		Draw.Hint(Spend, Centre - Draw.HintWidth(Spend) / 2, Top + 50, W - 30);
}
} // namespace

const FVaultTouch* AVaultHUD::Touched() const
{
	const int32 Index =
	    Touches.FindLastByPredicate([this](const FVaultTouch& Touch) { return IsUnderCursor(Touch.Area); });
	return Index == INDEX_NONE ? nullptr : &Touches[Index];
}
void AVaultHUD::FollowCursor(AVaultCharacter& Hero)
{
	const bool bPoint = Hero.HasMenu() || Hero.CanRetry();
	if (bPoint != bPointing)
	{
		bPointing = bPoint;
		PlayerOwner->SetShowMouseCursor(bPoint);
		if (bPoint)
			PlayerOwner->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
		else
			PlayerOwner->SetInputMode(FInputModeGameOnly());
	}
	FVector2D Now;
	if (!bPoint || !PlayerOwner->GetMousePosition(Now.X, Now.Y))
	{
		Cursor.Reset();
		return;
	}
	// A cursor that lies still must not undo what the keyboard chose.
	const bool bMoved = Cursor && !Cursor->Equals(Now, .5);
	Cursor = Now;
	if (const auto* Touch = bMoved ? Touched() : nullptr)
		Hero.PointAt(*Touch);
}

void AVaultHUD::DrawHUD()
{
	Super::DrawHUD();
	FVaultPainter Draw(*this, *Canvas);
	auto* Hero = Cast<AVaultCharacter>(PlayerOwner->GetPawn());
	if (Draw.S <= 0 || !Hero)
		return;
	// The places from the last frame are the ones that the player sees and points at.
	FollowCursor(*Hero);
	Touches.Reset();
	if (Hero->CanRetry())
	{
		FVaultPage Fall;
		Fall.Kind = EVaultPage::Notice;
		Fall.Title = TEXT("You have fallen");
		Fall.Body = TEXT("Retry takes you back there with the gear and progress you had then.");
		Fall.Help = {{TEXT("Enter"), TEXT("Retry from ") + Hero->ReturnPointName()}};
		DrawNotice(Fall);
		return;
	}
	const auto Page = MenuPage();
	if (Page.Pack)
	{
		DrawPack(Page);
		return;
	}
	if (Page.Title.IsEmpty())
		DrawMeters(Draw, Resources());
	if (!Page.Title.IsEmpty())
	{
		if (Page.Kind == EVaultPage::Title)
			DrawTitle(Page);
		else if (Page.Kind == EVaultPage::Creation)
			DrawCreation(Page);
		else if (Page.Kind == EVaultPage::Sheet)
			DrawSheet(Page);
		else if (Page.Kind == EVaultPage::Trade)
			DrawTrade(Page);
		else if (Page.Kind == EVaultPage::Craft)
			DrawCraft(Page);
		else if (Page.Kind == EVaultPage::Notice || Page.Kind == EVaultPage::Ending)
			DrawNotice(Page);
		else if (Page.Kind == EVaultPage::Dialogue)
			DrawDialogue(Page);
		else if (Page.Kind == EVaultPage::Reading)
			DrawReading(Page);
		else
			DrawPage(Page);
		return;
	}
	const float VW = Draw.ScreenW(), VH = Draw.ScreenH();
	// Keep the centre of the interaction ray visible against both firelight and stone.
	Draw.Box(VW / 2 - 3, VH / 2 - 3, 6, 6, VaultPaint::DeepTeal);
	Draw.Box(VW / 2 - 1.5f, VH / 2 - 1.5f, 3, 3, VaultPaint::Cream);

	const auto* Foe = FocusedFoe();
	if (Foe)
		DrawFoeHealth(Draw, *Foe);
	float NoticeTop = Foe ? 90 : 24;
	if (!Page.Body.IsEmpty())
	{
		// Go below the foe's name where the two would meet.
		const float ArrivalTop = Foe && (VW - FoeW) / 2 < 510 ? 90 : 24;
		NoticeTop = DrawArrival(Draw, ArrivalTop, Page) + 12;
	}
	DrawLevelNotice(Draw, LevelNotice(), Hero->PointsWaiting(), NoticeTop);

	if (!Page.Help.IsEmpty())
	{
		float W = 28 + 26 * (Page.Help.Num() - 1);
		for (const auto& Hint : Page.Help)
			W += Draw.HintWidth(Hint);
		Draw.Plate(HudEdge, VH - 66, W, 42);
		Draw.Hints(Page.Help, HudEdge + 14, VH - 58, W - 28);
	}

	const auto Hint = InteractionHint();
	DrawPrompt(Draw, Hint.Binding, VH * Hint.TopFraction);
	DrawPrompt(Draw, {{}, CombatPrompt()}, VH * .69f);
}
void AVaultHUD::DrawNotice(const FVaultPage& Page)
{
	using namespace VaultPaint;
	const FVaultPainter Screen(*this, *Canvas);
	const bool bEnding = Page.Kind == EVaultPage::Ending;
	constexpr float W = 640, Margin = 44, Measure = W - 2 * Margin, RowH = 44, BodySize = 21;
	const auto Lines = Screen.Wrap(Page.Body, BodySize, Measure);
	const float BodyTop = bEnding ? 118 : 94;
	const float RowsTop = BodyTop + Lines.Num() * FVaultPainter::LineHeight(BodySize) + 16;
	const float FootTop = RowsTop + Page.Rows.Num() * RowH + (Page.Rows.IsEmpty() ? 6 : 14);
	const float H = FootTop + FVaultPainter::HintHeight + 38;
	Screen.Dim(.6f);
	const auto Draw = Screen.At((Screen.ScreenW() - W) / 2, (Screen.ScreenH() - H) / 2);
	Draw.Panel(W, H);
	Draw.LabelCentred(Page.Title, W / 2, bEnding ? 38 : 30, bEnding ? 40 : 32, Heading, Measure,
	                  EVaultFace::Heading);
	Draw.Rule(Margin, BodyTop - 14, Measure);
	for (int32 Index = 0; Index < Lines.Num(); ++Index)
		Draw.Label(Lines[Index], Margin, BodyTop + FVaultPainter::LineHeight(BodySize) * Index, BodySize,
		           Cream, Measure);
	for (int32 Index = 0; Index < Page.Rows.Num(); ++Index)
	{
		const float Top = RowsTop + RowH * Index;
		Draw.Slot(Margin, Top, Measure, RowH - 6, Index == Page.Selected);
		Draw.LabelCentred(Page.Rows[Index], W / 2, Top + 4, 21, Index == Page.Selected ? Heading : Cream,
		                  Measure - 30);
		Draw.Touch(Margin, Top, Measure, RowH - 6, {EVaultTouch::Row, Index});
	}
	float HintsW = 26.f * FMath::Max(0, Page.Help.Num() - 1);
	for (const auto& Hint : Page.Help)
		HintsW += Draw.HintWidth(Hint);
	HintsW = FMath::Min(HintsW, Measure);
	Draw.Hints(Page.Help, (W - HintsW) / 2, FootTop, HintsW + 1);
}
void AVaultHUD::DrawPage(const FVaultPage& Page)
{
	using namespace VaultInk;
	const float S = FVaultMenuCanvas::Scale(*Canvas);
	const float VW = Canvas->ClipX / S, VH = Canvas->ClipY / S;
	const bool Dialogue = Page.Kind == EVaultPage::Dialogue;
	const bool Reading = Page.Kind == EVaultPage::Reading;
	const bool Paused = Page.Kind == EVaultPage::Pause;
	const bool Ending = Page.Kind == EVaultPage::Ending;
	const float W = Paused ? 640 : Reading ? 516 : Dialogue ? 430 : 460;
	const float Margin = Reading ? 38 : 25;
	const float Measure = W - 2 * Margin;
	const float BodySize = Reading ? 1.27f : 1.12f;
	FVaultMenuCanvas Draw{*this, *Canvas, 0, 0, S};
	const auto Lines = Draw.Wrap(Page.Body, BodySize, Measure);
	const float Leading = Reading ? 27.f : 22.f;
	const float BodyH = Lines.Num() * Leading;
	const int32 Count = FMath::Min(6, Page.Rows.Num());
	const float HeaderH = Reading ? 94 : Ending ? 102 : 72;
	const float ContentEnd = HeaderH + BodyH;
	float H = ContentEnd + 65;
	if (Paused)
		H += 28 + 25 * FMath::Max(Page.Exploration.Num(), Page.Combat.Num());
	else if (Dialogue)
		H += Count * 30 + 12;
	else if (Reading)
		H = FMath::Max(H + 16, 325.f);

	Draw.X = (Dialogue ? 22.f : (VW - W) * .5f) * S;
	Draw.Y = (Dialogue ? VH - H - 24 : (VH - H) * .5f) * S;
	if (!Dialogue)
		DrawRect(FLinearColor(.003f, .009f, .01f, .65f), 0, 0, Canvas->ClipX, Canvas->ClipY);
	Draw.Frame(W, H);
	if (Ending)
	{
		Draw.Seal(W / 2, 28, 17);
		const float TitleW = Draw.Width(Page.Title, 2.18f);
		Draw.Label(Page.Title, (W - TitleW) / 2, 51, 2.18f, Paper, Measure);
	}
	else
	{
		Draw.Seal(Margin + 12, 34, 13);
		const float FolioW = Reading ? Draw.Width(Page.Folio, 1.f) + 16 : 0;
		Draw.Label(Page.Title, Margin + 39, 12, 2.1f, Paper, Measure - 39 - FolioW);
		if (Reading)
			Draw.Label(Page.Folio, W - Margin - FolioW + 16, 27, 1.f, Gold, FolioW);
	}
	Draw.Box(Margin, HeaderH - (Reading ? 32 : 12), Measure, 1, Rule);
	FLinearColor BodyInk = Paper;
	if (Reading)
	{
		// A warm leaf sits inside the same dark binding as the pack.
		Draw.Box(12, 67, W - 24, H - 125, FLinearColor(.71f, .59f, .40f));
		Draw.Box(18, 67, 1, H - 125, FLinearColor(.40f, .29f, .17f));
		BodyInk = FLinearColor(.033f, .021f, .012f);
	}
	for (int32 I = 0; I < Lines.Num(); ++I)
		Draw.Label(Lines[I], Margin, HeaderH + Leading * I, BodySize, BodyInk, Measure);

	if (Paused)
	{
		const float T = ContentEnd + 9;
		const float ColW = (Measure - 26) / 2;
		auto Controls = [&](float L, const FString& Name, const TArray<FVaultBinding>& Rows) {
			Draw.Label(Name, L, T, 1.f, Gold, ColW);
			Draw.Box(L, T + 21, ColW, 1, Rule);
			for (int32 I = 0; I < Rows.Num(); ++I)
			{
				const float RowY = T + 29 + I * 25;
				const float KeyW = L == Margin ? 84 : 108;
				Draw.Label(Rows[I].Key, L, RowY, 1.f, Muted, KeyW - 6);
				Draw.Label(Rows[I].Action, L + KeyW, RowY, 1.04f, Paper, ColW - KeyW);
			}
		};
		Controls(Margin, TEXT("EXPLORATION"), Page.Exploration);
		Controls(Margin + ColW + 26, TEXT("COMBAT"), Page.Combat);
	}
	else if (Dialogue)
	{
		const int32 First = FMath::Clamp(Page.Selected - Count + 1, 0, Page.Rows.Num() - Count);
		for (int32 I = First; I < First + Count; ++I)
		{
			const float Top = ContentEnd + 8 + (I - First) * 30;
			if (I == Page.Selected)
				Draw.Selection(Margin - 4, Top, Measure + 8, 28);
			Draw.Label(Page.Rows[I], Margin + 16, Top + 4, 1.07f, I == Page.Selected ? Paper : Muted,
			           Measure - 16);
		}
	}
	Draw.Footer(Page.Help, Margin, H - 48, Measure);
}
