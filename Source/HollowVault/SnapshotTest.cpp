#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultDeparture.h"
#include "VaultDoor.h"
#include "VaultFareCounter.h"
#include "VaultFloodedLock.h"
#include "VaultInscription.h"
#include "VaultPickup.h"
#include "VaultPuzzle.h"
#include "VaultRegistryLift.h"
#include "VaultSave.h"
#include "VaultSmithy.h"
#include "VaultSnapshot.h"
#include "VaultSpeaker.h"
#include "VaultStableId.h"
#include "VaultTestInput.h"
#include "VaultVitality.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"

// Named, because its short names would clash with other files in a unity build.
namespace SnapshotWalk
{
const FName Mural(TEXT("Barrow.Mural.Puzzle"));
const FName Seal(TEXT("Barrow.Mural.Seal"));
const FName CampDoor(TEXT("Barrow.Camp.Door"));
const FName ShopDoor(TEXT("Hollowmere.Shop.Door"));
const FName Halvar(TEXT("Hollowmere.Shop.Counter"));
const FName Bryn(TEXT("Hollowmere.Smithy.Counter"));
const FName Works(TEXT("Barrow.FloodedLock.Works"));
const FName Lift(TEXT("Barrow.Registry.Lift"));
const FName Hound(TEXT("Barrow.Cistern.Hound"));
const FName Keeper(TEXT("Barrow.Burial.Keeper"));
const FName Crab(TEXT("Barrow.FloodedLock.Crab"));
const FName Flask(TEXT("Barrow.Camp.Flask"));
const FName Dagger(TEXT("Barrow.Cistern.Dagger"));

// Plays into the middle of the adventure, then restores that moment into the running world and into two
// newly built ones.
class FSnapshotWalk final : public IAutomationLatentCommand
{
public:
	explicit FSnapshotWalk(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		World = GEngine->GetCurrentPlayWorld();
		auto* Player = World ? World->GetFirstPlayerController() : nullptr;
		Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
		if (!Hero || !World->HasBegunPlay() || World == Leaving)
		{
			if (FPlatformTime::Seconds() - LastReady < 120)
				return false;
			Test.AddError(TEXT("No playable world"));
			return true;
		}
		LastReady = FPlatformTime::Seconds();
		if (World->GetTimeSeconds() < Next)
			return false;
		const bool bDone = Step(*Player);
		return bDone || Test.HasAnyErrors();
	}

private:
	bool Step(APlayerController& Player)
	{
		switch (Stage++)
		{
		case 0:
			Untouched = Capture();
			Untouched.ReturnPoint = Hero->GetActorLocation();
			Pillar(0).Use(*Hero);
			Wait(.2);
			break;
		case 1:
			// A stone caught turning settles on the mark it was leaving, ready to turn again.
			Untouched.World.Murals = Capture().World.Murals;
			Hero->RestoreSnapshot(Untouched);
			Test.TestEqual(TEXT("Turning stone settles"), Pillar(0).Offer().Label,
			               FString(TEXT("Turn stone - Peak")));
			Test.TestTrue(TEXT("Settled stone can turn"), Pillar(0).Offer().bAvailable);
			break;
		case 2:
			Solve();
			break;
		case 3:
			// A retry from before the mural was solved leaves it ready to solve again.
			Test.TestTrue(TEXT("The seal opens"), !Get<AVaultDoor>(Seal).IsLocked());
			Hero->RestoreSnapshot(Untouched);
			Test.TestTrue(TEXT("The world returns to its opening state"), Capture().World == Untouched.World);
			Test.TestTrue(TEXT("The seal locks again"), Get<AVaultDoor>(Seal).IsLocked());
			Test.TestEqual(TEXT("No falling dust is left over"), DustCount(), 0);
			break;
		case 4:
			Solve();
			break;
		case 5:
			Wait(.5);
			break;
		case 6:
			Test.TestTrue(TEXT("Dust falls the second time too"), DustCount() > 0);
			Explore();
			Wait(5);
			break;
		case 7:
			// Leave a door, a lift, the sluice and the bell in motion as the hero reaches the checkpoint.
			Get<AVaultDoor>(ShopDoor).Use(*Hero);
			Get<AVaultFloodedLock>(Works).Work(true);
			Get<AVaultRegistryLift>(Lift).Restore({200, true, true});
			TActorIterator<AVaultMourningBell>(World)->Use(*Hero);
			Wait(.3);
			break;
		case 8:
			Hero->SetActorLocation({3100, 0, 90}, false, nullptr, ETeleportType::TeleportPhysics);
			Wait(.05);
			break;
		case 9:
			Saved = Hero->LastSnapshot();
			CheckRichness();
			// Change what the checkpoint holds, then fall.
			Get<AVaultPickup>(Flask).Use(*Hero);
			Get<AVaultDoor>(CampDoor).Use(*Hero);
			Wound(Crab, 1000);
			BuyLeather();
			Test.TestFalse(TEXT("The world has moved on"), Capture().World == Saved.World);
			Hero->Hurt(1000);
			SendVaultKey(&Player, EKeys::Enter, true);
			SendVaultKey(&Player, EKeys::Enter, false);
			Wait(.05);
			break;
		case 10:
			Test.TestTrue(TEXT("Enter retries"), !Hero->IsDefeated());
			Test.TestTrue(TEXT("Retry keeps the checkpoint"), Hero->LastSnapshot() == Saved);
			Wait(5);
			break;
		case 11:
			CheckSettled();
			Settled = Capture().World;
			Scene = Describe();
			CheckRestored();
			// The reloaded world gets the snapshot back from disk.
			Test.TestTrue(TEXT("Save the snapshot"), FVaultSaveStore().Write(SaveId, Saved));
			Reload();
			break;
		case 12:
			Test.TestTrue(TEXT("The save holds the same snapshot"),
			              FVaultSaveStore().Read(SaveId).Snapshot == Saved);
			Saved = FVaultSaveStore().Read(SaveId).Snapshot;
			Authored = Capture().World;
			Test.TestTrue(TEXT("The new world starts afresh"), Authored == Untouched.World);
			CheckRestored();
			Wait(5);
			break;
		case 13: {
			CheckSettled();
			Test.TestTrue(TEXT("Both worlds settle to the same state"), Capture().World == Settled);
			const auto Rebuilt = Describe();
			Test.TestEqual(TEXT("Both worlds hold the same objects"), Rebuilt.Num(), Scene.Num());
			for (const auto& [Name, Looks] : Scene)
				Test.TestEqual(*Name, Rebuilt.FindRef(Name), Looks);
			// The next purchase needs a name the pack does not already hold.
			BuyLeather();
			Test.TestEqual(TEXT("Trade continues after a reload"),
			               Hero->FindComponentByClass<UVaultInventory>()->MaterialCount(TEXT("Leather")), 2);
			Reload();
			break;
		}
		case 14:
			CheckOtherVersion();
			Wait(.05);
			break;
		default:
			// The hero stands in the cistern, which is a checkpoint that this version does have.
			Test.TestEqual(TEXT("The next checkpoint takes over from a retired one"),
			               Hero->LastSnapshot().CheckpointId, FName(TEXT("Barrow.Cistern")));
			return true;
		}
		return false;
	}
	void Wait(double Seconds)
	{
		Next = World->GetTimeSeconds() + Seconds;
	}
	void Reload()
	{
		Leaving = World;
		Next = 0;
		UGameplayStatics::OpenLevel(World, FName(*World->GetOutermost()->GetName()));
	}
	FVaultSnapshot Capture() const
	{
		FVaultSnapshot Now = Hero->LastSnapshot();
		Now.Character = Hero->CaptureRecord();
		Now.World = VaultSnapshot::CaptureWorld(*World);
		return Now;
	}
	template <typename T = AActor> T& Get(FName Id) const
	{
		for (TActorIterator<T> Actor(World); Actor; ++Actor)
			if (UVaultStableId::Of(**Actor) == Id)
				return **Actor;
		UE_LOG(LogTemp, Fatal, TEXT("Missing %s"), *Id.ToString());
		return **TActorIterator<T>(World);
	}
	// From left to right.
	AVaultPillar& Pillar(int32 Index) const
	{
		TArray<AVaultPillar*> Stones;
		for (TActorIterator<AVaultPillar> Stone(World); Stone; ++Stone)
			Stones.Add(*Stone);
		Stones.Sort([](const AVaultPillar& Left, const AVaultPillar& Right) {
			return Left.GetActorLocation().Y < Right.GetActorLocation().Y;
		});
		return *Stones[Index];
	}
	int32 DustCount() const
	{
		return Get(Mural).FindComponentByClass<UInstancedStaticMeshComponent>()->GetInstanceCount();
	}
	// Repeats its stage until every stone has turned.
	void Solve()
	{
		static const int32 Order[] = {0, 1, 1, 1, 2};
		if (Turns < UE_ARRAY_COUNT(Order))
		{
			Pillar(Order[Turns++]).Use(*Hero);
			Wait(.5);
			--Stage;
			return;
		}
		Turns = 0;
		Test.TestTrue(TEXT("Matching the stones solves the mural"), Get<AVaultPuzzle>(Mural).Solved());
	}
	void Wound(FName Id, int32 Damage) const
	{
		Get(Id).FindComponentByClass<UVaultVitality>()->Hit(Damage, 1, *Hero);
	}
	void BuyLeather() const
	{
		auto& Counter = Get<AVaultFareCounter>(Bryn);
		Counter.Use(*Hero);
		Counter.Select(1);
		Counter.Confirm();
		Counter.Cancel();
	}
	void Explore() const
	{
		for (const FName Learned : {VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete,
		                            VaultBelfry::Lesson, VaultBelfry::Tally})
			Hero->Discover(Learned);
		Get<AVaultPickup>(Dagger).Use(*Hero);
		auto& Shop = Get<AVaultFareCounter>(Halvar);
		Shop.Use(*Hero);
		Shop.Select(1);
		Shop.Confirm();
		Shop.Confirm();
		Shop.Cancel();
		Shop.Cancel();
		BuyLeather();
		Get<AVaultPickup>(TEXT("Barrow.FerryGrave.Roll")).Use(*Hero);
		Hero->FindComponentByClass<UVaultInventory>()->Collect(
		    {VaultSmithy::FirstSword, TEXT("IronSword"), 1});
		Get<AVaultDoor>(TEXT("Hollowmere.Square.SunArch")).Use(*Hero);
		Get<AVaultDoor>(CampDoor).Use(*Hero);
		Get<AVaultFloodedLock>(Works).Work(false);
		Get(Hound).SetActorLocationAndRotation(FVector(3900, 60, 43), FRotator(0, 37, 0));
		for (const FName Fallen :
		     {Hound, FName(TEXT("Barrow.Armoury.Sentinel")), FName(TEXT("Barrow.Chapel.Wisp")),
		      FName(TEXT("Barrow.Belfry.Warden")), FName(TEXT("Barrow.Registry.InkMoth"))})
			Wound(Fallen, 1000);
		Wound(Keeper, 10);
	}
	void CheckRichness() const
	{
		const auto& State = Saved.World;
		Test.TestTrue(TEXT("The cistern checkpoint is saved"),
		              Saved.CheckpointId == TEXT("Barrow.Cistern") && Saved.ReturnYaw == 0 &&
		                  Saved.CheckpointName == TEXT("Bell Cistern") &&
		                  Saved.ReturnPoint.Equals({3100, 0, 90}, 1));
		Test.TestTrue(TEXT("Only the collected items are taken"),
		              State.Taken.Num() == 2 && State.Taken.Contains(Dagger));
		Test.TestTrue(TEXT("The shop door is moving"),
		              State.Doors[ShopDoor].Motion == EVaultDoorMotion::Opening &&
		                  State.Doors[ShopDoor].Progress > 0 && State.Doors[ShopDoor].Progress < 1);
		Test.TestTrue(TEXT("The lift is moving"),
		              State.Lifts[Lift].Height > 8 && State.Lifts[Lift].Height < 200);
		Test.TestTrue(TEXT("The sluice is recorded at its new level"),
		              State.FloodLevels[Works] == EFloodLevel::Low);
		Test.TestTrue(TEXT("The mural is solved"),
		              State.Murals[Mural] == FVaultMuralState{true, {EMark::Pine, EMark::Sun, EMark::Waves}});
		Test.TestTrue(TEXT("The hound rests where it fell"),
		              State.Bodies.Num() == 1 && State.EnemyHealth[Hound] == 0 &&
		                  State.Bodies[Hound].Location.Equals({3900, 60, 43}, 1) &&
		                  FMath::IsNearlyEqual(State.Bodies[Hound].Yaw, 37.f, .1f));
		Test.TestEqual(TEXT("The keeper is wounded"), State.EnemyHealth[Keeper], 80);
		Test.TestEqual(TEXT("Halvar bought the dagger"), State.Counters[Halvar].Quantities[TEXT("Dagger")],
		               2);
		Test.TestEqual(TEXT("Bryn made one sale"), State.Counters[Bryn].Purchased, 1);
		Test.TestTrue(TEXT("The rite is known"), Saved.Character.Discoveries.Contains(VaultBelfry::Rite));
	}
	void CheckRestored() const
	{
		Hero->RestoreSnapshot(Saved);
		Test.TestTrue(TEXT("The world matches the snapshot"), Capture().World == Saved.World);
		Test.TestTrue(TEXT("The whole snapshot matches"), Capture() == Saved);
		Test.TestTrue(TEXT("The hero stands at the return point"),
		              Hero->GetActorLocation().Equals(Saved.ReturnPoint, 1));
	}
	void CheckSettled() const
	{
		auto Label = [](const IVaultInteraction& Object) { return Object.Offer().Label; };
		Test.TestEqual(TEXT("The shop door finishes opening"), Label(Get<AVaultDoor>(ShopDoor)),
		               FString(TEXT("Close door")));
		Test.TestEqual(TEXT("The lift comes to rest"), Label(Get<AVaultRegistryLift>(Lift)),
		               FString(TEXT("Board the lift to work the brake")));
		Test.TestFalse(TEXT("The grille stays open"),
		               Get<AVaultDoor>(TEXT("Barrow.Armoury.Grille")).IsLocked());
		Test.TestFalse(TEXT("The dagger is gone"), Get<AVaultPickup>(Dagger).Offer().bAvailable);
		Test.TestTrue(TEXT("The flask is still there"), Get<AVaultPickup>(Flask).Offer().bAvailable);
		Test.TestEqual(TEXT("The rope is taut"), Label(**TActorIterator<AVaultTollRope>(World)),
		               FString(TEXT("Sound the restored bell rope")));
		Test.TestFalse(TEXT("The stones stay fixed"), Pillar(0).Offer().bAvailable);
	}
	// What a player could see or use, for everything that holds state. Living faces and the well's
	// bucket always move, and enemies breathe, so leave out their poses.
	TMap<FString, FString> Describe() const
	{
		TMap<FString, FString> Looks;
		for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
		{
			const FName Id = UVaultStableId::Of(**Actor);
			const auto* Usable = Cast<IVaultInteraction>(*Actor);
			if ((Id.IsNone() && !Usable) || Actor->IsA<AVaultSpeaker>() || Actor->IsA<AVaultWell>())
				continue;
			FString Text =
			    FString::Printf(TEXT("%s hidden %d solid %d ticking %d"), *Place(**Actor), Actor->IsHidden(),
			                    Actor->GetActorEnableCollision(), Actor->IsActorTickEnabled());
			if (Usable)
				Text += FString::Printf(TEXT(" '%s' %d"), *Usable->Offer().Label, Usable->Offer().bAvailable);
			if (const auto* Words = Cast<AVaultInscription>(*Actor))
				Text += Words->Page().Body;
			if (!Actor->FindComponentByClass<UVaultVitality>())
				Actor->ForEachComponent<UPrimitiveComponent>(false, [&Text](const UPrimitiveComponent* Part) {
					const FTransform Pose = Part->GetComponentTransform();
					Text += FString::Printf(
					    TEXT("\n%s %s %s %s visible %d solid %d"), *Pose.GetLocation().ToCompactString(),
					    *Pose.GetUnitAxis(EAxis::X).ToCompactString(),
					    *Pose.GetUnitAxis(EAxis::Z).ToCompactString(), *Pose.GetScale3D().ToCompactString(),
					    Part->IsVisible(), static_cast<int32>(Part->GetCollisionEnabled()));
					if (const auto* Cloud = Cast<UInstancedStaticMeshComponent>(Part))
						Text += FString::Printf(TEXT(" count %d"), Cloud->GetInstanceCount());
				});
			Looks.Add(Id.IsNone() ? Actor->GetClass()->GetName() + Place(**Actor) : Id.ToString(), Text);
		}
		return Looks;
	}
	static FString Place(const AActor& Actor)
	{
		return Actor.GetActorLocation().ToCompactString() + Actor.GetActorRotation().ToCompactString();
	}
	// A save from another version has objects that are gone and lacks objects that are new.
	void CheckOtherVersion() const
	{
		FVaultSnapshot Old = Saved;
		const FName Retired(TEXT("Barrow.Retired.Object"));
		auto& State = Old.World;
		State.Taken.Add(Retired);
		State.Doors.Add(Retired, {});
		State.EnemyHealth.Add(Retired, 5);
		State.Bodies.Add(Retired, {});
		State.Counters.Add(Retired, {});
		State.FloodLevels.Add(Retired, EFloodLevel::Low);
		State.Lifts.Add(Retired, {});
		State.Murals.Add(Retired, {true, {}});
		State.Taken.Remove(Dagger);
		State.Doors.Remove(ShopDoor);
		State.EnemyHealth.Remove(Keeper);
		State.FloodLevels.Remove(Works);
		State.Lifts.Remove(Lift);
		State.Murals.Remove(Mural);
		State.Counters[Halvar].Quantities.Remove(TEXT("Potion"));
		State.Doors[CampDoor].bLocked = true;
		Old.CheckpointId = Retired;
		Old.ReturnYaw = 90;
		const FVaultStack Kept{TEXT("Test.Kept"), TEXT("Dagger")};
		Old.Character.Pack.Owned = {{TEXT("Test.Retired"), TEXT("RetiredItem")}, Kept};
		Hero->RestoreSnapshot(Old);
		Test.TestTrue(TEXT("A retired checkpoint keeps its return point"),
		              Hero->GetActorLocation().Equals(Old.ReturnPoint, 1));
		Test.TestTrue(TEXT("The hero faces the saved way"),
		              FMath::IsNearlyEqual(Hero->GetActorRotation().Yaw, 90, .1) &&
		                  FMath::IsNearlyEqual(Hero->GetControlRotation().Yaw, 90, .1));
		Test.TestTrue(TEXT("A retired item leaves the pack"),
		              Hero->CaptureRecord().Pack.Owned == TArray<FVaultStack>{Kept});

		FVaultWorldState Expected = Saved.World;
		Expected.Taken.Remove(Dagger);
		Expected.Doors[ShopDoor] = Authored.Doors[ShopDoor];
		Expected.EnemyHealth[Keeper] = Authored.EnemyHealth[Keeper];
		Expected.FloodLevels[Works] = Authored.FloodLevels[Works];
		Expected.Lifts[Lift] = Authored.Lifts[Lift];
		Expected.Murals[Mural] = Authored.Murals[Mural];
		Expected.Counters[Halvar].Quantities[TEXT("Potion")] = 1;
		Test.TestTrue(TEXT("New objects keep their opening state and retired ones are ignored"),
		              Capture().World == Expected);
		Test.TestFalse(TEXT("A door without a lock cannot be locked by a save"),
		               Get<AVaultDoor>(CampDoor).IsLocked());
	}

	FAutomationTestBase& Test;
	int32 Stage = 0, Turns = 0;
	double Next = 0, LastReady = FPlatformTime::Seconds();
	UWorld* World = nullptr;
	AVaultCharacter* Hero = nullptr;
	TWeakObjectPtr<UWorld> Leaving;
	const FGuid SaveId = FGuid::NewGuid();
	FVaultSnapshot Untouched, Saved;
	FVaultWorldState Settled, Authored;
	TMap<FString, FString> Scene;
};
} // namespace SnapshotWalk

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSnapshotTest, "HollowVault.Snapshot",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSnapshotTest::RunTest(const FString&)
{
	const FName Id(TEXT("Test.Object"));
	FVaultSnapshot Plain;
	Plain.CheckpointId = Id;
	Plain.World.Taken = {Id, TEXT("Test.Other")};
	Plain.World.Doors.Add(Id);
	Plain.World.EnemyHealth.Add(Id, 20);
	Plain.World.Bodies.Add(Id);
	Plain.World.Counters.Add(Id, {{{TEXT("Potion"), 1}, {TEXT("Dagger"), 2}}, 3});
	Plain.World.FloodLevels.Add(Id, EFloodLevel::Middle);
	Plain.World.Lifts.Add(Id);
	Plain.World.Murals.Add(Id, {false, {EMark::Sun}});
	const FVaultSnapshot Copy = Plain;
	TestTrue(TEXT("A copy matches"), Copy == Plain);
	auto Differs = [&](const TCHAR* What, TFunctionRef<void(FVaultSnapshot&)> Change) {
		FVaultSnapshot Changed = Plain;
		Change(Changed);
		TestTrue(What, Changed != Plain && Copy == Plain);
	};
	using FShot = FVaultSnapshot;
	Differs(TEXT("Checkpoint"), [](FShot& It) { It.CheckpointId = TEXT("Test.Other"); });
	Differs(TEXT("Checkpoint name"), [](FShot& It) { It.CheckpointName = TEXT("Belfry"); });
	Differs(TEXT("Return point"), [](FShot& It) { It.ReturnPoint.X = 1; });
	Differs(TEXT("Return facing"), [](FShot& It) { It.ReturnYaw = 1; });
	Differs(TEXT("Character"), [](FShot& It) { It.Character.Health = 1; });
	Differs(TEXT("Taken"), [=](FShot& It) { It.World.Taken.Remove(Id); });
	Differs(TEXT("Lock"), [=](FShot& It) { It.World.Doors[Id].bLocked = true; });
	Differs(TEXT("Door motion"), [=](FShot& It) { It.World.Doors[Id].Motion = EVaultDoorMotion::Opening; });
	Differs(TEXT("Door swing"), [=](FShot& It) { It.World.Doors[Id].Swing = -1; });
	Differs(TEXT("Enemy health"), [=](FShot& It) { It.World.EnemyHealth[Id] = 0; });
	Differs(TEXT("Body"), [=](FShot& It) { It.World.Bodies[Id].Yaw = 1; });
	Differs(TEXT("Stock"), [=](FShot& It) { It.World.Counters[Id].Quantities[TEXT("Potion")] = 0; });
	Differs(TEXT("Purchases"), [=](FShot& It) { It.World.Counters[Id].Purchased = 4; });
	Differs(TEXT("Water level"), [=](FShot& It) { It.World.FloodLevels[Id] = EFloodLevel::Low; });
	Differs(TEXT("Lift"), [=](FShot& It) { It.World.Lifts[Id].Height = 8; });
	Differs(TEXT("Mural"), [=](FShot& It) { It.World.Murals[Id].bSolved = true; });
	Differs(TEXT("Stones"), [=](FShot& It) { It.World.Murals[Id].Marks[0] = EMark::Pine; });

	ADD_LATENT_AUTOMATION_COMMAND(SnapshotWalk::FSnapshotWalk(*this));
	return true;
}
#endif
