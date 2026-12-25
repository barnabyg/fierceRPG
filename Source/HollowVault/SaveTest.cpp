#if WITH_DEV_AUTOMATION_TESTS
#include "VaultSave.h"
#include "VaultSavedGame.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include <limits>

namespace
{
using EStatus = EVaultSaveStatus;
using VaultSaved::FInterruptedStore;
using VaultSaved::Reseal;
using VaultSaved::WithVersion;

const FDateTime SampleDate(2026, 12, 24, 18, 30, 15);

// What Tests/Saves/Version1.save holds. That file may never change, and must always mean this. It stores 110
// and 120 as the largest health and stamina.
FVaultSnapshot SampleVersion1()
{
	FVaultSnapshot It;
	It.ReturnPointId = TEXT("Barrow.Belfry");
	It.ReturnPointName = TEXT("the Mourning Belfry");
	It.ReturnPoint = {4650, -1750.5, 90};
	It.ReturnYaw = -45;
	auto& Hero = It.Character;
	Hero.Name = TEXT("\u00c5sta");
	Hero.Class = TEXT("Fighter");
	Hero.Experience.Awards = {TEXT("Mural"), TEXT("Cistern.Hound")};
	Hero.Experience.XP = 150;
	Hero.Experience.Pending = 1;
	Hero.Attributes.Vigour = 1;
	Hero.Attributes.Endurance = 2;
	Hero.Discoveries = {TEXT("Smithy.Lesson"), TEXT("Edda.Rite")};
	// Older versions did not store this. It follows from Bryn's lesson.
	Hero.Adventures = {{TEXT("Namesake"), EVaultAdventureStatus::Active}};
	Hero.Pack.Owned = {{TEXT("Camp.Flask"), TEXT("Potion"), 3, {TEXT("Halvar.1"), TEXT("Halvar.2")}},
	                   {TEXT("Smithy.First"), TEXT("IronSword")},
	                   {TEXT("Watch.Shield"), TEXT("Shield")},
	                   {TEXT("Bryn.1"), TEXT("LeatherArmour")}};
	Hero.Pack.Equipped = TEXT("Smithy.First");
	Hero.Pack.OffHand = TEXT("Watch.Shield");
	Hero.Pack.Body = TEXT("Bryn.1");
	Hero.Pack.bDraw = true;
	Hero.Pack.Selected = 2;
	Hero.Pack.Marks = 17;
	Hero.Health = 64;
	Hero.Stamina = 12.5f;
	Hero.RecoveryDelay = .75f;
	Hero.bExhausted = true;
	Hero.bHasInteracted = true;
	auto& World = It.World;
	World.Taken = {TEXT("Barrow.Camp.Flask"), TEXT("Barrow.Watch.RoundShield")};
	World.Doors.Add(TEXT("Barrow.Camp.Door"), {false, 1, EVaultDoorMotion::Idle, -1});
	World.Doors.Add(TEXT("Hollowmere.Shop.Door"), {false, .25f, EVaultDoorMotion::Closing, 1});
	World.Doors.Add(TEXT("Barrow.Burial.Gate"), {true, 0, EVaultDoorMotion::Idle, 1});
	World.EnemyHealth = {{TEXT("Barrow.Cistern.Hound"), 0}, {TEXT("Barrow.Burial.Keeper"), 80}};
	World.Bodies.Add(TEXT("Barrow.Cistern.Hound"), {{3900, 60.25, 43}, 37.5f});
	World.Counters.Add(TEXT("Hollowmere.Shop.Counter"), {{{TEXT("Potion"), 0}, {TEXT("Dagger"), 2}}, 2});
	World.FloodLevels.Add(TEXT("Barrow.FloodedLock.Works"), EFloodLevel::Middle);
	World.Lifts.Add(TEXT("Barrow.Registry.Lift"), {200, true, true});
	World.Murals.Add(TEXT("Barrow.Mural.Puzzle"), {true, {EMark::Pine, EMark::Sun, EMark::Waves}});
	return It;
}

// What Tests/Saves/Version2.save holds.
FVaultSnapshot SampleVersion2()
{
	FVaultSnapshot It = SampleVersion1();
	It.Character.Attributes.Strength = 3;
	It.Character.GloveColour = TEXT("Moss");
	return It;
}

// What Tests/Saves/Version3.save holds.
FVaultSnapshot SampleVersion3()
{
	FVaultSnapshot It = SampleVersion2();
	It.Character.Skills = {TEXT("SecondWind"), TEXT("LongGuard")};
	return It;
}

// What Tests/Saves/Version4.save holds.
FVaultSnapshot SampleVersion4()
{
	FVaultSnapshot It = SampleVersion3();
	It.Character.Adventures = {{TEXT("Namesake"), EVaultAdventureStatus::Complete},
	                           {TEXT("WesternRoad"), EVaultAdventureStatus::Active}};
	return It;
}

FVaultSnapshot SampleWithMarks(int32 Marks)
{
	FVaultSnapshot It = SampleVersion4();
	It.Character.Pack.Marks = Marks;
	return It;
}

EStatus DecodeStatus(TConstArrayView<uint8> File)
{
	FVaultSnapshot Ignored;
	return VaultSave::Decode(File, Ignored);
}

TArray<uint8> LoadSample(FAutomationTestBase& Test, const TCHAR* Name)
{
	FString Samples;
	FParse::Value(FCommandLine::Get(), TEXT("-SaveSamples="), Samples, false);
	TArray<uint8> File;
	Test.TestTrue(FString(Name) + TEXT(" is there"),
	              FFileHelper::LoadFileToArray(File, *(Samples / Name), FILEREAD_Silent));
	return File;
}

void CheckFormat(FAutomationTestBase& Test)
{
	const FVaultSnapshot Sample = SampleVersion4();
	const TArray<uint8> File = VaultSave::Encode(Sample, SampleDate);
	FVaultSnapshot Read;
	Test.TestTrue(TEXT("A save loads"), VaultSave::Decode(File, Read) == EStatus::Loaded);
	Test.TestTrue(TEXT("A save round-trips without loss"), Read == Sample);
	Test.TestTrue(TEXT("So does a new character"), [] {
		FVaultSnapshot Back = SampleVersion4();
		return VaultSave::Decode(VaultSave::Encode({}, SampleDate), Back) == EStatus::Loaded &&
		       Back == FVaultSnapshot();
	}());

	FVaultSnapshot Unknown = Sample;
	Unknown.Character.GloveColour = TEXT("Glove.Gone");
	Test.TestTrue(TEXT("A glove colour from another version is kept"),
	              VaultSave::Decode(VaultSave::Encode(Unknown, SampleDate), Read) == EStatus::Loaded &&
	                  Read.Character.GloveColour == TEXT("Glove.Gone") && Read == Unknown);

	Unknown = Sample;
	Unknown.Character.Skills.Add(TEXT("Skill.Gone"));
	Test.TestTrue(TEXT("So is a skill"),
	              VaultSave::Decode(VaultSave::Encode(Unknown, SampleDate), Read) == EStatus::Loaded &&
	                  Read.Character.Skills.Contains(TEXT("Skill.Gone")) && Read == Unknown);

	Unknown = Sample;
	Unknown.Character.Adventures.Add(TEXT("Adventure.Gone"), EVaultAdventureStatus::Active);
	Test.TestTrue(TEXT("So is an adventure"),
	              VaultSave::Decode(VaultSave::Encode(Unknown, SampleDate), Read) == EStatus::Loaded &&
	                  Read.Character.Adventures.FindRef(TEXT("Adventure.Gone")) ==
	                      EVaultAdventureStatus::Active &&
	                  Read == Unknown);

	FVaultSnapshot Reordered = Sample;
	Reordered.Character.Adventures = {{TEXT("WesternRoad"), EVaultAdventureStatus::Active},
	                                  {TEXT("Namesake"), EVaultAdventureStatus::Complete}};
	Reordered.Character.Skills = {TEXT("LongGuard"), TEXT("SecondWind")};
	Reordered.Character.Discoveries = {TEXT("Edda.Rite"), TEXT("Smithy.Lesson")};
	Reordered.World.Taken = {TEXT("Barrow.Watch.RoundShield"), TEXT("Barrow.Camp.Flask")};
	Reordered.World.EnemyHealth = {{TEXT("Barrow.Burial.Keeper"), 80}, {TEXT("Barrow.Cistern.Hound"), 0}};
	Test.TestTrue(TEXT("Equal snapshots give equal files"), VaultSave::Encode(Reordered, SampleDate) == File);

	const FVaultSaveHeader Expected{TEXT("\u00c5sta"), TEXT("Fighter"), 2, TEXT("the Mourning Belfry"),
	                                SampleDate};
	FVaultSaveHeader Header;
	Test.TestTrue(TEXT("The header describes the character"),
	              VaultSave::DecodeHeader(File, Header) == EStatus::Loaded && Header == Expected);

	// Kept from each version, so a change that breaks old saves fails here.
	for (const auto& [Name, Held] : {std::pair(TEXT("Version1.save"), SampleVersion1()),
	                                 std::pair(TEXT("Version2.save"), SampleVersion2()),
	                                 std::pair(TEXT("Version3.save"), SampleVersion3()),
	                                 std::pair(TEXT("Version4.save"), SampleVersion4())})
	{
		const TArray<uint8> Old = LoadSample(Test, Name);
		Header = {};
		Read = {};
		Test.TestTrue(FString(Name) + TEXT(" loads"),
		              VaultSave::Decode(Old, Read) == EStatus::Loaded && Read == Held);
		Test.TestTrue(FString(Name) + TEXT(" has a good header"),
		              VaultSave::DecodeHeader(Old, Header) == EStatus::Loaded && Header == Expected);
	}
	// The next version's sample starts from this file. See docs/persistence.md.
	FFileHelper::SaveArrayToFile(File, *(VaultSave::Directory() / TEXT("Sample.save")));
}

// Versions 1 to 3 had no adventures. The Namesake is active only for a character who had Bryn's lesson.
void CheckOlderAdventures(FAutomationTestBase& Test)
{
	for (const TCHAR* Name : {TEXT("Version1.save"), TEXT("Version2.save"), TEXT("Version3.save")})
	{
		TArray<uint8> File = LoadSample(Test, Name);
		int32 At = 16;
		while (At + 13 <= File.Num() && FMemory::Memcmp(&File[At], "Smithy.Lesson", 13) != 0)
			++At;
		if (!Test.TestTrue(TEXT("The sample has the lesson"), At + 13 <= File.Num()))
			return;
		File[At + 12] = 'x';
		Reseal(File);
		FVaultSnapshot Read;
		Test.TestTrue(FString(Name) + TEXT(" without the lesson has started no adventure"),
		              VaultSave::Decode(File, Read) == EStatus::Loaded &&
		                  Read.Character.Adventures.IsEmpty());
	}
}

// Version 1 stored the largest health and stamina and allowed any number from 1.
void CheckVersion1Maxima(FAutomationTestBase& Test)
{
	const TArray<uint8> Sample = LoadSample(Test, TEXT("Version1.save"));
	// XP, unspent points, largest health and largest stamina, then health and stamina.
	const int32 Progress[] = {150, 1, 110, 120};
	const struct
	{
		int32 Health;
		float Stamina;
	} Condition = {64, 12.5f};
	auto Find = [&Sample](const void* Part, int32 Size) {
		for (int32 At = 16; At + Size <= Sample.Num(); ++At)
			if (FMemory::Memcmp(&Sample[At], Part, Size) == 0)
				return At;
		return static_cast<int32>(INDEX_NONE);
	};
	const int32 MaximaAt = Find(Progress, sizeof(Progress)) + 8, ConditionAt = Find(&Condition, 8);
	if (!Test.TestTrue(TEXT("The sample has its numbers"), MaximaAt > 16 && ConditionAt > 16))
		return;
	const struct
	{
		int32 Stored, Points, Maximum;
	} Cases[] = {{100, 0, 100}, {110, 1, 110}, {120, 2, 120},
	             {101, 1, 110}, {105, 1, 110}, {119, 2, 120},
	             {99, 0, 100},  {1, 0, 100},   {MAX_int32, 214748355, MAX_int32}};
	for (const auto& Case : Cases)
	{
		// The largest whole number that a float holds exactly without passing the maximum.
		const float Stamina = Case.Stored == MAX_int32 ? 2147483520.f : static_cast<float>(Case.Stored);
		TArray<uint8> File = Sample;
		FMemory::Memcpy(&File[MaximaAt], &Case.Stored, 4);
		FMemory::Memcpy(&File[MaximaAt + 4], &Case.Stored, 4);
		FMemory::Memcpy(&File[ConditionAt], &Case.Stored, 4);
		FMemory::Memcpy(&File[ConditionAt + 4], &Stamina, 4);
		VaultSaved::Reseal(File);
		const FString Where = FString::Printf(TEXT("A version 1 maximum of %d"), Case.Stored);
		FVaultSnapshot Read;
		Test.TestTrue(Where + TEXT(" loads"), VaultSave::Decode(File, Read) == EStatus::Loaded);
		const auto& Hero = Read.Character;
		Test.TestTrue(Where + TEXT(" becomes whole points"),
		              Hero.Attributes == FVaultAttributes{0, Case.Points, Case.Points} &&
		                  Hero.Attributes.MaxHealth() == Case.Maximum &&
		                  Hero.Attributes.MaxStamina() == Case.Maximum);
		Test.TestTrue(Where + TEXT(" keeps health, stamina and unspent points"),
		              Hero.Health == Case.Stored && Hero.Stamina == Stamina && Hero.Experience.Pending == 1);
		FVaultSnapshot Again;
		Test.TestTrue(Where + TEXT(" can be saved again"),
		              VaultSave::Decode(VaultSave::Encode(Read, SampleDate), Again) == EStatus::Loaded &&
		                  Again == Read);
	}
}

// Before level 4 existed XP stopped at 200, but later awards were still recorded.
void CheckCappedExperience(FAutomationTestBase& Test)
{
	// Awards as a file holds them: their number, then the size and letters of each.
	auto Stored = [](const TArray<const char*>& Awards) {
		TArray<uint8> Bytes;
		auto Add = [&Bytes](const void* From, int32 Size) {
			Bytes.Append(static_cast<const uint8*>(From), Size);
		};
		const int32 Count = Awards.Num();
		Add(&Count, 4);
		for (const char* Award : Awards)
		{
			const int32 Size = FCStringAnsi::Strlen(Award);
			Add(&Size, 4);
			Add(Award, Size);
		}
		return Bytes;
	};
	const TArray<uint8> Before = Stored({"Cistern.Hound", "Mural"});
	const TArray<const char*> Direct = {"Bridge.Sentinel", "Cistern.Hound", "Keeper", "Mural",
	                                    "Registry.InkMoth"};
	const TArray<const char*> BeforeKeeper = {"Armoury.Sentinel", "Belfry.Warden", "Bridge.Sentinel",
	                                          "Chapel.Shrine",    "Chapel.Wisp",   "Cistern.Hound",
	                                          "FloodedLock.Crab", "Mural",         "Registry.InkMoth"};
	TArray<const char*> Everything = BeforeKeeper;
	Everything.Add("Keeper");
	const struct
	{
		const TCHAR* What;
		TArray<const char*> Awards;
		int32 XP, Pending, LoadedXP, Level, LoadedPending;
	} Cases[] = {{TEXT("every award, points spent"), Everything, 200, 0, 440, 4, 1},
	             {TEXT("every award, points waiting"), Everything, 200, 2, 440, 4, 3},
	             {TEXT("everything before the keeper"), BeforeKeeper, 200, 1, 340, 3, 1},
	             {TEXT("the direct route and the keeper"), Direct, 200, 2, 300, 3, 2},
	             {TEXT("exactly 200 earned"), {"Keeper", "Mural"}, 200, 2, 200, 3, 2},
	             {TEXT("awards that this build does not know"), {"Mural", "Other.Foe"}, 200, 2, 200, 3, 2},
	             {TEXT("below the old limit"), Everything, 199, 1, 199, 2, 1},
	             {TEXT("already in full"), Everything, 440, 3, 440, 4, 3},
	             {TEXT("as many points as fit"), Everything, 200, MAX_int32, 440, 4, MAX_int32},
	             {TEXT("far more XP than the game gives"), Everything, MAX_int32, 0, MAX_int32, 6, 0}};
	for (const TCHAR* Name : {TEXT("Version1.save"), TEXT("Version2.save")})
	{
		const TArray<uint8> Sample = LoadSample(Test, Name);
		int32 At = 16;
		while (At + Before.Num() + 8 <= Sample.Num() &&
		       FMemory::Memcmp(&Sample[At], Before.GetData(), Before.Num()) != 0)
			++At;
		if (!Test.TestTrue(TEXT("The sample has its awards"), At + Before.Num() + 8 <= Sample.Num()))
			return;
		for (const auto& Case : Cases)
		{
			TArray<uint8> File(Sample.GetData(), At);
			File.Append(Stored(Case.Awards));
			File.Append(reinterpret_cast<const uint8*>(&Case.XP), 4);
			File.Append(reinterpret_cast<const uint8*>(&Case.Pending), 4);
			const int32 Rest = At + Before.Num() + 8;
			File.Append(&Sample[Rest], Sample.Num() - Rest);
			Reseal(File);
			const FString Where = FString(Name) + TEXT(" with ") + Case.What;
			FVaultSnapshot Read, Again;
			Test.TestTrue(Where + TEXT(" loads"), VaultSave::Decode(File, Read) == EStatus::Loaded);
			const auto& Found = Read.Character.Experience;
			Test.TestEqual(Where + TEXT(": XP"), Found.XP, Case.LoadedXP);
			Test.TestEqual(Where + TEXT(": level"), Found.Level(), Case.Level);
			Test.TestEqual(Where + TEXT(": points"), Found.Pending, Case.LoadedPending);
			Test.TestEqual(Where + TEXT(": awards"), Found.Awards.Num(), Case.Awards.Num());
			Test.TestTrue(Where + TEXT(" is the same after another save"),
			              VaultSave::Decode(VaultSave::Encode(Read, SampleDate), Again) == EStatus::Loaded &&
			                  Again == Read);
		}
	}
}

void CheckDamage(FAutomationTestBase& Test)
{
	const TArray<uint8> File = VaultSave::Encode(SampleVersion4(), SampleDate);
	int32 Accepted = 0;
	for (int32 Size = 0; Size < File.Num(); ++Size)
	{
		TArray<uint8> Short(File.GetData(), Size);
		Accepted += DecodeStatus(Short) != EStatus::Damaged;
		// The same cut with a true checksum leaves only the fields to notice it.
		if (Size < 16)
			continue;
		Reseal(Short);
		Accepted += DecodeStatus(Short) != EStatus::Damaged;
	}
	Test.TestEqual(TEXT("No cut file loads"), Accepted, 0);
	for (int32 Index = 0; Index < File.Num(); ++Index)
	{
		TArray<uint8> Flipped = File;
		Flipped[Index] ^= 0x10;
		Accepted += DecodeStatus(Flipped) != EStatus::Damaged;
	}
	Test.TestEqual(TEXT("No altered file loads"), Accepted, 0);
	TArray<uint8> Longer = File;
	Longer.Add(0);
	Reseal(Longer);
	Test.TestTrue(TEXT("Nothing may follow the last field"), DecodeStatus(Longer) == EStatus::Damaged);

	Test.TestTrue(TEXT("A later version is recognised"),
	              DecodeStatus(WithVersion(File, VaultSave::Version + 1)) == EStatus::TooNew &&
	                  DecodeStatus(WithVersion(File, MAX_uint32)) == EStatus::TooNew);
	Test.TestTrue(TEXT("There is no version 0"), DecodeStatus(WithVersion(File, 0)) == EStatus::Damaged);

	// Files with a true checksum but altered contents. A file that still loads must hold a snapshot that
	// could be saved.
	int32 Unsound = 0;
	auto Try = [&](TArray<uint8> Altered) {
		Reseal(Altered);
		FVaultSnapshot Read = SampleVersion4();
		if (VaultSave::Decode(Altered, Read) == EStatus::Loaded)
			Unsound += DecodeStatus(VaultSave::Encode(Read, SampleDate)) != EStatus::Loaded;
		else
			Unsound += Read != SampleVersion4();
	};
	for (int32 Index = 16; Index < File.Num(); ++Index)
	{
		for (const int32 Byte : {0, 1, 0x7f, 0x80, 0xff})
		{
			TArray<uint8> Altered = File;
			Altered[Index] = static_cast<uint8>(Byte);
			Try(Altered);
		}
		for (const int32 Word : {MAX_int32, MIN_int32, -1, 0x7fc00000})
		{
			TArray<uint8> Altered = File;
			FMemory::Memcpy(&Altered[Index], &Word, FMath::Min(4, File.Num() - Index));
			Try(Altered);
		}
	}
	Test.TestEqual(TEXT("Altered contents are refused whole or make sense"), Unsound, 0);
}

void CheckValues(FAutomationTestBase& Test)
{
	using FShot = FVaultSnapshot;
	auto Refused = [&Test](const TCHAR* What, TFunctionRef<void(FShot&)> Change) {
		FShot Wrong = SampleVersion4();
		Change(Wrong);
		FShot Read = SampleVersion4();
		Test.TestTrue(What,
		              VaultSave::Decode(VaultSave::Encode(Wrong, SampleDate), Read) == EStatus::Damaged &&
		                  Read == SampleVersion4());
	};
	const float Nan = std::numeric_limits<float>::quiet_NaN();
	const FName Door(TEXT("Barrow.Camp.Door")), Hound(TEXT("Barrow.Cistern.Hound")),
	    Lift(TEXT("Barrow.Registry.Lift")), Works(TEXT("Barrow.FloodedLock.Works")),
	    Mural(TEXT("Barrow.Mural.Puzzle")), Shop(TEXT("Hollowmere.Shop.Counter"));
	Refused(TEXT("Return point"), [=](FShot& It) { It.ReturnPoint.Y = Nan; });
	Refused(TEXT("Distant return point"), [](FShot& It) { It.ReturnPoint.X = 1e30; });
	Refused(TEXT("Return facing"), [](FShot& It) { It.ReturnYaw = std::numeric_limits<float>::infinity(); });
	Refused(TEXT("Long name"), [](FShot& It) { It.Character.Name = FString::ChrN(600, TEXT('a')); });
	Refused(TEXT("Negative XP"), [](FShot& It) { It.Character.Experience.XP = -1; });
	Refused(TEXT("Negative Strength"), [](FShot& It) { It.Character.Attributes.Strength = -1; });
	Refused(TEXT("Negative Vigour"), [](FShot& It) { It.Character.Attributes.Vigour = -1; });
	Refused(TEXT("Negative Endurance"), [](FShot& It) { It.Character.Attributes.Endurance = -1; });
	Refused(TEXT("No health"), [](FShot& It) { It.Character.Health = 0; });
	Refused(TEXT("Too much health"), [](FShot& It) { It.Character.Health = 111; });
	Refused(TEXT("Stamina"), [=](FShot& It) { It.Character.Stamina = Nan; });
	Refused(TEXT("Recovery delay"), [](FShot& It) { It.Character.RecoveryDelay = -1; });
	Refused(TEXT("Nameless skill"), [](FShot& It) { It.Character.Skills.Add(NAME_None); });
	Refused(TEXT("Nameless adventure"),
	        [](FShot& It) { It.Character.Adventures.Add(NAME_None, EVaultAdventureStatus::Active); });
	Refused(TEXT("Adventure status"), [](FShot& It) {
		It.Character.Adventures[TEXT("Namesake")] = static_cast<EVaultAdventureStatus>(4);
	});
	Refused(TEXT("Marks"), [](FShot& It) { It.Character.Pack.Marks = -5; });
	Refused(TEXT("Quantity"), [](FShot& It) { It.Character.Pack.Owned[0].Quantity = 0; });
	Refused(TEXT("Nameless item"), [](FShot& It) { It.Character.Pack.Owned[0].Item = NAME_None; });
	Refused(TEXT("Nameless pickup"), [](FShot& It) { It.World.Taken.Add(NAME_None); });
	Refused(TEXT("Door progress"), [=](FShot& It) { It.World.Doors[Door].Progress = 1.5f; });
	Refused(TEXT("Door motion"),
	        [=](FShot& It) { It.World.Doors[Door].Motion = static_cast<EVaultDoorMotion>(3); });
	Refused(TEXT("Enemy health"), [=](FShot& It) { It.World.EnemyHealth[Hound] = -1; });
	Refused(TEXT("Body"), [=](FShot& It) { It.World.Bodies[Hound].Location.Z = Nan; });
	Refused(TEXT("Stock"), [=](FShot& It) { It.World.Counters[Shop].Quantities[TEXT("Potion")] = -1; });
	Refused(TEXT("Purchases"), [=](FShot& It) { It.World.Counters[Shop].Purchased = -1; });
	Refused(TEXT("Flood level"),
	        [=](FShot& It) { It.World.FloodLevels[Works] = static_cast<EFloodLevel>(3); });
	Refused(TEXT("Lift height"), [=](FShot& It) { It.World.Lifts[Lift].Height = -10; });
	Refused(TEXT("Mark"), [=](FShot& It) { It.World.Murals[Mural].Marks[1] = static_cast<EMark>(4); });

	// Turn one door's name into the other's.
	FVaultSnapshot Pair;
	Pair.World.Doors.Add(TEXT("Test.A"));
	Pair.World.Doors.Add(TEXT("Test.B"));
	TArray<uint8> File = VaultSave::Encode(Pair, SampleDate);
	int32 At = 0;
	while (FMemory::Memcmp(&File[At], "Test.B", 6) != 0)
		++At;
	File[At + 5] = 'A';
	Reseal(File);
	Test.TestTrue(TEXT("An object cannot be listed twice"), DecodeStatus(File) == EStatus::Damaged);
}

class FStoreCheck
{
public:
	explicit FStoreCheck(FAutomationTestBase& InTest) : Test(InTest)
	{
	}
	void Run()
	{
		CheckRotation();
		CheckDamagedFiles();
		CheckLaterVersion();
		CheckBusyFiles();
		CheckInterruption();
		CheckLastPlayed();
	}

private:
	void CheckRotation()
	{
		const FGuid Id = FGuid::NewGuid(), Other = FGuid::NewGuid();
		Holds(TEXT("An unknown character has no save"), Id, EStatus::None);
		Test.TestTrue(TEXT("Write"), Store.Write(Id, SampleWithMarks(1)));
		Holds(TEXT("A save reads back"), Id, EStatus::Loaded, 1);
		Holds(TEXT("Another character has no save"), Other, EStatus::None);
		Test.TestTrue(TEXT("Write again"), Store.Write(Id, SampleWithMarks(2)));
		Holds(TEXT("The latest save reads back"), Id, EStatus::Loaded, 2);
		Test.TestFalse(TEXT("The file name does not give the character away"),
		               Store.CurrentPath(Id).Contains(SampleVersion4().Character.Name));

		FVaultSnapshot Broken = SampleWithMarks(3);
		Broken.Character.Stamina = std::numeric_limits<float>::quiet_NaN();
		Test.TestFalse(TEXT("A snapshot that could not load again is not written"), Store.Write(Id, Broken));
		Holds(TEXT("The save stays"), Id, EStatus::Loaded, 2);
		IFileManager::Get().Delete(*Store.CurrentPath(Id));
		Holds(TEXT("The backup is the save before"), Id, EStatus::Recovered, 1);
	}
	void CheckDamagedFiles()
	{
		const FGuid Id = Saved({1, 2});
		Spoil(Store.CurrentPath(Id));
		Holds(TEXT("A damaged save falls back"), Id, EStatus::Recovered, 1);
		Test.TestTrue(TEXT("Write over damage"), Store.Write(Id, SampleWithMarks(3)));
		Holds(TEXT("The new save loads"), Id, EStatus::Loaded, 3);
		Spoil(Store.CurrentPath(Id));
		Holds(TEXT("The damaged save did not replace the backup"), Id, EStatus::Recovered, 1);

		Spoil(Store.BackupPath(Id));
		const auto Current = Bytes(Store.CurrentPath(Id)), Backup = Bytes(Store.BackupPath(Id));
		Holds(TEXT("Two damaged files are reported"), Id, EStatus::Damaged);
		Test.TestTrue(TEXT("Damaged files stay in place"),
		              Bytes(Store.CurrentPath(Id)) == Current && Bytes(Store.BackupPath(Id)) == Backup);
		Test.TestTrue(TEXT("Write over two damaged files"), Store.Write(Id, SampleWithMarks(4)));
		Holds(TEXT("The character can go on"), Id, EStatus::Loaded, 4);

		const FGuid Single = Saved({1});
		Place(Store.CurrentPath(Single), {});
		Holds(TEXT("An empty file is damaged"), Single, EStatus::Damaged);
		Test.TestTrue(TEXT("Write over an empty file"), Store.Write(Single, SampleWithMarks(2)));
		Holds(TEXT("An empty file can be replaced"), Single, EStatus::Loaded, 2);
	}
	void CheckLaterVersion()
	{
		const FGuid Id = Saved({1, 2});
		const FString Current = Store.CurrentPath(Id), Backup = Store.BackupPath(Id);
		const auto Later = WithVersion(Bytes(Current), VaultSave::Version + 1);
		const auto Before = Bytes(Backup);
		Place(Current, Later);
		Holds(TEXT("A save from a later version is refused"), Id, EStatus::TooNew);
		Test.TestFalse(TEXT("It cannot be written over"), Store.Write(Id, SampleWithMarks(3)));
		Test.TestTrue(TEXT("Its files are untouched"), Bytes(Current) == Later && Bytes(Backup) == Before);

		Place(Backup, Later);
		Spoil(Current);
		const auto Damaged = Bytes(Current);
		Holds(TEXT("A backup from a later version is refused too"), Id, EStatus::TooNew);
		Test.TestFalse(TEXT("Nor can that be written over"), Store.Write(Id, SampleWithMarks(3)));
		Test.TestTrue(TEXT("Those files are untouched"), Bytes(Current) == Damaged && Bytes(Backup) == Later);
	}
	// Another program has a file open, so nothing is known about it.
	void CheckBusyFiles()
	{
		const FGuid Id = Saved({1, 2});
		const FString Current = Store.CurrentPath(Id), Backup = Store.BackupPath(Id);
		const auto Good = Bytes(Current), Before = Bytes(Backup);
		auto Held = VaultSaved::Hold(Current);
		Holds(TEXT("A busy save is not damaged"), Id, EStatus::Unread);
		Test.TestFalse(TEXT("It cannot be written over"), Store.Write(Id, SampleWithMarks(3)));
		Held.Reset();
		Test.TestTrue(TEXT("Both files are untouched"), Bytes(Current) == Good && Bytes(Backup) == Before);
		Holds(TEXT("It loads later"), Id, EStatus::Loaded, 2);

		Held = VaultSaved::Hold(Backup);
		Holds(TEXT("A busy backup does not matter to a good save"), Id, EStatus::Loaded, 2);
		Spoil(Current);
		Holds(TEXT("But it may be good, so it is not damaged either"), Id, EStatus::Unread);
		Held.Reset();
		Holds(TEXT("The backup loads later"), Id, EStatus::Recovered, 1);
	}
	// Whatever step fails, the character has the save from before or the new one, and can save again.
	void CheckInterruption()
	{
		struct FStart
		{
			const TCHAR* Name;
			TArray<int32> Writes;
			bool bSpoil;
			bool bDelete;
			int32 Held;
		};
		const FStart Starts[] = {{TEXT("first save"), {}, false, false, 0},
		                         {TEXT("second save"), {1}, false, false, 1},
		                         {TEXT("later save"), {1, 2}, false, false, 2},
		                         {TEXT("damaged save"), {1, 2}, true, false, 1},
		                         {TEXT("missing save"), {1, 2}, false, true, 1}};
		for (const auto& Start : Starts)
		{
			bool bFinished = false;
			int32 Step = 0;
			for (; !bFinished && Step < 20; ++Step)
			{
				const FGuid Id = Saved(Start.Writes);
				if (Start.bSpoil)
					Spoil(Store.CurrentPath(Id));
				if (Start.bDelete)
					IFileManager::Get().Delete(*Store.CurrentPath(Id));
				bFinished = FInterruptedStore(Step).Write(Id, SampleWithMarks(9));
				const auto Found = Store.Read(Id);
				const int32 Marks = Found.Snapshot.Character.Pack.Marks;
				const FString Where = FString::Printf(TEXT("%s, step %d"), Start.Name, Step);
				if (bFinished)
					Test.TestTrue(Where, Found.Status == EStatus::Loaded && Marks == 9);
				else if (Start.Held == 0)
					Test.TestTrue(Where, Found.Status == EStatus::None);
				else
					Test.TestTrue(Where,
					              (Found.Status == EStatus::Loaded || Found.Status == EStatus::Recovered) &&
					                  Found.Snapshot == SampleWithMarks(Start.Held));
				Test.TestTrue(Where + TEXT(", write again"), Store.Write(Id, SampleWithMarks(10)));
				Holds(*(Where + TEXT(", read again")), Id, EStatus::Loaded, 10);
			}
			Test.TestTrue(TEXT("Several steps were interrupted"), bFinished && Step > 2);
		}
	}

	// The record decides who carries on. The clock counts only without a good one.
	void CheckLastPlayed()
	{
		const FGuid Early = Saved({1}), Late = Saved({2}), Nobody = FGuid::NewGuid();
		const FString Record = Store.LastPlayedPath();
		Place(Store.CurrentPath(Late),
		      VaultSave::Encode(SampleWithMarks(2), FDateTime::UtcNow() + FTimespan::FromDays(400)));
		// The running game recorded its own character here.
		Test.TestTrue(TEXT("Remove the game's record"), IFileManager::Get().Delete(*Record));
		CarriesOn(TEXT("Without a record the latest time decides"), Late, false);
		Test.TestTrue(TEXT("Record the other"), Store.SetLastPlayed(Early));
		CarriesOn(TEXT("The record outweighs the clock"), Early, true);

		Test.TestTrue(TEXT("Record a character without files"), Store.SetLastPlayed(Nobody));
		CarriesOn(TEXT("A record of nobody does not count"), Late, false);
		for (const char* Words : {"", "nonsense", "00000000000000000000000000000000"})
		{
			Place(Record, TArray<uint8>(reinterpret_cast<const uint8*>(Words), FCStringAnsi::Strlen(Words)));
			CarriesOn(TEXT("Nor does a damaged one"), Late, false);
		}

		Test.TestTrue(TEXT("Record again"), Store.SetLastPlayed(Early));
		auto Held = VaultSaved::Hold(Record);
		Test.TestTrue(TEXT("A busy record does not hand over to the clock"),
		              Store.ReadLatest().Status == EStatus::Unread);
		Test.TestFalse(TEXT("A stale record is reported"), Store.SetLastPlayed(Late));
		Held.Reset();
		CarriesOn(TEXT("Nothing changed"), Early, true);

		// Once the old record is gone, half a new one leaves the choice to the clock.
		Test.TestFalse(TEXT("Lose power"), FInterruptedStore(1).SetLastPlayed(Early));
		CarriesOn(TEXT("Half a record does not count"), Late, false);
	}
	void CarriesOn(const TCHAR* What, const FGuid& Id, bool bRecorded) const
	{
		const auto Last = Store.ReadLatest();
		Test.TestEqual(What, Last.Id, Id);
		Test.TestEqual(What, static_cast<int32>(Last.Status), static_cast<int32>(EStatus::Loaded));
		Test.TestEqual(What, Last.bRecorded, bRecorded);
	}

	FGuid Saved(const TArray<int32>& Writes)
	{
		const FGuid Id = FGuid::NewGuid();
		for (const int32 Marks : Writes)
			Test.TestTrue(TEXT("Prepare a save"), Store.Write(Id, SampleWithMarks(Marks)));
		return Id;
	}
	void Holds(const TCHAR* What, const FGuid& Id, EStatus Status, int32 Marks = 0) const
	{
		const auto Found = Store.Read(Id);
		Test.TestEqual(What, static_cast<int32>(Found.Status), static_cast<int32>(Status));
		Test.TestTrue(What, Found.Snapshot == (Marks ? SampleWithMarks(Marks) : FVaultSnapshot()));
	}
	TArray<uint8> Bytes(const FString& Path) const
	{
		TArray<uint8> Contents;
		Test.TestTrue(*(TEXT("Read ") + Path), FFileHelper::LoadFileToArray(Contents, *Path));
		return Contents;
	}
	void Place(const FString& Path, const TArray<uint8>& Contents) const
	{
		Test.TestTrue(*(TEXT("Write ") + Path), FFileHelper::SaveArrayToFile(Contents, *Path));
	}
	void Spoil(const FString& Path) const
	{
		auto Contents = Bytes(Path);
		Contents[Contents.Num() / 2] ^= 0xff;
		Place(Path, Contents);
	}

	FAutomationTestBase& Test;
	FVaultSaveStore Store;
};
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSaveFilesTest, "HollowVault.SaveFiles",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSaveFilesTest::RunTest(const FString&)
{
	const FString Local = VaultSave::Directory(TEXT("-game -ExecCmds=\"Scalability 3\""), false);
	TestTrue(TEXT("Saves go to the player's local app data"),
	         Local == FString(FPlatformProcess::UserSettingsDir()) / TEXT("HollowVault/Saves") &&
	             !FPaths::IsUnderDirectory(Local, FPaths::ProjectDir()));
	const FString Saved = FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir());
	const FString Running = VaultSave::Directory(TEXT("-game"));
	const FString Requested = VaultSave::Directory(
	    TEXT("-game \"-ExecCmds=Scalability 3,automation RunTests HollowVault\""), false);
	TestTrue(TEXT("A running test never uses the player's folder"), FPaths::IsUnderDirectory(Running, Saved));
	TestEqual(TEXT("Nor does a launch that is about to run one"), Requested, Running);
	TestEqual(TEXT("A launch option moves them"),
	          VaultSave::Directory(TEXT("-game -SaveDir=\"C:/My saves\" -windowed")),
	          FString(TEXT("C:/My saves")));
	CheckFormat(*this);
	CheckOlderAdventures(*this);
	CheckVersion1Maxima(*this);
	CheckCappedExperience(*this);
	CheckDamage(*this);
	CheckValues(*this);
	FStoreCheck(*this).Run();
	return !HasAnyErrors();
}
#endif
