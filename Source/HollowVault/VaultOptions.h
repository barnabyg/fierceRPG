#pragma once
#include "VaultMenu.h"

class AVaultCharacter;

// The settings and the list of controls. The title screen and the pause menu both lead here.
class FVaultOptions final : public IVaultMenu
{
public:
	enum class EView : uint8
	{
		Settings,
		Controls
	};
	// Take the place of the open menu. Leaving calls Back.
	void Open(AVaultCharacter& Hero, EView Which, TFunction<void()> Back);

	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Adjust(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;

private:
	EView View = EView::Settings;
	int32 Row = 0;
	TWeakObjectPtr<AVaultCharacter> Player;
	TFunction<void()> Leave;
};
