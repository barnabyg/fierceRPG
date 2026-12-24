#if WITH_DEV_AUTOMATION_TESTS
#include "VaultSave.h"
#include "VaultSavedGame.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformTime.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

namespace
{
FDateTime PlayedOn(int32 Day)
{
	return FDateTime(2026, 12, Day, 18, 30, 15);
}
FVaultSnapshot Someone(const TCHAR* Name, int32 Marks = 0)
{
	FVaultSnapshot It;
	It.ReturnPointName = TEXT("the Mourning Belfry");
	It.Character.Name = Name;
	It.Character.Class = TEXT("Fighter");
	It.Character.Experience.XP = 150;
	It.Character.Pack.Marks = Marks;
	return It;
}

// Each check has a folder of its own, away from the character that the running game saves.
class FCharactersCheck
{
public:
	FCharactersCheck(FAutomationTestBase& InTest, const FString& Name)
	    : Test(InTest), Folder(VaultSave::Directory() / Name), Store(Folder)
	{
	}

	void CheckList()
	{
		Test.TestEqual(TEXT("No folder, no characters"), Store.List().Num(), 0);
		const FGuid Early = Add(TEXT("Asta"), 1), Late = Add(TEXT("Asta"), 3), Nameless = Add(TEXT(""), 2);
		Place(Folder / TEXT("notes.save"), {1, 2, 3});
		Place(Folder / FGuid::NewGuid().ToString() + TEXT(".new"), {1, 2, 3});
		Place(Store.CurrentPath({}), Bytes(Store.CurrentPath(Early)));
		Lists(TEXT("The latest comes first, and names do not matter"), {Late, Nameless, Early});
		const FVaultSaveHeader Expected{TEXT("Asta"), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"),
		                                PlayedOn(3)};
		Shows(TEXT("An entry describes the character"), Late, EVaultSaveStatus::Loaded, Expected);
		Shows(TEXT("A name may be empty"), Nameless, EVaultSaveStatus::Loaded,
		      {TEXT(""), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"), PlayedOn(2)});
		Test.TestTrue(TEXT("Each loads by ID"), Store.Read(Early).Id == Early &&
		                                            Store.Read(Early).Played == PlayedOn(1) &&
		                                            Store.Read(Late).Played == PlayedOn(3));

		Test.TestTrue(TEXT("Record the earliest"), Store.SetLastPlayed(Early));
		Lists(TEXT("The record outweighs the clock"), {Early, Late, Nameless});
		Test.TestTrue(TEXT("Record nobody"), Store.SetLastPlayed(FGuid::NewGuid()));
		Lists(TEXT("A record of nobody does not count"), {Late, Nameless, Early});

		// The world makes no sense, though the checksum is true. Only decoding it could tell.
		auto Short = Bytes(Store.CurrentPath(Late));
		Short.Pop();
		VaultSaved::Reseal(Short);
		Place(Store.CurrentPath(Late), Short);
		Shows(TEXT("The world is not decoded"), Late, EVaultSaveStatus::Loaded, Expected);
		Test.TestTrue(TEXT("Loading refuses it"), Store.Read(Late).Status == EVaultSaveStatus::Damaged);
	}

	void CheckTrouble()
	{
		const FGuid Good = Add(TEXT("Good"), 5), Restored = Add(TEXT("Restored"), 4, 3),
		            Lost = Add(TEXT("Lost"), 4, 2), Ruined = Add(TEXT("Ruined"), 4, 3),
		            Later = Add(TEXT("Later"), 4, 3);
		Spoil(Store.CurrentPath(Restored));
		Test.TestTrue(TEXT("Lose a save"), IFileManager::Get().Delete(*Store.CurrentPath(Lost)));
		Spoil(Store.CurrentPath(Ruined));
		Spoil(Store.BackupPath(Ruined));
		Place(Store.CurrentPath(Later),
		      VaultSaved::WithVersion(Bytes(Store.CurrentPath(Later)), VaultSave::Version + 1));
		// The disk says when those that cannot be opened were played.
		Stamp(Store.CurrentPath(Restored), 9);
		Stamp(Store.CurrentPath(Ruined), 8);
		Stamp(Store.CurrentPath(Later), 7);

		Lists(TEXT("Everyone is listed"), {Restored, Ruined, Later, Good, Lost});
		Shows(TEXT("A damaged save shows the backup"), Restored, EVaultSaveStatus::Recovered,
		      {TEXT("Restored"), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"), PlayedOn(3)});
		Shows(TEXT("So does a missing one"), Lost, EVaultSaveStatus::Recovered,
		      {TEXT("Lost"), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"), PlayedOn(2)});
		Shows(TEXT("Two damaged files"), Ruined, EVaultSaveStatus::Damaged, OnlyTime(8));
		Shows(TEXT("A later version"), Later, EVaultSaveStatus::TooNew, OnlyTime(7));
		Shows(TEXT("The others are unharmed"), Good, EVaultSaveStatus::Loaded,
		      {TEXT("Good"), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"), PlayedOn(5)});

		for (const FGuid& Id : {Restored, Lost, Ruined, Later})
			Deletes(Id);
		Lists(TEXT("Only the good one is left"), {Good});
	}

	// Other programs have several files open. The list waits once, not once for each.
	void CheckBusy()
	{
		TArray<FGuid> Busy;
		TArray<TUniquePtr<IFileHandle>> Held;
		for (int32 Day = 1; Day <= 6; ++Day)
		{
			Busy.Insert(Add(TEXT("Busy"), Day, Day), 0);
			Stamp(Store.CurrentPath(Busy[0]), Day);
			Held.Add(VaultSaved::Hold(Store.CurrentPath(Busy[0])));
		}
		const FGuid Free = Add(TEXT("Free"), 20);
		Busy.Insert(Free, 0);
		const double Start = FPlatformTime::Seconds();
		const auto Everyone = Store.List();
		Test.TestTrue(TEXT("Busy files do not hold up the list"), FPlatformTime::Seconds() - Start < 1.5);
		Test.TestEqual(TEXT("Everyone is listed"), Everyone.Num(), 7);
		for (const auto& Entry : Everyone)
			Test.TestTrue(TEXT("A busy save is not damaged"),
			              Entry.Status ==
			                  (Entry.Id == Free ? EVaultSaveStatus::Loaded : EVaultSaveStatus::Unread));
		Held.Empty();
		Lists(TEXT("They are listed as usual later"), Busy);
	}

	void CheckDelete()
	{
		const FGuid Chosen = Add(TEXT("Twin"), 3, 2), Twin = Add(TEXT("Twin"), 2, 1),
		            Third = Add(TEXT("Third"), 1);
		Place(Fresh(Chosen), {1, 2, 3});
		Place(Fresh(Twin), {4, 5, 6});
		Place(Folder / TEXT("notes.txt"), {7});
		Test.TestTrue(TEXT("Record the twin"), Store.SetLastPlayed(Twin));
		auto Before = Contents();
		Deletes(Chosen);
		for (const FString& Path : {Store.CurrentPath(Chosen), Store.BackupPath(Chosen), Fresh(Chosen)})
			Before.Remove(FPaths::GetCleanFilename(Path));
		Test.TestTrue(TEXT("Every other file is untouched"), Contents().OrderIndependentCompareEqual(Before));
		Lists(TEXT("The others stay"), {Twin, Third});
		Test.TestTrue(TEXT("Deleting nobody changes nothing"),
		              Store.Delete(FGuid::NewGuid()) && Contents().OrderIndependentCompareEqual(Before));
		Test.TestFalse(TEXT("There is no character without an ID"), Store.Delete({}));

		Deletes(Twin);
		Test.TestFalse(TEXT("The record goes with the last character played"),
		               IFileManager::Get().FileExists(*Store.LastPlayedPath()));
		Lists(TEXT("The latest of the others carries on"), {Third});
		Deletes(Third);
		Lists(TEXT("Nobody is left"), {});
	}

	// Whatever step fails, the character is as they were or gone, and can still be deleted.
	void CheckInterruption()
	{
		enum class EStart
		{
			Whole,
			Damaged,
			BackupOnly
		};
		const FGuid Other = Add(TEXT("Other"), 1);
		for (const EStart Start : {EStart::Whole, EStart::Damaged, EStart::BackupOnly})
		{
			bool bFinished = false;
			int32 Step = 0;
			for (; !bFinished && Step < 20; ++Step)
			{
				const FGuid Id = Add(TEXT("Chosen"), 3, 2);
				Place(Fresh(Id), {1, 2, 3});
				if (Start == EStart::Damaged)
					Spoil(Store.CurrentPath(Id));
				if (Start == EStart::BackupOnly)
					Test.TestTrue(TEXT("Lose the save"), IFileManager::Get().Delete(*Store.CurrentPath(Id)));
				Test.TestTrue(TEXT("Record them"), Store.SetLastPlayed(Id));
				bFinished = VaultSaved::FInterruptedStore(Step, Folder).Delete(Id);
				const FString Where =
				    FString::Printf(TEXT("Start %d, step %d"), static_cast<int32>(Start), Step);
				const auto Found = Store.Read(Id);
				const bool bGone = Found.Status == EVaultSaveStatus::None;
				if (Start == EStart::Whole)
					Test.TestTrue(
					    Where + TEXT(", no older save comes back"),
					    bGone || (Found.Status == EVaultSaveStatus::Loaded && Found.Played == PlayedOn(3)));
				if (bFinished)
					Test.TestTrue(Where + TEXT(", all is gone"), bGone && IsClear(Id));
				if (bGone)
					Test.TestFalse(Where + TEXT(", the record does not name them"), IsRecorded(Id));
				Test.TestEqual(Where + TEXT(", they are listed until they are gone"), Store.List().Num(),
				               bGone ? 1 : 2);
				Agrees();
				Deletes(Id);
				Lists(TEXT("The other character stays"), {Other});
			}
			Test.TestTrue(TEXT("Several steps were interrupted"), bFinished && Step > 3);
		}
	}

	void CheckLocked()
	{
		const FGuid Id = Add(TEXT("Chosen"), 3, 2), Other = Add(TEXT("Other"), 1);
		Place(Fresh(Id), {1, 2, 3});
		Test.TestTrue(TEXT("Record them"), Store.SetLastPlayed(Id));
		for (const FString& Path :
		     {Fresh(Id), Store.LastPlayedPath(), Store.BackupPath(Id), Store.CurrentPath(Id)})
		{
			auto Held = VaultSaved::Hold(Path);
			Test.TestTrue(*(TEXT("Hold ") + Path), Held.IsValid());
			Test.TestFalse(*(TEXT("A locked file is reported: ") + Path), Store.Delete(Id));
			Held.Reset();
			const auto Found = Store.Read(Id);
			Test.TestTrue(TEXT("The latest save is still theirs"),
			              Found.Status == EVaultSaveStatus::Loaded && Found.Played == PlayedOn(3));
			Lists(TEXT("They are still listed"), {Id, Other});
		}
		Deletes(Id);
		Lists(TEXT("The other character stays"), {Other});
	}

private:
	// A character last played on one day in December, with a backup from another if that is given.
	FGuid Add(const TCHAR* Name, int32 Day, int32 BackupDay = 0) const
	{
		const FGuid Id = FGuid::NewGuid();
		Place(Store.CurrentPath(Id), VaultSave::Encode(Someone(Name), PlayedOn(Day)));
		if (BackupDay)
			Place(Store.BackupPath(Id), VaultSave::Encode(Someone(Name, 1), PlayedOn(BackupDay)));
		return Id;
	}
	static FVaultSaveHeader OnlyTime(int32 Day)
	{
		FVaultSaveHeader Header;
		Header.Played = PlayedOn(Day);
		return Header;
	}
	void Lists(const TCHAR* What, const TArray<FGuid>& Ids) const
	{
		TArray<FGuid> Listed;
		for (const auto& Entry : Store.List())
			Listed.Add(Entry.Id);
		Test.TestTrue(What, Listed == Ids);
		Agrees();
	}
	void Agrees() const
	{
		const auto Everyone = Store.List();
		Test.TestEqual(TEXT("The first in the list carries on"), Store.ReadLatest().Id,
		               Everyone.IsEmpty() ? FGuid() : Everyone[0].Id);
	}
	void Shows(const TCHAR* What, const FGuid& Id, EVaultSaveStatus Status,
	           const FVaultSaveHeader& Header) const
	{
		for (const auto& Entry : Store.List())
			if (Entry.Id == Id)
			{
				Test.TestEqual(What, static_cast<int32>(Entry.Status), static_cast<int32>(Status));
				Test.TestTrue(What, Entry.Header == Header);
				return;
			}
		Test.AddError(FString(What) + TEXT(": not listed"));
	}
	void Deletes(const FGuid& Id)
	{
		Test.TestTrue(TEXT("Delete"), Store.Delete(Id));
		Test.TestTrue(TEXT("Nothing of theirs is left"), IsClear(Id));
		Test.TestFalse(TEXT("The record does not name them"), IsRecorded(Id));
	}
	bool IsClear(const FGuid& Id) const
	{
		TArray<FString> Names;
		IFileManager::Get().FindFiles(Names, *(Folder / Id.ToString() + TEXT("*")), true, true);
		return Names.IsEmpty();
	}
	bool IsRecorded(const FGuid& Id) const
	{
		FString Words;
		return FFileHelper::LoadFileToString(Words, *Store.LastPlayedPath(), FFileHelper::EHashOptions::None,
		                                     FILEREAD_Silent) &&
		       Words == Id.ToString();
	}
	FString Fresh(const FGuid& Id) const
	{
		return Folder / Id.ToString() + TEXT(".new");
	}
	TMap<FString, TArray<uint8>> Contents() const
	{
		TArray<FString> Names;
		IFileManager::Get().FindFiles(Names, *(Folder / TEXT("*")), true, false);
		TMap<FString, TArray<uint8>> All;
		for (const FString& Name : Names)
			All.Add(Name, Bytes(Folder / Name));
		return All;
	}
	void Stamp(const FString& Path, int32 Day) const
	{
		Test.TestTrue(TEXT("Set the time on disk"), IFileManager::Get().SetTimeStamp(*Path, PlayedOn(Day)));
	}
	TArray<uint8> Bytes(const FString& Path) const
	{
		TArray<uint8> Read;
		Test.TestTrue(*(TEXT("Read ") + Path), FFileHelper::LoadFileToArray(Read, *Path));
		return Read;
	}
	void Place(const FString& Path, const TArray<uint8>& File) const
	{
		Test.TestTrue(*(TEXT("Write ") + Path), FFileHelper::SaveArrayToFile(File, *Path));
	}
	void Spoil(const FString& Path) const
	{
		auto File = Bytes(Path);
		File[File.Num() / 2] ^= 0xff;
		Place(Path, File);
	}

	FAutomationTestBase& Test;
	FString Folder;
	FVaultSaveStore Store;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCharactersTest, "HollowVault.Characters",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FCharactersTest::RunTest(const FString&)
{
	FCharactersCheck(*this, TEXT("List")).CheckList();
	FCharactersCheck(*this, TEXT("Trouble")).CheckTrouble();
	FCharactersCheck(*this, TEXT("Busy")).CheckBusy();
	FCharactersCheck(*this, TEXT("Delete")).CheckDelete();
	FCharactersCheck(*this, TEXT("Interruption")).CheckInterruption();
	FCharactersCheck(*this, TEXT("Locked")).CheckLocked();
	return !HasAnyErrors();
}
#endif
