#include "VaultViewport.h"
#include "VaultCharacter.h"
#include "Engine/Console.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

namespace
{
// Which keys make letters depends on the keyboard layout, so name the ones that never do.
bool MakesText(const FKey& Key)
{
	static const TSet<FKey> Others = {EKeys::Enter, EKeys::Escape, EKeys::Up, EKeys::Down, EKeys::Left,
	                                  EKeys::Right, EKeys::F1,     EKeys::F2, EKeys::F3,   EKeys::F4,
	                                  EKeys::F5,    EKeys::F6,     EKeys::F7, EKeys::F8,   EKeys::F9,
	                                  EKeys::F10,   EKeys::F11,    EKeys::F12};
	return !Key.IsMouseButton() && !Key.IsGamepadKey() && !Key.IsTouch() && !Key.IsModifierKey() &&
	       !Key.IsAnalog() && !Others.Contains(Key);
}
} // namespace

AVaultCharacter* UVaultViewport::Hero() const
{
	const auto* Now = GetWorld();
	const auto* Player = Now ? Now->GetFirstPlayerController() : nullptr;
	return Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
}
bool UVaultViewport::InputKey(const FInputKeyEventArgs& Event)
{
	// The engine binds keys that also make letters: in Development builds the console, a debug camera on the
	// semicolon and the gameplay debugger on the apostrophe, which acts when the key is let go. While the
	// player types a name, those keys only make letters and accents.
	if (Event.Event == IE_Released)
	{
		// Nobody heard the press, even if the page has closed since.
		if (Typed.Remove(Event.Key) > 0)
			return true;
	}
	else if (MakesText(Event.Key))
	{
		const auto* Character = Hero();
		const bool bTyping =
		    Character && Character->IsTyping() && !(ViewportConsole && ViewportConsole->ConsoleActive());
		// A key that was down before the page opened still has to be let go, so its repeats are not typed.
		if (Event.Event == IE_Repeat)
		{
			if (bTyping || Typed.Contains(Event.Key))
				return true;
		}
		else if (bTyping)
		{
			Typed.Add(Event.Key);
			return true;
		}
		else
			// Windows can lose a release when the game loses the focus.
			Typed.Remove(Event.Key);
	}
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
