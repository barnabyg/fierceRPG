#pragma once
#include "VaultAdventure.h"

// The third adventure: the light in the old house on the west road.
namespace VaultHouseAdventure
{
inline const FName Id(TEXT("HauntedHouse"));
// Halvar has told the player about the light.
inline const FName Lead(TEXT("HauntedHouse.Lead"));
FVaultAdventure Adventure();
} // namespace VaultHouseAdventure
