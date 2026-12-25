#pragma once
#include "VaultDoor.h"
#include "VaultBelfry.generated.h"

struct FVaultStonework;
class AVaultCharacter;

namespace VaultBelfry
{
inline const FName Rite(TEXT("Belfry.LastCrossing"));
inline const FName Tally(TEXT("Tollhouse.Tally"));
inline const FName Lesson(TEXT("Edda.Rite"));
// True once the player holds any lead to the last ferry, until they toll the bell or return the Namesake.
bool IsCrossingUnfinished(const AVaultCharacter& Hero);
// Never true once the Namesake is returned, because the leads are then of no use.
bool HasBothLeads(const AVaultCharacter& Hero);
void Build(const FVaultStonework& Room);
} // namespace VaultBelfry
UCLASS()
class AVaultBelfryDoor : public AVaultDoor
{
	GENERATED_BODY()
public:
	FVaultOffer Offer() const override;
};

UCLASS()
class AVaultTollRope : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultTollRope();
	void Tick(float Delta) override;
	void Pluck();
	void Build(const FVaultStonework& Room);
	void Restore(bool bRestored);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Knot;
	bool bTaut = false;
	float Sway = 0;
};

UCLASS()
class AVaultMourningBell : public AActor, public IVaultInteraction
{
	GENERATED_BODY()
public:
	AVaultMourningBell();
	void Tick(float Delta) override;
	void Build(const FVaultStonework& Room);
	void Restore(bool bRestored);
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;

private:
	TWeakObjectPtr<class AVaultBellWarden> Warden;
	TWeakObjectPtr<AVaultTollRope> Rope;
	TWeakObjectPtr<class AVaultInscription> Stone;
	TWeakObjectPtr<class UTextRenderComponent> Letters;
	TWeakObjectPtr<UStaticMeshComponent> Bell;
	UPROPERTY()
	TObjectPtr<class UAudioComponent> Voice;
	TWeakObjectPtr<UStaticMeshComponent> Cord;
	void Swing(double Pitch);
	FTimerHandle Peal;
	int32 Strokes = 0;
	void Toll();
};
