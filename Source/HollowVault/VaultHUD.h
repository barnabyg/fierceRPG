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
struct FVaultPainter;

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
	UPROPERTY()
	TMap<FString, TObjectPtr<class UTexture2D>> Portraits;
	// The frame and tabs of the pack and the character sheet. Returns a painter for the page inside.
	FVaultPainter DrawBook(int32 Tab, const FString& Heading, const FString& Side);
	static constexpr float BookW = 1180, BookH = 660, BookMargin = 38, BookTop = 90, BookFoot = 604;
	// The first line to show of a list that is too long, moving no more than it must.
	static int32 ScrollTo(int32& First, int32 Selected, int32 Shown, int32 Total);
	// One for each list on the open page.
	int32 Scrolled[2] = {};
	// An item's picture, name and numbers over its description, which shrinks to end above Bottom.
	void DrawStudy(const FVaultPainter& Draw, const FVaultStudy& Study, const FString& Worth,
	               const FString& Description, float L, float W, float Bottom, float PictureSize = 128);
	void DrawGoods(const FVaultPainter& Draw, const FVaultPage& Page, int32 Side, float L, float W);
	// A page over the village at the left of the screen, with its title and body. Returns a painter for the
	// rest.
	FVaultPainter DrawRoadside(const FVaultPage& Page, float ContentH, float& Top);
	void DrawPause(const FVaultPage& Page);
	void DrawJournal(const FVaultPage& Page);
	// On parchment: what to do, and as many of the latest steps as fit above Bottom, struck through.
	void DrawEntry(const FVaultPainter& Draw, const FVaultJournalEntry& Entry, float L, float T, float W,
	               float Bottom);
	void DrawSettings(const FVaultPage& Page);
	void DrawControls(const FVaultPage& Page);
	void DrawDialogue(const FVaultPage& Page);
	void DrawReading(const FVaultPage& Page);
	void DrawTrade(const FVaultPage& Page);
	void DrawCraft(const FVaultPage& Page);
	void DrawNotice(const FVaultPage& Page);
	void DrawTitle(const FVaultPage& Page);
	void DrawCreation(const FVaultPage& Page);
	void DrawSheet(const FVaultPage& Page);
};
