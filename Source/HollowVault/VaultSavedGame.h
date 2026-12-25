#pragma once
#if WITH_DEV_AUTOMATION_TESTS
#include "VaultCharacter.h"
#include "VaultDeparture.h"
#include "VaultGameMode.h"
#include "VaultHUD.h"
#include "VaultInscription.h"
#include "VaultPuzzle.h"
#include "VaultSave.h"
#include "VaultSpeaker.h"
#include "VaultStableId.h"
#include "VaultTestInput.h"
#include "VaultVitality.h"
#include "VaultWalkSteps.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformFileManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Crc.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"

namespace VaultSaved
{
// Make the size and checksum true again after a change. Bytes 0 to 3 are the magic, 4 to 7 the version, 8
// to 11 the size and 12 to 15 the checksum.
inline void Reseal(TArray<uint8>& File)
{
	const uint32 Size = File.Num() - 16;
	FMemory::Memcpy(&File[8], &Size, 4);
	const uint32 Checksum = FCrc::MemCrc32(File.GetData() + 16, Size, FCrc::MemCrc32(File.GetData(), 12));
	FMemory::Memcpy(&File[12], &Checksum, 4);
}
inline TArray<uint8> WithVersion(TArray<uint8> File, uint32 Version)
{
	FMemory::Memcpy(&File[4], &Version, 4);
	Reseal(File);
	return File;
}
// Keep a file open, as another program might, so that the game cannot read it.
inline TUniquePtr<IFileHandle> Hold(const FString& Path)
{
	return TUniquePtr<IFileHandle>(FPlatformFileManager::Get().GetPlatformFile().OpenWrite(*Path, true));
}
// Loses power at the given step, halfway through a file if that step writes one.
class FInterruptedStore final : public FVaultSaveStore
{
public:
	explicit FInterruptedStore(int32 InStepsLeft, FString InDirectory = VaultSave::Directory())
	    : FVaultSaveStore(MoveTemp(InDirectory)), StepsLeft(InStepsLeft)
	{
	}

private:
	bool Put(const FString& Path, TConstArrayView<uint8> Bytes) override
	{
		if (StepsLeft-- > 0)
			return FVaultSaveStore::Put(Path, Bytes);
		FVaultSaveStore::Put(Path, Bytes.Left(Bytes.Num() / 2));
		return false;
	}
	bool Remove(const FString& Path) override
	{
		return StepsLeft-- > 0 && FVaultSaveStore::Remove(Path);
	}
	bool Rename(const FString& To, const FString& From) override
	{
		return StepsLeft-- > 0 && FVaultSaveStore::Rename(To, From);
	}
	int32 StepsLeft;
};
inline FString Place(const AActor& Actor)
{
	return Actor.GetActorLocation().ToCompactString() + Actor.GetActorRotation().ToCompactString();
}
// What a player could see or use, for everything that holds state. Living faces and the well's
// bucket always move, and enemies breathe, so leave out their poses.
inline TMap<FString, FString> Describe(UWorld& World)
{
	TMap<FString, FString> Looks;
	for (TActorIterator<AActor> Actor(&World); Actor; ++Actor)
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
			// Swinging parts come to rest a hair from upright, so round to what a player could see.
			Actor->ForEachComponent<UPrimitiveComponent>(false, [&Text](const UPrimitiveComponent* Part) {
				const FTransform Pose = Part->GetComponentTransform();
				Text += FString::Printf(TEXT("\n%s %s %s %s visible %d solid %d"),
				                        *Pose.GetLocation().GridSnap(.01).ToCompactString(),
				                        *Pose.GetUnitAxis(EAxis::X).GridSnap(.01).ToCompactString(),
				                        *Pose.GetUnitAxis(EAxis::Z).GridSnap(.01).ToCompactString(),
				                        *Pose.GetScale3D().ToCompactString(), Part->IsVisible(),
				                        static_cast<int32>(Part->GetCollisionEnabled()));
				if (const auto* Cloud = Cast<UInstancedStaticMeshComponent>(Part))
					Text += FString::Printf(TEXT(" count %d"), Cloud->GetInstanceCount());
			});
		Looks.Add(Id.IsNone() ? Actor->GetClass()->GetName() + Place(**Actor) : Id.ToString(), Text);
	}
	return Looks;
}

// Shared by the scenarios that check what a launch or a reload shows the player.
class FSavedGame : public IAutomationLatentCommand
{
public:
	explicit FSavedGame(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	bool Update() override
	{
		World = GEngine->GetCurrentPlayWorld();
		Player = World ? World->GetFirstPlayerController() : nullptr;
		Hero = Player ? Cast<AVaultCharacter>(Player->GetPawn()) : nullptr;
		if (!Hero || !World->HasBegunPlay() || World == Leaving)
		{
			if (FPlatformTime::Seconds() - LastReady < 120)
				return false;
			Test.AddError(TEXT("The world did not load"));
			return true;
		}
		LastReady = FPlatformTime::Seconds();
		if (World->GetTimeSeconds() < Next)
			return false;
		return Step() || VaultWalk::IsLost(Test);
	}

protected:
	virtual bool Step() = 0;

	void Wait(double Seconds)
	{
		Next = World->GetTimeSeconds() + Seconds;
	}
	void Tap(FKey Key) const
	{
		SendVaultKey(Player, Key, true);
		SendVaultKey(Player, Key, false);
	}
	void GoTo(const FVector& Place)
	{
		Hero->SetActorLocation(Place, false, nullptr, ETeleportType::TeleportPhysics);
		Wait(.1);
	}
	void LookAt(const FVector& Point) const
	{
		FVector Eye;
		FRotator Look;
		Player->GetPlayerViewPoint(Eye, Look);
		Player->SetControlRotation((Point - Eye).Rotation());
	}
	// Wait for the next world, because this one is about to close.
	void Leave()
	{
		Leaving = World;
		Next = 0;
	}
	void Reload()
	{
		Leave();
		UGameplayStatics::OpenLevel(World, FName(*World->GetOutermost()->GetName()));
	}
	template <typename T = AActor> T& Get(FName Id) const
	{
		for (TActorIterator<T> Actor(World); Actor; ++Actor)
			if (UVaultStableId::Of(**Actor) == Id)
				return **Actor;
		UE_LOG(LogTemp, Fatal, TEXT("Missing %s"), *Id.ToString());
		return **TActorIterator<T>(World);
	}
	// Which launch of the scenario this is, counting from 1.
	int32 ThisLaunch() const
	{
		int32 Number = 0;
		if (!FParse::Value(FCommandLine::Get(), TEXT("-Visit="), Number))
			Test.AddError(TEXT("Run this through Game.ps1, which sets -Visit="));
		return Number;
	}
	// The mural's stones from left to right.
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
	// Repeats its stage until every stone has turned.
	void SolveMural()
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
		Test.TestTrue(TEXT("Matching the stones solves the mural"),
		              Get<AVaultPuzzle>(TEXT("Barrow.Mural.Puzzle")).Solved());
	}
	// From the first row of an open sheet to this one, then yes to its question.
	static TArray<FKey> SpendKeys(int32 Row)
	{
		TArray<FKey> Keys;
		Keys.Init(EKeys::Down, Row);
		Keys.Append({EKeys::Enter, EKeys::Down, EKeys::Enter});
		return Keys;
	}
	// Spend a point on the character sheet as a player does. Repeats its stage until the sheet has closed.
	void Raise(EVaultAttribute Attribute)
	{
		TArray<FKey> Keys = {EKeys::C};
		Keys.Append(SpendKeys(static_cast<int32>(Attribute)));
		Keys.Add(EKeys::C);
		Wait(.05);
		if (Turns < Keys.Num())
		{
			Tap(Keys[Turns++]);
			--Stage;
			return;
		}
		Turns = 0;
		Test.TestFalse(TEXT("The sheet has closed"), Hero->HasMenu());
	}
	const AVaultHUD& HUD() const
	{
		return *CastChecked<AVaultHUD>(Player->GetHUD());
	}
	FString Body() const
	{
		return HUD().MenuPage().Body;
	}
	// The character whom the next launch would carry on with.
	FGuid LastId() const
	{
		return Store.ReadLatest().Id;
	}
	FName LastPlace() const
	{
		return Hero->LastSnapshot().ReturnPointId;
	}
	int32 Carried(FName Item) const
	{
		int32 Count = 0;
		for (const auto& Stack : Hero->CaptureRecord().Pack.Owned)
			if (Stack.Item == Item)
				Count += Stack.Quantity;
		return Count;
	}
	void StandsAt(const FVector& Place, float Yaw) const
	{
		Test.TestTrue(FString::Printf(TEXT("At stage %d the hero stands at the return point, not %s"), Stage,
		                              *Hero->GetActorLocation().ToCompactString()),
		              FVector::Dist2D(Hero->GetActorLocation(), Place) < 2 &&
		                  FMath::Abs(Hero->GetActorLocation().Z - Place.Z - 90) < 4);
		Test.TestTrue(TEXT("The hero faces a sensible way"),
		              FMath::Abs(FRotator::NormalizeAxis(Hero->GetControlRotation().Yaw - Yaw)) < .1);
	}
	// The memory, the disk and the expected place must agree.
	void SavedAt(const TCHAR* What, FName Place) const
	{
		Test.TestEqual(What, LastPlace(), Place);
		const auto File = Store.ReadLatest();
		Test.TestTrue(FString(What) + TEXT(", on disk"),
		              File.Status == EVaultSaveStatus::Loaded && File.Snapshot == Hero->LastSnapshot());
	}

	void Reach(FName Id)
	{
		for (const auto& Dungeon : World->GetAuthGameMode<AVaultGameMode>()->Dungeons)
			for (const auto& Landing : Dungeon.Checkpoints)
				if (Landing.Id == Id)
				{
					GoTo(Landing.Floor + FVector(0, 0, 90));
					return;
				}
		Test.AddError(TEXT("No checkpoint ") + Id.ToString());
	}
	TArray<FString> Files(const TCHAR* Kind) const
	{
		TArray<FString> Names;
		IFileManager::Get().FindFiles(Names, *(FPaths::GetPath(Store.CurrentPath({})) / Kind), true, false);
		return Names;
	}
	TArray<uint8> Bytes(const FString& Path) const
	{
		TArray<uint8> Contents;
		Test.TestTrue(*(TEXT("Read ") + Path), FFileHelper::LoadFileToArray(Contents, *Path));
		return Contents;
	}
	FVaultSnapshot Backup(const FGuid& Id) const
	{
		FVaultSnapshot Snapshot;
		Test.TestTrue(TEXT("The backup is good"),
		              VaultSave::Decode(Bytes(Store.BackupPath(Id)), Snapshot) == EVaultSaveStatus::Loaded);
		return Snapshot;
	}
	void Spoil(const FString& Path) const
	{
		auto Contents = Bytes(Path);
		Contents[Contents.Num() / 2] ^= 0xff;
		Test.TestTrue(TEXT("Damage a file"), FFileHelper::SaveArrayToFile(Contents, *Path));
	}
	// Turn a save into one that a later version of the game wrote.
	void MakeLater(const FString& Path) const
	{
		const auto Contents = WithVersion(Bytes(Path), VaultSave::Version + 1);
		Test.TestTrue(TEXT("Write a later save"), FFileHelper::SaveArrayToFile(Contents, *Path));
	}

	// A folder in the way of the file that a write starts with.
	FString Obstacle() const
	{
		return FPaths::ChangeExtension(Store.CurrentPath(LastId()), TEXT("new"));
	}
	void BlockSaves() const
	{
		Test.TestTrue(TEXT("Block the save"), IFileManager::Get().MakeDirectory(*Obstacle()));
	}
	void UnblockSaves() const
	{
		Test.TestTrue(TEXT("Unblock the save"), IFileManager::Get().DeleteDirectory(*Obstacle()));
	}

	// Far enough either side of the sun arch to save, and between the two lines.
	const FVector Square{-1600, 0, 400}, InArch{-1250, 0, 400}, BeyondArch{-1000, 0, 400};
	FAutomationTestBase& Test;
	UWorld* World = nullptr;
	APlayerController* Player = nullptr;
	AVaultCharacter* Hero = nullptr;
	FVaultSaveStore Store;
	int32 Stage = 0;

private:
	TWeakObjectPtr<UWorld> Leaving;
	double Next = 0, LastReady = FPlatformTime::Seconds();
	int32 Turns = 0;
};
} // namespace VaultSaved
#endif
