#pragma once
#include "VaultMenu.h"

class AVaultCharacter;
struct FVaultAdventure;

// The journal: each adventure that the player has begun, what to do next and what they have done so far. It
// follows from the character's record, so nothing of its own is saved.
class FVaultJournal final : public IVaultMenu
{
public:
	explicit FVaultJournal(AVaultCharacter& InHero) : Hero(InHero)
	{
	}
	// The part about one adventure. The pause menu shows this for the current one.
	static FVaultJournalEntry Entry(const AVaultCharacter& Hero, const FVaultAdventure* Adventure);

	void Opened() override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override
	{
	}
	void Cancel() override;

private:
	// The current adventure first, then the others begun, latest first.
	TArray<const FVaultAdventure*> Entries() const;
	AVaultCharacter& Hero;
	int32 Row = 0;
};
