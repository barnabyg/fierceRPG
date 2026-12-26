#include "VaultSettings.h"
#include "AudioDevice.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/GameUserSettings.h"
#include "Misc/App.h"

UVaultSettings& UVaultSettings::Get()
{
	static bool bReady = false;
	auto& Settings = *GetMutableDefault<UVaultSettings>();
	if (!bReady && FApp::IsUnattended())
	{
		Settings.Volume = 100;
		Settings.LookSpeed = 100;
		Settings.bInvertLook = false;
	}
	bReady = true;
	return Settings;
}
void UVaultSettings::ApplyVolume(const UWorld& World) const
{
	if (auto Audio = World.GetAudioDevice())
		Audio->SetTransientPrimaryVolume(FMath::Clamp(Volume, 0, 100) / 100.f);
}
void UVaultSettings::Store()
{
	if (!FApp::IsUnattended())
		SaveConfig();
}
bool UVaultSettings::IsFullScreen()
{
	return GEngine->GetGameUserSettings()->GetFullscreenMode() != EWindowMode::Windowed;
}
void UVaultSettings::SetFullScreen(bool bFull)
{
	if (FApp::IsUnattended())
		return;
	auto& Screen = *GEngine->GetGameUserSettings();
	const FIntPoint Desktop = Screen.GetDesktopResolution();
	Screen.SetFullscreenMode(bFull ? EWindowMode::WindowedFullscreen : EWindowMode::Windowed);
	// Leave room for the desktop around a window.
	Screen.SetScreenResolution(bFull ? Desktop : Desktop * 3 / 4);
	Screen.ApplyResolutionSettings(false);
	Screen.ConfirmVideoMode();
	Screen.SaveSettings();
}
