#include "VaultNamesake.h"
#include "VaultCharacter.h"
#include "VaultSmithy.h"

namespace
{
FString NamesakeRoad(const AVaultCharacter& Hero)
{
	return VaultNamesake::IsCarriedBy(&Hero) ? TEXT("Return the Namesake at the well.")
	                                         : VaultSmithy::Instruction(Hero);
}
FString NamesakePause(const AVaultCharacter& Hero)
{
	if (VaultNamesake::IsCarriedBy(&Hero))
		return TEXT(
		    "Return the Namesake at the well in Hollowmere. The double gate by the shrine leads home.");
	return FString(VaultSmithy::Instruction(Hero)) +
	       TEXT(" Follow the road from Hollowmere to Runa's fire and bring the Namesake home.");
}
} // namespace

bool VaultNamesake::IsCarriedBy(const APawn* User)
{
	const auto* Pack = User ? User->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake"));
}

FVaultAdventure VaultNamesake::Adventure()
{
	return {Id, NAME_None, VaultSmithy::Lesson, &NamesakeRoad, &NamesakePause};
}
