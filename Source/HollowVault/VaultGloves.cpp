#include "VaultGloves.h"

TConstArrayView<FVaultGloveColour> VaultGloves::Colours()
{
	static const FVaultGloveColour All[] = {
	    {TEXT("Walnut"), TEXT("Walnut brown"), TEXT("Bark-tanned hide, worn pale at the fingers."), {}},
	    {TEXT("IronBlack"), TEXT("Iron black"), TEXT("Tanned hide darkened with iron salts."),
	     FLinearColor(.24f, .22f, .19f)},
	    {TEXT("Moss"), TEXT("Moss green"), TEXT("Pale hide dyed with weld and woad."),
	     FLinearColor(.36f, .47f, .19f)},
	};
	return All;
}

const FVaultGloveColour& VaultGloves::Find(FName Id)
{
	const auto All = Colours();
	const auto* Known =
	    All.FindByPredicate([Id](const FVaultGloveColour& Colour) { return Colour.Id == Id; });
	return Known ? *Known : All[0];
}
