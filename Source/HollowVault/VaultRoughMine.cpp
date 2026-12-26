#include "VaultRoughMine.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultDoor.h"
#include "VaultGameMode.h"
#include "VaultDelver.h"
#include "VaultKeeper.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultPickup.h"
#include "VaultRoughStory.h"
#include "VaultRoughThings.h"
#include "VaultPitOx.h"
#include "VaultSmithy.h"
#include "VaultSpeaker.h"
#include "VaultMetaHuman.h"
#include "VaultStableId.h"
#include "VaultVillageArt.h"
#include "VaultVitality.h"
#include "VaultWestRoad.h"
#include "Camera/PlayerCameraManager.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Sound/SoundBase.h"

namespace
{
const FVaultLanding AtRoughDoors{
    TEXT("Rough.Mine.Doors"), {-7560, -330, 1497}, 180, TEXT("the doors of the old mine")};

bool HasAnswered(const AVaultCharacter& Hero)
{
	return Hero.HasDiscovered(VaultRoughMine::OrderRead) || Hero.HasDiscovered(VaultRoughMine::OrderBurned);
}
// The way down. Once the order has been answered for, the way home has checkpoints of its own.
FVaultDungeon RoughCheckpoints()
{
	const auto Before = [](const AVaultCharacter& Hero) { return !HasAnswered(Hero); };
	return {{{TEXT("Rough.Mine.Drift"), VaultRoughMine::Inside, 180, TEXT("the Drift"), Before},
	         {TEXT("Rough.Mine.OxRoad"), {-11900, 490, 440}, 180, TEXT("the Ox Road"), Before},
	         {TEXT("Rough.Mine.Fall"), {-9610, -1600, 120}, -90, TEXT("the Fall"), Before},
	         {TEXT("Rough.Mine.DeepHeading"),
	          {-9900, -3130, 0},
	          -90,
	          TEXT("the Deep Heading"),
	          [](const AVaultCharacter& Hero) {
		          return !HasAnswered(Hero) && Hero.Experience().Awards.Contains(VaultRoughMine::Hakon);
	          }}}};
}
FVaultDungeon RoughWayHome()
{
	return {{VaultRoughMine::Answered(true),
	         VaultRoughMine::Answered(false),
	         {TEXT("Rough.Mine.Fall.Home"),
	          {-9610, -1600, 120},
	          90,
	          TEXT("the Fall"),
	          // Aud burns it here, and that has already saved.
	          [](const AVaultCharacter& Hero) { return Hero.HasDiscovered(VaultRoughMine::OrderRead); }},
	         {TEXT("Rough.Mine.OxRoad.Home"), {-11900, 490, 440}, 0, TEXT("the Ox Road"), &HasAnswered},
	         {TEXT("Rough.Mine.Drift.Home"), VaultRoughMine::Inside, 0, TEXT("the Drift"), &HasAnswered}}};
}

// Quest and salvage items that only the rough mine has. The portraits and models are borrowed.
void AddRoughItems()
{
	auto Paper = [](FName Id, const TCHAR* Label, const TCHAR* Description, const TCHAR* Words) {
		FVaultItem Item;
		Item.Id = Id;
		Item.Label = Label;
		Item.bQuestItem = true;
		Item.Description = Description;
		Item.Portrait = TEXT("/Game/Supplies/PortraitPassengerRoll.PortraitPassengerRoll");
		Item.Mesh = TEXT("/Game/Supplies/PassengerRoll.PassengerRoll");
		Item.Pages = {Words};
		UVaultInventory::AddProvisionalItem(Item);
	};
	Paper(
	    VaultRoughMine::Order, TEXT("Sealing order"),
	    TEXT("The order that shut the mine and the barrow, signed by Aud."),
	    TEXT("Nine miners are buried under the hill, twelve people have drowned at the lock, and no bell has "
	         "been rung for any of them. Tonight the watch can hear knocking under the barrow floor. I "
	         "believe that it is our dead, trying to come back. Shut the doors of the barrow and the mine "
	         "before they can, and tell nobody that I was the one who asked. Signed, Aud, carver of names."));
	Paper(VaultRoughMine::SecondOrder, TEXT("Second order"),
	      TEXT("A second order, written by Aud. Nobody ever carried it out."),
	      TEXT("Open the doors of the mine. I was wrong about the knocking. It isn't the dead. It is the "
	           "signal that miners use when they are trapped, so they must still be alive down there. If "
	           "nobody will carry this order up the road for me, I will climb down the air shaft and dig "
	           "them out myself. Signed, Aud, carver of names."));
	auto Salvage = [](const TCHAR* Id, const TCHAR* Label, const TCHAR* Description) {
		FVaultItem Item;
		Item.Id = Id;
		Item.Label = Label;
		Item.BaseValue = 40;
		Item.Description = Description;
		Item.Portrait = TEXT("/Game/Supplies/PortraitFerryFitting.PortraitFerryFitting");
		Item.Mesh = TEXT("/Game/Supplies/FerryFitting.FerryFitting");
		UVaultInventory::AddProvisionalItem(Item);
	};
	Salvage(TEXT("RoughDrillSteels"), TEXT("Drill steels"),
	        TEXT("A roll of sharp steels. Halvar will buy them."));
	Salvage(TEXT("RoughBrassLamp"), TEXT("Brass lamp"),
	        TEXT("A miner's lamp, dry of oil. Halvar will buy it."));
	Salvage(TEXT("RoughOreSample"), TEXT("Ore sample"), TEXT("Heavy ore from the vein. Halvar will buy it."));
}

void PassRoughDoors(AVaultCharacter& Hero, const FVector& Floor, double Yaw)
{
	auto* Player = Hero.GetController<APlayerController>();
	if (!Player)
		return;
	Hero.GetCharacterMovement()->StopMovementImmediately();
	Hero.SetActorLocationAndRotation(Floor + FVector(0, 0, 92), FRotator(0, Yaw, 0), false, nullptr,
	                                 ETeleportType::TeleportPhysics);
	Player->SetControlRotation({0, Yaw, 0});
	// The doors open in the dark, because the hill behind them is still solid.
	if (Player->PlayerCameraManager)
		Player->PlayerCameraManager->StartCameraFade(1, 0, 1.1f, FLinearColor::Black);
	UGameplayStatics::PlaySound2D(&Hero,
	                              LoadObject<USoundBase>(nullptr, TEXT("/Game/Puzzle/OakSwing.OakSwing")));
}

template <typename T>
T& RoughFoe(UWorld& World, FName Id, FVector Position, double Yaw, int32 XP, const TCHAR* Label, int32 Health,
            UClass* Class = T::StaticClass())
{
	auto* Enemy = World.SpawnActor<T>(Class, Position, FRotator(0, Yaw, 0));
	UVaultStableId::Assign(*Enemy, Id);
	auto* Life = Enemy->template FindComponentByClass<UVaultVitality>();
	Life->RewardSource = Id;
	Life->RewardXP = XP;
	// A keeper takes its name and health from its form as play begins.
	if constexpr (std::is_base_of_v<AVaultKeeper, T>)
	{
		Enemy->Form.Label = Label;
		Enemy->Form.Health = Health;
	}
	else
	{
		Life->Label = Label;
		Life->Health = Health;
	}
	return *Enemy;
}
} // namespace

bool VaultRoughMine::IsOn(const TCHAR* CommandLine)
{
	return FParse::Param(CommandLine, TEXT("RoughMine"));
}

const FVaultLanding& VaultRoughMine::Answered(bool bRead)
{
	// The story saves these. Nobody reaches one by walking.
	const auto Never = [](const AVaultCharacter&) { return false; };
	static const FVaultLanding Read{
	    TEXT("Rough.Mine.Read"), {-9900, -3130, 0}, -90, TEXT("the Deep Heading"), Never};
	static const FVaultLanding Burned{
	    TEXT("Rough.Mine.Burned"), {-9830, -1560, 120}, 90, TEXT("the Fall"), Never};
	return bRead ? Read : Burned;
}

void VaultRoughMine::Build(AVaultGameMode& Mode, const FVaultScenery& Scenery)
{
	auto& World = *Mode.GetWorld();
	AddRoughItems();
	Mode.Dungeons.Add(RoughCheckpoints());
	Mode.Dungeons.Add(RoughWayHome());
	for (auto& Adventure : Mode.Adventures)
		if (Adventure.Id == VaultMineAdventure::Id)
		{
			Adventure.Road = &Road;
			Adventure.Pause = &Pause;
		}
	DigRooms(Scenery);
	Furnish(Scenery);

	auto* Story = World.SpawnActor<AVaultRoughStory>();
	auto* Aud = World.SpawnActor<AVaultEdda>(FVector(-9900, -1690, 120), FRotator(0, 60, 0));
	auto* Kneeling = World.SpawnActor<AVaultTor>(FVector(-9900, -3370, 0), FRotator(0, 90, 0));
	Story->Aud = Aud;
	Story->KneelingHakon = Kneeling;

	auto& First = RoughFoe<AVaultDelver>(World, FirstDelver, {-11250, 620, 643}, 0, 40, TEXT("Delver"), 45);
	// The stages with their steps, and the way down from the Count House.
	First.Timber = {FBox(FVector(-11800, 95, 400), FVector(-10850, 350, 1000)),
	                FBox(FVector(-10800, 470, 740), FVector(-10300, 670, 1000))};
	// Each keeps to its own end of the Old Workings, and the light of the air shaft falls between them.
	for (auto* Delver :
	     {&RoughFoe<AVaultDelver>(World, NorthDelver, {-11350, -620, 603}, -90, 40, TEXT("Delver"), 45),
	      &RoughFoe<AVaultDelver>(World, SouthDelver, {-10450, -1390, 603}, 90, 40, TEXT("Delver"), 45)})
	{
		Delver->Territory = 560;
		Delver->Timber = {FBox(FVector(-11800, -1110, 400), FVector(-11440, -890, 700))};
	}
	// It runs between the two tubs.
	auto& Ox = RoughFoe<AVaultPitOx>(World, PitOx, {-12080, -900, 440 + AVaultPitOx::BodyHeight}, 90, 70,
	                                 TEXT("Pit Ox"), 80);
	Ox.Ahead = 985;
	Ox.Behind = 275;
	UClass* Keeper = LoadClass<AVaultKeeper>(nullptr, TEXT("/Game/Keeper/BP_Barrow.BP_Barrow_C"));
	// He faces the drain, 850 cm to the north. A keeper looks back along its own yaw.
	auto& Fighting = RoughFoe<AVaultKeeper>(World, VaultRoughMine::Hakon, {-9900, -3370, 116}, -90, 160,
	                                        TEXT("Hakon"), 150, Keeper);
	Fighting.Form.Damage = 22;
	Story->FightingHakon = &Fighting;
}

void VaultRoughMine::Furnish(const FVaultScenery& Scenery)
{
	auto& World = *Scenery.Room.GetWorld();
	auto Read = [&Scenery](FVector Position, FVector Size, UMaterialInterface* Finish, const TCHAR* Title,
	                       const TCHAR* Words) { Scenery.Inscription(Position, Size, Finish, Title, Words); };
	auto Supply = [&World](const TCHAR* Id, FName Item, FVector Position, double Yaw = 0) {
		auto* Pickup = World.SpawnActor<AVaultPickup>(Position, FRotator(0, Yaw, 0));
		Pickup->Configure({Id, Item, 1});
		UVaultStableId::Assign(*Pickup, Id);
	};
	auto Crate = [&Scenery](FVector Foot, double Height = 50) {
		Scenery.Box(Foot - FVector(28, 34, 0), Foot + FVector(28, 34, Height), Scenery.Timber);
	};
	const FColor Ink(240, 212, 157);

	// The doors keep the finished art outside. Inside, two plain leaves stand for their backs.
	AVaultRoughThing::Place(World, VaultWestRoad::MineDoor,
	                        {TEXT("Open the doors"),
	                         {},
	                         {},
	                         [](AVaultCharacter& Hero) { PassRoughDoors(Hero, Inside, 180); },
	                         [](const AVaultCharacter& Hero) {
		                         return Hero.HasDiscovered(VaultMineAdventure::Lead)
		                                    ? FString()
		                                    : FString(TEXT("Locked. Ask at Bryn's forge."));
	                         }})
	    .Target({26, 0, 120}, {8, 212, 230});
	auto& WayOut = AVaultRoughThing::Place(
	    World, {-7906, -328, 1240}, {TEXT("Go out to the west road"), {}, {}, [](AVaultCharacter& Hero) {
		                                 PassRoughDoors(Hero, AtRoughDoors.Floor, 0);
	                                 }});
	for (double Side : {-1., 1.})
	{
		WayOut.Box({0, Side * 54, 115}, {12, 104, 230}, Scenery.Timber);
		for (double Z : {45., 185.})
			WayOut.Box({-8, Side * 54, Z}, {4, 100, 12}, Scenery.Iron);
	}

	// 1 The Drift.
	Read({-8060, -184, 1385}, {110, 8, 70}, Scenery.Timber, TEXT("tally board"),
	     TEXT("Each miner moved a brass tag across to BELOW at the start of a shift, and back to HOME at the "
	          "end of it. Nine brass tags are still hanging under BELOW. There are none under HOME."));
	Scenery.Sign({-8060, -189, 1392}, TEXT("BELOW   HOME"), 11, -90, Ink);
	Crate({-8090, -440, 1240}, 78);
	Scenery.Sign({-8090, -474, 1370}, TEXT("LAMP STORE"), 13, 90, Ink);
	Supply(TEXT("Rough.Mine.Drift.Tonic"), TEXT("Potion"), {-8090, -440, 1318});

	// 2 The Winding Hall.
	Read({-9500, -822, 1105}, {90, 8, 70}, Scenery.Timber, TEXT("signal sheet"),
	     TEXT("Signals for the winding gear. One knock means stop, two knocks mean lower the cage, and three "
	          "mean raise it. Two knocks and a long scrape means that miners are walled in somewhere and "
	          "need help. If you hear it, leave everything and dig."));
	Scenery.Sign({-9500, -817, 1108}, TEXT("SIGNALS"), 16, 90, Ink);
	Scenery.Sign({-9830, 166, 1200}, TEXT("COUNT HOUSE"), 18, -90, Ink);
	Scenery.Sign({-9276, -328, 1236}, TEXT("WAY OUT"), 18, 180, Ink);

	auto* Lift = World.SpawnActor<AVaultRoughCage>(FVector(-9850, -328, 120), FRotator::ZeroRotator);
	UVaultStableId::Assign(*Lift, VaultRoughMine::Cage);
	auto Lever = [&](FVector Foot, bool bUp) {
		auto& Post =
		    AVaultRoughThing::Place(World, Foot,
		                            {bUp ? TEXT("Call the cage up") : TEXT("Pull the cage lever"),
		                             {},
		                             {},
		                             [Lift, bUp](AVaultCharacter&) {
			                             if (bUp || Lift->IsReleased())
				                             Lift->Call(bUp);
			                             else
				                             Lift->Release();
		                             },
		                             [Lift, bUp](const AVaultCharacter&) -> FString {
			                             if (Lift->IsAt(bUp))
				                             return TEXT("The cage is here");
			                             return bUp && !Lift->IsReleased()
			                                        ? TEXT("Jammed. It can only be freed from below.")
			                                        : TEXT("");
		                             }});
		Post.Box({0, 0, 55}, {16, 16, 110}, Scenery.Iron);
		Post.Box({-6, 0, 118}, {46, 12, 12}, Scenery.Bronze);
		Post.Box({0, 0, 150}, {60, 6, 26}, Scenery.Timber);
		for (double Side : {-1., 1.})
			Scenery.Sign(Foot + FVector(0, 4 * Side, 150), TEXT("CAGE"), 18, 90 * Side, Ink);
	};
	Lever({-9562, -470, 960}, true);
	Lever({-9560, -480, 120}, false);

	// 3 The Count House.
	Read({-10096, 510, 1046}, {34, 46, 5}, Scenery.Bronze, TEXT("watch ledger"),
	     TEXT("This page comes from the ledger of the barrow watch, and it was sent to Aud. \"At the second "
	          "bell we heard knocking under the floor. It came in pairs, with a long scrape after each one. "
	          "None of us knows what it is. You understand the dead better than we do, so please tell us "
	          "what they want.\""));
	auto& Hatch =
	    AVaultRoughThing::Place(World, {-10306, 570, 960},
	                            {TEXT("Take the order nailed to the hatch"),
	                             TEXT("Sealing order"),
	                             UVaultInventory::FindItem(VaultRoughMine::Order)->Pages[0],
	                             [](AVaultCharacter& Hero) {
		                             if (Hero.FindComponentByClass<UVaultInventory>()->Collect(
		                                     {TEXT("Rough.Mine.SealingOrder"), VaultRoughMine::Order, 1}))
			                             Hero.Discover(TookOrder);
	                             },
	                             {},
	                             [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(TookOrder); }});
	for (int32 Plank = 0; Plank < 5; ++Plank)
		Hatch.Box({0, -72. + 36 * Plank, 110}, {10, 34, 218}, Scenery.Timber);
	for (double Z : {50., 175.})
		Hatch.Box({7, 0, Z}, {5, 178, 12}, Scenery.Iron);
	Hatch.Box({9, 0, 128}, {2, 34, 44},
	          LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Supplies/M_Paper.M_Paper")));
	Scenery.Sign({-10292, 570, 1200}, TEXT("TO THE STOPE"), 15, 0, Ink);

	// 4 The Stope.
	Crate({-11400, 170, 690}, 60);
	Supply(TEXT("Rough.Mine.Stope.ScalingBar"), TEXT("Axe"), {-11400, 170, 750}, 40);
	Scenery.Sign({-11400, 104, 860}, TEXT("SCALING BAR"), 20, 90, Ink);
	Scenery.Sign({-11400, 104, 838}, TEXT("the hand axe stands in"), 11, 90, Ink);
	Crate({-10640, 170, 760}, 40);
	Supply(TEXT("Rough.Mine.Stope.DrillSteels"), TEXT("RoughDrillSteels"), {-10640, 170, 800});

	// 5 The Ox Road.
	Scenery.Sign({-12326, -25, 700}, TEXT("BRAND"), 26, 0, Ink);
	Scenery.Sign({-12326, 285, 700}, TEXT("KOLL"), 26, 0, Ink);
	Crate({-12290, 530, 440}, 60);
	Scenery.Sign({-12326, 530, 560}, TEXT("DRIVER"), 14, 0, Ink);
	Supply(TEXT("Rough.Mine.OxRoad.Draught"), TEXT("RootDraught"), {-12290, 530, 500});
	Crate({-11880, -1560, 440}, 50);
	Supply(TEXT("Rough.Mine.OxRoad.BrassLamp"), TEXT("RoughBrassLamp"), {-11880, -1560, 490});
	Scenery.Sign({-11834, -1000, 752}, TEXT("OLD WORKINGS"), 16, 180, Ink);
	Scenery.Sign({-11834, -1755, 715}, TEXT("THE FALL"), 22, 180, Ink);

	// 6 The Old Workings.
	auto& Satchel = AVaultRoughThing::Place(
	    World, {-10900, -1000, 560},
	    {TEXT("Search the satchel"),
	     TEXT("Second order"),
	     UVaultInventory::FindItem(VaultRoughMine::SecondOrder)->Pages[0],
	     [](AVaultCharacter& Hero) {
		     if (!Hero.FindComponentByClass<UVaultInventory>()->Collect(
		             {TEXT("Rough.Mine.SecondOrder"), VaultRoughMine::SecondOrder, 1}))
			     return;
		     Hero.Discover(FoundSecond);
		     Hero.AwardExperience(FoundSecond, 35);
	     },
	     {},
	     [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(FoundSecond); }});
	Satchel.Box({0, 0, 16}, {44, 26, 32}, Scenery.Timber);
	Satchel.Box({0, 0, 34}, {48, 30, 5}, Scenery.Bronze);
	// The end that fell.
	Scenery.Piece(Scenery.Cylinder, {-10860, -960, 564}, {70, 70, 9}, Scenery.Timber);
	Crate({-10440, -590, 560}, 60);
	// Leather armour has no model of its own to pick up.
	auto& Armour = AVaultRoughThing::Place(
	    World, {-10440, -590, 620},
	    {TEXT("Take the leather armour"),
	     {},
	     {},
	     [](AVaultCharacter& Hero) {
		     if (Hero.FindComponentByClass<UVaultInventory>()->Collect(
		             {TEXT("Rough.Mine.Brigandine"), TEXT("LeatherArmour"), 1}))
			     Hero.Discover(TookArmour);
	     },
	     {},
	     [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(TookArmour); }});
	Armour.Box({0, 0, 8}, {46, 58, 16},
	           LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Supplies/M_Hide.M_Hide")));
	Scenery.Sign({-10440, -524, 730}, TEXT("MINER'S BRIGANDINE"), 13, -90, Ink);
	Scenery.Sign({-10440, -524, 712}, TEXT("leather armour stands in"), 9, -90, Ink);
	Scenery.Sign({-10356, -1290, 762}, TEXT("DROP. NO WAY BACK UP."), 12, 180, Ink);

	// 7 The Fall.
	Crate({-9530, -1590, 120}, 60);
	Supply(TEXT("Rough.Mine.Fall.Tonic"), TEXT("Potion"), {-9530, -1605, 180});
	Supply(TEXT("Rough.Mine.Fall.Draught"), TEXT("RootDraught"), {-9530, -1573, 180});
	Scenery.Sign({-9610, -1896, 352}, TEXT("DRAIN"), 20, 90, Ink);

	// 8 The Deep Heading.
	Crate({-10540, -3760, 0}, 50);
	Supply(TEXT("Rough.Mine.DeepHeading.Ore"), TEXT("RoughOreSample"), {-10540, -3760, 50});
	Scenery.Sign({-9204, -3155, 225}, TEXT("REFUGE"), 18, 180, Ink);
	AVaultRoughThing::Place(World, {-8824, -3090, 120},
	                        {TEXT("Look at the scratches on the wall"), TEXT("Scratches"),
	                         TEXT("Somebody has scratched six short lines into the rock, low down, where "
	                              "they could reach while they were sitting. The trapped miners must have "
	                              "been counting the days. The sixth line was never finished."),
	                         [](AVaultCharacter& Hero) { Hero.AwardExperience(DayMarks, 25); }})
	    .Box({0, 0, 0}, {8, 70, 60}, Scenery.Stone);
	Scenery.Sign({-8830, -3090, 112}, TEXT("I I I I I I"), 20, 180, Ink);
}

VaultRoughMine::EStart VaultRoughMine::StartAskedFor(const TCHAR* CommandLine)
{
	FString Where;
	if (!IsOn(CommandLine) || !FParse::Value(CommandLine, TEXT("-RoughStart="), Where))
		return EStart::None;
	return Where == TEXT("Doors") ? EStart::Doors : Where == TEXT("Forge") ? EStart::Forge : EStart::Unknown;
}
bool VaultRoughMine::StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave)
{
	const EStart Where = StartAskedFor();
	if (Where == EStart::Unknown)
		UE_LOG(LogTemp, Error, TEXT("Use -RoughStart=Doors or -RoughStart=Forge"));
	if (Where != EStart::Doors && Where != EStart::Forge)
		return false;
	Start(Hero, Autosave, Where == EStart::Forge);
	return true;
}
void VaultRoughMine::Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromForge)
{
	// The shortest way through the Barrow that beats the hound, the moth and the bridge guard.
	FVaultCharacterRecord Ready = UVaultClasses::Find(TEXT("Fighter"))->NewCharacter();
	Ready.Name = TEXT("Walker");
	static const TPair<FName, int32> Earned[] = {
	    {TEXT("Mural"), 100},        {TEXT("Keeper"), 100},          {TEXT("Namesake.Returned"), 50},
	    {TEXT("Cistern.Hound"), 50}, {TEXT("Registry.InkMoth"), 25}, {TEXT("Bridge.Sentinel"), 25}};
	for (const auto& [Source, Amount] : Earned)
	{
		Ready.Experience.Awards.Add(Source);
		Ready.Experience.Gain(Amount);
	}
	Ready.Discoveries.Append({VaultSmithy::Lesson, VaultSmithy::BoughtIngot, VaultSmithy::Complete,
	                          VaultSmithy::Passed, VaultMineAdventure::Lead});
	Ready.Adventures.Add(VaultNamesake::Id, EVaultAdventureStatus::Complete);
	Ready.Adventures.Add(VaultMineAdventure::Id, EVaultAdventureStatus::Active);
	Ready.bHasInteracted = true;
	auto& Pack = Ready.Pack;
	Pack.Owned = {{VaultSmithy::FirstSword, TEXT("IronSword"), 1},
	              {TEXT("Watch.RoundShield"), TEXT("Shield"), 1},
	              {TEXT("Rough.Start.Leather"), TEXT("LeatherArmour"), 1},
	              {TEXT("Camp.Flask"), TEXT("Potion"), 1}};
	Pack.Equipped = VaultSmithy::FirstSword;
	Pack.OffHand = TEXT("Watch.RoundShield");
	Pack.Body = TEXT("Rough.Start.Leather");
	Pack.Marks = 24;

	// Leave the Barrow as that character did.
	for (TActorIterator<AActor> Actor(Hero.GetWorld()); Actor; ++Actor)
	{
		static const FName Beaten[] = {TEXT("Barrow.Burial.Keeper"), TEXT("Barrow.Cistern.Hound"),
		                               TEXT("Barrow.Registry.InkMoth"), TEXT("Barrow.Bridge.Sentinel")};
		static const FName Taken[] = {TEXT("Barrow.Treasury.Namesake"), TEXT("Barrow.Watch.RoundShield"),
		                              TEXT("Barrow.Camp.Flask")};
		const FName Id = UVaultStableId::Of(**Actor);
		if (auto* Life = Actor->FindComponentByClass<UVaultVitality>();
		    Life && MakeArrayView(Beaten).Contains(Id))
		{
			Life->Health = 0;
			Life->OnRestore.Broadcast(0);
		}
		if (auto* Pickup = Cast<AVaultPickup>(*Actor); Pickup && MakeArrayView(Taken).Contains(Id))
			Pickup->SetTaken(true);
	}
	if (!bFromForge)
	{
		Autosave.Start(Hero, Ready, AtRoughDoors);
		Hero.RestoreSnapshot(Hero.LastSnapshot());
		return;
	}
	Autosave.Start(Hero, Ready);
	Hero.SetActorLocationAndRotation({-1950, 220, 392}, FRotator(0, 90, 0), false, nullptr,
	                                 ETeleportType::TeleportPhysics);
	Hero.GetController()->SetControlRotation({0, 90, 0});
}
