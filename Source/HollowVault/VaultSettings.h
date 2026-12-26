#pragma once
#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "VaultSettings.generated.h"

// The player's own preferences. They belong to this computer, not to a character, so they stay out of saves.
UCLASS(config = GameUserSettings)
class UVaultSettings : public UObject
{
	GENERATED_BODY()
public:
	// Automated runs always use the defaults and never write to the player's file.
	static UVaultSettings& Get();
	static constexpr int32 LeastLookSpeed = 20, MostLookSpeed = 300;

	UPROPERTY(config)
	int32 Volume = 100;
	// Both of these are percentages.
	UPROPERTY(config)
	int32 LookSpeed = 100;
	UPROPERTY(config)
	bool bInvertLook = false;

	float LookScale() const
	{
		return FMath::Clamp(LookSpeed, LeastLookSpeed, MostLookSpeed) / 100.f;
	}
	void ApplyVolume(const UWorld& World) const;
	void Store();

	static bool IsFullScreen();
	static void SetFullScreen(bool bFull);
};
