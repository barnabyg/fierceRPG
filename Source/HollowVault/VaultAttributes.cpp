#include "VaultAttributes.h"
#include "VaultInventory.h"

namespace
{
// A save may hold any number of points, so stop at the largest value instead of wrapping round.
int32 Raised(int32 Start, int32 Points, double Each)
{
	return static_cast<int32>(FMath::Min<double>(MAX_int32, FMath::FloorToDouble(Start + Points * Each)));
}
} // namespace

int32 FVaultAttributes::MaxHealth() const
{
	return Raised(Base, Vigour, PerPoint);
}
int32 FVaultAttributes::MaxStamina() const
{
	return Raised(Base, Endurance, PerPoint);
}
int32 FVaultAttributes::QuickDamage(const FVaultItem& Weapon) const
{
	return Raised(Weapon.QuickDamage, Strength, Weapon.QuickPerStrength);
}
int32 FVaultAttributes::PowerDamage(const FVaultItem& Weapon) const
{
	return Raised(Weapon.PowerDamage, Strength, Weapon.PowerPerStrength);
}
int32 FVaultAttributes::Points(EVaultAttribute Attribute) const
{
	return Attribute == EVaultAttribute::Strength ? Strength
	       : Attribute == EVaultAttribute::Vigour ? Vigour
	                                              : Endurance;
}
FVaultAttributes FVaultAttributes::With(EVaultAttribute Attribute) const
{
	FVaultAttributes Next = *this;
	++(Attribute == EVaultAttribute::Strength ? Next.Strength
	   : Attribute == EVaultAttribute::Vigour ? Next.Vigour
	                                          : Next.Endurance);
	return Next;
}
FString FVaultAttributes::Effect(EVaultAttribute Attribute, const FVaultItem* Weapon) const
{
	const FVaultAttributes Next = With(Attribute);
	if (Attribute == EVaultAttribute::Vigour)
		return FString::Printf(TEXT("+%d maximum health"), Next.MaxHealth() - MaxHealth());
	if (Attribute == EVaultAttribute::Endurance)
		return FString::Printf(TEXT("+%d maximum stamina"), Next.MaxStamina() - MaxStamina());
	const FVaultItem Sword;
	const FVaultItem& Held = Weapon ? *Weapon : Sword;
	return FString::Printf(TEXT("+%d quick, +%d power damage"), Next.QuickDamage(Held) - QuickDamage(Held),
	                       Next.PowerDamage(Held) - PowerDamage(Held));
}
