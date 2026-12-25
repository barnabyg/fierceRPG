#include "VaultSheet.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultInventory.h"
#include "VaultName.h"
#include "VaultSkills.h"

namespace
{
constexpr int32 AttributeCount = UE_ARRAY_COUNT(VaultAttributeRows);

// What the character and their equipped gear come to, beside what they would come to with another choice.
TArray<FVaultFigure> Figures(const UVaultInventory& Pack, const FVaultBuild& Now, const FVaultBuild& Next)
{
	TArray<FVaultFigure> Rows;
	auto Add = [&Rows](const TCHAR* Label, const FString& Value, const FString& Changed = {}) {
		Rows.Add({Label, Value, Changed.Equals(Value) ? FString() : Changed});
	};
	// Nothing in the game makes one of these 0 except the lack of a skill for it.
	auto Number = [&](const TCHAR* Label, const TCHAR* Unit, TFunctionRef<int32(const FVaultBuild&)> Value) {
		auto Text = [&](const FVaultBuild& Build) {
			const int32 Amount = Value(Build);
			return Amount > 0 ? FString::FromInt(Amount) + Unit : FString(TEXT("None"));
		};
		Add(Label, Text(Now), Text(Next));
	};
	Number(TEXT("Maximum health"), TEXT(""), [](const FVaultBuild& It) { return It.Attributes.MaxHealth(); });
	Number(TEXT("Maximum stamina"), TEXT(""),
	       [](const FVaultBuild& It) { return It.Attributes.MaxStamina(); });
	Number(TEXT("Stamina a second"), TEXT(""), [](const FVaultBuild& It) { return It.Recovery(); });
	const auto* Weapon = Pack.EquippedWeapon();
	Add(TEXT("Weapon"), Weapon ? Weapon->Label : TEXT("None"));
	if (Weapon)
	{
		Number(TEXT("Quick damage"), TEXT(""),
		       [Weapon](const FVaultBuild& It) { return It.Attributes.QuickDamage(*Weapon); });
		Number(TEXT("Power damage"), TEXT(""),
		       [Weapon](const FVaultBuild& It) { return It.Attributes.PowerDamage(*Weapon); });
		Number(TEXT("Power charge"), TEXT(" ms"),
		       [Weapon](const FVaultBuild& It) { return It.ChargeMs(*Weapon); });
		Number(TEXT("Power stagger"), TEXT(""),
		       [Weapon](const FVaultBuild& It) { return It.PowerStagger(*Weapon); });
		Number(TEXT("Riposte damage"), TEXT(""),
		       [Weapon](const FVaultBuild& It) { return It.RiposteDamage(*Weapon); });
	}
	const auto* Guard = Pack.EquippedGuard();
	Add(TEXT("Blocks with"), Guard ? Guard->Label : TEXT("Nothing"));
	if (Guard)
	{
		Add(TEXT("Block cost"), FString::Printf(TEXT("%.0f stamina"), Guard->BlockCost));
		Number(TEXT("Block refund"), TEXT(" stamina"),
		       [Guard](const FVaultBuild& It) { return It.BlockRefund(*Guard); });
		Number(TEXT("Guard time"), TEXT(" ms"),
		       [Guard](const FVaultBuild& It) { return It.GuardMs(*Guard); });
	}
	const int32 Protection = Pack.WornProtection();
	Add(TEXT("Protection"),
	    Protection > 0 ? FString::Printf(TEXT("%d off each hit"), Protection) : TEXT("None"));
	return Rows;
}
FString Counted(int32 Points, const TCHAR* Kind)
{
	return FString::Printf(TEXT("%d %s point%s"), Points, Kind, Points == 1 ? TEXT("") : TEXT("s"));
}
} // namespace

void FVaultSheet::Open()
{
	if (!Hero.OpenMenu(*this))
		return;
	Row = 0;
	Answer.Reset();
}
TArray<const FVaultSkill*> FVaultSheet::Skills() const
{
	TArray<const FVaultSkill*> Offered;
	for (const auto& Skill : UVaultSkills::All())
		if (Hero.IsSkillForClass(Skill) || Hero.HasLearned(Skill.Id))
			Offered.Add(&Skill);
	return Offered;
}
const FVaultSkill* FVaultSheet::ChosenSkill() const
{
	const auto Offered = Skills();
	return Offered.IsValidIndex(Row - AttributeCount) ? Offered[Row - AttributeCount] : nullptr;
}
bool FVaultSheet::CanSpend() const
{
	const auto* Skill = ChosenSkill();
	return Skill ? Hero.CanLearn(Skill->Id) : Hero.Experience().Pending > 0;
}
void FVaultSheet::Select(int32 Delta)
{
	if (Answer)
		Answer = FMath::Clamp(*Answer + Delta, 0, 1);
	else
		Row = FMath::Clamp(Row + Delta, 0, AttributeCount + Skills().Num() - 1);
}
void FVaultSheet::Confirm()
{
	if (!Answer)
	{
		if (CanSpend())
			Answer = 0;
		return;
	}
	const bool bYes = *Answer == 1;
	Answer.Reset();
	if (!bYes)
		return;
	if (const auto* Skill = ChosenSkill())
		Hero.LearnSkill(Skill->Id);
	else
		Hero.SpendPoint(ChosenAttribute());
}
void FVaultSheet::Cancel()
{
	if (Answer)
		Answer.Reset();
	else
		Hero.CloseMenu();
}

FVaultPage FVaultSheet::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Sheet;
	Page.Title = VaultName::Shown(Hero.CharacterName());
	auto& Sheet = Page.Sheet.Emplace();
	const auto& Experience = Hero.Experience();
	Sheet.Identity =
	    FString::Printf(TEXT("Level %d %s"), Experience.Level(), *UVaultClasses::LabelOf(Hero.ClassId()))
	        .TrimEnd();
	Sheet.Progress = FString::Printf(TEXT("%d XP in total. "), Experience.XP);
	if (const int32 Left = Experience.ToNextLevel(); Left > 0)
		Sheet.Progress += FString::Printf(TEXT("%d more to level %d."), Left, Experience.Level() + 1);
	else
		Sheet.Progress += TEXT("This is the top level.");
	const auto* Pack = Hero.FindComponentByClass<UVaultInventory>();
	const auto* Weapon = Pack ? Pack->EquippedWeapon() : nullptr;
	const auto* Skill = ChosenSkill();
	if (Skill)
	{
		Sheet.Subject = Skill->Label;
		Sheet.Description = Skill->Text();
	}
	else
	{
		Sheet.Subject = VaultAttributeRows[Row].Label;
		Sheet.Description = TEXT("Next point: ") + Hero.Attributes().Effect(ChosenAttribute(), Weapon);
		if (ChosenAttribute() == EVaultAttribute::Strength && !Weapon)
			Sheet.Description += TEXT(" with a sword");
	}
	if (Pack)
	{
		const FVaultBuild Now = Hero.Build();
		Sheet.Figures = Figures(*Pack, Now,
		                        !CanSpend() ? Now
		                        : Skill     ? Now.With(Skill->Id)
		                                    : Now.With(ChosenAttribute()));
	}
	if (Answer)
		AddQuestion(Page);
	else
		AddRows(Page);
	return Page;
}
// What the player can spend on the chosen row, or how they will get something to spend.
FString FVaultSheet::Waiting() const
{
	const auto& Experience = Hero.Experience();
	const auto* Skill = ChosenSkill();
	if (!Skill)
	{
		if (Experience.Pending > 0)
			return FString::Printf(TEXT("You have %s to spend. A spent point cannot be taken back."),
			                       *Counted(Experience.Pending, TEXT("attribute")));
		return FString(TEXT("You have no attribute points to spend.")) +
		       (Experience.ToNextLevel() > 0 ? TEXT(" The next level brings one.") : TEXT(""));
	}
	if (Hero.HasLearned(Skill->Id))
		return TEXT("You have learned this skill.");
	if (CanSpend())
		return FString::Printf(TEXT("You have %s to spend. A learned skill cannot be changed for another."),
		                       *Counted(Hero.SkillPointsLeft(), TEXT("skill")));
	FString Text = TEXT("You have no skill points to spend.");
	if (const int32 Level = Experience.NextSkillLevel(); Level > 0)
		Text += FString::Printf(TEXT(" Level %d brings one."), Level);
	return Text;
}
void FVaultSheet::AddRows(FVaultPage& Page) const
{
	auto& Sheet = *Page.Sheet;
	const int32 Points = Hero.Experience().Pending;
	Sheet.Groups.Add(
	    {TEXT("Attributes"), Points > 0 ? FString::Printf(TEXT("%d to spend"), Points) : TEXT(""), 0});
	for (const auto& It : VaultAttributeRows)
	{
		Page.Rows.Add(It.Label);
		Sheet.Values.Add(FString::FromInt(Hero.Attributes().Points(It.Attribute)));
	}
	bool bCanLearn = false;
	for (const auto* Skill : Skills())
	{
		bCanLearn |= Hero.CanLearn(Skill->Id);
		if (!Hero.HasLearned(Skill->Id))
			Sheet.Unlearned.Add(Page.Rows.Num());
		Page.Rows.Add(Skill->Label);
		Sheet.Values.Add(Hero.HasLearned(Skill->Id) ? TEXT("Learned") : TEXT("Not learned"));
	}
	if (Page.Rows.Num() > AttributeCount)
		Sheet.Groups.Add({TEXT("Skills"),
		                  bCanLearn ? FString::Printf(TEXT("%d to learn"), Hero.SkillPointsLeft()) : TEXT(""),
		                  AttributeCount});
	Page.Body = Waiting();
	Page.Selected = Row;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")}};
	if (CanSpend())
		Page.Help.Add({TEXT("E / Enter"), ChosenSkill() ? TEXT("Learn") : TEXT("Raise")});
	Page.Help.Add({TEXT("C / Esc"), TEXT("Close")});
}
void FVaultSheet::AddQuestion(FVaultPage& Page) const
{
	const auto* Skill = ChosenSkill();
	auto& Sheet = *Page.Sheet;
	const int32 Points = Skill ? Hero.SkillPointsLeft() : Hero.Experience().Pending;
	const TCHAR* Kind = Skill ? TEXT("skill") : TEXT("attribute");
	const TCHAR* Verb = Skill ? TEXT("learn") : TEXT("raise");
	Sheet.Groups.Add({Skill ? FString::Printf(TEXT("Learn %s?"), *Skill->Label)
	                        : FString::Printf(TEXT("Raise %s to %d?"), *Sheet.Subject,
	                                          Hero.Attributes().Points(ChosenAttribute()) + 1),
	                  TEXT(""), 0});
	Page.Body = Points == 1 ? FString::Printf(TEXT("This spends your last %s point"), Kind)
	                        : FString::Printf(TEXT("This spends 1 of your %s"), *Counted(Points, Kind));
	Page.Body += TEXT(" and cannot be undone.");
	if (!Skill && ChosenAttribute() == EVaultAttribute::Vigour)
		Page.Body += TEXT(" It also fills your health.");
	else if (!Skill && ChosenAttribute() == EVaultAttribute::Endurance)
		Page.Body += TEXT(" It also fills your stamina.");
	Page.Rows = {TEXT("No"), FString::Printf(TEXT("Yes, %s %s"), Verb, *Sheet.Subject)};
	Page.Selected = Answer.Get(0);
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("E / Enter"), TEXT("Confirm")},
	             {TEXT("C / Esc"), TEXT("No")}};
}
