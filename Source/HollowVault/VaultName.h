#pragma once
#include "CoreMinimal.h"

// The rules for a character's name.
namespace VaultName
{
// In characters as the player sees them. A name this long still fits the title screen's Continue row in the
// widest letter of the font. CreateName measures it.
inline constexpr int32 Longest = 18;

int32 Length(const FString& Name);
// Add a typed character, unless the name is full or the character has no place in a name. A name being typed
// may end in one space.
void Add(FString& Name, TCHAR Character);
// Remove the last character that the player sees, with any accents on it.
void Erase(FString& Name);
// The name to keep, without the last space.
FString Finish(const FString& Name);
// The name to show. Characters had none at first, and neither has the standard fighter.
FString Shown(const FString& Name);
} // namespace VaultName
