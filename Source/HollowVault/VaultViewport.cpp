#include "VaultViewport.h"
#include "VaultCharacter.h"
#include "Engine/Console.h"
#include "Engine/World.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/PlayerController.h"

AVaultCharacter* UVaultViewport::Hero() const
{
	const auto* Now = GetWorld();
	const auto* Player = Now ? Now->GetFirstPlayerController() : nullptr;
	return Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
}
bool UVaultViewport::InputKey(const FInputKeyEventArgs& Event)
{
	// Development builds open the console with the grave key and a debug camera with the semicolon. While the
	// player types a name, those keys only make letters and accents.
	const auto* Character = Hero();
	if (Character && Character->IsTyping() && Event.Event != IE_Released &&
	    !(ViewportConsole && ViewportConsole->ConsoleActive()) &&
	    (Event.Key == EKeys::Semicolon || GetDefault<UInputSettings>()->ConsoleKeys.Contains(Event.Key)))
		return true;
	return Super::InputKey(Event);
}
bool UVaultViewport::InputChar(FViewport* InViewport, int32 ControllerId, TCHAR Character)
{
	if (Super::InputChar(InViewport, ControllerId, Character))
		return true;
	auto* Typist = Hero();
	if (IgnoreInput() || !Typist || !Typist->IsTyping())
		return false;
	Typist->Type(Character);
	return true;
}
