#if WITH_DEV_AUTOMATION_TESTS
#include "VaultBelfry.h"
#include "VaultCharacter.h"
#include "VaultDeparture.h"
#include "VaultGameMode.h"
#include "VaultHUD.h"
#include "VaultPickup.h"
#include "VaultSave.h"
#include "VaultStableId.h"
#include "VaultTestInput.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "HAL/FileManager.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Crc.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"

namespace
{
using EStatus = EVaultSaveStatus;
const FName AutosaveFlask(TEXT("Barrow.Camp.Flask"));
const FName AutosaveJournal(TEXT("Barrow.Camp.Journal"));
const FName AutosaveRelic(TEXT("Barrow.Treasury.Namesake"));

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
		return Step() || Test.HasAnyErrors();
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
	void Reload()
	{
		Leaving = World;
		Next = 0;
		UGameplayStatics::OpenLevel(World, FName(*World->GetOutermost()->GetName()));
	}
	template <typename T> T& Get(FName Id) const
	{
		for (TActorIterator<T> Actor(World); Actor; ++Actor)
			if (UVaultStableId::Of(**Actor) == Id)
				return **Actor;
		UE_LOG(LogTemp, Fatal, TEXT("Missing %s"), *Id.ToString());
		return **TActorIterator<T>(World);
	}
	const AVaultHUD& HUD() const
	{
		return *CastChecked<AVaultHUD>(Player->GetHUD());
	}
	FString Body() const
	{
		return HUD().MenuPage().Body;
	}
	FName LastPlace() const
	{
		return Hero->LastSnapshot().CheckpointId;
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
		const auto File = Store.Read(Store.Latest());
		Test.TestTrue(FString(What) + TEXT(", on disk"),
		              File.Status == EStatus::Loaded && File.Snapshot == Hero->LastSnapshot());
	}

	FAutomationTestBase& Test;
	UWorld* World = nullptr;
	APlayerController* Player = nullptr;
	AVaultCharacter* Hero = nullptr;
	FVaultSaveStore Store;
	int32 Stage = 0;

private:
	TWeakObjectPtr<UWorld> Leaving;
	double Next = 0, LastReady = FPlatformTime::Seconds();
};

class FAutosaveWalk final : public FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		switch (Stage++)
		{
		case 0:
			Test.TestEqual(TEXT("A new character saves at once"), Files(TEXT("*.save")).Num(), 1);
			SavedAt(TEXT("New character"), TEXT("Hollowmere.Arrival"));
			First = Store.Latest();
			StandsAt({-4000, 0, 300}, 0);
			Test.TestFalse(TEXT("A new character sees the hints"), HUD().MenuPage().Exploration.IsEmpty());
			Tap(EKeys::Escape);
			break;
		case 1:
			Tap(EKeys::Q);
			break;
		case 2:
			Test.TestTrue(TEXT("The quit prompt says when and where the game last saved"),
			              Body().Contains(TEXT("last saved less than a minute ago")) &&
			                  Body().Contains(TEXT("the edge of Hollowmere")));
			Test.TestFalse(TEXT("The quit prompt no longer warns of lost progress"),
			               Body().Contains(TEXT("lost")));
			Tap(EKeys::Escape);
			break;
		case 3:
			Tap(EKeys::Escape);
			break;
		case 4:
			GoTo(InArch);
			break;
		case 5:
			Test.TestEqual(TEXT("Standing in the arch does not save"), LastPlace(),
			               FName(TEXT("Hollowmere.Arrival")));
			GoTo(BeyondArch);
			break;
		case 6:
			SavedAt(TEXT("Leaving Hollowmere"), TEXT("Hollowmere.SunArch"));
			Before = Bytes(Store.CurrentPath(First));
			break;
		case 7:
			// Step back and forth across the sill.
			GoTo(Loiter % 2 ? BeyondArch : InArch);
			if (++Loiter < 8)
				--Stage;
			break;
		case 8:
			Test.TestTrue(TEXT("Loitering at the arch does not save again"),
			              Bytes(Store.CurrentPath(First)) == Before);
			Get<AVaultPickup>(AutosaveFlask).Use(*Hero);
			Hero->AwardExperience(TEXT("Test.Award"), 60);
			break;
		case 9:
			// Come and go. Every return saves, and nothing multiplies.
			GoTo(Crossing % 2 ? BeyondArch : Square);
			if (++Crossing < 7)
				--Stage;
			break;
		case 10:
			SavedAt(TEXT("Entering Hollowmere"), TEXT("Hollowmere.Square"));
			CheckGoods();
			Hero->Discover(TEXT("Test.Unsaved"));
			Hero->Hurt(1000);
			Wait(.1);
			break;
		case 11:
			Test.TestEqual(TEXT("Defeat offers the village save"), HUD().InteractionPrompt(),
			               FString(TEXT("[Enter] Retry from the Hollowmere square")));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 12:
			StandsAt({-1570, 0, 300}, 180);
			SavedAt(TEXT("Retry in Hollowmere"), TEXT("Hollowmere.Square"));
			Test.TestFalse(TEXT("Retry forgets what came after the save"),
			               Hero->HasDiscovered(TEXT("Test.Unsaved")));
			CheckGoods();
			Hero->AwardExperience(TEXT("Test.Award"), 60);
			Test.TestEqual(TEXT("An award is given once"), Hero->Experience().XP, 60);
			GoTo(BeyondArch);
			break;
		case 13:
			Reach(TEXT("Barrow.Cistern"));
			break;
		case 14:
			SavedAt(TEXT("First checkpoint"), TEXT("Barrow.Cistern"));
			GoTo(Square);
			break;
		case 15:
			SavedAt(TEXT("Home from the dungeon"), TEXT("Hollowmere.Square"));
			Reach(TEXT("Barrow.Cistern"));
			break;
		case 16:
			SavedAt(TEXT("The checkpoint counts again after the village"), TEXT("Barrow.Cistern"));
			Hero->Hurt(1000);
			Wait(.1);
			break;
		case 17:
			Test.TestEqual(TEXT("Defeat offers the checkpoint again"), HUD().InteractionPrompt(),
			               FString(TEXT("[Enter] Retry from Bell Cistern")));
			Tap(EKeys::Enter);
			Wait(.1);
			break;
		case 18:
			if (Visit == 0)
				StandsAt({3100, 0, 0}, 0);
			Follow();
			break;
		case 19:
			// The relic home, with the last ferry unfinished.
			Get<AVaultPickup>(AutosaveRelic).Use(*Hero);
			GoTo({10030, 0, 100});
			break;
		case 20:
			SavedAt(TEXT("Home through the double gate"), TEXT("Hollowmere.Square"));
			StandsAt({-1570, 0, 300}, 180);
			Well().Use(*Hero);
			Test.TestEqual(TEXT("The well's question does not save"), LastPlace(),
			               FName(TEXT("Hollowmere.Square")));
			Well().Select(1);
			Well().Confirm();
			SavedAt(TEXT("The ending"), TEXT("Hollowmere.Well"));
			Test.TestEqual(TEXT("The ending shows"), HUD().MenuPage().Title,
			               FString(TEXT("Adventure complete")));
			Saved = Hero->LastSnapshot();
			Reload();
			break;
		case 21:
			Test.TestTrue(TEXT("The last character carries on"), Hero->LastSnapshot() == Saved);
			StandsAt({-2650, 0, 300}, 90);
			Test.TestTrue(TEXT("The relic is still in the pack, once"), Carried(TEXT("Namesake")) == 1);
			Test.TestFalse(TEXT("The relic is not back on its seat"),
			               Get<AVaultPickup>(AutosaveRelic).Offer().bAvailable);
			CheckGoods();
			Test.TestTrue(TEXT("The hints stay away"), HUD().MenuPage().Exploration.IsEmpty());
			Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
			Test.TestEqual(TEXT("Resuming makes no new character"), Files(TEXT("*.save")).Num(), 1);
			GoTo(BeyondArch);
			break;
		case 22:
			SavedAt(TEXT("Leaving after the ending"), TEXT("Hollowmere.SunArch"));
			// A folder in the way of the new file stops the write.
			Saved = Hero->LastSnapshot();
			Test.TestTrue(TEXT("Block the save"), IFileManager::Get().MakeDirectory(*FreshPath()));
			GoTo(Square);
			break;
		case 23:
			Test.TestEqual(TEXT("A failed save still moves the return point"), LastPlace(),
			               FName(TEXT("Hollowmere.Square")));
			Test.TestTrue(TEXT("The earlier save is still good"), Store.Read(First).Snapshot == Saved);
			Test.TestEqual(TEXT("The player is told"), HUD().CombatPrompt(),
			               FString(TEXT("The game could not be saved")));
			Tap(EKeys::Escape);
			break;
		case 24:
			Tap(EKeys::Q);
			break;
		case 25:
			Test.TestTrue(TEXT("The quit prompt admits the failure and gives the last good save"),
			              Body().Contains(TEXT("could not be saved")) &&
			                  Body().Contains(TEXT("at the sun arch")));
			Tap(EKeys::Escape);
			break;
		case 26:
			Tap(EKeys::Escape);
			Test.TestTrue(TEXT("Unblock the save"), IFileManager::Get().DeleteDirectory(*FreshPath()));
			break;
		case 27:
			GoTo(BeyondArch);
			break;
		case 28:
			SavedAt(TEXT("The next save works"), TEXT("Hollowmere.SunArch"));
			Test.TestEqual(TEXT("The game says so"), HUD().CombatPrompt(), FString(TEXT("Game saved")));
			// Damage the latest save.
			Saved = Backup();
			Spoil(Store.CurrentPath(First));
			Reload();
			break;
		case 29:
			Test.TestEqual(TEXT("The player learns that an earlier save was used"), HUD().MenuPage().Title,
			               FString(TEXT("An earlier save was used")));
			Test.TestTrue(TEXT("The earlier save is loaded"), Hero->LastSnapshot() == Saved);
			Tap(EKeys::Enter);
			break;
		case 30:
			Test.TestFalse(TEXT("The player can carry on"), Hero->HasMenu());
			Spoil(Store.BackupPath(First));
			Before = Bytes(Store.CurrentPath(First));
			Reload();
			break;
		case 31:
			if (!Refused(TEXT("damaged"), First))
			{
				--Stage;
				break;
			}
			Test.TestTrue(TEXT("The damaged file is kept"), Bytes(Store.CurrentPath(First)) == Before);
			Second = Store.Latest();
			MakeLater(Store.CurrentPath(Second));
			Before = Bytes(Store.CurrentPath(Second));
			Reload();
			break;
		case 32:
			if (!Refused(TEXT("later version"), Second))
			{
				--Stage;
				break;
			}
			Test.TestTrue(TEXT("The later file is kept"), Bytes(Store.CurrentPath(Second)) == Before);
			Second = Store.Latest();
			Before = Bytes(Store.CurrentPath(Second));
			Reload();
			break;
		case 33:
			Test.TestEqual(TEXT("The new character carries on"), Store.Latest(), Second);
			Test.TestEqual(TEXT("Three characters so far"), Files(TEXT("*.save")).Num(), 3);
			FCommandLine::Append(TEXT(" -NewGame"));
			Reload();
			break;
		default:
			SavedAt(TEXT("The launch option starts a new character"), TEXT("Hollowmere.Arrival"));
			Test.TestNotEqual(TEXT("The new character has a new ID"), Store.Latest(), Second);
			Test.TestEqual(TEXT("Every character keeps their files"), Files(TEXT("*.save")).Num(), 4);
			Test.TestTrue(TEXT("The other save is untouched"), Bytes(Store.CurrentPath(Second)) == Before);
			Test.TestEqual(TEXT("The new character has nothing"), Carried(TEXT("Potion")), 0);
			Test.TestFalse(TEXT("The new character sees the hints"), HUD().MenuPage().Exploration.IsEmpty());
			return true;
		}
		return false;
	}
	void Reach(FName Id)
	{
		for (const auto& Landing : World->GetAuthGameMode<AVaultGameMode>()->Checkpoints)
			if (Landing.Id == Id)
			{
				GoTo(Landing.Floor + FVector(0, 0, 90));
				return;
			}
		Test.AddError(TEXT("No checkpoint ") + Id.ToString());
	}
	// Both quest orders, with trips home between the checkpoints. Repeats its stage until it is done.
	void Follow()
	{
		struct FVisit
		{
			const TCHAR* Go;
			const TCHAR* Expected;
			const TCHAR* Learn = nullptr;
		};
		static const FVisit Visits[] = {
		    // The keeper first. The Belfry has nothing new to save until both leads are known.
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry")},
		    {TEXT("Barrow.Keeper"), TEXT("Barrow.Keeper")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Keeper"), TEXT("Leads")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.Return")},
		    {TEXT("Home"), TEXT("Hollowmere.Square")},
		    // Then the Belfry first, with the leads in hand.
		    {TEXT("Barrow.Cistern"), TEXT("Barrow.Cistern")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.WithLeads")},
		    {TEXT("Barrow.Keeper"), TEXT("Barrow.Keeper")},
		    {TEXT("Barrow.Cistern"), TEXT("Barrow.Keeper")},
		    {TEXT("Home"), TEXT("Hollowmere.Square")},
		    {TEXT("Barrow.Belfry"), TEXT("Barrow.Belfry.WithLeads")},
		};
		if (Visit > 0)
		{
			const auto& Last = Visits[Visit - 1];
			SavedAt(*FString::Printf(TEXT("Visit %d"), Visit), Last.Expected);
			if (Last.Learn)
			{
				Hero->Discover(VaultBelfry::Tally);
				Hero->Discover(VaultBelfry::Lesson);
				Hero->FindComponentByClass<UVaultInventory>()->Collect(
				    {TEXT("Ferry.Roll"), TEXT("PassengerRoll"), 1});
			}
		}
		if (Visit == UE_ARRAY_COUNT(Visits))
			return;
		const FString Go = Visits[Visit++].Go;
		if (Go == TEXT("Home"))
			GoTo(Square);
		else
			Reach(FName(*Go));
		--Stage;
	}
	// The save cannot be opened. Read the page, then start again under a new ID.
	// True once that is done. Until then its stage repeats.
	bool Refused(const TCHAR* Reason, const FGuid& Old)
	{
		if (!bAnswered)
		{
			const auto Page = HUD().MenuPage();
			Test.TestEqual(TEXT("The player learns that the save cannot be opened"), Page.Title,
			               FString(TEXT("Your save cannot be opened")));
			Test.TestTrue(FString(TEXT("The page explains: ")) + Reason, Page.Body.Contains(Reason));
			Characters = Files(TEXT("*.save")).Num();
			Test.TestTrue(TEXT("Nothing is saved before the player decides"),
			              LastPlace().IsNone() && Store.Latest() == Old);
			bAnswered = true;
			Tap(EKeys::Enter);
			return false;
		}
		bAnswered = false;
		Test.TestFalse(TEXT("The page closes"), Hero->HasMenu());
		Test.TestEqual(TEXT("A new character is added"), Files(TEXT("*.save")).Num(), Characters + 1);
		Test.TestNotEqual(TEXT("They have an ID of their own"), Store.Latest(), Old);
		SavedAt(TEXT("The new character starts"), TEXT("Hollowmere.Arrival"));
		Test.TestEqual(TEXT("They start with nothing"), Carried(TEXT("Potion")), 0);
		return true;
	}
	void CheckGoods() const
	{
		Test.TestEqual(TEXT("One tonic"), Carried(TEXT("Potion")), 1);
		Test.TestFalse(TEXT("The tonic is not back on the table"),
		               Get<AVaultPickup>(AutosaveFlask).Offer().bAvailable);
		Test.TestEqual(TEXT("The purse is unchanged"), Hero->CaptureRecord().Pack.Marks, 10);
		Test.TestEqual(TEXT("The award is unchanged"), Hero->Experience().XP, 60);
	}
	AVaultWell& Well() const
	{
		return **TActorIterator<AVaultWell>(World);
	}
	FString FreshPath() const
	{
		return FPaths::ChangeExtension(Store.CurrentPath(First), TEXT("new"));
	}
	TArray<FString> Files(const TCHAR* Kind) const
	{
		TArray<FString> Names;
		IFileManager::Get().FindFiles(Names, *(FPaths::GetPath(Store.CurrentPath(First)) / Kind), true,
		                              false);
		return Names;
	}
	TArray<uint8> Bytes(const FString& Path) const
	{
		TArray<uint8> Contents;
		Test.TestTrue(*(TEXT("Read ") + Path), FFileHelper::LoadFileToArray(Contents, *Path));
		return Contents;
	}
	FVaultSnapshot Backup() const
	{
		FVaultSnapshot Snapshot;
		Test.TestTrue(TEXT("The backup is good"),
		              VaultSave::Decode(Bytes(Store.BackupPath(First)), Snapshot) == EStatus::Loaded);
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
		auto Contents = Bytes(Path);
		const uint32 Version = VaultSave::Version + 1;
		FMemory::Memcpy(&Contents[4], &Version, 4);
		const uint32 Sum =
		    FCrc::MemCrc32(&Contents[16], Contents.Num() - 16, FCrc::MemCrc32(Contents.GetData(), 12));
		FMemory::Memcpy(&Contents[12], &Sum, 4);
		Test.TestTrue(TEXT("Write a later save"), FFileHelper::SaveArrayToFile(Contents, *Path));
	}

	const FVector Square{-1600, 0, 400}, InArch{-1250, 0, 400}, BeyondArch{-1000, 0, 400};
	int32 Loiter = 0, Crossing = 0, Visit = 0, Characters = 0;
	bool bAnswered = false;
	FGuid First, Second;
	TArray<uint8> Before;
	FVaultSnapshot Saved;
};

// Game.ps1 launches the game twice with the same save folder. -Visit= says which launch this is.
class FRelaunch final : public FSavedGame
{
public:
	using FSavedGame::FSavedGame;

private:
	bool Step() override
	{
		int32 Visit = 0;
		FParse::Value(FCommandLine::Get(), TEXT("-Visit="), Visit);
		if (Visit == 1)
			return Leave();
		if (Visit == 2)
			return Resume();
		Test.AddError(TEXT("Run this through Game.ps1, which sets -Visit="));
		return true;
	}
	bool Leave()
	{
		switch (Stage++)
		{
		case 0:
			SavedAt(TEXT("First launch"), TEXT("Hollowmere.Arrival"));
			Get<AVaultPickup>(AutosaveFlask).Use(*Hero);
			GoTo({3100, 0, 90});
			return false;
		default:
			SavedAt(TEXT("Reach the cistern"), TEXT("Barrow.Cistern"));
			// This comes after the save, so quitting forgets it.
			Get<AVaultPickup>(AutosaveJournal).Use(*Hero);
			Test.TestEqual(TEXT("Take the journal"), Carried(TEXT("Journal")), 1);
			return true;
		}
	}
	bool Resume()
	{
		switch (Stage++)
		{
		case 0:
			SavedAt(TEXT("The second launch carries on"), TEXT("Barrow.Cistern"));
			StandsAt({3100, 0, 0}, 0);
			Test.TestFalse(TEXT("Nothing is in the way"), Hero->HasMenu());
			Test.TestFalse(TEXT("The hints stay away"),
			               HUD().MenuPage().Help.Contains(FVaultBinding{TEXT("Tab"), TEXT("Pack")}));
			Test.TestEqual(TEXT("The tonic is kept"), Carried(TEXT("Potion")), 1);
			Test.TestFalse(TEXT("The tonic is not back on the table"),
			               Get<AVaultPickup>(AutosaveFlask).Offer().bAvailable);
			Test.TestEqual(TEXT("The journal came after the save"), Carried(TEXT("Journal")), 0);
			Test.TestTrue(TEXT("The journal is back on the table"),
			              Get<AVaultPickup>(AutosaveJournal).Offer().bAvailable);
			SendVaultKey(Player, EKeys::W, true);
			Wait(1);
			return false;
		case 1:
			SendVaultKey(Player, EKeys::W, false);
			Test.TestTrue(TEXT("The player can walk on"), Hero->GetActorLocation().X > 3250);
			GoTo({-1600, 0, 400});
			return false;
		default:
			SavedAt(TEXT("The game goes on saving"), TEXT("Hollowmere.Square"));
			return true;
		}
	}
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAutosaveTest, "HollowVault.Autosave",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAutosaveTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FAutosaveWalk(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRelaunchTest, "HollowVault.Relaunch",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRelaunchTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(FRelaunch(*this));
	return true;
}
#endif
