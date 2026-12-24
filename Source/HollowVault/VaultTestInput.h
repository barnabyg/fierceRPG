#pragma once
#include "GameFramework/PlayerController.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "InputKeyEventArgs.h"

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
