#include "VaultCharacterRecord.h"
#include "VaultClass.h"
#include "VaultSkills.h"

namespace
{
// Sets have no order, so the sequence in which names were added does not matter.
bool SameNames(const TSet<FName>& Left, const TSet<FName>& Right)
{
	return Left.Num() == Right.Num() && Left.Includes(Right);
}
} // namespace

int32 FVaultExperience::Level() const
{
	int32 Level = 1;
	for (const int32 Threshold : Thresholds)
		Level += XP >= Threshold;
	return Level;
}
int32 FVaultExperience::ToNextLevel() const
{
	const int32 Current = Level();
	return Current < TopLevel ? Thresholds[Current - 1] - XP : 0;
}
int32 FVaultExperience::AttributePoints() const
{
	return Level() - 1;
}
int32 FVaultExperience::SkillPoints() const
{
	return Level() / 2;
}
int32 FVaultExperience::NextSkillLevel() const
{
	const int32 Current = Level(), Next = Current + 2 - Current % 2;
	return Next <= TopLevel ? Next : 0;
}
void FVaultExperience::Gain(int32 Amount)
{
	const int32 Before = AttributePoints();
	XP += FMath::Min(Amount, MAX_int32 - XP);
	Pending += FMath::Min(AttributePoints() - Before, MAX_int32 - Pending);
}
FString FVaultExperience::Description() const
{
	const int32 Current = Level();
	if (Current >= TopLevel)
		return FString::Printf(TEXT("Level %d    Top level"), Current);
	const int32 Start = Current > 1 ? Thresholds[Current - 2] : 0;
	return FString::Printf(TEXT("Level %d    %d / %d XP"), Current, XP - Start,
	                       Thresholds[Current - 1] - Start);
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
EVaultAdventureStatus FVaultCharacterRecord::StatusOf(const FVaultAdventure& Adventure) const
{
	if (const auto Stored = Adventures.FindRef(Adventure.Id); Stored >= EVaultAdventureStatus::Active)
		return Stored;
	return Adventure.Prerequisite.IsNone() ||
	               Adventures.FindRef(Adventure.Prerequisite) == EVaultAdventureStatus::Complete
	           ? EVaultAdventureStatus::Available
	           : EVaultAdventureStatus::Unavailable;
}
int32 FVaultCharacterRecord::SkillPointsLeft() const
{
	return FMath::Max(0, Experience.SkillPoints() - Skills.Num());
}
bool FVaultCharacterRecord::IsSkillForClass(const FVaultSkill& Skill) const
{
	return Class.IsNone() || Skill.Class == Class;
}
bool FVaultCharacterRecord::CanLearn(FName Skill) const
{
	const auto* Known = UVaultSkills::Find(Skill);
	return Known && IsSkillForClass(*Known) && !Skills.Contains(Skill) && SkillPointsLeft() > 0;
}
FString FVaultCharacterRecord::PointsWaiting() const
{
	int32 Learnable = 0;
	for (const auto& Skill : UVaultSkills::All())
		Learnable += CanLearn(Skill.Id);
	TArray<FString> Kinds;
	if (Experience.Pending > 0)
		Kinds.Add(FString::Printf(TEXT("%d attribute"), Experience.Pending));
	if (Learnable > 0)
		Kinds.Add(FString::Printf(TEXT("%d skill"), SkillPointsLeft()));
	return FString::Join(Kinds, TEXT(", "));
}
bool FVaultCharacterRecord::operator==(const FVaultCharacterRecord& Other) const
{
	return Name.Equals(Other.Name) && Class == Other.Class && Experience == Other.Experience &&
	       Attributes == Other.Attributes && SameNames(Skills, Other.Skills) &&
	       SameNames(Discoveries, Other.Discoveries) &&
	       Adventures.OrderIndependentCompareEqual(Other.Adventures) && Pack == Other.Pack &&
	       Health == Other.Health && Stamina == Other.Stamina && RecoveryDelay == Other.RecoveryDelay &&
	       bExhausted == Other.bExhausted && bHasInteracted == Other.bHasInteracted &&
	       GloveColour == Other.GloveColour;
}
