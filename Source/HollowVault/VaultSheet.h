#pragma once
#include "CoreMinimal.h"
#include "VaultAttributes.h"
#include "VaultMenu.h"

class AVaultCharacter;
struct FVaultSkill;

// The character sheet: who the character is, what their points, skills and gear come to, and where they
// spend attribute points and learn skills. Each character owns one. Nothing is spent until the player
// answers yes.
class FVaultSheet final : public IVaultMenu
{
public:
	explicit FVaultSheet(AVaultCharacter& InHero) : Hero(InHero)
	{
	}
	void Opened() override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	// The skills for this character's class, and any others they have learned. They follow the attributes.
	TArray<const FVaultSkill*> Skills() const;
	// The skill on the chosen row, or null on an attribute.
	const FVaultSkill* ChosenSkill() const;
	EVaultAttribute ChosenAttribute() const
	{
		return VaultAttributeRows[Row].Attribute;
	}
	bool CanSpend() const;
	void AddRows(FVaultPage& Page) const;
	void AddQuestion(FVaultPage& Page) const;
	FString Waiting() const;

	AVaultCharacter& Hero;
	int32 Row = 0;
	// While the sheet asks whether to go ahead: 0 for no and 1 for yes.
	TOptional<int32> Answer;
};
