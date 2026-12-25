#include "VaultBuild.h"
#include "VaultInventory.h"
#include "VaultSkills.h"

namespace
{
template <typename T> T Total(const TSet<FName>& Skills, T FVaultSkill::* Value)
{
	T Sum = 0;
	for (const FName Id : Skills)
		if (const auto* Skill = UVaultSkills::Find(Id))
			Sum += Skill->*Value;
	return Sum;
}
} // namespace

int32 FVaultBuild::GuardMs(const FVaultItem& Guard) const
{
	return Guard.GuardWindowMs() + Total(Skills, &FVaultSkill::GuardMs);
}
int32 FVaultBuild::RiposteDamage(const FVaultItem& Weapon) const
{
	return RiposteSeconds() > 0 ? Attributes.QuickDamage(Weapon) + Total(Skills, &FVaultSkill::RiposteDamage)
	                            : 0;
}
float FVaultBuild::RiposteSeconds() const
{
	return Total(Skills, &FVaultSkill::RiposteSeconds);
}
int32 FVaultBuild::BlockRefund(const FVaultItem& Guard) const
{
	return FMath::FloorToInt32(Guard.BlockCost * Total(Skills, &FVaultSkill::BlockRefundPercent) / 100);
}
int32 FVaultBuild::ChargeMs(const FVaultItem& Weapon) const
{
	return FMath::RoundToInt32(Weapon.ChargeTime * 10 *
	                           (100 - Total(Skills, &FVaultSkill::ChargeCutPercent)));
}
int32 FVaultBuild::PowerStagger(const FVaultItem& Weapon) const
{
	return Weapon.Stagger + Total(Skills, &FVaultSkill::PowerStagger);
}
int32 FVaultBuild::ForcedDamage(const FVaultItem& Weapon) const
{
	const int64 Whole = Attributes.PowerDamage(Weapon);
	return static_cast<int32>(Whole * Total(Skills, &FVaultSkill::ForcedDamagePercent) / 100);
}
int32 FVaultBuild::Recovery() const
{
	return BaseRecovery * (100 + Total(Skills, &FVaultSkill::RecoveryPercent)) / 100;
}
FVaultBuild FVaultBuild::With(EVaultAttribute Attribute) const
{
	return {Attributes.With(Attribute), Skills};
}
FVaultBuild FVaultBuild::With(FName Skill) const
{
	FVaultBuild Next = *this;
	Next.Skills.Add(Skill);
	return Next;
}
