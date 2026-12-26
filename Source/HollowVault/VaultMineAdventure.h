#pragma once
#include "VaultAdventure.h"

// The second adventure: the mine up the west road. Its IDs keep its first name, because they are in saves.
// Saves from before the mine opened can also hold a discovery called WesternRoad.Entrance, which means
// nothing now. VaultWestRoad builds the road and VaultMine the mine.
namespace VaultMineAdventure
{
inline const FName Id(TEXT("WesternRoad"));
// Bryn has told the player about the mine.
inline const FName Lead(TEXT("WesternRoad.Lead"));
FVaultAdventure Adventure();
} // namespace VaultMineAdventure
