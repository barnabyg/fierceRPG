#pragma once
#include "CoreMinimal.h"
#include "VaultCreation.h"
#include "VaultMenu.h"
#include "VaultOptions.h"
#include "VaultSave.h"

class AVaultCharacter;
class FVaultAutosave;

// The title screen, where the player chooses who to play. The game mode owns one and opens it over the
// village as the world begins. Nobody is being played while it is open, so nothing is saved.
class FVaultTitle final : public IVaultMenu
{
public:
	explicit FVaultTitle(FVaultAutosave& InAutosave) : Autosave(InAutosave), Creation(InAutosave)
	{
	}
	// Whether this, the settings or character creation is the character's open menu.
	bool IsOpen(const AVaultCharacter& Hero) const;

	// Open the title screen, or start in the world if the launch options say so. Practice rooms have no
	// title. Call it once play has begun.
	void Begin(AVaultCharacter& Hero);
	// Leave the character for the title screen, in a fresh world. A practice room quits the game instead.
	void Return() const;

	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;
	void Discard() override;

private:
	enum class EView : uint8
	{
		Main,
		Load,
		// Asks before deleting.
		Ask,
		NotDeleted,
		// Says what is wrong with a save.
		Trouble
	};
	void Show(EView Next);
	void ConfirmMain();
	void NewCharacter();
	// Play the chosen character, or the last one played if there is no choice.
	void Load();
	void Delete();
	void Quit() const;
	void ShowOptions(FVaultOptions::EView Which);
	void AddMain(FVaultPage& Page) const;
	void AddTrouble(FVaultPage& Page) const;
	int32& Row();
	int32 RowCount() const;

	FVaultAutosave& Autosave;
	FVaultCreation Creation;
	FVaultOptions Options;
	TWeakObjectPtr<AVaultCharacter> Player;
	EView View = EView::Main;
	// Where to go back to from trouble with a save.
	EView Origin = EView::Main;
	// Reading the characters can take a moment, so this is only refreshed when a view opens.
	TArray<FVaultSaveEntry> Everyone;
	FVaultSaveEntry Chosen;
	EVaultSaveStatus Found = EVaultSaveStatus::None;
	int32 MainRow = 0, ListRow = 0, Answer = 0;
};
