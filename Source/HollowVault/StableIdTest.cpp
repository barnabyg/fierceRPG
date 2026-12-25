#if WITH_DEV_AUTOMATION_TESTS
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultFloodedLock.h"
#include "VaultGameMode.h"
#include "VaultPickup.h"
#include "VaultPuzzle.h"
#include "VaultRegistryLift.h"
#include "VaultStableId.h"
#include "VaultVitality.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Misc/AutomationTest.h"

namespace
{
// Every ID in the normal world. Add new ones. Never rename, remove or reuse one that has shipped.
const TCHAR* const KnownIds[] = {
    TEXT("Hollowmere.Shop.Door"),      TEXT("Hollowmere.Shop.Counter"),     TEXT("Hollowmere.Smithy.Counter"),
    TEXT("Hollowmere.Square.SunArch"), TEXT("Barrow.Camp.Journal"),         TEXT("Barrow.Camp.Flask"),
    TEXT("Barrow.Camp.Door"),          TEXT("Barrow.Mural.Puzzle"),         TEXT("Barrow.Mural.Seal"),
    TEXT("Barrow.Cistern.Dagger"),     TEXT("Barrow.Cistern.FerryFitting"), TEXT("Barrow.Cistern.Hound"),
    TEXT("Barrow.Watch.RoundShield"),  TEXT("Barrow.FloodedLock.Works"),    TEXT("Barrow.FloodedLock.Crab"),
    TEXT("Barrow.FerryGrave.Roll"),    TEXT("Barrow.FerryGrave.Cleat"),     TEXT("Barrow.FerryGrave.Hatch"),
    TEXT("Barrow.Registry.InkMoth"),   TEXT("Barrow.Registry.Lift"),        TEXT("Barrow.Belfry.Door"),
    TEXT("Barrow.Belfry.Warden"),      TEXT("Barrow.Armoury.HandAxe"),      TEXT("Barrow.Armoury.Grille"),
    TEXT("Barrow.Armoury.Sentinel"),   TEXT("Barrow.Chapel.Gate"),          TEXT("Barrow.Chapel.Wisp"),
    TEXT("Barrow.Chapel.Phial0"),      TEXT("Barrow.Chapel.Phial1"),        TEXT("Barrow.Bridge.Sentinel"),
    TEXT("Barrow.Burial.Keeper"),      TEXT("Barrow.Burial.Gate"),          TEXT("Barrow.Treasury.Namesake"),
    TEXT("Barrow.Treasury.HomeGate"),
};

// The checkpoints of the normal world in the order they can be reached. The same rules apply.
const TArray<FName> ExpectedCheckpoints = {
    TEXT("Barrow.Cistern"), TEXT("Barrow.Belfry"),        TEXT("Barrow.Belfry.WithLeads"),
    TEXT("Barrow.Keeper"),  TEXT("Barrow.Belfry.Return"), TEXT("Barrow.Keeper.AfterRite"),
};

// The places that save in Hollowmere. The same rules apply.
const TArray<FName> ExpectedVillage = {
    TEXT("Hollowmere.Arrival"), TEXT("Hollowmere.Well"),     TEXT("Hollowmere.Square"),
    TEXT("Hollowmere.SunArch"), TEXT("Hollowmere.WestGate"), TEXT("Hollowmere.WestRoad"),
};

// The adventures of the normal world in the order of the story. The same rules apply.
const TArray<FName> ExpectedAdventures = {TEXT("Namesake"), TEXT("WesternRoad")};

// The objects a snapshot holds.
bool IsStateful(const AActor& Actor)
{
	return Actor.IsA<AVaultPickup>() || Actor.IsA<AVaultDoor>() || Actor.IsA<AVaultFareCounter>() ||
	       Actor.IsA<AVaultFloodedLock>() || Actor.IsA<AVaultRegistryLift>() || Actor.IsA<AVaultPuzzle>() ||
	       Actor.FindComponentByClass<UVaultVitality>();
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStableIdsTest, "HollowVault.StableIds",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FStableIdsTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World))
		return false;
	TMap<FName, FString> Owners;
	for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
	{
		const FName Id = UVaultStableId::Of(**Actor);
		const FString Owner = FString::Printf(TEXT("%s at %s"), *Actor->GetName(),
		                                      *Actor->GetActorLocation().ToCompactString());
		if (Id.IsNone())
		{
			if (IsStateful(**Actor))
				AddError(FString::Printf(TEXT("Missing stable ID: %s"), *Owner));
			continue;
		}
		if (const auto* Other = Owners.Find(Id))
			AddError(
			    FString::Printf(TEXT("Duplicate stable ID %s: %s and %s"), *Id.ToString(), **Other, *Owner));
		Owners.Add(Id, Owner);
	}
	for (const TCHAR* Id : KnownIds)
		if (!Owners.Remove(Id))
			AddError(FString::Printf(TEXT("Stable ID %s is no longer in the world"), Id));
	for (const auto& [Id, Owner] : Owners)
		AddError(
		    FString::Printf(TEXT("Stable ID %s is not listed in this test: %s"), *Id.ToString(), *Owner));
	TArray<FName> Checkpoints;
	for (const auto& Dungeon : World->GetAuthGameMode<AVaultGameMode>()->Dungeons)
		for (const auto& Landing : Dungeon.Checkpoints)
			Checkpoints.Add(Landing.Id);
	TestTrue(TEXT("The checkpoints match the list"), Checkpoints == ExpectedCheckpoints);
	TArray<FName> Village;
	for (const auto& Landing : FVaultAutosave::Village())
		Village.Add(Landing.Id);
	for (const auto& Way : World->GetAuthGameMode<AVaultGameMode>()->VillageWays)
		Village.Append({Way.Entered.Id, Way.Left.Id});
	TestTrue(TEXT("The village saves match the list"), Village == ExpectedVillage);
	TArray<FName> Adventures;
	for (const auto& Adventure : World->GetAuthGameMode<AVaultGameMode>()->Adventures)
		Adventures.Add(Adventure.Id);
	TestTrue(TEXT("The adventures match the list"), Adventures == ExpectedAdventures);
	return !HasAnyErrors();
}
#endif
