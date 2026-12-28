#pragma once
#include "CoreMinimal.h"
#include "VaultHaunt.h"
#include "VaultSpeaker.h"
#include "VaultOrm.generated.h"

// The master of the house. He fights as his servants' shades do, and can put out every lamp at once. Half
// beaten, he calls up his steward. He is never killed. At no health he sinks to his knees and talks.
UCLASS()
class AVaultOrm : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	// Taken from the player by a rush that they do not block.
	static constexpr int32 Damage = 20;
	AVaultOrm();
	void Haunt(const FBox& Room, class AVaultBones& Servant);
	const FVaultHaunt& Mind() const
	{
		return Ghost;
	}
	bool IsLit() const;
	bool IsKneeling() const
	{
		return Ghost.Phase == FVaultHaunt::EPhase::Over;
	}
	FVaultOffer Offer() const override;
	UPROPERTY(VisibleAnywhere, Category = "Encounter")
	TObjectPtr<class UVaultVitality> Life;
	UPROPERTY()
	TObjectPtr<AVaultBones> Steward;

private:
	void BeginPlay() override;
	void Tick(float Delta) override;
	bool Express(const FQuat& Look, FVector2D Eyes, float Closed) override;
	void React(int32 Remaining, int32 Stagger);
	void Restore(int32 Health);
	void Stand(bool bKneeling);
	void Pose(float Delta);
	FVaultHaunt Ghost;
	FQuat Attention = FQuat::Identity;
	float Solid = 0, Lean = 0, Reach = 0, Lift = 0, Rise = 0, Sink = 0, Flinch = 0;
	UPROPERTY()
	TObjectPtr<class USceneComponent> Figure;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Robe;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Skull;
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> Arms;
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Chill;
	UPROPERTY()
	TArray<TObjectPtr<class UMaterialInstanceDynamic>> Skins;
};

// Orm's daughter. She can be seen only by the light of her candle.
UCLASS()
class AVaultEira : public AVaultPosedSpeaker
{
	GENERATED_BODY()
public:
	AVaultEira();
	void Show(bool bShown);

private:
	UPROPERTY()
	TObjectPtr<class UPointLightComponent> Paleness;
};
