#include "VaultMine.h"
#include "VaultCharacter.h"
#include "VaultClass.h"
#include "VaultDoor.h"
#include "VaultGameMode.h"
#include "VaultDelver.h"
#include "VaultHakon.h"
#include "VaultMineAdventure.h"
#include "VaultNamesake.h"
#include "VaultPickup.h"
#include "VaultMineStory.h"
#include "VaultMineThings.h"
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
const FVaultLanding AtMineDoors{
    TEXT("Mine.Doors"), {-7560, -330, 1497}, 180, TEXT("the doors of the old mine")};

bool HasAnswered(const AVaultCharacter& Hero)
{
	return Hero.HasDiscovered(VaultMine::OrderRead) || Hero.HasDiscovered(VaultMine::OrderBurned);
}
// The way down. Once the order has been answered for, the way home has checkpoints of its own.
FVaultDungeon MineCheckpoints()
{
	const auto Before = [](const AVaultCharacter& Hero) { return !HasAnswered(Hero); };
	return {{{TEXT("Mine.Drift"), VaultMine::Inside, 180, TEXT("the Drift"), Before},
	         {TEXT("Mine.OxRoad"), {-11900, 490, 440}, 180, TEXT("the Ox Road"), Before},
	         {TEXT("Mine.Fall"), {-9610, -1600, 120}, -90, TEXT("the Fall"), Before},
	         VaultMine::HakonBeaten(),
	         // Whoever goes back up to search the Old Workings drops down here again. It comes last, so that
	         // what they found is saved even after Hakon has fallen.
	         {TEXT("Mine.Fall.WithSecond"),
	          {-9610, -1600, 120},
	          -90,
	          TEXT("the Deep Heading"),
	          [](const AVaultCharacter& Hero) {
		          return !HasAnswered(Hero) && Hero.Experience().Awards.Contains(VaultMine::Hakon);
	          }}}};
}
FVaultDungeon MineWayHome()
{
	return {{VaultMine::Answered(true),
	         VaultMine::Answered(false),
	         {TEXT("Mine.Fall.Home"),
	          {-9610, -1600, 120},
	          90,
	          TEXT("the Fall"),
	          // Aud burns it here, and that has already saved.
	          [](const AVaultCharacter& Hero) { return Hero.HasDiscovered(VaultMine::OrderRead); }},
	         {TEXT("Mine.OxRoad.Home"), {-11900, 490, 440}, 0, TEXT("the Ox Road"), &HasAnswered},
	         {TEXT("Mine.Drift.Home"), VaultMine::Inside, 0, TEXT("the Drift"), &HasAnswered}}};
}

void PassMineDoors(AVaultCharacter& Hero, const FVector& Floor, double Yaw)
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
T& MineFoe(UWorld& World, FName Id, FVector Position, double Yaw, int32 XP, const TCHAR* Label, int32 Health)
{
	auto* Enemy = World.SpawnActor<T>(Position, FRotator(0, Yaw, 0));
	UVaultStableId::Assign(*Enemy, Id);
	auto* Life = Enemy->template FindComponentByClass<UVaultVitality>();
	Life->RewardSource = Id;
	Life->RewardXP = XP;
	Life->Label = Label;
	Life->Health = Health;
	return *Enemy;
}
} // namespace

bool VaultMine::IsOn(const TCHAR* CommandLine)
{
	return FParse::Param(CommandLine, TEXT("Mine"));
}

const FVaultLanding& VaultMine::Answered(bool bRead)
{
	// The story saves these. Nobody reaches one by walking.
	const auto Never = [](const AVaultCharacter&) { return false; };
	static const FVaultLanding Read{
	    TEXT("Mine.Read"), {-9900, -3130, 0}, -90, TEXT("the Deep Heading"), Never};
	static const FVaultLanding Burned{TEXT("Mine.Burned"), {-9830, -1560, 120}, 90, TEXT("the Fall"), Never};
	return bRead ? Read : Burned;
}

const FVaultLanding& VaultMine::HakonBeaten()
{
	static const FVaultLanding Landing{TEXT("Mine.DeepHeading"),
	                                   {-9900, -3130, 0},
	                                   -90,
	                                   TEXT("the Deep Heading"),
	                                   [](const AVaultCharacter& Hero) {
		                                   return !HasAnswered(Hero) &&
		                                          Hero.Experience().Awards.Contains(Hakon);
	                                   }};
	return Landing;
}

void VaultMine::Build(AVaultGameMode& Mode, const FVaultScenery& Scenery)
{
	auto& World = *Mode.GetWorld();
	Mode.Dungeons.Add(MineCheckpoints());
	Mode.Dungeons.Add(MineWayHome());
	DigRooms(Scenery);
	Furnish(Scenery);

	auto* Story = World.SpawnActor<AVaultMineStory>();
	auto* Aud = World.SpawnActor<AVaultAud>(FVector(-9900, -1690, 120), FRotator(0, 60, 0));
	Story->Aud = Aud;

	auto& First = MineFoe<AVaultDelver>(World, FirstDelver, {-11250, 620, 643}, 0, 40, TEXT("Delver"), 45);
	// The stages with their steps, and the way down from the Count House.
	First.Timber = {FBox(FVector(-11800, 95, 400), FVector(-10850, 350, 1000)),
	                FBox(FVector(-10800, 470, 740), FVector(-10300, 670, 1000))};
	// Each keeps to its own end of the Old Workings, and the light of the air shaft falls between them.
	for (auto* Delver :
	     {&MineFoe<AVaultDelver>(World, NorthDelver, {-11350, -620, 603}, -90, 40, TEXT("Delver"), 45),
	      &MineFoe<AVaultDelver>(World, SouthDelver, {-10450, -1390, 603}, 90, 40, TEXT("Delver"), 45)})
	{
		Delver->Territory = 560;
		Delver->Timber = {FBox(FVector(-11800, -1110, 400), FVector(-11440, -890, 700))};
	}
	// It runs between the two tubs.
	auto& Ox = MineFoe<AVaultPitOx>(World, PitOx, {-12080, -900, 440 + AVaultPitOx::BodyHeight}, 90, 70,
	                                TEXT("Pit Ox"), 80);
	Ox.Ahead = 985;
	Ox.Behind = 275;
	auto& Foreman =
	    MineFoe<AVaultHakon>(World, VaultMine::Hakon, {-9900, -3370, 0}, 90, 160, TEXT("Hakon"), 150);
	Foreman.Hall = FBox(FVector(-10600, -3900, -50), FVector(-9200, -2530, 450));
	// He never blocks the way in or the way to the Refuge.
	Foreman.KeepClear = {FBox(FVector(-9760, -2700, -50), FVector(-9460, -2500, 450)),
	                     FBox(FVector(-9340, -3300, -50), FVector(-9180, -3010, 450))};
	Story->Hakon = &Foreman;
}

void VaultMine::Furnish(const FVaultScenery& Scenery)
{
	auto& World = *Scenery.Room.GetWorld();
	auto Read = [&Scenery](FVector Position, FVector Size, UMaterialInterface* Finish, const TCHAR* Title,
	                       const TCHAR* Words) -> AVaultInscription& {
		return Scenery.Inscription(Position, Size, Finish, Title, Words);
	};
	auto Supply = [&World](const TCHAR* Id, FName Item, FVector Position, double Yaw = 0) {
		auto* Pickup = World.SpawnActor<AVaultPickup>(Position, FRotator(0, Yaw, 0));
		Pickup->Configure({Id, Item, 1});
		UVaultStableId::Assign(*Pickup, Id);
	};
	// The boxes are drawn with their rooms.
	auto Crate = [&Scenery](FVector Foot, double Height = 50) {
		Scenery.Guard(Foot - FVector(28, 34, 0), Foot + FVector(28, 34, Height));
	};
	// Something drawn that stops nobody. A guard beside it does that.
	auto Art = [](AVaultMineThing& Thing, const TCHAR* Name) {
		Thing
		    .Part(LoadObject<UStaticMesh>(nullptr,
		                                  *FString::Printf(TEXT("/Game/Mine/Rooms/%s.%s"), Name, Name)),
		          FVector::ZeroVector, FVector::OneVector)
		    .SetCollisionEnabled(ECollisionEnabled::NoCollision);
	};
	const FColor Ink(240, 212, 157);

	// The doors keep the finished art outside. Inside, the backs of two leaves hang in the rock.
	AVaultMineThing::Place(World, VaultWestRoad::MineDoor,
	                       {TEXT("Open the doors"),
	                        {},
	                        {},
	                        [](AVaultCharacter& Hero) { PassMineDoors(Hero, Inside, 180); },
	                        [](const AVaultCharacter& Hero) {
		                        return Hero.HasDiscovered(VaultMineAdventure::Lead)
		                                   ? FString()
		                                   : FString(TEXT("Locked. Ask at Bryn's forge."));
	                        }})
	    .Target({26, 0, 120}, {8, 212, 230});
	auto& WayOut = AVaultMineThing::Place(
	    World, {-7906, -328, 1240}, {TEXT("Go out to the west road"), {}, {}, [](AVaultCharacter& Hero) {
		                                 PassMineDoors(Hero, AtMineDoors.Floor, 0);
	                                 }});
	for (double Side : {-1., 1.})
	{
		// One mesh serves both, because its hinges have to be on the outside.
		WayOut
		    .Part(LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Mine/Rooms/DriftDoor.DriftDoor")),
		          {0, Side * 54, 0}, {1, Side, 1})
		    .SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	WayOut.Guard({0, 0, 115}, {12, 212, 230});

	// 1 The Drift. The boards and the bench are drawn with the room.
	Read({-8060, -184, 1385}, {110, 8, 70}, Scenery.Timber, TEXT("tally board"),
	     TEXT("Each miner moved a brass tag across to BELOW at the start of a shift, and back to HOME at the "
	          "end of it. Nine brass tags are still hanging under BELOW. There are none under HOME."))
	    .SetActorHiddenInGame(true);
	Scenery.Sign({-8036, -189, 1397}, TEXT("BELOW"), 11, -90, Ink);
	Scenery.Sign({-8084, -189, 1397}, TEXT("HOME"), 11, -90, Ink);
	Scenery.Guard({-8118, -474, 1240}, {-8062, -406, 1318});
	Scenery.Sign({-8090, -470.8, 1406.5}, TEXT("LAMP STORE"), 13, 90, Ink);
	Supply(TEXT("Mine.Drift.Tonic"), TEXT("Potion"), {-8090, -440, 1318});

	// 2 The Winding Hall.
	Read({-9500, -822, 1105}, {90, 8, 70}, Scenery.Timber, TEXT("signal sheet"),
	     TEXT("Signals for the winding gear. One knock means stop, two knocks mean lower the cage, and three "
	          "mean raise it. Two knocks and a long scrape means that miners are walled in somewhere and "
	          "need help. If you hear it, leave everything and dig."))
	    .SetActorHiddenInGame(true);
	Scenery.Sign({-9500, -817, 1108}, TEXT("SIGNALS"), 16, 90, Ink);
	Scenery.Sign({-9830, 166, 1200}, TEXT("COUNT HOUSE"), 18, -90, Ink);
	Scenery.Sign({-9276, -328, 1236}, TEXT("WAY OUT"), 18, 180, Ink);

	auto* Lift = World.SpawnActor<AVaultMineCage>(FVector(-9850, -328, 120), FRotator::ZeroRotator);
	UVaultStableId::Assign(*Lift, VaultMine::Cage);
	auto Lever = [&](FVector Foot, bool bUp) {
		auto& Post = AVaultMineThing::Place(World, Foot,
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
		Art(Post, TEXT("CageLever"));
		Post.Guard({0, 0, 55}, {16, 16, 110});
		Post.Guard({-6, 0, 118}, {46, 12, 12});
		Post.Guard({0, 0, 150}, {60, 6, 26});
		for (double Side : {-1., 1.})
			Scenery.Sign(Foot + FVector(0, 13 * Side, 150), TEXT("CAGE"), 18, 90 * Side, Ink);
	};
	Lever({-9562, -470, 960}, true);
	Lever({-9560, -480, 120}, false);

	// 3 The Count House.
	Read({-10096, 510, 1046}, {34, 46, 5}, Scenery.Bronze, TEXT("watch ledger"),
	     TEXT("This page comes from the ledger of the barrow watch, and it was sent to Aud. \"At the second "
	          "bell we heard knocking under the floor. It came in pairs, with a long scrape after each one. "
	          "None of us knows what it is. You understand the dead better than we do, so please tell us "
	          "what they want.\""))
	    .SetActorHiddenInGame(true);
	auto& Hatch =
	    AVaultMineThing::Place(World, {-10306, 570, 960},
	                           {TEXT("Take the order nailed to the hatch"),
	                            TEXT("Sealing order"),
	                            UVaultInventory::FindItem(VaultMine::Order)->Pages[0],
	                            [](AVaultCharacter& Hero) {
		                            if (Hero.FindComponentByClass<UVaultInventory>()->Collect(
		                                    {TEXT("Mine.SealingOrder"), VaultMine::Order, 1}))
			                            Hero.Discover(TookOrder);
	                            },
	                            {},
	                            [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(TookOrder); }});
	Art(Hatch, TEXT("Hatch"));
	Hatch.Guard({0, 0, 110}, {10, 178, 218});
	Hatch.Guard({7, 0, 110}, {5, 178, 140});
	Scenery.Sign({-10292, 570, 1200}, TEXT("TO THE STOPE"), 15, 0, Ink);

	// 4 The Stope.
	// Leaning on the wall where the last shift left it.
	Supply(TEXT("Mine.Stope.ScalingBar"), TEXT("ScalingBar"), {-11400, 152, 690});
	Crate({-10640, 170, 760}, 40);
	Supply(TEXT("Mine.Stope.DrillSteels"), TEXT("DrillSteels"), {-10640, 170, 800});

	// 5 The Ox Road.
	Scenery.Sign({-12309, -25, 681}, TEXT("BRAND"), 22, 0, Ink);
	Scenery.Sign({-12309, 285, 681}, TEXT("KOLL"), 22, 0, Ink);
	Crate({-12290, 530, 440}, 60);
	Scenery.Sign({-12326, 530, 560}, TEXT("DRIVER"), 14, 0, Ink);
	Supply(TEXT("Mine.OxRoad.Draught"), TEXT("RootDraught"), {-12290, 530, 500});
	Crate({-11880, -1560, 440}, 50);
	Supply(TEXT("Mine.OxRoad.BrassLamp"), TEXT("BrassLamp"), {-11880, -1560, 490});
	Scenery.Sign({-11834, -1000, 752}, TEXT("OLD WORKINGS"), 16, 180, Ink);
	Scenery.Sign({-11834, -1755, 715}, TEXT("THE FALL"), 22, 180, Ink);

	// 6 The Old Workings.
	auto& Satchel = AVaultMineThing::Place(
	    World, {-10900, -1000, 560},
	    {TEXT("Search the satchel"),
	     TEXT("Second order"),
	     UVaultInventory::FindItem(VaultMine::SecondOrder)->Pages[0],
	     [](AVaultCharacter& Hero) {
		     if (!Hero.FindComponentByClass<UVaultInventory>()->Collect(
		             {TEXT("Mine.SecondOrder"), VaultMine::SecondOrder, 1}))
			     return;
		     Hero.Discover(FoundSecond);
		     Hero.AwardExperience(FoundSecond, 35);
	     },
	     {},
	     [](const AVaultCharacter& Hero) { return !Hero.HasDiscovered(FoundSecond); }});
	Art(Satchel, TEXT("Satchel"));
	Satchel.Guard({0, 0, 18}, {48, 30, 37});
	Crate({-10440, -590, 560}, 60);
	Supply(TEXT("Mine.Brigandine"), TEXT("Brigandine"), {-10440, -590, 620}, -90);
	Scenery.Sign({-10356, -1290, 762}, TEXT("DROP. NO WAY BACK UP."), 12, 180, Ink);

	// 7 The Fall.
	Crate({-9530, -1590, 120}, 60);
	Supply(TEXT("Mine.Fall.Tonic"), TEXT("Potion"), {-9530, -1605, 180});
	Supply(TEXT("Mine.Fall.Draught"), TEXT("RootDraught"), {-9530, -1573, 180});
	Scenery.Sign({-9610, -1896, 352}, TEXT("DRAIN"), 20, 90, Ink);

	// 8 The Deep Heading.
	Crate({-10540, -3760, 0}, 50);
	Supply(TEXT("Mine.DeepHeading.Ore"), TEXT("OreSample"), {-10540, -3760, 50});
	Scenery.Sign({-9204, -3155, 225}, TEXT("REFUGE"), 18, 180, Ink);
	AVaultMineThing::Place(World, {-8824, -3090, 120},
	                       {TEXT("Look at the scratches on the wall"), TEXT("Scratches"),
	                        TEXT("Somebody has scratched six short lines into the rock, low down, where "
	                             "they could reach while they were sitting. The trapped miners must have "
	                             "been counting the days. The sixth line was never finished."),
	                        [](AVaultCharacter& Hero) { Hero.AwardExperience(DayMarks, 25); }})
	    .Target({0, 0, 0}, {8, 70, 60});
}

VaultMine::EStart VaultMine::StartAskedFor(const TCHAR* CommandLine)
{
	FString Where;
	if (!IsOn(CommandLine) || !FParse::Value(CommandLine, TEXT("-MineStart="), Where))
		return EStart::None;
	return Where == TEXT("Doors") ? EStart::Doors : Where == TEXT("Forge") ? EStart::Forge : EStart::Unknown;
}
bool VaultMine::StartIfAsked(AVaultCharacter& Hero, FVaultAutosave& Autosave)
{
	const EStart Where = StartAskedFor();
	if (Where == EStart::Unknown)
		UE_LOG(LogTemp, Error, TEXT("Use -MineStart=Doors or -MineStart=Forge"));
	if (Where != EStart::Doors && Where != EStart::Forge)
		return false;
	Start(Hero, Autosave, Where == EStart::Forge);
	return true;
}
void VaultMine::Start(AVaultCharacter& Hero, FVaultAutosave& Autosave, bool bFromForge)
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
	              {TEXT("Walker.Leather"), TEXT("LeatherArmour"), 1},
	              {TEXT("Camp.Flask"), TEXT("Potion"), 1}};
	Pack.Equipped = VaultSmithy::FirstSword;
	Pack.OffHand = TEXT("Watch.RoundShield");
	Pack.Body = TEXT("Walker.Leather");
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
		Autosave.Start(Hero, Ready, AtMineDoors);
		Hero.RestoreSnapshot(Hero.LastSnapshot());
		return;
	}
	Autosave.Start(Hero, Ready);
	Hero.SetActorLocationAndRotation({-1950, 220, 392}, FRotator(0, 90, 0), false, nullptr,
	                                 ETeleportType::TeleportPhysics);
	Hero.GetController()->SetControlRotation({0, 90, 0});
}
