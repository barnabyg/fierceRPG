#include "VaultNamesake.h"
#include "VaultCharacter.h"
#include "VaultSmithy.h"

namespace
{
bool HoldsNamesake(const AVaultCharacter& Hero)
{
	return Hero.FindComponentByClass<UVaultInventory>()->Has(TEXT("Namesake"));
}
FString NamesakeRoad(const AVaultCharacter& Hero)
{
	return HoldsNamesake(Hero) ? TEXT("Return the Namesake at the well.") : VaultSmithy::Instruction(Hero);
}
FString NamesakePause(const AVaultCharacter& Hero)
{
	if (HoldsNamesake(Hero))
		return TEXT(
		    "Return the Namesake at the well in Hollowmere. The double gate by the shrine leads home.");
	return FString(VaultSmithy::Instruction(Hero)) +
	       TEXT(" Follow the road from Hollowmere to Runa's fire and bring the Namesake home.");
}
} // namespace

FVaultAdventure VaultNamesake::Adventure()
{
	return {Id, TEXT("The Namesake"), NAME_None, VaultSmithy::Lesson, &NamesakeRoad, &NamesakePause};
}
