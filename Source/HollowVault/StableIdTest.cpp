#if WITH_DEV_AUTOMATION_TESTS
#include "VaultGameMode.h"
#include "VaultStableIdCheck.h"
#include "Engine/Engine.h"
#include "Misc/AutomationTest.h"

namespace
{
// Every ID in the normal world. Add new ones. Never rename, remove or reuse one that has shipped.
const TCHAR* const KnownIds[] = {
    TEXT("Hollowmere.Shop.Door"),
    TEXT("Hollowmere.Shop.Counter"),
    TEXT("Hollowmere.Smithy.Counter"),
    TEXT("Hollowmere.Square.SunArch"),
    TEXT("Barrow.Camp.Journal"),
    TEXT("Barrow.Camp.Flask"),
    TEXT("Barrow.Camp.Door"),
    TEXT("Barrow.Mural.Puzzle"),
    TEXT("Barrow.Mural.Seal"),
    TEXT("Barrow.Cistern.Dagger"),
    TEXT("Barrow.Cistern.FerryFitting"),
    TEXT("Barrow.Cistern.Hound"),
    TEXT("Barrow.Watch.RoundShield"),
    TEXT("Barrow.FloodedLock.Works"),
    TEXT("Barrow.FloodedLock.Crab"),
    TEXT("Barrow.FerryGrave.Roll"),
    TEXT("Barrow.FerryGrave.Cleat"),
    TEXT("Barrow.FerryGrave.Hatch"),
    TEXT("Barrow.Registry.InkMoth"),
    TEXT("Barrow.Registry.Lift"),
    TEXT("Barrow.Belfry.Door"),
    TEXT("Barrow.Belfry.Warden"),
    TEXT("Barrow.Armoury.HandAxe"),
    TEXT("Barrow.Armoury.Grille"),
    TEXT("Barrow.Armoury.Sentinel"),
    TEXT("Barrow.Chapel.Gate"),
    TEXT("Barrow.Chapel.Wisp"),
    TEXT("Barrow.Chapel.Phial0"),
    TEXT("Barrow.Chapel.Phial1"),
    TEXT("Barrow.Bridge.Sentinel"),
    TEXT("Barrow.Burial.Keeper"),
    TEXT("Barrow.Burial.Gate"),
    TEXT("Barrow.Treasury.Namesake"),
    TEXT("Barrow.Treasury.HomeGate"),
    TEXT("Mine.Drift.Tonic"),
    TEXT("Mine.WindingHall.Cage"),
    TEXT("Mine.Stope.Delver"),
    TEXT("Mine.Stope.ScalingBar"),
    TEXT("Mine.OldWorkings.Brigandine"),
    TEXT("Mine.Stope.DrillSteels"),
    TEXT("Mine.OxRoad.PitOx"),
    TEXT("Mine.OxRoad.Draught"),
    TEXT("Mine.OxRoad.BrassLamp"),
    TEXT("Mine.OldWorkings.NorthDelver"),
    TEXT("Mine.OldWorkings.SouthDelver"),
    TEXT("Mine.Fall.Tonic"),
    TEXT("Mine.Fall.Draught"),
    TEXT("Mine.DeepHeading.Hakon"),
    TEXT("Mine.DeepHeading.Ore"),
    TEXT("House.Hall.Bones"),
    TEXT("House.Dining.Shade"),
    TEXT("House.Dining.Candlesticks"),
    TEXT("House.Kitchen.Bones"),
    TEXT("House.Kitchen.Tonic"),
    TEXT("House.Gallery.Shade"),
    TEXT("House.Gallery.Bones"),
    TEXT("House.Gallery.StudyDoor"),
    TEXT("House.Study.Orm"),
    TEXT("House.Study.Steward"),
    TEXT("House.Cellar.WestBones"),
    TEXT("House.Cellar.EastBones"),
    TEXT("House.Cellar.Sabre"),
    TEXT("House.Cellar.Draught"),
};

// The checkpoints of the normal world in the order they can be reached, one dungeon after another. The same
// rules apply.
const TArray<FName> ExpectedCheckpoints = {
    TEXT("Barrow.Cistern"),
    TEXT("Barrow.Belfry"),
    TEXT("Barrow.Belfry.WithLeads"),
    TEXT("Barrow.Keeper"),
    TEXT("Barrow.Belfry.Return"),
    TEXT("Barrow.Keeper.AfterRite"),
    TEXT("Mine.Drift"),
    TEXT("Mine.OxRoad"),
    TEXT("Mine.Fall"),
    TEXT("Mine.DeepHeading"),
    TEXT("Mine.Fall.WithSecond"),
    TEXT("Mine.Read"),
    TEXT("Mine.Burned"),
    TEXT("Mine.Fall.Home"),
    TEXT("Mine.OxRoad.Home"),
    TEXT("Mine.Drift.Home"),
    TEXT("House.Hall"),
    TEXT("House.Gallery"),
    TEXT("House.Study"),
    TEXT("House.Lit"),
    TEXT("House.Kept"),
};

// The places that save in Hollowmere. The same rules apply.
const TArray<FName> ExpectedVillage = {
    TEXT("Hollowmere.Arrival"), TEXT("Hollowmere.Well"),     TEXT("Hollowmere.Square"),
    TEXT("Hollowmere.SunArch"), TEXT("Hollowmere.WestGate"), TEXT("Hollowmere.WestRoad"),
};

// The adventures of the normal world in the order of the story. The same rules apply.
const TArray<FName> ExpectedAdventures = {TEXT("Namesake"), TEXT("WesternRoad"), TEXT("HauntedHouse")};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStableIdsTest, "HollowVault.StableIds",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FStableIdsTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	if (!TestNotNull(TEXT("Playable world"), World))
		return false;
	TMap<FName, FString> Owners = VaultStableIdCheck::Owners(*this, *World);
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
