#pragma once
#include "CoreMinimal.h"

class AVaultCharacter;
class AVaultGameMode;
class FVaultAutosave;
struct FVaultCharacterRecord;
struct FVaultLanding;
struct FVaultScenery;

// The Sealers' Mine, behind the doors at the top of the west road. Every name here is in saves, so it is
// permanent. See docs/persistence.md. VaultMineStory tells the story, and docs/sealers-mine.md is the
// outline.
namespace VaultMine
{
// Whether the game started with -Mine, which plays a trial character who is ready for the mine.
bool IsOn(const TCHAR* CommandLine = FCommandLine::Get());

// Discoveries.
inline const FName TookOrder(TEXT("Mine.TookOrder"));
inline const FName HeardHakon(TEXT("Mine.HeardHakon"));
inline const FName OrderRead(TEXT("Mine.OrderRead"));
inline const FName OrderBurned(TEXT("Mine.OrderBurned"));
inline const FName FoundSecond(TEXT("Mine.FoundSecond"));
inline const FName GaveSecond(TEXT("Mine.GaveSecond"));
inline const FName ToldAud(TEXT("Mine.ToldAud"));
inline const FName ToldNobody(TEXT("Mine.ToldNobody"));
inline const FName ToldBurned(TEXT("Mine.ToldBurned"));
// Items.
inline const FName Order(TEXT("SealingOrder"));
inline const FName SecondOrder(TEXT("SecondOrder"));
// Awards. Each foe's is the same as its stable ID.
inline const FName FirstDelver(TEXT("Mine.Stope.Delver"));
inline const FName PitOx(TEXT("Mine.OxRoad.PitOx"));
inline const FName NorthDelver(TEXT("Mine.OldWorkings.NorthDelver"));
inline const FName SouthDelver(TEXT("Mine.OldWorkings.SouthDelver"));
inline const FName Hakon(TEXT("Mine.DeepHeading.Hakon"));
inline const FName DayMarks(TEXT("Mine.DayMarks"));
inline const FName TellingBryn(TEXT("Mine.TellingBryn"));
// The cage between the Fall and the Winding Hall.
inline const FName Cage(TEXT("Mine.WindingHall.Cage"));

// Where the mine begins, just inside its doors.
inline const FVector Inside(-8000, -328, 1240);

// Where the game saves once the order has been read or burned.
const FVaultLanding& Answered(bool bRead);

// Where the game saves the moment Hakon falls.
const FVaultLanding& HakonBeaten();

// Add the mine to a finished world, before play begins.
void Build(AVaultGameMode& Mode, const FVaultScenery& Scenery);
// A character who is ready for the mine. It also leaves the Barrow as they did.
FVaultCharacterRecord Walker(AVaultCharacter& Hero);
// Play and save a character who is ready for the mine, at its doors or by Bryn's forge.
void Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromForge = false);
enum class EStart
{
	None,
	Doors,
	Forge,
	Unknown
};
// Where -MineStart=Doors or -MineStart=Forge asks to start. It means nothing without -Mine.
EStart StartAskedFor(const TCHAR* CommandLine = FCommandLine::Get());
// Start there if the launch asks for it. An unknown place is an error, and the title screen opens instead.
bool StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave);

// The parts of Build.
void DigRooms(const FVaultScenery& Scenery);
void Furnish(const FVaultScenery& Scenery);
} // namespace VaultMine
