#include "VaultMineAdventure.h"
#include "VaultCharacter.h"
#include "VaultNamesake.h"

namespace
{
FString MineRoad(const AVaultCharacter& Hero)
{
	if (!Hero.HasDiscovered(VaultMineAdventure::Lead))
		return TEXT("Ask Bryn what comes next.");
	return Hero.HasDiscovered(VaultMineAdventure::Entrance) ? TEXT("The mine is shut. Rest in Hollowmere.")
	                                                        : TEXT("Follow the west road to the old mine.");
}
FString MinePause(const AVaultCharacter& Hero)
{
	if (!Hero.HasDiscovered(VaultMineAdventure::Lead))
		return TEXT("Ask Bryn at the forge what comes next. The Namesake is home, and the road west of "
		            "Hollowmere is open again.");
	if (Hero.HasDiscovered(VaultMineAdventure::Entrance))
		return TEXT("The old mine is shut, and there is nothing more to do there for now. Rest in "
		            "Hollowmere or walk where you like.");
	return TEXT("Follow the road west out of Hollowmere to the old mine and look at its door.");
}
} // namespace

FVaultAdventure VaultMineAdventure::Adventure()
{
	return {Id, VaultNamesake::Id, Lead, &MineRoad, &MinePause};
}
