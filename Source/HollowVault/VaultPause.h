#pragma once
#include "VaultOptions.h"

class AVaultCharacter;

// The pause menu. The world stands still while it is open.
class FVaultPause final : public IVaultMenu
{
public:
	explicit FVaultPause(AVaultCharacter& InHero) : Hero(InHero)
	{
	}
	void Opened() override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;
	// Ask before leaving, then leave. Asking again confirms.
	void Quit();

private:
	enum class EPrompt : uint8
	{
		None,
		Ask,
		// Asked again, because leaving loses a save that failed.
		Unsaved
	};
	void ShowOptions(FVaultOptions::EView View);
	AVaultCharacter& Hero;
	FVaultOptions Options;
	EPrompt Prompt = EPrompt::None;
	int32 Row = 0, Answer = 0;
};
