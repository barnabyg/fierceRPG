#if WITH_DEV_AUTOMATION_TESTS
#include "VaultPlace.h"
#include "VaultRoughWalk.h"
#include "VaultStableIdCheck.h"

// The three routes of docs/sealers-mine.md, on foot from Bryn's forge and back.
namespace RoughMineRoutes
{
using namespace VaultRoughMine;

class FShortest final : public RoughWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Ready();
		UpTheRoad();
		Lap(TEXT("shortest, forge to doors"));
		EnterDoors();
		DownToHatch();
		TakeOrder();
		ByStages(true);
		DownOxRoad(true);
		ToHakon();
		AskHakon();
		Reads(TEXT("two knocks and a long scrape"));
		Dismiss();
		Lap(TEXT("shortest, doors to Hakon"));
		ToAud();
		AskAud();
		Choose(TEXT("What would you do with it?"));
		Choose(TEXT("Give Aud the order"));
		Dismiss();
		Path({{-9640, -1520}});
		RideHome();
		LeaveDoors();
		Lap(TEXT("shortest, Hakon to doors by Aud and the cage"));
		UpTheRoad(true);
		Lap(TEXT("shortest, doors to forge"));
		AskBryn();
		Choose(TEXT("I burned the order."));
		Dismiss();
		// 350 on arrival, 160 for Hakon and 40 for telling Bryn.
		Finished(550);
		Do([this] {
			for (const FName Foe : {FirstDelver, PitOx})
				Test.TestTrue(TEXT("Left alive: ") + Foe.ToString(),
				              Get(Foe).FindComponentByClass<UVaultVitality>()->Health > 0);
		});
	}
};

class FOrdinary final : public RoughWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Ready();
		UpTheRoad();
		EnterDoors();
		Lap(TEXT("ordinary, forge to doors"));
		Path({{-8080, -390}});
		DownToHatch();
		TakeOrder();
		Path({{-10345, 570}, {-10780, 570}});
		Slay(FirstDelver);
		Path({{-11100, 560}, {-11420, 520}, {-11772, 490}, {-11900, 490}});
		Path({{-12080, 440}, {-12200, 450}, {-11950, 200}, {-11950, -430}});
		Slay(PitOx);
		DownOxRoad();
		ToHakon();
		AskHakon();
		Choose(TEXT("I have the order here."));
		Choose(TEXT("Give Hakon the order"));
		Dismiss();
		Lap(TEXT("ordinary, doors to Hakon"));
		Path({{-9900, -2950}, {-9700, -2700}, {-9610, -2580}, {-9610, -1900}});
		RideHome();
		LeaveDoors();
		Lap(TEXT("ordinary, Hakon to doors"));
		UpTheRoad(true);
		Lap(TEXT("ordinary, doors to forge"));
		AskBryn();
		Choose(TEXT("It was Aud. The miners were alive."));
		Dismiss();
		Finished(660);
	}
};

class FThorough final : public RoughWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Ready();
		UpTheRoad();
		EnterDoors();
		Lap(TEXT("thorough, forge to doors"));
		Go(-8060, -330);
		Use({-8060, -184, 1385}, TEXT("Read tally board"));
		Reads(TEXT("Nine brass tags"));
		Dismiss();
		Path({{-9250, -328}, {-9460, -640}, {-9500, -700}});
		Use({-9500, -822, 1105}, TEXT("Read signal sheet"));
		Reads(TEXT("walled in"));
		Dismiss();
		Path({{-9440, -330},
		      {-9440, 60},
		      {-9830, 110},
		      {-9830, 300},
		      {-9930, 632},
		      {-10200, 632},
		      {-10215, 600}});
		TakeOrder();
		Path({{-10345, 570}, {-10780, 570}});
		Slay(FirstDelver);
		Path({{-10820, 285},
		      {-11330, 285},
		      {-11440, 285},
		      {-11772, 285},
		      {-11772, 490},
		      {-11900, 490},
		      {-11950, 200},
		      {-11950, -430}});
		Slay(PitOx);
		Path({{-11985, -550}, {-11985, -860}, {-11890, -960}, {-11890, -1000}});
		// Up into the Old Workings and out by the drop.
		Path({{-11780, -1000}, {-11460, -1000}, {-11350, -1000}});
		Slay(NorthDelver);
		Path({{-10990, -1000}});
		Use({-10900, -1000, 580}, TEXT("Search the satchel"));
		Reads(TEXT("Open the doors"));
		Dismiss();
		Slay(SouthDelver);
		Path({{-10650, -1000},
		      {-10450, -1000},
		      {-10450, -680},
		      {-10450, -1000},
		      {-10450, -1290},
		      {-10180, -1290}});
		Stands(TEXT("Dropped into the Fall"), 120);
		Path({{-10000, -1500}, {-9640, -1540}});
		ToHakon();
		// The Refuge.
		Path({{-9500, -3150}, {-9230, -3155}, {-9100, -3155}, {-8930, -3130}});
		Use({-8824, -3090, 120}, TEXT("Look at the scratches on the wall"));
		Reads(TEXT("six short lines"));
		Dismiss();
		Path({{-9100, -3155}, {-9230, -3155}, {-9500, -3150}, {-9900, -3215}});
		AskHakon();
		Choose(TEXT("I have the order here."));
		Choose(TEXT("Give Hakon the order"));
		Dismiss();
		Lap(TEXT("thorough, doors to Hakon"));
		// Home on foot, without the cage.
		Path({{-9900, -2950},  {-9700, -2700},  {-9610, -2580},  {-9610, -1900},  {-9640, -1540},
		      {-9900, -1540},  {-10150, -1620}, {-10230, -1755}, {-11780, -1755}, {-11960, -1755},
		      {-11960, -1500}, {-11890, -1420}, {-11890, -960},  {-11985, -860},  {-11985, -550},
		      {-11890, -450},  {-11890, 400},   {-11900, 490},   {-11772, 490},   {-11420, 520},
		      {-11100, 560},   {-10780, 570},   {-10345, 570},   {-10200, 632},   {-9930, 632},
		      {-9830, 300},    {-9830, 110},    {-9440, 60},     {-9250, -328}});
		LeaveDoors();
		Lap(TEXT("thorough, Hakon to doors on foot"));
		UpTheRoad(true);
		Lap(TEXT("thorough, doors to forge"));
		AskBryn();
		Choose(TEXT("It was Aud. The miners were alive."));
		Dismiss();
		Finished(800);
		Do([this] {
			Test.TestEqual(TEXT("Level at the end"), Hero->Experience().Level(), 6);
			// The mine's awards by name, against the outline's table.
			static const TPair<FName, int32> Table[] = {
			    {FirstDelver, 40}, {PitOx, 70},       {Hakon, 160},      {TellingBryn, 40},
			    {NorthDelver, 40}, {SouthDelver, 40}, {FoundSecond, 35}, {DayMarks, 25}};
			int32 Total = 0;
			for (const auto& [Award, XP] : Table)
			{
				Test.TestTrue(TEXT("Earned ") + Award.ToString(), Hero->Experience().Awards.Contains(Award));
				Total += XP;
			}
			Test.TestEqual(TEXT("The table adds up to what was earned"), Total, Hero->Experience().XP - 350);
		});
	}
};
// The timber stages are the way past the first Delver for anyone who keeps to them.
class FStages final : public RoughWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Ready();
		Do([this] { GoTo({-10780, 570, 852}); });
		Pause(.3);
		// Walk about at the end near it and in the middle, then walk off.
		Path({{-10820, 285}, {-10900, 230}, {-10960, 285}, {-10900, 230}, {-10960, 285}, {-11250, 300}});
		Path({{-11150, 240}, {-11250, 300}, {-11150, 240}, {-11250, 300}});
		Pause(3);
		Path({{-11440, 285}, {-11772, 285}, {-11772, 490}, {-11900, 490}});
		Do([this] {
			Test.TestEqual(TEXT("Nobody was hurt on the stages"), Hero->Health(),
			               Hero->Attributes().MaxHealth());
			Test.TestTrue(TEXT("The Delver is alive"),
			              Get(FirstDelver).FindComponentByClass<UVaultVitality>()->Health > 0);
		});
		// Down on the spoil it still hunts.
		Do([this] { GoTo({-11150, 520, 692}); });
		Until(TEXT("a blow on the spoil"), [this] {
			const bool bHurt = Hero->Health() < Hero->Attributes().MaxHealth();
			Pace(!bHurt);
			return bHurt;
		});
	}
};
} // namespace RoughMineRoutes

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRoughMineRoutesTest, "HollowVault.MineRoutes",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRoughMineRoutesTest::RunTest(const FString&)
{
	// These stay out of the permanent list in StableIdTest.cpp, but a save still needs each to be there once.
	const auto Owners = VaultStableIdCheck::Owners(*this, *GEngine->GetCurrentPlayWorld());
	for (const FName Id :
	     {VaultRoughMine::FirstDelver, VaultRoughMine::NorthDelver, VaultRoughMine::SouthDelver,
	      VaultRoughMine::PitOx, VaultRoughMine::Hakon, VaultRoughMine::Cage})
		TestTrue(TEXT("In the world: ") + Id.ToString(), Owners.Contains(Id));
	ADD_LATENT_AUTOMATION_COMMAND(RoughMineRoutes::FStages(*this));
	ADD_LATENT_AUTOMATION_COMMAND(RoughMineRoutes::FShortest(*this));
	ADD_LATENT_AUTOMATION_COMMAND(RoughMineRoutes::FOrdinary(*this));
	ADD_LATENT_AUTOMATION_COMMAND(RoughMineRoutes::FThorough(*this));
	return true;
}

// An ordinary launch has none of it.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRoughMineShutTest, "HollowVault.MineShut",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRoughMineShutTest::RunTest(const FString&)
{
	auto* World = GEngine->GetCurrentPlayWorld();
	TestFalse(TEXT("Off by default"), VaultRoughMine::IsOn());
	TestTrue(TEXT("On with its option"), VaultRoughMine::IsOn(TEXT("-game -RoughMine")));
	static const TPair<const TCHAR*, VaultRoughMine::EStart> Starts[] = {
	    {TEXT("-game -RoughMine -RoughStart=Doors"), VaultRoughMine::EStart::Doors},
	    {TEXT("-game -RoughMine -RoughStart=Forge -windowed"), VaultRoughMine::EStart::Forge},
	    {TEXT("-game -RoughMine -RoughStart=Cellar"), VaultRoughMine::EStart::Unknown},
	    {TEXT("-game -RoughMine"), VaultRoughMine::EStart::None},
	    {TEXT("-game -RoughStart=Doors"), VaultRoughMine::EStart::None}};
	for (const auto& [Line, Expected] : Starts)
		TestTrue(FString(TEXT("Starts as asked by ")) + Line,
		         VaultRoughMine::StartAskedFor(Line) == Expected);
	TestFalse(TEXT("No cage"), !!TActorIterator<AVaultRoughCage>(World));
	TestFalse(TEXT("No objects"), !!TActorIterator<AVaultRoughThing>(World));
	TestFalse(TEXT("No story"), !!TActorIterator<AVaultRoughStory>(World));
	TestNull(TEXT("No order"), UVaultInventory::FindItem(VaultRoughMine::Order));
	TestEqual(TEXT("Only the Barrow has checkpoints"),
	          World->GetAuthGameMode<AVaultGameMode>()->Dungeons.Num(), 1);
	for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
		TestFalse(TEXT("Provisional ID in an ordinary launch"),
		          UVaultStableId::Of(**Actor).ToString().StartsWith(TEXT("Rough.")));
	// A player's own saves are out of reach even without a save folder on the command line.
	TestTrue(TEXT("The rough mine saves in the project"),
	         VaultSave::Directory(TEXT("-game -RoughMine"), false).EndsWith(TEXT("Saved/Trial")));
	// Haze and sound follow the depth, so it must not jump on the way in.
	for (double X = -7600; X > -10400; X -= 10)
	{
		const double Step = VaultPlace::DepthUnderground({X - 10, -328, 1300}) -
		                    VaultPlace::DepthUnderground({X, -328, 1300});
		if (!TestTrue(FString::Printf(TEXT("Depth rises smoothly at %.0f, by %.0f"), X, Step),
		              Step >= 0 && Step <= 80))
			break;
	}
	// The deep rooms turn back towards the doors and are still deep.
	for (const FVector& Place : {FVector(-8900, -3110, 90), FVector(-9600, -1600, 210)})
		TestTrue(TEXT("Deep at ") + Place.ToCompactString(), VaultPlace::DepthUnderground(Place) > 3200);
	FHitResult Hit;
	TestTrue(TEXT("The doors are shut"),
	         World->SweepSingleByChannel(Hit, {-7560, -328, 1620}, {-7760, -328, 1620}, FQuat::Identity,
	                                     ECC_Pawn, FCollisionShape::MakeCapsule(35, 85)));
	FCollisionQueryParams Sight;
	World->LineTraceSingleByChannel(Hit, {-7560, -328, 1610}, {-7700, -328, 1610}, ECC_Visibility, Sight);
	TestNull(TEXT("The doors offer nothing"), Cast<IVaultInteraction>(Hit.GetActor()));
	return true;
}
#endif
