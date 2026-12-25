#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultFloodedLock.h"
#include "VaultPickup.h"
#include "VaultPuzzle.h"
#include "VaultRegistryLift.h"
#include "VaultRoughThings.h"
#include "VaultStableId.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"

namespace VaultStableIdCheck
{
// The objects a snapshot holds.
inline bool IsStateful(const AActor& Actor)
{
	return Actor.IsA<AVaultPickup>() || Actor.IsA<AVaultDoor>() || Actor.IsA<AVaultFareCounter>() ||
	       Actor.IsA<AVaultFloodedLock>() || Actor.IsA<AVaultRegistryLift>() || Actor.IsA<AVaultPuzzle>() ||
	       Actor.IsA<AVaultRoughCage>() || Actor.FindComponentByClass<UVaultVitality>();
}
// Every stable ID in the world with its owner. Reports the ones that are missing or used twice.
inline TMap<FName, FString> Owners(FAutomationTestBase& Test, UWorld& World)
{
	TMap<FName, FString> Found;
	for (TActorIterator<AActor> Actor(&World); Actor; ++Actor)
	{
		const FName Id = UVaultStableId::Of(**Actor);
		const FString Owner = FString::Printf(TEXT("%s at %s"), *Actor->GetName(),
		                                      *Actor->GetActorLocation().ToCompactString());
		if (Id.IsNone())
		{
			if (IsStateful(**Actor))
				Test.AddError(FString::Printf(TEXT("Missing stable ID: %s"), *Owner));
			continue;
		}
		if (const auto* Other = Found.Find(Id))
			Test.AddError(
			    FString::Printf(TEXT("Duplicate stable ID %s: %s and %s"), *Id.ToString(), **Other, *Owner));
		Found.Add(Id, Owner);
	}
	return Found;
}
} // namespace VaultStableIdCheck
#endif
