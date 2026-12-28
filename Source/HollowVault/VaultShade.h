#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultHaunt.h"
#include "VaultShade.generated.h"

// The ghost of one of Orm's servants, still putting out every light. A blade goes through it in the dark.
UCLASS()
class AVaultShade : public AActor
{
	GENERATED_BODY()
public:
	// Taken from the player by a rush that they do not block.
	static constexpr int32 Damage = 14;
	AVaultShade();
	// Use this once it stands where it belongs.
	void Haunt(const FBox& Room);
	const FVaultHaunt& Mind() const
	{
		return Ghost;
	}
	// Whether a blow would touch it.
	bool IsLit() const;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;

private:
	void BeginPlay() override;
	void Tick(float Delta) override;
	void React(int32 Remaining, int32 Stagger);
	void Restore(int32 Health);
	void Pose(float Delta);
	FVaultHaunt Ghost;
	float Solid = 0, Lean = 0, Reach = 0, Rise = 0, Flinch = 0, Fade = 1;
	UPROPERTY()
	TObjectPtr<class USceneComponent> Figure;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Shroud;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Hands[2];
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Chill;
	UPROPERTY()
	TArray<TObjectPtr<class UMaterialInstanceDynamic>> Skins;
};
