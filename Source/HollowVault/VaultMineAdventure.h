#pragma once
#include "VaultAdventure.h"

// The second adventure: the mine up the west road. So far it has only the lead, the road and a shut door. Its
// IDs keep its first name, because they are in saves. VaultWestRoad builds the road itself.
namespace VaultMineAdventure
{
inline const FName Id(TEXT("WesternRoad"));
// Bryn has told the player about the mine.
inline const FName Lead(TEXT("WesternRoad.Lead"));
// The player has seen that the mine is shut. They may see it before Bryn tells them about it.
inline const FName Entrance(TEXT("WesternRoad.Entrance"));
FVaultAdventure Adventure();
} // namespace VaultMineAdventure
