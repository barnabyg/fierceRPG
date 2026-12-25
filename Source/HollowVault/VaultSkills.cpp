#include "VaultSkills.h"
#include "UObject/UnrealType.h"

FString FVaultSkill::Text() const
{
	FStringFormatNamedArguments Numbers;
	for (TFieldIterator<FNumericProperty> It(StaticStruct()); It; ++It)
	{
		const void* Value = It->ContainerPtrToValuePtr<void>(this);
		Numbers.Add(It->GetName(), It->IsFloatingPoint()
		                               ? FString::SanitizeFloat(It->GetFloatingPointPropertyValue(Value), 0)
		                               : LexToString(It->GetSignedIntPropertyValue(Value)));
	}
	return FString::Format(*Description, Numbers);
}
TConstArrayView<FVaultSkill> UVaultSkills::All()
{
	return GetDefault<UVaultSkills>()->Skills;
}
const FVaultSkill* UVaultSkills::Find(FName Id)
{
	return All().FindByPredicate([Id](const FVaultSkill& Skill) { return Skill.Id == Id; });
}
