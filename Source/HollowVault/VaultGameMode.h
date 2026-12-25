#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VaultAdventure.h"
#include "VaultAutosave.h"
#include "VaultTitle.h"
#include "VaultGameMode.generated.h"

UCLASS(Config = Game)
class HOLLOWVAULT_API AVaultGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVaultGameMode();
	// The adventures of this world, in the order that the story reaches them. A practice room without
	// Hollowmere has none.
	TArray<FVaultAdventure> Adventures;
	// The dungeons of this world. Progress through the checkpoints of one never affects another.
	TArray<FVaultDungeon> Dungeons;
	// The ways in and out of Hollowmere. A practice room without the village has none.
	TArray<FVaultWay> VillageWays;
	FVaultAutosave Autosave;
	FVaultTitle Title{Autosave};
	// Completing an adventure calls this, before the save that holds the ending.
	void RestockMerchants();
	void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;
	void StartPlay() override;
	void EndPlay(const EEndPlayReason::Type Reason) override;

	AActor* ChoosePlayerStart_Implementation(AController* Player) override;

private:
	UPROPERTY()
	TObjectPtr<class APlayerStart> Start;

	UPROPERTY()
	TObjectPtr<UStaticMesh> Block;

	UPROPERTY()
	TMap<FName, TObjectPtr<UStaticMesh>> Kit;
	void BuildAntechamber(bool WithVillage);
	void BuildHollowmere(bool RequireLesson);
	void BuildShop();
	void BuildTreasury(double EntranceX, bool Standalone = false);
	void BuildRoutes();
	void BuildRegistry();
	void BuildTraversalRoom();
	void BuildInteractionRoom();
};
