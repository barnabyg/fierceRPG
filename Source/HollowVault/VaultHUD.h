#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "VaultMenu.h"
#include "VaultHUD.generated.h"

struct FVaultMeters
{
	int32 Health = 100;
	float Stamina = 100;
	bool bExhausted = false;
	int32 MaxHealth = 100, MaxStamina = 100;
	bool bRecoveringFast = false;

	// The stamina gauge pales while a skill speeds up recovery.
	FLinearColor StaminaInk() const;
};
UCLASS()
class AVaultHUD : public AHUD
{
	GENERATED_BODY()
public:
	FVaultMeters Resources() const;
	FVaultPage MenuPage() const;
	class UTexture2D* ResolvePackPortrait(const FString& Path);
	FString ArrivalObjective() const;
	FString LevelNotice() const;
	FString CombatPrompt() const;
	const class UVaultVitality* FocusedFoe() const;
	FString InteractionPrompt() const;
	void DrawHUD() override;

	// Painters call these while they draw. Places are in pixels.
	void AddTouch(const FVaultTouch& Touch)
	{
		if (bPointing)
			Touches.Add(Touch);
	}
	bool IsUnderCursor(const FBox2D& Area) const
	{
		return Cursor && Area.IsInside(*Cursor);
	}
	// What a click at the cursor would do. Later drawings lie on top of earlier ones.
	const FVaultTouch* Touched() const;
	const TArray<FVaultTouch>& AllTouches() const
	{
		return Touches;
	}

private:
	// Shows the cursor while there is something to point at. Moving it over a list chooses from the list.
	void FollowCursor(class AVaultCharacter& Hero);
	TArray<FVaultTouch> Touches;
	TOptional<FVector2D> Cursor;
	bool bPointing = false;
	struct FInteractionHint
	{
		FVaultBinding Binding;
		float TopFraction = .57f;
	};
	FInteractionHint InteractionHint() const;
	void DrawPack(const FVaultPage& Page);
	FString PortraitPath;
	UPROPERTY()
	TObjectPtr<class UTexture2D> Portrait;
	void DrawNotice(const FVaultPage& Page);
	void DrawPage(const FVaultPage& Page);
	void DrawTitle(const FVaultPage& Page);
	void DrawCreation(const FVaultPage& Page);
	void DrawSheet(const FVaultPage& Page);
};
