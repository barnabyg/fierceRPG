#pragma once
#include "GameFramework/PlayerController.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "InputKeyEventArgs.h"
#include "VaultMenu.h"

inline void SendVaultKey(APlayerController* Player, FKey Button, bool Down)
{
	Player->InputKey(FInputKeyEventArgs(nullptr, INPUTDEVICEID_NONE, Button, Down ? IE_Pressed : IE_Released,
	                                    Down ? 1.f : 0.f, false, FPlatformTime::Cycles64()));
}

// Send a key the way Windows does, through the game's own viewport, which may keep it from the player.
// The keyboard is device 0.
inline void SendVaultViewportKey(const APlayerController* Player, FKey Button, EInputEvent Event)
{
	if (auto* Viewport = Player->GetWorld()->GetGameViewport(); Viewport && Viewport->Viewport)
		Viewport->InputKey(FInputKeyEventArgs(Viewport->Viewport, FInputDeviceId::CreateFromInternalId(0),
		                                      Button, Event, Event == IE_Released ? 0.f : 1.f, false,
		                                      FPlatformTime::Cycles64()));
}

// Send a typed character the way Windows does, through the game's own viewport.
inline void SendVaultCharacter(const APlayerController* Player, TCHAR Character)
{
	if (auto* Viewport = Player->GetWorld()->GetGameViewport(); Viewport && Viewport->Viewport)
		Viewport->InputChar(Viewport->Viewport, 0, Character);
}

// What the open pack says about the chosen item, such as "1.15 m -1.00 m" for a reach that is a metre shorter
// than that of the weapon in hand.
inline FString VaultMeasured(const FVaultPage& Page, const TCHAR* Label)
{
	const auto* Measure = Page.Pack ? Page.Pack->Measures.FindByPredicate(
	                                      [Label](const FVaultMeasure& It) { return It.Label == Label; })
	                                : nullptr;
	return Measure ? (Measure->Value + TEXT(" ") + Measure->Change).TrimEnd() : FString(TEXT("(missing)"));
}

// The words on a page, including those about the item that a merchant or a workstation shows.
inline FString VaultWords(const FVaultPage& Page)
{
	FString Words = Page.Body;
	auto Tell = [&Words](const FVaultStudy& Study) {
		for (const auto& Measure : Study.Measures)
			Words += TEXT("\n") + Measure.Label + TEXT("   ") + Measure.Value;
	};
	if (Page.Pack)
		Tell(*Page.Pack);
	if (Page.Trade)
	{
		Tell(*Page.Trade);
		Words += TEXT("\nPurse   ") + Page.Trade->Purse + TEXT(". ") + Page.Trade->Reserve;
		for (const FString& Line : {Page.Trade->Price, Page.Trade->Stock, Page.Trade->Refusal})
			Words += TEXT("\n") + Line + TEXT(".");
	}
	if (Page.Craft)
	{
		Tell(*Page.Craft);
		Words += FString::Printf(TEXT("\n%s   %d owned / %d required\n%s"), *Page.Craft->Material.Label,
		                         Page.Craft->Material.Count, Page.Craft->Required, *Page.Craft->Refusal);
	}
	return Words;
}
