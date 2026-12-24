#include "VaultClass.h"

FVaultCharacterRecord FVaultClass::NewCharacter(TConstArrayView<EVaultAttribute> Points) const
{
	FVaultCharacterRecord Record;
	Record.Class = Id;
	Record.Attributes = {Strength, Vigour, Endurance};
	for (const auto Point : Points)
		Record.Attributes = Record.Attributes.With(Point);
	Record.Health = Record.Attributes.MaxHealth();
	Record.Stamina = Record.Attributes.MaxStamina();
	Record.Pack.Marks = Marks;
	return Record;
}
TConstArrayView<FVaultClass> UVaultClasses::All()
{
	return GetDefault<UVaultClasses>()->Classes;
}
const FVaultClass* UVaultClasses::Find(FName Id)
{
	return All().FindByPredicate([Id](const FVaultClass& Class) { return Class.Id == Id; });
}
FString UVaultClasses::LabelOf(FName Id)
{
	const auto* Class = Find(Id);
	return Class ? Class->Label : Id.IsNone() ? FString() : Id.ToString();
}
