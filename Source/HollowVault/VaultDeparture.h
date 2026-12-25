#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultDoor.h"
#include "VaultMenu.h"
#include "VaultDeparture.generated.h"

UCLASS()
class AVaultWell : public AActor, public IVaultInteraction, public IVaultMenu
{
	GENERATED_BODY()
public:
	AVaultWell();
	void Tick(float DeltaSeconds) override;
	FVaultOffer Offer() const override;
	void Use(APawn& User) override;
	FVaultPage Page() const override;
	void Select(int32 Delta) override;
	void Confirm() override;
	void Cancel() override;
	// Set the Namesake on the rim once it has been returned.
	void Restore(bool bReturned);

private:
	void End(class AVaultCharacter& Hero);
	// The return cannot be undone, so ask first while the last ferry is unfinished.
	bool bAsking = false;
	int32 Selected = 0;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> Bucket;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Relic;
};

UCLASS()
class AVaultHomeGate : public AVaultDoor
{
	GENERATED_BODY()
public:
	AVaultHomeGate();
	FVaultOffer Offer() const override;
	void NotifyActorBeginOverlap(AActor* Other) override;
};
