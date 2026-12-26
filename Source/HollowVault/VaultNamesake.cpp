#include "VaultNamesake.h"
#include "VaultBelfry.h"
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
TArray<FString> NamesakeSteps(const AVaultCharacter& Hero)
{
	TArray<FString> Done;
	auto Add = [&Done](bool bDone, const TCHAR* Step) {
		if (bDone)
			Done.Add(Step);
	};
	const bool bHome = Hero.HasCompleted(VaultNamesake::Id);
	Add(Hero.HasDiscovered(VaultSmithy::Lesson), TEXT("You spoke to Bryn, the blacksmith."));
	Add(Hero.HasDiscovered(VaultSmithy::BoughtIngot), TEXT("You bought an iron ingot."));
	Add(Hero.HasDiscovered(VaultSmithy::Complete), TEXT("You made your first iron sword."));
	Add(bHome || VaultNamesake::IsCarriedBy(&Hero), TEXT("You found the Namesake."));
	Add(Hero.HasDiscovered(VaultBelfry::Rite), TEXT("You read the roll and tolled the burial bell."));
	Add(bHome, TEXT("You brought the Namesake home to the well."));
	return Done;
}
} // namespace

bool VaultNamesake::IsCarriedBy(const APawn* User)
{
	const auto* Pack = User ? User->FindComponentByClass<UVaultInventory>() : nullptr;
	return Pack && Pack->Has(TEXT("Namesake"));
}

FVaultAdventure VaultNamesake::Adventure()
{
	return {Id,
	        NAME_None,
	        VaultSmithy::Lesson,
	        &NamesakeRoad,
	        &NamesakePause,
	        TEXT("The Namesake"),
	        &NamesakeSteps};
}
