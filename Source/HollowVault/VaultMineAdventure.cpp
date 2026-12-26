#include "VaultMineAdventure.h"
#include "VaultMineStory.h"
#include "VaultNamesake.h"

FVaultAdventure VaultMineAdventure::Adventure()
{
	return {Id,
	        VaultNamesake::Id,
	        Lead,
	        &VaultMine::Road,
	        &VaultMine::Pause,
	        TEXT("The old mine"),
	        &VaultMine::Steps};
}
