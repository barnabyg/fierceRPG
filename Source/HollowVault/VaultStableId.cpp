#include "VaultStableId.h"
#include "GameFramework/Actor.h"

void UVaultStableId::Assign(AActor& Actor, FName Id)
{
	checkf(!Id.IsNone() && Of(Actor).IsNone(), TEXT("%s needs exactly one stable ID, not %s"),
	       *Actor.GetName(), *Id.ToString());
	NewObject<UVaultStableId>(&Actor)->Id = Id;
}
FName UVaultStableId::Of(const AActor& Actor)
{
	const auto* Named = Actor.FindComponentByClass<UVaultStableId>();
	return Named ? Named->Id : FName();
}
