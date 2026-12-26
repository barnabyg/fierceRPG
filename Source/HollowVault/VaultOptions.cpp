#include "VaultOptions.h"
#include "VaultCharacter.h"
#include "VaultSettings.h"

namespace
{
enum ESettingRow
{
	VolumeRow,
	LookSpeedRow,
	InvertRow,
	DisplayRow,
	SettingRows
};
constexpr int32 PercentStep = 10;
} // namespace

void FVaultOptions::Open(AVaultCharacter& Hero, EView Which, TFunction<void()> Back)
{
	Player = &Hero;
	View = Which;
	Row = 0;
	Leave = MoveTemp(Back);
	Hero.SwapMenu(*this);
}
FVaultPage FVaultOptions::Page() const
{
	FVaultPage Page;
	if (View == EView::Controls)
	{
		Page.Kind = EVaultPage::Controls;
		Page.Title = TEXT("Controls");
		Page.Exploration = {{TEXT("WASD"), TEXT("Walk")},         {TEXT("Mouse"), TEXT("Look")},
		                    {TEXT("Left Shift"), TEXT("Sprint")}, {TEXT("Left Ctrl"), TEXT("Crouch")},
		                    {TEXT("Space"), TEXT("Jump")},        {TEXT("E"), TEXT("Interact")},
		                    {TEXT("Tab"), TEXT("Open pack")},     {TEXT("C"), TEXT("Character sheet")},
		                    {TEXT("J"), TEXT("Journal")}};
		Page.Combat = {{TEXT("R"), TEXT("Draw or stow weapon")},
		               {TEXT("Left click"), TEXT("Strike")},
		               {TEXT("Hold left, release"), TEXT("Power strike")},
		               {TEXT("Right click"), TEXT("Block just before impact")}};
		Page.Help = {{TEXT("E / Esc"), TEXT("Back")}};
		return Page;
	}
	const auto& Settings = UVaultSettings::Get();
	Page.Kind = EVaultPage::Settings;
	Page.Title = TEXT("Settings");
	Page.Rows = {TEXT("Volume"), TEXT("Mouse sensitivity"), TEXT("Invert look"), TEXT("Display")};
	Page.Details = {FString::Printf(TEXT("%d%%"), Settings.Volume),
	                FString::Printf(TEXT("%d%%"), Settings.LookSpeed),
	                Settings.bInvertLook ? TEXT("On") : TEXT("Off"),
	                UVaultSettings::IsFullScreen() ? TEXT("Full screen") : TEXT("Window")};
	Page.Selected = Row;
	Page.Help = {{TEXT("Up / Down"), TEXT("Choose")},
	             {TEXT("Left / Right"), TEXT("Change")},
	             {TEXT("Esc"), TEXT("Back")}};
	return Page;
}
void FVaultOptions::Select(int32 Delta)
{
	Row = FMath::Clamp(Row + Delta, 0, SettingRows - 1);
}
void FVaultOptions::Adjust(int32 Delta)
{
	if (View != EView::Settings || !Player.IsValid())
		return;
	auto& Settings = UVaultSettings::Get();
	switch (Row)
	{
	case VolumeRow:
		Settings.Volume = FMath::Clamp(Settings.Volume + Delta * PercentStep, 0, 100);
		Settings.ApplyVolume(*Player->GetWorld());
		break;
	case LookSpeedRow:
		Settings.LookSpeed = FMath::Clamp(Settings.LookSpeed + Delta * PercentStep,
		                                  UVaultSettings::LeastLookSpeed, UVaultSettings::MostLookSpeed);
		break;
	case InvertRow:
		Settings.bInvertLook = !Settings.bInvertLook;
		break;
	default:
		UVaultSettings::SetFullScreen(!UVaultSettings::IsFullScreen());
		break;
	}
	Settings.Store();
}
void FVaultOptions::Confirm()
{
	if (View == EView::Controls)
		Cancel();
	else if (Row == InvertRow || Row == DisplayRow)
		Adjust(1);
}
void FVaultOptions::Cancel()
{
	// Going back may open these again with something else to do on leaving.
	const auto Back = MoveTemp(Leave);
	if (Back)
		Back();
}
