#include "VaultCharacterRecord.h"
#include "VaultClass.h"

namespace
{
// Sets have no order, so the sequence in which names were added does not matter.
bool SameNames(const TSet<FName>& Left, const TSet<FName>& Right)
{
	return Left.Num() == Right.Num() && Left.Includes(Right);
}
} // namespace

FString FVaultExperience::Description() const
{
	const FString Points =
	    Level() == Cap ? TEXT("XP capped") : FString::Printf(TEXT("%d / %d XP"), XP % Threshold, Threshold);
	return FString::Printf(TEXT("Level %d    %s"), Level(), *Points);
}
bool FVaultExperience::operator==(const FVaultExperience& Other) const
{
	return SameNames(Awards, Other.Awards) && XP == Other.XP && Pending == Other.Pending;
}
FVaultCharacterRecord FVaultCharacterRecord::StandardFighter()
{
	const auto* Fighter = UVaultClasses::Find(TEXT("Fighter"));
	checkf(Fighter, TEXT("DefaultGame.ini has no Fighter class"));
	return Fighter->NewCharacter();
}
bool FVaultCharacterRecord::operator==(const FVaultCharacterRecord& Other) const
{
	return Name.Equals(Other.Name) && Class == Other.Class && Experience == Other.Experience &&
	       Attributes == Other.Attributes && SameNames(Discoveries, Other.Discoveries) &&
	       Pack == Other.Pack && Health == Other.Health && Stamina == Other.Stamina &&
	       RecoveryDelay == Other.RecoveryDelay && bExhausted == Other.bExhausted &&
	       bHasInteracted == Other.bHasInteracted && GloveColour == Other.GloveColour;
}
