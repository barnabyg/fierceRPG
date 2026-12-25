#pragma once
#include "VaultAdventure.h"

class APawn;

// The first adventure: bring the Namesake home from the Barrow.
namespace VaultNamesake
{
inline const FName Id(TEXT("Namesake"));
FVaultAdventure Adventure();
// Whether the relic is in this character's pack.
bool IsCarriedBy(const APawn* User);
} // namespace VaultNamesake
