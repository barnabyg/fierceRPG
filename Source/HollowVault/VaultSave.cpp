#include "VaultSave.h"
#include "VaultRoughMine.h"
#include "HAL/PlatformFileManager.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/Crc.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/MemoryWriter.h"

namespace
{
// Every version keeps this envelope: magic, version, body size and checksum, then the body. The checksum
// covers the rest of the envelope too, so damage never passes for a later version.
constexpr uint32 SaveMagic = 0x56535648; // "HVSV"
constexpr int32 SaveChecksumAt = 12;
constexpr int32 SaveEnvelopeSize = 16;
constexpr int64 SaveFileLimit = 16 * 1024 * 1024;

uint32 SaveChecksum(TConstArrayView<uint8> File)
{
	const uint32 Envelope = FCrc::MemCrc32(File.GetData(), SaveChecksumAt);
	return FCrc::MemCrc32(File.GetData() + SaveEnvelopeSize, File.Num() - SaveEnvelopeSize, Envelope);
}
uint32 SaveWord(TConstArrayView<uint8> File, int32 Offset)
{
	uint32 Word;
	FMemory::Memcpy(&Word, File.GetData() + Offset, sizeof(Word));
	return Word;
}

// Reads or writes the same fields in the same order. Reading checks each value and stops at the first
// that makes no sense.
class FSaveFields
{
public:
	FSaveFields(FArchive& InArchive, uint32 InVersion) : Version(InVersion), Archive(InArchive)
	{
	}
	// The version of the file. Read a field added in version 3 only when this is 3 or more.
	const uint32 Version;

	bool IsGood() const
	{
		return bGood;
	}
	bool IsLoading() const
	{
		return Archive.IsLoading();
	}
	bool IsAtEnd() const
	{
		return Archive.Tell() == Archive.TotalSize();
	}
	void Whole(int32& Value, int32 Least = 0, int32 Most = MAX_int32)
	{
		Raw(Value);
		Require(Value >= Least && Value <= Most);
	}
	// Not a number fails both comparisons.
	template <typename T> void Real(T& Value, double Least, double Most)
	{
		Raw(Value);
		Require(Value >= Least && Value <= Most);
	}
	void Flag(bool& Value)
	{
		uint8 Byte = Value;
		Raw(Byte);
		Require(Byte <= 1);
		Value = Byte == 1;
	}
	template <typename T> void Choice(T& Value, T Last)
	{
		uint8 Byte = static_cast<uint8>(Value);
		Raw(Byte);
		Require(Byte <= static_cast<uint8>(Last));
		Value = static_cast<T>(Byte);
	}
	void Date(FDateTime& Value)
	{
		int64 Ticks = Value.GetTicks();
		Raw(Ticks);
		Require(Ticks >= FDateTime::MinValue().GetTicks() && Ticks <= FDateTime::MaxValue().GetTicks());
		if (bGood)
			Value = FDateTime(Ticks);
	}
	void Position(FVector& Value)
	{
		constexpr double Edge = 1e7;
		for (int32 Axis = 0; Axis < 3; ++Axis)
			Real(Value[Axis], -Edge, Edge);
	}
	void Turn(float& Yaw)
	{
		Real(Yaw, -360, 360);
	}
	void Text(FString& Value)
	{
		constexpr int32 Longest = 512;
		if (!Archive.IsLoading())
		{
			const FTCHARToUTF8 Bytes(*Value, Value.Len());
			int32 Size = Bytes.Length();
			Raw(Size);
			Archive.Serialize(const_cast<ANSICHAR*>(Bytes.Get()), Size);
			return;
		}
		int32 Size = 0;
		Whole(Size, 0, Longest);
		Require(Size <= Remaining());
		if (!bGood)
			return;
		UTF8CHAR Bytes[Longest];
		Archive.Serialize(Bytes, Size);
		for (int32 Index = 0; Index < Size; ++Index)
			Require(Bytes[Index] != UTF8CHAR(0));
		Value = FString::ConstructFromPtrSize(Bytes, Size);
	}
	// Names go in as text, because their numbers differ on every launch.
	void Label(FName& Value)
	{
		FString Words = Value.IsNone() ? FString() : Value.ToString();
		Text(Words);
		if (bGood && Archive.IsLoading())
			Value = FName(*Words);
	}
	// A name that must not be empty.
	void Key(FName& Value)
	{
		Label(Value);
		Require(!Value.IsNone());
	}
	template <typename T> void List(TArray<T>& Values, TFunctionRef<void(T&)> Each)
	{
		const int32 Count = Entries(Values.Num());
		for (int32 Index = 0; Index < Count && bGood; ++Index)
			Each(Archive.IsLoading() ? Values.AddDefaulted_GetRef() : Values[Index]);
	}
	void Names(TSet<FName>& Values)
	{
		TArray<FName> Sorted = Values.Array();
		Sorted.Sort(FNameLexicalLess());
		List<FName>(Sorted, [this](FName& Value) { Key(Value); });
		if (!Archive.IsLoading())
			return;
		Values.Append(Sorted);
		Require(Values.Num() == Sorted.Num());
	}
	template <typename T> void Table(TMap<FName, T>& Values, TFunctionRef<void(T&)> Each)
	{
		TArray<FName> Sorted;
		Values.GetKeys(Sorted);
		Sorted.Sort(FNameLexicalLess());
		List<FName>(Sorted, [&](FName& Name) {
			Key(Name);
			Require(!Archive.IsLoading() || !Values.Contains(Name));
			if (bGood)
				Each(Values.FindOrAdd(Name));
		});
	}

private:
	int64 Remaining() const
	{
		return Archive.TotalSize() - Archive.Tell();
	}
	// No entry is smaller than a byte, so a count beyond the end of the file is false.
	int32 Entries(int32 Count)
	{
		Whole(Count);
		Require(!Archive.IsLoading() || Count <= Remaining());
		return bGood ? Count : 0;
	}
	template <typename T> void Raw(T& Value)
	{
		static_assert(TIsArithmetic<T>::Value && PLATFORM_LITTLE_ENDIAN);
		Require(!Archive.IsLoading() || Remaining() >= static_cast<int64>(sizeof(T)));
		if (bGood)
			Archive.Serialize(&Value, sizeof(T));
	}
	void Require(bool bTrue)
	{
		bGood &= bTrue || !Archive.IsLoading();
	}

	FArchive& Archive;
	bool bGood = true;
};

void HeaderFields(FSaveFields& Fields, FVaultSaveHeader& Header)
{
	Fields.Text(Header.Name);
	Fields.Label(Header.Class);
	Fields.Whole(Header.Level, 1);
	Fields.Text(Header.Place);
	Fields.Date(Header.Played);
}
// Version 1 stored the largest health and stamina. Round up to whole points, so that nobody loses any.
int32 PointsBehind(int32 Maximum)
{
	return FMath::DivideAndRoundUp(FMath::Max(Maximum, FVaultAttributes::Base) - FVaultAttributes::Base,
	                               FVaultAttributes::PerPoint);
}
void AttributeFields(FSaveFields& Fields, FVaultAttributes& Attributes)
{
	if (Fields.Version >= 2)
	{
		Fields.Whole(Attributes.Strength);
		Fields.Whole(Attributes.Vigour);
		Fields.Whole(Attributes.Endurance);
		return;
	}
	int32 MaxHealth = FVaultAttributes::Base, MaxStamina = FVaultAttributes::Base;
	Fields.Whole(MaxHealth, 1);
	Fields.Whole(MaxStamina, 1);
	if (Fields.IsGood())
	{
		Attributes.Vigour = PointsBehind(MaxHealth);
		Attributes.Endurance = PointsBehind(MaxStamina);
	}
}
// Until levels went past 3, XP stopped at 200 but every later award was still recorded, so it could never pay
// again. Give back what those awards were worth. These are the amounts from that time, so never change them.
// XP counts in full now, so a save that has had this done, or never needed it, stays as it is.
void RestoreCappedExperience(FVaultExperience& Experience)
{
	constexpr int32 OldLimit = 200;
	static const TPair<const TCHAR*, int32> Amounts[] = {
	    {TEXT("Mural"), 100},           {TEXT("Cistern.Hound"), 50}, {TEXT("Armoury.Sentinel"), 40},
	    {TEXT("Chapel.Wisp"), 25},      {TEXT("Chapel.Shrine"), 25}, {TEXT("FloodedLock.Crab"), 25},
	    {TEXT("Registry.InkMoth"), 25}, {TEXT("Belfry.Warden"), 25}, {TEXT("Bridge.Sentinel"), 25},
	    {TEXT("Keeper"), 100}};
	int32 Earned = 0;
	for (const auto& [Source, Amount] : Amounts)
		if (Experience.Awards.Contains(Source))
			Earned += Amount;
	if (Experience.XP == OldLimit && Earned > OldLimit)
		Experience.Gain(Earned - OldLimit);
}
void CharacterFields(FSaveFields& Fields, FVaultCharacterRecord& Character)
{
	auto& Experience = Character.Experience;
	Fields.Names(Experience.Awards);
	Fields.Whole(Experience.XP);
	Fields.Whole(Experience.Pending);
	if (Fields.Version <= 2 && Fields.IsLoading() && Fields.IsGood())
		RestoreCappedExperience(Experience);
	AttributeFields(Fields, Character.Attributes);
	Fields.Names(Character.Discoveries);

	auto& Pack = Character.Pack;
	Fields.List<FVaultStack>(Pack.Owned, [&Fields](FVaultStack& Stack) {
		Fields.Key(Stack.Instance);
		Fields.Key(Stack.Item);
		Fields.Whole(Stack.Quantity, 1);
		Fields.List<FName>(Stack.AdditionalInstances, [&Fields](FName& Instance) { Fields.Key(Instance); });
	});
	Fields.Label(Pack.Equipped);
	Fields.Label(Pack.OffHand);
	Fields.Label(Pack.Body);
	Fields.Flag(Pack.bDraw);
	Fields.Whole(Pack.Selected);
	Fields.Whole(Pack.Marks);

	// A defeated character would be defeated again on every load.
	Fields.Whole(Character.Health, 1, Character.Attributes.MaxHealth());
	Fields.Real(Character.Stamina, 0, Character.Attributes.MaxStamina());
	Fields.Real(Character.RecoveryDelay, 0, 60);
	Fields.Flag(Character.bExhausted);
	Fields.Flag(Character.bHasInteracted);
	// Any name will do. The record keeps one that this build does not know.
	if (Fields.Version >= 2)
		Fields.Label(Character.GloveColour);
	if (Fields.Version >= 3)
		Fields.Names(Character.Skills);
	if (Fields.Version >= 4)
		Fields.Table<EVaultAdventureStatus>(Character.Adventures, [&Fields](EVaultAdventureStatus& Status) {
			Fields.Choice(Status, EVaultAdventureStatus::Complete);
		});
	// Older saves had only the Namesake, which Bryn's lesson starts. Even one made at the ending still holds
	// the relic, so the player returns it again. These IDs are from that time, so never change them.
	else if (Fields.IsLoading() && Fields.IsGood() && Character.Discoveries.Contains(TEXT("Smithy.Lesson")))
		Character.Adventures.Add(TEXT("Namesake"), EVaultAdventureStatus::Active);
}
void WorldFields(FSaveFields& Fields, FVaultWorldState& World)
{
	Fields.Names(World.Taken);
	Fields.Table<FVaultDoorState>(World.Doors, [&Fields](FVaultDoorState& Door) {
		Fields.Flag(Door.bLocked);
		Fields.Real(Door.Progress, 0, 1);
		Fields.Choice(Door.Motion, EVaultDoorMotion::Closing);
		bool bForward = Door.Swing > 0;
		Fields.Flag(bForward);
		Door.Swing = bForward ? 1 : -1;
	});
	Fields.Table<int32>(World.EnemyHealth, [&Fields](int32& Health) { Fields.Whole(Health); });
	Fields.Table<FVaultBody>(World.Bodies, [&Fields](FVaultBody& Body) {
		Fields.Position(Body.Location);
		Fields.Turn(Body.Yaw);
	});
	Fields.Table<FVaultStockSnapshot>(World.Counters, [&Fields](FVaultStockSnapshot& Stock) {
		Fields.Table<int32>(Stock.Quantities, [&Fields](int32& Quantity) { Fields.Whole(Quantity); });
		Fields.Whole(Stock.Purchased);
	});
	Fields.Table<EFloodLevel>(World.FloodLevels,
	                          [&Fields](EFloodLevel& Level) { Fields.Choice(Level, EFloodLevel::Low); });
	Fields.Table<FVaultLiftState>(World.Lifts, [&Fields](FVaultLiftState& Lift) {
		Fields.Real(Lift.Height, 0, 1000);
		Fields.Flag(Lift.bReleased);
		Fields.Flag(Lift.bDescending);
	});
	Fields.Table<FVaultMuralState>(World.Murals, [&Fields](FVaultMuralState& Mural) {
		Fields.Flag(Mural.bSolved);
		Fields.List<EMark>(Mural.Marks, [&Fields](EMark& Mark) { Fields.Choice(Mark, EMark::Peak); });
	});
}
// The character's name, class and place are only in the header.
void SnapshotFields(FSaveFields& Fields, FVaultSnapshot& Snapshot)
{
	Fields.Label(Snapshot.ReturnPointId);
	Fields.Position(Snapshot.ReturnPoint);
	Fields.Turn(Snapshot.ReturnYaw);
	CharacterFields(Fields, Snapshot.Character);
	WorldFields(Fields, Snapshot.World);
}

EVaultSaveStatus CheckEnvelope(TConstArrayView<uint8> File)
{
	if (File.Num() < SaveEnvelopeSize || SaveWord(File, 0) != SaveMagic ||
	    SaveWord(File, 8) != static_cast<uint32>(File.Num() - SaveEnvelopeSize) ||
	    SaveWord(File, SaveChecksumAt) != SaveChecksum(File) || SaveWord(File, 4) == 0)
		return EVaultSaveStatus::Damaged;
	return SaveWord(File, 4) > VaultSave::Version ? EVaultSaveStatus::TooNew : EVaultSaveStatus::Loaded;
}

// Loaded when Bytes holds the whole file. None, Unread, or Damaged for a size that no save has.
EVaultSaveStatus LoadBytes(const FString& Path, TArray<uint8>& Bytes)
{
	auto& Disk = FPlatformFileManager::Get().GetPlatformFile();
	if (!Disk.FileExists(*Path))
		return EVaultSaveStatus::None;
	const TUniquePtr<IFileHandle> File(Disk.OpenRead(*Path));
	const int64 Size = File ? File->Size() : -1;
	if (Size < 0)
		return EVaultSaveStatus::Unread;
	if (Size == 0 || Size > SaveFileLimit)
		return EVaultSaveStatus::Damaged;
	Bytes.SetNumUninitialized(static_cast<int32>(Size));
	return File->Read(Bytes.GetData(), Size) ? EVaultSaveStatus::Loaded : EVaultSaveStatus::Unread;
}
// Backup and virus scanners let go of a file within moments. Only for loading, because it stops the game.
// Files that share their tries wait half a second between them, however many are busy.
constexpr int32 SaveTries = 5;
EVaultSaveStatus WaitForBytes(const FString& Path, TArray<uint8>& Bytes, int32& Tries)
{
	EVaultSaveStatus Status = LoadBytes(Path, Bytes);
	for (; Tries > 0 && Status == EVaultSaveStatus::Unread; --Tries)
	{
		FPlatformProcess::Sleep(.1f);
		Status = LoadBytes(Path, Bytes);
	}
	return Status;
}

struct FSaveFile
{
	EVaultSaveStatus Status = EVaultSaveStatus::None;
	FVaultSaveHeader Header;
	// Left empty when only the header is wanted.
	FVaultSnapshot Snapshot;
};
enum class ESavePart : uint8
{
	Header,
	Whole
};
FSaveFile ExamineSave(const FString& Path, ESavePart Part, int32& Tries)
{
	FSaveFile Found;
	TArray<uint8> Bytes;
	Found.Status = WaitForBytes(Path, Bytes, Tries);
	if (Found.Status == EVaultSaveStatus::Loaded)
		Found.Status = VaultSave::DecodeHeader(Bytes, Found.Header);
	if (Found.Status == EVaultSaveStatus::Loaded && Part == ESavePart::Whole)
		Found.Status = VaultSave::Decode(Bytes, Found.Snapshot);
	return Found;
}
// The save to use for a character, which is the backup if the current file is damaged or missing.
FSaveFile ChooseSave(const FString& Current, const FString& Backup, ESavePart Part, int32& Tries)
{
	FSaveFile Now = ExamineSave(Current, Part, Tries);
	// Falling back from a file that may be good would lose the newer save at the next write.
	if (Now.Status != EVaultSaveStatus::Damaged && Now.Status != EVaultSaveStatus::None)
		return Now;
	FSaveFile Before = ExamineSave(Backup, Part, Tries);
	if (Before.Status == EVaultSaveStatus::None)
		return Now;
	if (Before.Status == EVaultSaveStatus::Loaded)
		Before.Status = EVaultSaveStatus::Recovered;
	return Before;
}
// The ID may be invalid or name someone without files. Unread means that it is not known.
EVaultSaveStatus ReadRecord(const FString& Path, FGuid& Id, int32& Tries)
{
	TArray<uint8> Digits;
	const EVaultSaveStatus Status = WaitForBytes(Path, Digits, Tries);
	const FString Words =
	    FString::ConstructFromPtrSize(reinterpret_cast<const ANSICHAR*>(Digits.GetData()), Digits.Num());
	if (Status != EVaultSaveStatus::Loaded || !FGuid::ParseExact(Words, EGuidFormats::Digits, Id))
		Id.Invalidate();
	return Status;
}
} // namespace

bool FVaultSaveHeader::operator==(const FVaultSaveHeader& Other) const
{
	return Name.Equals(Other.Name) && Class == Other.Class && Level == Other.Level &&
	       Place.Equals(Other.Place) && Played == Other.Played;
}

bool VaultSave::IsAutomated(const TCHAR* CommandLine, bool bTesting)
{
	const TCHAR* Commands = FCString::Stristr(CommandLine, TEXT("ExecCmds="));
	return bTesting || (Commands && FCString::Stristr(Commands, TEXT("Automation ")));
}
FString VaultSave::Directory(const TCHAR* CommandLine, bool bTesting)
{
	FString Chosen;
	if (FParse::Value(CommandLine, TEXT("-SaveDir="), Chosen, false) && !Chosen.IsEmpty())
		return FPaths::ConvertRelativePathToFull(Chosen);
	if (IsAutomated(CommandLine, bTesting))
	{
		static const FString Launch = FGuid::NewGuid().ToString();
		return FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir() / TEXT("TestSaves") / Launch);
	}
	// A rough layout keeps things in its saves that no other launch can read.
	if (VaultRoughMine::IsOn(CommandLine))
		return FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir() / TEXT("Trial"));
	// Not the project's Saved folder, because packaging the game again can delete that.
	return FPaths::Combine(FPlatformProcess::UserSettingsDir(), TEXT("HollowVault"), TEXT("Saves"));
}
TArray<uint8> VaultSave::Encode(const FVaultSnapshot& Snapshot, FDateTime Played)
{
	TArray<uint8> File;
	FMemoryWriter Archive(File);
	uint32 Envelope[] = {SaveMagic, Version, 0, 0};
	static_assert(sizeof(Envelope) == SaveEnvelopeSize);
	Archive.Serialize(Envelope, SaveEnvelopeSize);

	// Reading and writing share their field lists, so writing needs a copy that it could change.
	FVaultSnapshot Copy = Snapshot;
	const auto& Character = Snapshot.Character;
	FVaultSaveHeader Header{Character.Name, Character.Class, Character.Experience.Level(),
	                        Snapshot.ReturnPointName, Played};
	FSaveFields Fields(Archive, Version);
	HeaderFields(Fields, Header);
	SnapshotFields(Fields, Copy);

	Envelope[2] = File.Num() - SaveEnvelopeSize;
	FMemory::Memcpy(File.GetData(), Envelope, SaveEnvelopeSize);
	Envelope[3] = SaveChecksum(File);
	FMemory::Memcpy(File.GetData(), Envelope, SaveEnvelopeSize);
	return File;
}
EVaultSaveStatus VaultSave::Decode(TConstArrayView<uint8> File, FVaultSnapshot& Snapshot)
{
	if (const auto Status = CheckEnvelope(File); Status != EVaultSaveStatus::Loaded)
		return Status;
	FMemoryReaderView Archive(File);
	Archive.Seek(SaveEnvelopeSize);
	FSaveFields Fields(Archive, SaveWord(File, 4));
	FVaultSaveHeader Header;
	FVaultSnapshot Read;
	HeaderFields(Fields, Header);
	SnapshotFields(Fields, Read);
	if (!Fields.IsGood() || !Fields.IsAtEnd())
		return EVaultSaveStatus::Damaged;
	Read.Character.Name = Header.Name;
	Read.Character.Class = Header.Class;
	Read.ReturnPointName = Header.Place;
	Snapshot = MoveTemp(Read);
	return EVaultSaveStatus::Loaded;
}
EVaultSaveStatus VaultSave::DecodeHeader(TConstArrayView<uint8> File, FVaultSaveHeader& Header)
{
	if (const auto Status = CheckEnvelope(File); Status != EVaultSaveStatus::Loaded)
		return Status;
	FMemoryReaderView Archive(File);
	Archive.Seek(SaveEnvelopeSize);
	FSaveFields Fields(Archive, SaveWord(File, 4));
	FVaultSaveHeader Read;
	HeaderFields(Fields, Read);
	if (!Fields.IsGood())
		return EVaultSaveStatus::Damaged;
	Header = MoveTemp(Read);
	return EVaultSaveStatus::Loaded;
}

FVaultSaveStore::FVaultSaveStore(FString InDirectory) : Folder(MoveTemp(InDirectory))
{
}
const FString& FVaultSaveStore::Directory() const
{
	return Folder;
}
FString FVaultSaveStore::CurrentPath(const FGuid& Id) const
{
	return Folder / Id.ToString() + TEXT(".save");
}
FString FVaultSaveStore::BackupPath(const FGuid& Id) const
{
	return Folder / Id.ToString() + TEXT(".backup");
}
FString FVaultSaveStore::FreshPath(const FGuid& Id) const
{
	return Folder / Id.ToString() + TEXT(".new");
}
FVaultLoad FVaultSaveStore::Read(const FGuid& Id) const
{
	int32 Tries = SaveTries;
	FSaveFile Save = ChooseSave(CurrentPath(Id), BackupPath(Id), ESavePart::Whole, Tries);
	if (Save.Status != EVaultSaveStatus::Loaded && Save.Status != EVaultSaveStatus::Recovered)
		return {Save.Status, {}, FDateTime(0), Id};
	return {Save.Status, MoveTemp(Save.Snapshot), Save.Header.Played, Id};
}
FString FVaultSaveStore::LastPlayedPath() const
{
	return Folder / TEXT("LastPlayed");
}
TArray<FVaultSaveEntry> FVaultSaveStore::List() const
{
	auto& Files = IFileManager::Get();
	TArray<FString> Names;
	for (const TCHAR* Kind : {TEXT("*.save"), TEXT("*.backup")})
		Files.FindFiles(Names, *(Folder / Kind), true, false);
	TSet<FGuid> Ids;
	for (const FString& Name : Names)
		if (FGuid Id; FGuid::ParseExact(FPaths::GetBaseFilename(Name), EGuidFormats::Digits, Id))
			Ids.Add(Id);
	Ids.Remove(FGuid());

	int32 Tries = SaveTries;
	FGuid Last;
	ReadRecord(LastPlayedPath(), Last, Tries);
	struct FListed
	{
		FVaultSaveEntry Entry;
		FDateTime Written;
	};
	TArray<FListed> Everyone;
	for (const FGuid& Id : Ids)
	{
		const FString Current = CurrentPath(Id), Backup = BackupPath(Id);
		FSaveFile Save = ChooseSave(Current, Backup, ESavePart::Header, Tries);
		if (Save.Status == EVaultSaveStatus::None)
			continue;
		// A file that cannot be opened does not say when it was played, but the disk does. A damaged one
		// still tells when a character with a good backup was played last.
		const bool bCurrent = Files.FileExists(*Current);
		FDateTime Written = Save.Header.Played;
		if (Save.Status != EVaultSaveStatus::Loaded &&
		    (bCurrent || Save.Status != EVaultSaveStatus::Recovered))
			Written = Files.GetTimeStamp(bCurrent ? *Current : *Backup);
		if (Save.Status != EVaultSaveStatus::Loaded && Save.Status != EVaultSaveStatus::Recovered)
			Save.Header.Played = Written;
		Everyone.Add({{Id, Save.Status, MoveTemp(Save.Header)}, Written});
	}
	Everyone.Sort([&Last](const FListed& Left, const FListed& Right) {
		if ((Left.Entry.Id == Last) != (Right.Entry.Id == Last))
			return Left.Entry.Id == Last;
		return Left.Written != Right.Written ? Left.Written > Right.Written : Left.Entry.Id < Right.Entry.Id;
	});
	TArray<FVaultSaveEntry> Entries;
	for (FListed& Listed : Everyone)
		Entries.Add(MoveTemp(Listed.Entry));
	return Entries;
}
FVaultLoad FVaultSaveStore::ReadLatest() const
{
	FGuid Id;
	int32 Tries = SaveTries;
	if (ReadRecord(LastPlayedPath(), Id, Tries) == EVaultSaveStatus::Unread)
		return {EVaultSaveStatus::Unread, {}};
	auto& Disk = FPlatformFileManager::Get().GetPlatformFile();
	const bool bRecorded =
	    Id.IsValid() && (Disk.FileExists(*CurrentPath(Id)) || Disk.FileExists(*BackupPath(Id)));
	if (!bRecorded)
	{
		const TArray<FVaultSaveEntry> Everyone = List();
		if (Everyone.IsEmpty())
			return {};
		Id = Everyone[0].Id;
	}
	FVaultLoad Last = Read(Id);
	Last.bRecorded = bRecorded;
	return Last;
}
bool FVaultSaveStore::Delete(const FGuid& Id)
{
	FGuid Last;
	int32 Tries = SaveTries;
	if (!Id.IsValid() || ReadRecord(LastPlayedPath(), Last, Tries) == EVaultSaveStatus::Unread)
		return false;
	// The unused file goes first, because nobody could find it once the others had gone. The record goes
	// before the saves, so it never names someone who is gone. The backup goes before the current save, or
	// it would bring the character back as they were before.
	return Remove(FreshPath(Id)) && (Last != Id || Remove(LastPlayedPath())) && Remove(BackupPath(Id)) &&
	       Remove(CurrentPath(Id));
}
bool FVaultSaveStore::SetLastPlayed(const FGuid& Id)
{
	// A stale record would bring back someone else, so it goes first. With none, or half of one, the times of
	// the saves decide, and those are right unless the clock is wrong.
	const FTCHARToUTF8 Digits(*Id.ToString(EGuidFormats::Digits));
	return Remove(LastPlayedPath()) &&
	       Put(LastPlayedPath(), {reinterpret_cast<const uint8*>(Digits.Get()), Digits.Length()});
}
bool FVaultSaveStore::Write(const FGuid& Id, const FVaultSnapshot& Snapshot)
{
	const TArray<uint8> Bytes = VaultSave::Encode(Snapshot, FDateTime::UtcNow());
	FVaultSnapshot Check;
	if (!Id.IsValid() || Bytes.Num() > SaveFileLimit ||
	    VaultSave::Decode(Bytes, Check) != EVaultSaveStatus::Loaded || Check != Snapshot)
		return false;

	const FString Current = CurrentPath(Id), Backup = BackupPath(Id);
	int32 NoTries = 0;
	const FSaveFile Now = ExamineSave(Current, ESavePart::Whole, NoTries),
	                Before = ExamineSave(Backup, ESavePart::Whole, NoTries);
	for (const FSaveFile* File : {&Now, &Before})
		if (File->Status == EVaultSaveStatus::TooNew || File->Status == EVaultSaveStatus::Unread)
			return false;

	const FString Fresh = FreshPath(Id);
	if (!Put(Fresh, Bytes))
		return false;
	// At every step one of the two readable files is good. Only a good save becomes the backup.
	if (Now.Status == EVaultSaveStatus::Loaded)
	{
		if (!Remove(Backup) || !Rename(Backup, Current))
			return false;
	}
	else if (!Remove(Current))
		return false;
	return Rename(Current, Fresh);
}
bool FVaultSaveStore::Put(const FString& Path, TConstArrayView<uint8> Bytes)
{
	auto& Disk = FPlatformFileManager::Get().GetPlatformFile();
	if (!Disk.CreateDirectoryTree(*FPaths::GetPath(Path)))
		return false;
	const TUniquePtr<IFileHandle> File(Disk.OpenWrite(*Path));
	return File && File->Write(Bytes.GetData(), Bytes.Num()) && File->Flush(true);
}
bool FVaultSaveStore::Remove(const FString& Path)
{
	auto& Disk = FPlatformFileManager::Get().GetPlatformFile();
	return !Disk.FileExists(*Path) || Disk.DeleteFile(*Path);
}
bool FVaultSaveStore::Rename(const FString& To, const FString& From)
{
	return FPlatformFileManager::Get().GetPlatformFile().MoveFile(*To, *From);
}
