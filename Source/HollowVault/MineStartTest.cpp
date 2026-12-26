#if WITH_DEV_AUTOMATION_TESTS
#include "VaultDelver.h"
#include "VaultMineWalk.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "UnrealClient.h"

// What Game.ps1 Play -Mine starts, how the creatures fight, quitting and continuing, and the pictures.
namespace MineStart
{
using namespace VaultMine;

class FStart final : public MineWalk::FWalker
{
public:
	FStart(FAutomationTestBase& InTest, bool bInForge) : FWalker(InTest), bForge(bInForge)
	{
	}

private:
	void Prepare() override
	{
		Pause(.5);
		Do([this] {
			const auto Record = Hero->CaptureRecord();
			SavedAt(TEXT("Saved at once"), bForge ? TEXT("Hollowmere.Arrival") : TEXT("Mine.Doors"));
			Test.TestEqual(TEXT("XP"), Record.Experience.XP, 350);
			Test.TestEqual(TEXT("Level"), Record.Experience.Level(), 4);
			Test.TestTrue(TEXT("Points are left to spend"), Record.Experience.Pending > 0);
			int32 Loops = 0;
			for (TActorIterator<AActor> Actor(World); Actor; ++Actor)
				Actor->ForEachComponent<UAudioComponent>(false, [&Loops](const UAudioComponent* Source) {
					Loops += Source->Sound &&
					         Source->Sound->GetPathName().StartsWith(TEXT("/Game/Mine/Rooms/")) &&
					         Source->Sound->IsLooping() && Source->bOverrideAttenuation;
				});
			Test.TestEqual(TEXT("The mine's sounds"), Loops, 14);
			for (const TCHAR* Item :
			     {TEXT("IronSword"), TEXT("Shield"), TEXT("LeatherArmour"), TEXT("Potion")})
				Test.TestEqual(FString(TEXT("Carried ")) + Item, Carried(Item), 1);
			Test.TestEqual(TEXT("Objective"), HUD().ArrivalObjective(),
			               FString(TEXT("Follow the west road to the old mine.")));
			// Nothing that was earned can be earned again.
			for (const FName Source :
			     {FName(TEXT("Mural")), FName(TEXT("Keeper")), FName(TEXT("Cistern.Hound")),
			      FName(TEXT("Registry.InkMoth")), FName(TEXT("Bridge.Sentinel"))})
				Hero->AwardExperience(Source, 50);
			Test.TestEqual(TEXT("XP after asking again"), Hero->Experience().XP, 350);
			for (const TCHAR* Id : {TEXT("Barrow.Burial.Keeper"), TEXT("Barrow.Cistern.Hound"),
			                        TEXT("Barrow.Registry.InkMoth"), TEXT("Barrow.Bridge.Sentinel")})
				Test.TestEqual(FString(TEXT("Beaten: ")) + Id,
				               Get(Id).FindComponentByClass<UVaultVitality>()->Health, 0);
		});
		if (bForge)
		{
			AskBryn();
			Reads(TEXT("The mine is at the top of the west road"));
			Dismiss();
			UpTheRoad();
			EnterDoors();
			Stands(TEXT("In the Drift"), 1240);
			return;
		}
		EnterDoors();
		Stands(TEXT("In the Drift"), 1240);
		Fights(FirstDelver, {-11100, 610, 692});
		Fights(NorthDelver, {-11240, -800, 652});
		Fights(SouthDelver, {-10480, -1180, 652});
		Fights(PitOx, {-12080, -750, 532});
		Fights(VaultMine::Hakon, {-9900, -3000, 92});
	}
	// Stand in front of a foe with the guard down.
	void Fights(FName Id, FVector Place)
	{
		Do([this, Place] {
			Heal();
			GoTo(Place);
		});
		Until(
		    FString(TEXT("a blow from ")) + Id.ToString(),
		    [this, Id] {
			    const bool bHurt = Hero->Health() < Hero->CaptureRecord().Attributes.MaxHealth();
			    if (Get(Id).IsA<AVaultDelver>())
				    Pace(!bHurt);
			    return bHurt;
		    },
		    25);
		Slay(Id);
	}
	bool bForge;
};

// Three launches with one save folder, and one adventure.
class FRelaunch final : public MineWalk::FWalker
{
	using FWalker::FWalker;
	void At(FVector Place)
	{
		Do([this, Place] { GoTo(Place); });
		Pause(.4);
	}
	void Prepare() override
	{
		if (ThisLaunch() == 1)
		{
			Ready();
			At({-7560, -330, 1590});
			EnterDoors();
			At({-10215, 600, 1052});
			TakeOrder();
			Slay(FirstDelver);
			At({-9630, -430, 212});
			Use({-9560, -480, 200}, TEXT("Pull the cage lever"));
			Until(TEXT("the cage below"), [this] { return TheCage().IsAt(false); });
			Do([this] { Reach(TEXT("Mine.Fall")); });
			Pause(.4);
			Do([this] { SavedAt(TEXT("Saved below"), TEXT("Mine.Fall")); });
			return;
		}
		if (ThisLaunch() == 2)
		{
			Pause(.5);
			Do([this] {
				StandsAt({-9610, -1600, 120}, -90);
				Test.TestEqual(TEXT("The order is still carried"), Carried(Order), 1);
				Test.TestTrue(TEXT("The cage is still below"),
				              TheCage().IsReleased() && TheCage().IsAt(false));
				Test.TestEqual(TEXT("The Delver is still beaten"),
				               Get(FirstDelver).FindComponentByClass<UVaultVitality>()->Health, 0);
				Test.TestTrue(TEXT("The Pit Ox is not"),
				              Get(PitOx).FindComponentByClass<UVaultVitality>()->Health > 0);
				Test.TestEqual(TEXT("XP"), Hero->Experience().XP, 390);
				Test.TestEqual(TEXT("Objective"), HUD().ArrivalObjective(),
				               FString(TEXT("Find out who is knocking, deep in the mine.")));
			});
			ToHakon();
			AskHakon();
			Choose(TEXT("I have the order here."));
			Choose(TEXT("Give Hakon the order"));
			Dismiss();
			// Quit at once. The answer has to survive.
			Do([this] { SavedAt(TEXT("Saved with the reading"), TEXT("Mine.Read")); });
			return;
		}
		Pause(.5);
		Do([this] {
			StandsAt({-9900, -3130, 0}, -90);
			Test.TestEqual(TEXT("The order is gone"), Carried(Order), 0);
			Test.TestFalse(TEXT("The knocking has stopped for good"), Story().IsKnocking());
			Test.TestEqual(TEXT("Objective"), HUD().ArrivalObjective(),
			               FString(TEXT("Ride the cage up and tell Bryn at the forge.")));
		});
		At({-9900, -3215, 92});
		AskHakon();
		Reads(TEXT("You brought us our answer"));
		Dismiss();
		At({-1950, 220, 392});
		AskBryn();
		Choose(TEXT("It was Aud. The miners were alive."));
		Dismiss();
		Finished(590);
	}
};

// One picture of each room, at the height of the player's eyes.
class FViews final : public MineWalk::FWalker
{
	using FWalker::FWalker;
	void Prepare() override
	{
		Pause(1);
		View(TEXT("Entrance"), {-7300, -400, 1400}, {-7690, -328, 1640});
		View(TEXT("Yard"), {-7400, -180, 1375}, {-7580, -400, 1475});
		View(TEXT("Props"), {-7400, -420, 1360}, {-7550, -570, 1440});
		View(TEXT("Drift"), {-7990, -328, 1240}, {-9200, -328, 1080});
		View(TEXT("DriftTally"), {-8060, -340, 1240}, {-8060, -184, 1380});
		View(TEXT("DriftBench"), {-8060, -290, 1240}, {-8092, -478, 1325});
		View(TEXT("DriftSlip"), {-8560, -260, 1144}, {-8810, -430, 1150});
		View(TEXT("DriftBack"), {-9060, -328, 988}, {-8200, -328, 1330});
		View(TEXT("DriftDoors"), {-8240, -328, 1240}, {-7900, -328, 1360});
		View(TEXT("WindingHall"), {-9350, -770, 960}, {-9960, -120, 1030});
		View(TEXT("HallDrum"), {-9540, -690, 960}, {-9730, -760, 1030});
		View(TEXT("HallBack"), {-9850, 90, 960}, {-9400, -700, 1080});
		View(TEXT("Shaft"), {-9560, -330, 960}, {-9900, -330, 600});
		View(TEXT("CountHouse"), {-9780, 280, 960}, {-10280, 560, 1070});
		View(TEXT("CountDesk"), {-9990, 560, 960}, {-10096, 490, 1040});
		View(TEXT("CountShelves"), {-9930, 440, 960}, {-9716, 490, 1070});
		View(TEXT("Stope"), {-10380, 570, 960}, {-11200, 480, 700});
		View(TEXT("StopeBack"), {-11760, 480, 440}, {-10800, 420, 760});
		View(TEXT("StopeStage"), {-10900, 230, 690}, {-11420, 200, 740});
		View(TEXT("OxRoad"), {-11930, 540, 440}, {-12100, -900, 540});
		Slay(PitOx);
		View(TEXT("OxStalls"), {-12060, 170, 440}, {-12500, 140, 520});
		View(TEXT("OxFall"), {-12150, -480, 440}, {-11850, -720, 520});
		Slay(NorthDelver);
		Slay(SouthDelver);
		View(TEXT("OldWorkings"), {-11420, -1000, 560}, {-10850, -1010, 620});
		View(TEXT("OldSatchel"), {-11010, -930, 560}, {-10890, -1000, 570});
		View(TEXT("AirShaft"), {-10940, -1040, 560}, {-10890, -990, 1000});
		View(TEXT("Fall"), {-9700, -900, 120}, {-9880, -1850, 250});
		View(TEXT("ShaftFoot"), {-9620, -1000, 120}, {-9850, -300, 260});
		View(TEXT("Slope"), {-11780, -1755, 440}, {-10500, -1755, 250});
		View(TEXT("Drain"), {-9610, -1960, 114}, {-9610, -2500, 90});
		Slay(VaultMine::Hakon);
		View(TEXT("DeepHeading"), {-9620, -2620, 0}, {-9930, -3500, 130});
		View(TEXT("DeepVein"), {-10100, -3560, 0}, {-10250, -3900, 150});
		View(TEXT("Refuge"), {-9400, -3150, 0}, {-8900, -3110, 120});
		View(TEXT("Hakon"), {-9900, -3200, 0}, {-9900, -3370, 100});
		View(TEXT("Aud"), {-9790, -1500, 120}, {-9900, -1690, 220});
		// The longest pages have to fit.
		At({-10215, 600, 1052});
		TakeOrderFor(TEXT("OrderPage"));
		At({-9900, -3215, 92});
		AskHakon();
		Shoot(TEXT("HakonTalk"));
		Choose(TEXT("I have the order here."));
		Shoot(TEXT("HakonQuestion"));
		Dismiss();
		At({-9830, -1560, 212});
		AskAud();
		Choose(TEXT("What would you do with it?"));
		Shoot(TEXT("AudQuestion"));
		Dismiss();
		View(TEXT("Road"), {-6700, -481, 1112}, {-7600, -340, 1640});
	}
	void View(const TCHAR* Name, FVector Feet, FVector Aim)
	{
		Do([this, Feet, Aim] {
			GoTo(Feet + FVector(0, 0, 92));
			Player->SetControlRotation((Aim - Feet - FVector(0, 0, 154)).Rotation());
			Heal();
		});
		// Let the exposure settle and the save notice go.
		Pause(7);
		Shoot(Name);
	}
	void At(FVector Place)
	{
		Do([this, Place] { GoTo(Place); });
		Pause(.4);
	}
	void TakeOrderFor(const TCHAR* Name)
	{
		Use({-10300, 570, 1088}, TEXT("Take the order nailed to the hatch"));
		Shoot(Name);
		Dismiss();
	}
	void Shoot(const TCHAR* Name)
	{
		Pause(1);
		Do([Name] {
			FScreenshotRequest::RequestScreenshot(FString(TEXT("Mine")) + Name + TEXT(".png"), false, false);
		});
		Pause(.3);
	}
};
} // namespace MineStart

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMineDoorwayTest, "HollowVault.MineDoorway",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMineDoorwayTest::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
		ADD_LATENT_AUTOMATION_COMMAND(MineStart::FViews(*this))
	else
		ADD_LATENT_AUTOMATION_COMMAND(MineStart::FStart(*this, false));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMineForgeTest, "HollowVault.MineForge",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMineForgeTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(MineStart::FStart(*this, true));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMineRelaunchTest, "HollowVault.MineRelaunch",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMineRelaunchTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(MineStart::FRelaunch(*this));
	return true;
}
#endif
