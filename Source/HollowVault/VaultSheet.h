#pragma once
#include "CoreMinimal.h"
#include "VaultAttributes.h"
#include "VaultMenu.h"

class AVaultCharacter;

// The character sheet: who the character is, what their points and gear come to, and where they spend
// attribute points. Each character owns one. A point is spent only when the player answers yes.
class FVaultSheet final : public IVaultMenu
{
public:
	explicit FVaultSheet(AVaultCharacter& InHero) : Hero(InHero)
	{
	}
	void Open();

	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	EVaultAttribute Chosen() const
	{
		return VaultAttributeRows[Row].Attribute;
	}
	bool CanSpend() const;
	void AddAttributes(FVaultPage& Page) const;
	void AddQuestion(FVaultPage& Page) const;

	AVaultCharacter& Hero;
	int32 Row = 0;
	// While the sheet asks whether to spend the point: 0 for no and 1 for yes.
	TOptional<int32> Answer;
};
