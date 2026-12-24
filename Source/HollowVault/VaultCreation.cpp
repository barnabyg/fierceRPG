#include "VaultCreation.h"
#include "VaultAutosave.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultGloves.h"
#include "VaultInventory.h"
#include "VaultName.h"

namespace
{
struct FAttributeRow
{
	EVaultAttribute Attribute;
	const TCHAR* Label;
};
constexpr FAttributeRow AttributeRows[] = {{EVaultAttribute::Strength, TEXT("Strength")},
                                           {EVaultAttribute::Vigour, TEXT("Vigour")},
                                           {EVaultAttribute::Endurance, TEXT("Endurance")}};
// Every character forges this one first.
const FVaultItem& FirstSword()
{
	const auto* Item = UVaultInventory::FindItem(TEXT("IronSword"));
	static const FVaultItem Ordinary;
	return Item ? *Item : Ordinary;
}
void AddResults(TArray<FVaultFact>& Facts, const FVaultAttributes& Attributes)
{
	const auto& Sword = FirstSword();
	Facts.Add({TEXT("Health"), FString::FromInt(Attributes.MaxHealth())});
	Facts.Add({TEXT("Stamina"), FString::FromInt(Attributes.MaxStamina())});
	Facts.Add(
	    {TEXT("Iron sword"), FString::Printf(TEXT("%d quick, %d power damage"), Attributes.QuickDamage(Sword),
	                                         Attributes.PowerDamage(Sword))});
}
FString PointCount(int32 Count)
{
	return FString::Printf(TEXT("%d point%s"), Count, Count == 1 ? TEXT("") : TEXT("s"));
}
} // namespace

void FVaultCreation::Open(AVaultCharacter& Hero, TFunction<void()> Back)
{
	Player = &Hero;
	Leave = MoveTemp(Back);
	At = ClassRow = AttributeRow = GloveRow = 0;
	Name.Reset();
	Points.Reset();
	Refusal.Reset();
	Hero.OpenMenu(*this);
}
const FVaultClass& FVaultCreation::Chosen() const
{
	return UVaultClasses::All()[ClassRow];
}
FVaultCharacterRecord FVaultCreation::Draft() const
{
	auto Record = Chosen().NewCharacter(Points);
	Record.Name = VaultName::Finish(Name);
	Record.GloveColour = VaultGloves::Colours()[GloveRow].Id;
	return Record;
}
void FVaultCreation::Go(int32 Delta)
{
	At += Delta;
	Refusal.Reset();
	ShowChoice();
}
void FVaultCreation::ShowChoice() const
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	if (Step() == EStep::Gloves)
		Hero->ShowGloves(VaultGloves::Colours()[GloveRow].Id);
	else
		Hero->HideGloves();
}
FString FVaultCreation::Obstacle() const
{
	if (Step() == EStep::Name && VaultName::Finish(Name).IsEmpty())
		return TEXT("Type a name first.");
	if (Step() == EStep::Attributes && PointsLeft() > 0)
		return FString::Printf(TEXT("Spend %s first. Press Right to add one."), *PointCount(PointsLeft()));
	return {};
}

bool FVaultCreation::IsTyping() const
{
	return Step() == EStep::Name;
}
void FVaultCreation::Type(TCHAR Character)
{
	// Windows sends this for Backspace, and repeats it while the key is held.
	constexpr TCHAR Backspace = 8;
	if (Character == Backspace)
		VaultName::Erase(Name);
	else
		VaultName::Add(Name, Character);
	// Enter arrives here too, so keep the reason until there is a name.
	if (!Name.IsEmpty())
		Refusal.Reset();
}
void FVaultCreation::Select(int32 Delta)
{
	if (Step() == EStep::Class)
		ClassRow = FMath::Clamp(ClassRow + Delta, 0, UVaultClasses::All().Num() - 1);
	else if (Step() == EStep::Attributes)
		AttributeRow =
		    FMath::Clamp(AttributeRow + Delta, 0, static_cast<int32>(UE_ARRAY_COUNT(AttributeRows)) - 1);
	else if (Step() == EStep::Gloves)
	{
		GloveRow = FMath::Clamp(GloveRow + Delta, 0, VaultGloves::Colours().Num() - 1);
		ShowChoice();
	}
}
void FVaultCreation::Adjust(int32 Delta)
{
	if (Step() != EStep::Attributes)
		return;
	const auto Attribute = AttributeRows[AttributeRow].Attribute;
	if (Delta < 0)
		Points.RemoveSingle(Attribute);
	else if (PointsLeft() > 0)
		Points.Add(Attribute);
	Refusal.Reset();
}
void FVaultCreation::Confirm()
{
	Refusal = Obstacle();
	if (!Refusal.IsEmpty())
		return;
	if (Step() == EStep::Summary)
		Play();
	else
		Go(1);
}
void FVaultCreation::Cancel()
{
	if (At > 0)
		Go(-1);
	else if (auto* Hero = Player.Get())
	{
		Hero->CloseMenu();
		Leave();
	}
}
void FVaultCreation::Play()
{
	auto* Hero = Player.Get();
	if (!Hero)
		return;
	// A second press finds no menu, so it cannot make a second character.
	Hero->CloseMenu();
	Autosave.Start(*Hero, Draft());
}

FVaultPage FVaultCreation::Page() const
{
	FVaultPage Page;
	Page.Kind = EVaultPage::Creation;
	Page.Folio = FString::Printf(TEXT("%d / %d"), At + 1, static_cast<int32>(UE_ARRAY_COUNT(Steps)));
	Page.Creation.Emplace().Refusal = Refusal;
	switch (Step())
	{
	case EStep::Name:
		AddName(Page);
		break;
	case EStep::Class:
		AddClasses(Page);
		break;
	case EStep::Attributes:
		AddAttributes(Page);
		break;
	case EStep::Gloves:
		AddGloves(Page);
		break;
	case EStep::Summary:
		AddSummary(Page);
		break;
	}
	Page.Help.Add({TEXT("Esc"), TEXT("Back")});
	return Page;
}
void FVaultCreation::AddName(FVaultPage& Page) const
{
	Page.Title = TEXT("Name your character");
	Page.Body = TEXT("Type the name they will go by.");
	Page.Creation->Typed = Name;
	Page.Creation->Count = FString::Printf(TEXT("%d / %d"), VaultName::Length(Name), VaultName::Longest);
	Page.Help = {{TEXT("Backspace"), TEXT("Erase")}, {TEXT("Enter"), TEXT("Next")}};
}
void FVaultCreation::AddClasses(FVaultPage& Page) const
{
	Page.Title = TEXT("Choose a class");
	Page.Body = TEXT("Your class decides how you fight.");
	for (const auto& Class : UVaultClasses::All())
	{
		Page.Rows.Add(Class.Label);
		Page.Details.Add(Class.Description);
	}
	Page.Selected = ClassRow;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")}, {TEXT("Enter"), TEXT("Next")}};
}
void FVaultCreation::AddAttributes(FVaultPage& Page) const
{
	const auto Attributes = Draft().Attributes;
	Page.Title = TEXT("Spend your points");
	Page.Body = PointsLeft() > 0
	                ? FString::Printf(TEXT("You have %s left to spend."), *PointCount(PointsLeft()))
	                : FString(TEXT("Every point is spent. You can still take one back."));
	for (const auto& Row : AttributeRows)
	{
		Page.Rows.Add(Row.Label);
		Page.Details.Add(TEXT("Each point: ") + Attributes.Effect(Row.Attribute, &FirstSword()));
		Page.Creation->Values.Add(FString::FromInt(Attributes.Points(Row.Attribute)));
	}
	Page.Selected = AttributeRow;
	AddResults(Page.Creation->Facts, Attributes);
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("Left / Right"), TEXT("Remove / add")},
	             {TEXT("Enter"), TEXT("Next")}};
}
void FVaultCreation::AddGloves(FVaultPage& Page) const
{
	Page.Title = TEXT("Choose your gloves");
	Page.Body = TEXT("The colour changes only how they look.");
	for (const auto& Colour : VaultGloves::Colours())
	{
		Page.Rows.Add(Colour.Label);
		Page.Details.Add(Colour.Description);
	}
	Page.Selected = GloveRow;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")}, {TEXT("Enter"), TEXT("Next")}};
}
void FVaultCreation::AddSummary(FVaultPage& Page) const
{
	const auto Record = Draft();
	auto& Facts = Page.Creation->Facts;
	Page.Title = TEXT("Ready to begin?");
	Page.Body = TEXT("You will start at the edge of Hollowmere.");
	Facts = {{TEXT("Name"), Record.Name}, {TEXT("Class"), Chosen().Label}};
	for (const auto& Row : AttributeRows)
		Facts.Add({Row.Label, FString::FromInt(Record.Attributes.Points(Row.Attribute))});
	Facts.Add({TEXT("Gloves"), VaultGloves::Find(Record.GloveColour).Label});
	AddResults(Facts, Record.Attributes);
	Facts.Add({TEXT("Purse"), FString::Printf(TEXT("%d marks"), Record.Pack.Marks)});
	Page.Help = {{TEXT("Enter"), TEXT("Begin")}};
}
