#pragma once
#include "CoreMinimal.h"

class AVaultCharacter;
class AVaultGameMode;
class FVaultAutosave;
struct FVaultLanding;
struct FVaultScenery;

// Orm's House, behind the front door by the level rest in the west road. Every name here is in saves, so it
// is permanent. See docs/persistence.md. VaultHouseStory tells the story, and docs/haunted-house.md is the
// outline.
namespace VaultHouse
{
// Discoveries.
inline const FName MetEira(TEXT("House.MetEira"));
inline const FName TookCandle(TEXT("House.TookCandle"));
inline const FName HeardOrm(TEXT("House.HeardOrm"));
inline const FName CandleLit(TEXT("House.CandleLit"));
inline const FName CandleKept(TEXT("House.CandleKept"));
inline const FName FoundLetter(TEXT("House.FoundLetter"));
inline const FName GaveLetter(TEXT("House.GaveLetter"));
inline const FName ToldHalvar(TEXT("House.ToldHalvar"));
// Items.
inline const FName Candle(TEXT("EiraCandle"));
inline const FName Letter(TEXT("HalvarLetter"));
// Awards. Each foe's is the same as its stable ID.
inline const FName HallBones(TEXT("House.Hall.Bones"));
inline const FName DiningShade(TEXT("House.Dining.Shade"));
inline const FName KitchenBones(TEXT("House.Kitchen.Bones"));
inline const FName GalleryShade(TEXT("House.Gallery.Shade"));
inline const FName GalleryBones(TEXT("House.Gallery.Bones"));
inline const FName WestBones(TEXT("House.Cellar.WestBones"));
inline const FName EastBones(TEXT("House.Cellar.EastBones"));
inline const FName Orm(TEXT("House.Study.Orm"));
// He rises when Orm calls him and falls when Orm does. He is worth no experience.
inline const FName Steward(TEXT("House.Study.Steward"));
inline const FName StudyDoor(TEXT("House.Gallery.StudyDoor"));

// The rooms are built under the hill, to the scale of docs/haunted-house.md. This is the south-west corner
// of the hall floor. Inside, X runs east and Y north.
inline const FVector Corner(-6200, 0, -1500);
inline FVector At(double X, double Y, double Z = 0)
{
	return Corner + FVector(X, Y, Z);
}
inline FBox Space(FVector Min, FVector Max)
{
	return {Corner + Min, Corner + Max};
}
// The storeys, above the hall floor.
inline constexpr double Upstairs = 360, Below = -320;
// Where a foe or a lamp counts as being in each room.
namespace Rooms
{
inline const FBox Hall = Space({0, 0, -10}, {900, 1170, 350});
inline const FBox Dining = Space({930, 0, -10}, {1700, 800, 335});
inline const FBox Kitchen = Space({930, 830, -10}, {1700, 1500, 335});
inline const FBox Gallery = Space({0, 800, Upstairs - 10}, {900, 1170, 720});
inline const FBox Eira = Space({930, 500, Upstairs - 10}, {1600, 1170, 700});
inline const FBox Study = Space({-930, 300, Upstairs - 10}, {-30, 1200, 700});
inline const FBox Cellar = Space({900, 2090, Below - 10}, {1700, 2800, -50});
} // namespace Rooms

// The front door, seen from the road, at the sill. Scripts/House draws the outside round it.
inline const FVector FrontDoor(-5750, -350, 876);
// Where the way out leaves somebody.
inline const FVector Outside(-5750, -440, 876);

bool HasAnswered(const AVaultCharacter& Hero);
// Where the game saves the moment Orm falls, and once the candle has been lit or put away.
const FVaultLanding& OrmBeaten();
const FVaultLanding& Answered(bool bLit);

// Add the house to a finished world, before play begins.
void Build(AVaultGameMode& Mode, const FVaultScenery& Scenery);

enum class EStart
{
	None,
	Door,
	Shop,
	Unknown
};
// Where -House -HouseStart=Door or Shop asks to start. It plays a trial character who has finished the
// first two adventures.
EStart StartAskedFor(const TCHAR* CommandLine = FCommandLine::Get());
bool StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave);
void Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromShop = false);

// The parts of Build.
void RaiseWalls(const FVaultScenery& Scenery);
void Furnish(const FVaultScenery& Scenery);
} // namespace VaultHouse
