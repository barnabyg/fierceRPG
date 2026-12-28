#include "VaultSnapshot.h"
#include "VaultBelfry.h"
#include "VaultDeparture.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultFloodedLock.h"
#include "VaultHound.h"
#include "VaultHouseLamp.h"
#include "VaultNamesake.h"
#include "VaultPickup.h"
#include "VaultPuzzle.h"
#include "VaultRegistryLift.h"
#include "VaultMineThings.h"
#include "VaultStableId.h"
#include "VaultVitality.h"
#include "Engine/World.h"
#include "EngineUtils.h"

bool FVaultStockSnapshot::operator==(const FVaultStockSnapshot& Other) const
{
	return Quantities.OrderIndependentCompareEqual(Other.Quantities) && Purchased == Other.Purchased;
}
bool FVaultWorldState::operator==(const FVaultWorldState& Other) const
{
	return Taken.Num() == Other.Taken.Num() && Taken.Includes(Other.Taken) &&
	       Doors.OrderIndependentCompareEqual(Other.Doors) &&
	       EnemyHealth.OrderIndependentCompareEqual(Other.EnemyHealth) &&
	       Bodies.OrderIndependentCompareEqual(Other.Bodies) &&
	       Counters.OrderIndependentCompareEqual(Other.Counters) &&
	       FloodLevels.OrderIndependentCompareEqual(Other.FloodLevels) &&
	       Lifts.OrderIndependentCompareEqual(Other.Lifts) &&
	       Murals.OrderIndependentCompareEqual(Other.Murals);
}
bool FVaultSnapshot::operator==(const FVaultSnapshot& Other) const
{
	return ReturnPointId == Other.ReturnPointId && ReturnPointName.Equals(Other.ReturnPointName) &&
	       ReturnPoint == Other.ReturnPoint && ReturnYaw == Other.ReturnYaw && Character == Other.Character &&
	       World == Other.World;
}

// CaptureWorld and RestoreWorld each list every kind of actor with saved state. Add a new kind to both.
FVaultWorldState VaultSnapshot::CaptureWorld(UWorld& World)
{
	FVaultWorldState State;
	for (TActorIterator<AActor> Actor(&World); Actor; ++Actor)
	{
		const FName Id = UVaultStableId::Of(**Actor);
		if (Id.IsNone())
			continue;
		if (const auto* Pickup = Cast<AVaultPickup>(*Actor); Pickup && Pickup->IsHidden())
			State.Taken.Add(Id);
		if (const auto* Door = Cast<AVaultDoor>(*Actor))
			State.Doors.Add(Id, Door->Snapshot());
		if (const auto* Counter = Cast<AVaultFareCounter>(*Actor))
			State.Counters.Add(Id, Counter->Snapshot());
		if (const auto* Lock = Cast<AVaultFloodedLock>(*Actor))
			State.FloodLevels.Add(Id, Lock->Level());
		if (const auto* Lift = Cast<AVaultRegistryLift>(*Actor))
			State.Lifts.Add(Id, Lift->Snapshot());
		if (const auto* Cage = Cast<AVaultMineCage>(*Actor))
			State.Lifts.Add(Id, Cage->Snapshot());
		if (const auto* Mural = Cast<AVaultPuzzle>(*Actor))
			State.Murals.Add(Id, Mural->Snapshot());
		if (const auto* Life = Actor->FindComponentByClass<UVaultVitality>())
		{
			State.EnemyHealth.Add(Id, Life->Health);
			if (Life->Health <= 0 && Actor->IsA<AVaultHound>())
				State.Bodies.Add(
				    Id, {Actor->GetActorLocation(), static_cast<float>(Actor->GetActorRotation().Yaw)});
		}
	}
	return State;
}

void VaultSnapshot::RestoreWorld(UWorld& World, const FVaultSnapshot& Saved)
{
	// Enemies record their posts and listen for a restore when play begins.
	ensure(World.HasBegunPlay());
	const FVaultWorldState& State = Saved.World;
	for (TActorIterator<AActor> Actor(&World); Actor; ++Actor)
	{
		const FName Id = UVaultStableId::Of(**Actor);
		if (Id.IsNone())
			continue;
		if (auto* Pickup = Cast<AVaultPickup>(*Actor))
			Pickup->SetTaken(State.Taken.Contains(Id));
		if (auto* Door = Cast<AVaultDoor>(*Actor))
			if (const auto* Was = State.Doors.Find(Id))
				Door->Restore(*Was);
		if (auto* Counter = Cast<AVaultFareCounter>(*Actor))
			if (const auto* Was = State.Counters.Find(Id))
				Counter->Restore(*Was);
		if (auto* Lock = Cast<AVaultFloodedLock>(*Actor))
			if (const auto* Was = State.FloodLevels.Find(Id))
				Lock->Restore(*Was);
		if (auto* Lift = Cast<AVaultRegistryLift>(*Actor))
			if (const auto* Was = State.Lifts.Find(Id))
				Lift->Restore(*Was);
		if (auto* Cage = Cast<AVaultMineCage>(*Actor))
			if (const auto* Was = State.Lifts.Find(Id))
				Cage->Restore(*Was);
		if (auto* Mural = Cast<AVaultPuzzle>(*Actor))
			if (const auto* Was = State.Murals.Find(Id))
				Mural->Restore(*Was);
		if (auto* Life = Actor->FindComponentByClass<UVaultVitality>())
			if (const auto* Was = State.EnemyHealth.Find(Id))
			{
				Life->Health = *Was;
				Life->OnRestore.Broadcast(*Was);
				if (const auto* Body = State.Bodies.Find(Id))
					Actor->SetActorLocationAndRotation(Body->Location, FRotator(0, Body->Yaw, 0));
			}
	}
	// These follow from what is already restored, so they have no state of their own.
	for (TActorIterator<AVaultSwitch> Switch(&World); Switch; ++Switch)
		Switch->Restore();
	for (TActorIterator<AVaultHouseLamp> Lamp(&World); Lamp; ++Lamp)
		Lamp->Restore();
	for (TActorIterator<AVaultMourningBell> Bell(&World); Bell; ++Bell)
		Bell->Restore(Saved.Character.Discoveries.Contains(VaultBelfry::Rite));
	for (TActorIterator<AVaultWell> Well(&World); Well; ++Well)
		Well->Restore(Saved.Character.Adventures.FindRef(VaultNamesake::Id) ==
		              EVaultAdventureStatus::Complete);
}
