#include "VaultGloves.h"

TConstArrayView<FVaultGloveColour> VaultGloves::Colours()
{
	static const FVaultGloveColour All[] = {
	    {TEXT("Walnut"), TEXT("Walnut brown"), {}},
	    {TEXT("IronBlack"), TEXT("Iron black"), FLinearColor(.24f, .22f, .19f)},
	    {TEXT("Moss"), TEXT("Moss green"), FLinearColor(.36f, .47f, .19f)},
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
