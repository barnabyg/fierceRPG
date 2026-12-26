#include "VaultHouseAdventure.h"
#include "VaultHouseStory.h"
#include "VaultMineAdventure.h"

FVaultAdventure VaultHouseAdventure::Adventure()
{
	return {Id,
	        VaultMineAdventure::Id,
	        Lead,
	        &VaultHouse::Road,
	        &VaultHouse::Pause,
	        TEXT("The light in the window"),
	        &VaultHouse::Steps};
}
