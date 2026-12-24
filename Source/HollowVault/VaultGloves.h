#pragma once
#include "CoreMinimal.h"

struct FVaultGloveColour
{
	// Permanent, because saves will store it. Never rename or reuse one.
	FName Id;
	const TCHAR* Label;
	const TCHAR* Description;
	// Colour of the brightest leather. The gloves' own paint darkens it in the folds. Unset for leather as it
	// was painted.
	TOptional<FLinearColor> Dye;
};

namespace VaultGloves
{
// In the order to offer them. The first is the default.
TConstArrayView<FVaultGloveColour> Colours();
// The default for none or an ID the game does not know.
const FVaultGloveColour& Find(FName Id);
} // namespace VaultGloves
