#include "VaultAdventure.h"
#include "VaultCharacterRecord.h"

const FVaultAdventure* VaultAdventure::Current(TConstArrayView<FVaultAdventure> Adventures,
                                               const FVaultCharacterRecord& Character)
{
	auto Has = [&Character](EVaultAdventureStatus Status) {
		return [&Character, Status](const FVaultAdventure& It) { return Character.StatusOf(It) == Status; };
	};
	const int32 Active = Adventures.FindLastByPredicate(Has(EVaultAdventureStatus::Active));
	return Active != INDEX_NONE ? &Adventures[Active]
	                            : Adventures.FindByPredicate(Has(EVaultAdventureStatus::Available));
}
