#include "VaultHouse.h"
#include "VaultBones.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultDoor.h"
#include "VaultGameMode.h"
#include "VaultHouseAdventure.h"
#include "VaultHouseLamp.h"
#include "VaultHouseStory.h"
#include "VaultMine.h"
#include "VaultMineAdventure.h"
#include "VaultMineThings.h"
#include "VaultOrm.h"
#include "VaultPickup.h"
#include "VaultShade.h"
#include "VaultStableId.h"
#include "VaultVillageArt.h"
#include "VaultVitality.h"
#include "Components/PointLightComponent.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"

namespace
{
const FVaultLanding AtFrontDoor{TEXT("House.Door"), VaultHouse::Outside, 90, TEXT("the old house")};

FVaultDungeon HouseCheckpoints()
{
	return {{{TEXT("House.Hall"), VaultHouse::At(450, 90), 90, TEXT("the hall of the old house"),
	          [](const AVaultCharacter& Hero) { return !VaultHouse::HasAnswered(Hero); }},
	         {TEXT("House.Gallery"), VaultHouse::At(225, 1275, VaultHouse::Upstairs), -90,
	          TEXT("the servants' stair"),
	          [](const AVaultCharacter& Hero) { return !VaultHouse::HasAnswered(Hero); }},
	         VaultHouse::OrmBeaten(),
	         VaultHouse::Answered(true),
	         VaultHouse::Answered(false)}};
}

template <typename T>
T& HouseFoe(UWorld& World, FName Id, FVector Floor, double Yaw, const FBox& Room, int32 XP,
            const TCHAR* Label, int32 Health)
{
	auto* Enemy = World.SpawnActor<T>(Floor, FRotator(0, Yaw, 0));
	if constexpr (!std::is_same_v<T, AVaultOrm>)
		Enemy->Haunt(Room);
	UVaultStableId::Assign(*Enemy, Id);
	auto* Life = Enemy->template FindComponentByClass<UVaultVitality>();
	Life->RewardSource = Id;
	Life->RewardXP = XP;
	Life->Label = Label;
	Life->Health = Health;
	return *Enemy;
}
} // namespace

const FVaultLanding& VaultHouse::OrmBeaten()
{
	static const FVaultLanding Landing{TEXT("House.Study"), At(-140, 940, Upstairs), 180, TEXT("Orm's study"),
	                                   [](const AVaultCharacter& Hero) {
		                                   return !HasAnswered(Hero) &&
		                                          Hero.Experience().Awards.Contains(VaultHouse::Orm);
	                                   }};
	return Landing;
}
const FVaultLanding& VaultHouse::Answered(bool bLit)
{
	// The story saves these. Nobody reaches one by walking.
	const auto Never = [](const AVaultCharacter&) { return false; };
	static const FVaultLanding Lit{TEXT("House.Lit"), At(-140, 940, Upstairs), 180, TEXT("Orm's study"),
	                               Never};
	static const FVaultLanding Kept{TEXT("House.Kept"), At(-140, 940, Upstairs), 180, TEXT("Orm's study"),
	                                Never};
	return bLit ? Lit : Kept;
}

void VaultHouse::Build(AVaultGameMode& Mode, const FVaultScenery& Scenery)
{
	auto& World = *Mode.GetWorld();
	Mode.Dungeons.Add(HouseCheckpoints());
	RaiseWalls(Scenery);
	Furnish(Scenery);

	static const TCHAR *BonesName = TEXT("Bones"), *ShadeName = TEXT("Shade");
	HouseFoe<AVaultBones>(World, HallBones, At(520, 900), -90, Rooms::Hall, 25, BonesName, 50);
	HouseFoe<AVaultShade>(World, DiningShade, At(1330, 640), -90, Rooms::Dining, 30, ShadeName, 40);
	HouseFoe<AVaultBones>(World, KitchenBones, At(1240, 1260), -90, Rooms::Kitchen, 25, BonesName, 50);
	HouseFoe<AVaultShade>(World, GalleryShade, At(660, 910, Upstairs), 180, Rooms::Gallery, 30, ShadeName,
	                      40);
	HouseFoe<AVaultBones>(World, GalleryBones, At(780, 1040, Upstairs), 180, Rooms::Gallery, 25, BonesName,
	                      50);
	HouseFoe<AVaultBones>(World, WestBones, At(1080, 2620, Below), -90, Rooms::Cellar, 25, BonesName, 50);
	HouseFoe<AVaultBones>(World, EastBones, At(1520, 2560, Below), -90, Rooms::Cellar, 25, BonesName, 50);
	auto& Servant = HouseFoe<AVaultBones>(World, VaultHouse::Steward, At(-760, 980, Upstairs), -20,
	                                      Rooms::Study, 0, TEXT("Steward's bones"), 50);
	Servant.Sleep();
	auto& Master = HouseFoe<AVaultOrm>(World, VaultHouse::Orm, At(-600, 760, Upstairs), 0, Rooms::Study, 150,
	                                   TEXT("The dark man"), 160);
	Master.Haunt(Rooms::Study, Servant);

	auto* Story = World.SpawnActor<AVaultHouseStory>();
	Story->Orm = &Master;
	Story->Eira = World.SpawnActor<AVaultEira>(At(1210, 610, Upstairs), FRotator(0, 118, 0));
	Story->Reunited = World.SpawnActor<AVaultEira>(At(-600, 700, Upstairs), FRotator::ZeroRotator);
	auto* Door = World.SpawnActor<AVaultDoor>(At(-15, 940, Upstairs), FRotator::ZeroRotator);
	Door->ConfigureHinge({LoadObject<UStaticMesh>(nullptr, TEXT("/Game/OrmsHouse/Gear/InnerDoor.InnerDoor")),
	                      {7, 116, 206},
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/OakSwing.OakSwing")),
	                      LoadObject<USoundWave>(nullptr, TEXT("/Game/Puzzle/OakLatch.OakLatch"))},
	                     TEXT("Locked. Someone in the house may have the key"));
	UVaultStableId::Assign(*Door, StudyDoor);
	Story->StudyDoor = Door;

	// Her candle on the sill, with the same light in the window outside, and the last one in the study.
	auto Candlelight = [&Scenery](FVector Foot, float Power, float Radius) {
		auto* Flame =
		    Scenery.SetPiece(TEXT("CandleFlame"), Foot, 0, FVector::OneVector, false, TEXT("OrmsHouse/Gear"));
		Flame->SetCastShadow(false);
		return TPair<UStaticMeshComponent*, UPointLightComponent*>(
		    Flame, Scenery.Light(Foot + FVector(0, 0, 9), {1, .6f, .28f}, Power, Radius));
	};
	const FVector Sill = At(1255, 494, Upstairs + 98);
	Scenery.SetPiece(TEXT("Candle"), Sill, 0, FVector::OneVector, false, TEXT("OrmsHouse/Gear"));
	const auto Inside = Candlelight(Sill, 3200, 800);
	Inside.Value->AddLocalOffset({0, 34, 10});
	const FVector Upper = FrontDoor + FVector(215, 14, 372);
	const auto Outdoors = Candlelight(Upper, 900, 420);
	Outdoors.Value->AddLocalOffset({0, -40, 14});
	auto* Pane =
	    Scenery.SetPiece(TEXT("FrontGlow"), FrontDoor, 0, FVector::OneVector, false, TEXT("OrmsHouse/Rooms"));
	for (USceneComponent* Part :
	     TArray<USceneComponent*>{Inside.Key, Inside.Value, Outdoors.Key, Outdoors.Value, Pane})
		Story->AddGlow(*Part);
	const auto Last = Candlelight(At(-600, 760, Upstairs + 62), 5200, 900);
	auto* Stick = Scenery.SetPiece(TEXT("Candle"), At(-600, 760, Upstairs + 62), 0, FVector::OneVector, false,
	                               TEXT("OrmsHouse/Gear"));
	for (USceneComponent* Part : TArray<USceneComponent*>{Last.Key, Last.Value, Stick})
	{
		Part->SetMobility(EComponentMobility::Movable);
		Story->AddLastLight(*Part);
	}

	// Nobody may light the study again until Orm has had his answer.
	auto Lamp = [&World](FVector Foot, const FBox& Room, TArray<FName> Keepers,
	                     EVaultHouseLamp Kind = EVaultHouseLamp::Stand) -> AVaultHouseLamp& {
		return AVaultHouseLamp::Place(World, Foot, Kind, Room, MoveTemp(Keepers));
	};
	for (const FVector& Foot : {At(740, 130), At(150, 1070)})
		Lamp(Foot, Rooms::Hall, {HallBones});
	for (const FVector& Foot : {At(1010, 90), At(1620, 720)})
		Lamp(Foot, Rooms::Dining, {DiningShade});
	Lamp(At(1655, 1165), Rooms::Kitchen, {KitchenBones}, EVaultHouseLamp::Hearth);
	Lamp(At(990, 1430), Rooms::Kitchen, {KitchenBones});
	for (const FVector& Foot : {At(390, 1120, Upstairs), At(840, 1110, Upstairs)})
		Lamp(Foot, Rooms::Gallery, {GalleryShade, GalleryBones});
	for (const FVector& Foot : {At(1400, 2150, Below), At(1010, 2720, Below)})
		Lamp(Foot, Rooms::Cellar, {WestBones, EastBones});
	for (const FVector& Foot : {At(-120, 1110, Upstairs), At(-830, 1110, Upstairs), At(-830, 390, Upstairs),
	                            At(-120, 390, Upstairs)})
	{
		auto& Stand = Lamp(Foot, Rooms::Study, {VaultHouse::Orm});
		Stand.bKeeps = false;
		Stand.Refusal = [](const AVaultCharacter& Hero) {
			return Hero.Experience().Awards.Contains(VaultHouse::Orm) && !HasAnswered(Hero)
			           ? FString(TEXT("Orm begs you to leave the lamps dark"))
			           : FString();
		};
	}
}

void VaultHouse::Furnish(const FVaultScenery& Scenery)
{
	auto& World = *Scenery.Room.GetWorld();
	auto Read = [&World](FVector Place, FVector Size, const TCHAR* Prompt, const TCHAR* Title,
	                     const TCHAR* Words) {
		AVaultMineThing::Place(World, Place, {Prompt, Title, Words}).Target({0, 0, 0}, Size);
	};
	auto Supply = [&World](const TCHAR* Id, FName Item, FVector Position, double Yaw = 0) {
		auto* Pickup = World.SpawnActor<AVaultPickup>(Position, FRotator(0, Yaw, 0));
		Pickup->Configure({Id, Item, 1});
		UVaultStableId::Assign(*Pickup, Id);
	};

	// The front door, and its back in the hall.
	AVaultMineThing::Place(World, FrontDoor,
	                       {TEXT("Open the door"),
	                        {},
	                        {},
	                        [](AVaultCharacter& Hero) { AVaultMineThing::Pass(Hero, At(450, 90), 90); },
	                        [](const AVaultCharacter& Hero) {
		                        return Hero.HasDiscovered(VaultHouseAdventure::Lead)
		                                   ? FString()
		                                   : FString(TEXT("Locked. Halvar at the shop may have the key"));
	                        }})
	    .Target({0, -14, 110}, {130, 12, 220});
	AVaultMineThing::Place(World, At(450, 6),
	                       {TEXT("Go out to the west road"),
	                        {},
	                        {},
	                        [](AVaultCharacter& Hero) { AVaultMineThing::Pass(Hero, Outside, -90); }})
	    .Guard({0, 0, 112}, {130, 12, 224});

	Read(
	    At(897, 560, 150), {8, 74, 84}, TEXT("Read the notice"), TEXT("Rule of the house"),
	    TEXT("\"No fire is to be lit in this house, and no lamp or candle, for any reason. Anyone who sees a "
	         "light must put it out. Nobody is to open Eira's door. Signed, Orm, master of the house.\""));
	Read(At(1315, 330, 84), {330, 90, 10}, TEXT("Look at the table"), TEXT("The table"),
	     TEXT("Two places are laid for dinner, one at the head of the table and one beside it with a small "
	          "cup. The plates are clean, and somebody has straightened the knives. Everything else in the "
	          "room is thick with dust."));
	Read(At(1065, 1000, 84), {60, 60, 12}, TEXT("Read the cook's diary"), TEXT("The cook's diary"),
	     TEXT("\"Forty days since the fire. The master still won't allow a flame, so we ate the turnips raw "
	          "again. He walks about all night calling for Eira. The stable boy was too cold to wake up this "
	          "morning. We could all leave, but then who would look after the master?\" There are no more "
	          "entries."));
	Read(At(620, 1166, Upstairs + 150), {104, 8, 124}, TEXT("Look at the portrait"), TEXT("The portrait"),
	     TEXT("A tall man in a dark coat stands with his hand on the shoulder of a fair-haired girl. She is "
	          "holding up a candle, and both of them are trying not to laugh. The plate underneath says "
	          "\"Orm and his daughter Eira\"."));
	Read(At(1160, 506, Upstairs + 150), {60, 12, 170}, TEXT("Look at the curtain"), TEXT("The curtain"),
	     TEXT("Only a black rag of this curtain is left on its rail. The wall above it is burned right up to "
	          "the ceiling. The fire must have started here, beside the candle."));

	Supply(TEXT("House.Dining.Candlesticks"), TEXT("SilverCandlesticks"), At(1630, 520, 96), 90);
	Supply(TEXT("House.Kitchen.Tonic"), TEXT("Potion"), At(1040, 905, 80));
	Supply(TEXT("House.Cellar.Sabre"), TEXT("OrmSabre"), At(928, 2365, Below + 112));
	Supply(TEXT("House.Cellar.Draught"), TEXT("RootDraught"), At(1300, 2600, Below + 112));
	AVaultMineThing::Place(
	    World, At(1640, 2720, Below + 52),
	    {TEXT("Take the letter from the toy chest"),
	     TEXT("A letter to Eira"),
	     UVaultInventory::FindItem(Letter)->Pages[0],
	     [](AVaultCharacter& Hero) {
		     if (Hero.FindComponentByClass<UVaultInventory>()->Collect({TEXT("House.Letter"), Letter, 1}))
			     Hero.Discover(FoundLetter);
	     },
	     {},
	     [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(FoundLetter); }})
	    .Guard({0, 0, -22}, {70, 90, 56});
}

VaultHouse::EStart VaultHouse::StartAskedFor(const TCHAR* CommandLine)
{
	FString Where;
	if (!FParse::Param(CommandLine, TEXT("House")) ||
	    !FParse::Value(CommandLine, TEXT("-HouseStart="), Where))
		return EStart::None;
	return Where == TEXT("Door") ? EStart::Door : Where == TEXT("Shop") ? EStart::Shop : EStart::Unknown;
}
bool VaultHouse::StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave)
{
	const EStart Where = StartAskedFor();
	if (Where == EStart::Unknown)
		UE_LOG(LogTemp, Error, TEXT("Use -HouseStart=Door or -HouseStart=Shop"));
	if (Where != EStart::Door && Where != EStart::Shop)
		return false;
	Start(Hero, Autosave, Where == EStart::Shop);
	return true;
}
void VaultHouse::Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromShop)
{
	// The character who starts the mine, once they have read the order to Aud and told the village.
	FVaultCharacterRecord Ready = VaultMine::Walker(Hero);
	static const TPair<FName, int32> Earned[] = {{VaultMine::PitOx, 70},
	                                             {VaultMine::FirstDelver, 40},
	                                             {VaultMine::Hakon, 160},
	                                             {VaultMine::TellingBryn, 40}};
	for (const auto& [Source, Amount] : Earned)
	{
		Ready.Experience.Awards.Add(Source);
		Ready.Experience.Gain(Amount);
	}
	Ready.Discoveries.Append(
	    {VaultMine::TookOrder, VaultMine::HeardHakon, VaultMine::OrderRead, VaultMine::ToldAud});
	Ready.Adventures[VaultMineAdventure::Id] = EVaultAdventureStatus::Complete;
	Ready.Adventures.Add(VaultHouseAdventure::Id, EVaultAdventureStatus::Active);
	Ready.Pack.Owned.Add({TEXT("Mine.Drift.Tonic"), TEXT("Potion"), 1});
	Ready.Pack.Owned.Add({TEXT("Mine.OxRoad.Draught"), TEXT("RootDraught"), 1});
	for (TActorIterator<AActor> Actor(Hero.GetWorld()); Actor; ++Actor)
	{
		const FName Id = UVaultStableId::Of(**Actor);
		if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
		    Life && Life->RewardXP && Ready.Experience.Awards.Contains(Id) && Life->Health > 0)
		{
			Life->Health = 0;
			Life->OnRestore.Broadcast(0);
		}
		if (auto* Pickup = Cast<AVaultPickup>(*Actor);
		    Pickup && (Id == TEXT("Mine.Drift.Tonic") || Id == TEXT("Mine.OxRoad.Draught")))
			Pickup->SetTaken(true);
	}
	if (!bFromShop)
	{
		Ready.Discoveries.Add(VaultHouseAdventure::Lead);
		Autosave.Start(Hero, Ready, AtFrontDoor);
		Hero.RestoreSnapshot(Hero.LastSnapshot());
		return;
	}
	Autosave.Start(Hero, Ready);
	Hero.SetActorLocationAndRotation({-2700, -1060, 392}, FRotator(0, -90, 0), false, nullptr,
	                                 ETeleportType::TeleportPhysics);
	Hero.GetController()->SetControlRotation({0, -90, 0});
}
