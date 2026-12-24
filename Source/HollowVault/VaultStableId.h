#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VaultStableId.generated.h"

// The permanent name of a world object in saves. See docs/persistence.md before adding or changing one.
UCLASS()
class UVaultStableId : public UActorComponent
{
	GENERATED_BODY()
public:
	// Call once, where the actor is spawned.
	static void Assign(AActor& Actor, FName Id);
	// None when the actor has no ID.
	static FName Of(const AActor& Actor);

private:
	FName Id;
};
