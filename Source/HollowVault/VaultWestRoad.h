#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VaultWestRoad.generated.h"

struct FVaultScenery;

// The road from Hollowmere to the closed mine.
namespace VaultWestRoad
{
struct FStation
{
	// The middle of the walking surface.
	FVector Centre;
	double HalfWidth;
};
// From the village end to the mine. Scripts/Village/west.py draws the same line.
TConstArrayView<FStation> Route();
// The face of the mine's shut doors, at the sill. The road ends here.
inline const FVector MineDoor(-7670, -328, 1498);
} // namespace VaultWestRoad

void DressWestRoad(const FVaultScenery& Scenery);

// Shut until the Namesake is home. It asks the character's record, so nothing about it is saved. It also
// notes when the player has seen that the mine at the far end is shut.
UCLASS()
class AVaultWestGate : public AActor
{
	GENERATED_BODY()
public:
	AVaultWestGate();
	void BeginPlay() override;
	void Tick(float DeltaSeconds) override;
	bool IsOpen() const
	{
		return bOpen;
	}

private:
	void SetOpen(bool bNow);
	bool bOpen = false;
	UPROPERTY()
	TObjectPtr<class UStaticMeshComponent> South;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> North;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Bar;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Board;
	UPROPERTY()
	TObjectPtr<class UTextRenderComponent> Words;
	UPROPERTY()
	TObjectPtr<class UBoxComponent> Barrier;
	UPROPERTY()
	TObjectPtr<class AVaultInscription> Notice;
};
