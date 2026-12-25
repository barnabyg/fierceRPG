#pragma once
#include "CoreMinimal.h"

class AVaultCharacter;
class AVaultGameMode;
class FVaultAutosave;
struct FVaultLanding;
struct FVaultScenery;

// The rough layout of the Sealers' Mine, for walking through before anything in it is final. It exists only
// when the game starts with -RoughMine. See docs/sealers-mine/rough.md. Every name here is provisional, and
// none of them may reach a player's own save.
namespace VaultRoughMine
{
bool IsOn(const TCHAR* CommandLine = FCommandLine::Get());

// Discoveries.
inline const FName TookOrder(TEXT("Rough.Mine.TookOrder"));
inline const FName HeardHakon(TEXT("Rough.Mine.HeardHakon"));
inline const FName OrderRead(TEXT("Rough.Mine.OrderRead"));
inline const FName OrderBurned(TEXT("Rough.Mine.OrderBurned"));
inline const FName FoundSecond(TEXT("Rough.Mine.FoundSecond"));
inline const FName GaveSecond(TEXT("Rough.Mine.GaveSecond"));
inline const FName ToldAud(TEXT("Rough.Mine.ToldAud"));
inline const FName ToldNobody(TEXT("Rough.Mine.ToldNobody"));
inline const FName ToldBurned(TEXT("Rough.Mine.ToldBurned"));
inline const FName TookArmour(TEXT("Rough.Mine.TookArmour"));
// Items.
inline const FName Order(TEXT("RoughSealingOrder"));
inline const FName SecondOrder(TEXT("RoughSecondOrder"));
// Awards. Each foe's is the same as its stable ID.
inline const FName FirstDelver(TEXT("Rough.Mine.Stope.Delver"));
inline const FName PitOx(TEXT("Rough.Mine.OxRoad.PitOx"));
inline const FName NorthDelver(TEXT("Rough.Mine.OldWorkings.NorthDelver"));
inline const FName SouthDelver(TEXT("Rough.Mine.OldWorkings.SouthDelver"));
inline const FName Hakon(TEXT("Rough.Mine.DeepHeading.Hakon"));
inline const FName DayMarks(TEXT("Rough.Mine.DayMarks"));
inline const FName TellingBryn(TEXT("Rough.Mine.TellingBryn"));
// The cage between the Fall and the Winding Hall.
inline const FName Cage(TEXT("Rough.Mine.Cage"));

// Where the mine begins, just inside its doors.
inline const FVector Inside(-8000, -328, 1240);

// Where the game saves once the order has been read or burned.
const FVaultLanding& Answered(bool bRead);

// Add the mine to a finished world, before play begins.
void Build(AVaultGameMode& Mode, const FVaultScenery& Scenery);
// Play and save a character who is ready for the mine, at its doors or by Bryn's forge.
void Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromForge = false);
enum class EStart
{
	None,
	Doors,
	Forge,
	Unknown
};
// Where -RoughStart=Doors or -RoughStart=Forge asks to start. It means nothing without -RoughMine.
EStart StartAskedFor(const TCHAR* CommandLine = FCommandLine::Get());
// Start there if the launch asks for it. An unknown place is an error, and the title screen opens instead.
bool StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave);

// The parts of Build.
void DigRooms(const FVaultScenery& Scenery);
void Furnish(const FVaultScenery& Scenery);
} // namespace VaultRoughMine
