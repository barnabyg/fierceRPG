#include "VaultMineAdventure.h"
#include "VaultCharacter.h"
#include "VaultNamesake.h"

namespace
{
FString MineRoad(const AVaultCharacter& Hero)
{
	if (Hero.HasDiscovered(VaultMineAdventure::Entrance))
		return TEXT("The mine is shut. Rest in Hollowmere.");
	return Hero.HasDiscovered(VaultMineAdventure::Lead) ? TEXT("Follow the west road to the old mine.")
	                                                    : TEXT("Ask Bryn what comes next.");
}
FString MinePause(const AVaultCharacter& Hero)
{
	if (Hero.HasDiscovered(VaultMineAdventure::Entrance))
		return TEXT("The old mine is shut, and there is nothing more to do there for now. Rest in "
		            "Hollowmere or walk where you like.");
	if (Hero.HasDiscovered(VaultMineAdventure::Lead))
		return TEXT("Follow the road west out of Hollowmere to the old mine and look at its door.");
	return TEXT("Ask Bryn at the forge what comes next. The Namesake is home, and the road west of "
	            "Hollowmere is open again.");
}
} // namespace

FVaultAdventure VaultMineAdventure::Adventure()
{
	return {Id, TEXT("The western road"), VaultNamesake::Id, Lead, &MineRoad, &MinePause};
}
