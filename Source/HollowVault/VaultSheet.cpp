#include "VaultSheet.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultInventory.h"
#include "VaultName.h"

namespace
{
// What the points and the equipped gear come to, beside what they would come to with other points.
TArray<FVaultFigure> Figures(const UVaultInventory& Pack, const FVaultAttributes& Now,
                             const FVaultAttributes& Next)
{
	TArray<FVaultFigure> Rows;
	auto Add = [&Rows](const TCHAR* Label, const FString& Value, const FString& Changed = {}) {
		Rows.Add({Label, Value, Changed.Equals(Value) ? FString() : Changed});
	};
	auto Number = [&](const TCHAR* Label, TFunctionRef<int32(const FVaultAttributes&)> Value) {
		Add(Label, FString::FromInt(Value(Now)), FString::FromInt(Value(Next)));
	};
	Number(TEXT("Maximum health"), [](const FVaultAttributes& It) { return It.MaxHealth(); });
	Number(TEXT("Maximum stamina"), [](const FVaultAttributes& It) { return It.MaxStamina(); });
	const auto* Weapon = Pack.EquippedWeapon();
	Add(TEXT("Weapon"), Weapon ? Weapon->Label : TEXT("None"));
	if (Weapon)
	{
		Number(TEXT("Quick damage"),
		       [Weapon](const FVaultAttributes& It) { return It.QuickDamage(*Weapon); });
		Number(TEXT("Power damage"),
		       [Weapon](const FVaultAttributes& It) { return It.PowerDamage(*Weapon); });
	}
	const auto* Guard = Pack.EquippedGuard();
	Add(TEXT("Blocks with"), Guard ? Guard->Label : TEXT("Nothing"));
	if (Guard)
	{
		Add(TEXT("Block cost"), FString::Printf(TEXT("%.0f stamina"), Guard->BlockCost));
		Add(TEXT("Guard time"), FString::Printf(TEXT("%d ms"), Guard->GuardWindowMs()));
	}
	const int32 Protection = Pack.WornProtection();
	Add(TEXT("Protection"),
	    Protection > 0 ? FString::Printf(TEXT("%d off each hit"), Protection) : TEXT("None"));
	return Rows;
}
} // namespace

void FVaultSheet::Open()
{
	if (!Hero.OpenMenu(*this))
		return;
	Row = 0;
	Answer.Reset();
}
bool FVaultSheet::CanSpend() const
{
	return Hero.Experience().Pending > 0;
}
void FVaultSheet::Select(int32 Delta)
{
	if (Answer)
		Answer = FMath::Clamp(*Answer + Delta, 0, 1);
	else if (CanSpend())
		Row = FMath::Clamp(Row + Delta, 0, static_cast<int32>(UE_ARRAY_COUNT(VaultAttributeRows)) - 1);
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
	if (bYes)
		Hero.SpendPoint(Chosen());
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
	Sheet.Skills = {TEXT("You have not learned any skills.")};
	const auto& Attributes = Hero.Attributes();
	if (const auto* Pack = Hero.FindComponentByClass<UVaultInventory>())
		Sheet.Figures = Figures(*Pack, Attributes, CanSpend() ? Attributes.With(Chosen()) : Attributes);
	if (Answer)
		AddQuestion(Page);
	else
		AddAttributes(Page);
	return Page;
}
void FVaultSheet::AddAttributes(FVaultPage& Page) const
{
	const auto& Attributes = Hero.Attributes();
	const int32 Points = Hero.Experience().Pending;
	const auto* Pack = Hero.FindComponentByClass<UVaultInventory>();
	const auto* Weapon = Pack ? Pack->EquippedWeapon() : nullptr;
	Page.Sheet->Heading = TEXT("Attributes");
	for (const auto& It : VaultAttributeRows)
	{
		Page.Rows.Add(It.Label);
		FString Effect = TEXT("Next point: ") + Attributes.Effect(It.Attribute, Weapon);
		if (It.Attribute == EVaultAttribute::Strength && !Weapon)
			Effect += TEXT(" with a sword");
		Page.Details.Add(Effect);
		Page.Sheet->Values.Add(FString::FromInt(Attributes.Points(It.Attribute)));
	}
	const FVaultBinding Close{TEXT("C / Esc"), TEXT("Close")};
	if (Points > 0)
	{
		Page.Body = FString::Printf(
		    TEXT("You have %d attribute point%s to spend. A spent point cannot be taken back."), Points,
		    Points == 1 ? TEXT("") : TEXT("s"));
		Page.Selected = Row;
		Page.Help = {{TEXT("Up / Down"), TEXT("Choose")}, {TEXT("E / Enter"), TEXT("Raise")}, Close};
		return;
	}
	Page.Body = TEXT("You have no attribute points to spend.");
	if (Hero.Experience().ToNextLevel() > 0)
		Page.Body += TEXT(" The next level brings one.");
	Page.Selected = INDEX_NONE;
	Page.Help = {Close};
}
void FVaultSheet::AddQuestion(FVaultPage& Page) const
{
	const TCHAR* Label = VaultAttributeRows[Row].Label;
	const int32 Points = Hero.Experience().Pending;
	Page.Sheet->Heading =
	    FString::Printf(TEXT("Raise %s to %d?"), Label, Hero.Attributes().With(Chosen()).Points(Chosen()));
	Page.Body = Points == 1 ? FString(TEXT("This spends your last point"))
	                        : FString::Printf(TEXT("This spends 1 of your %d points"), Points);
	Page.Body += TEXT(" and cannot be undone.");
	if (Chosen() == EVaultAttribute::Vigour)
		Page.Body += TEXT(" It also fills your health.");
	else if (Chosen() == EVaultAttribute::Endurance)
		Page.Body += TEXT(" It also fills your stamina.");
	Page.Rows = {TEXT("No"), FString::Printf(TEXT("Yes, raise %s"), Label)};
	Page.Selected = Answer.Get(0);
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("E / Enter"), TEXT("Confirm")},
	             {TEXT("C / Esc"), TEXT("No")}};
}
