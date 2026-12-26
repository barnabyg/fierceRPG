#if WITH_DEV_AUTOMATION_TESTS
#include "VaultHouseWalk.h"
#include "UnrealClient.h"

// Every room of Orm's House on foot, both endings, quitting halfway, and the pictures.
namespace HouseRoute
{
using namespace VaultHouse;
using HouseWalk::FHouse;

// From the road to the study and out by the gap in the rail, with the cellar on the way.
class FRoute final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		ReadyAtDoor();
		CountXP();
		Objective(TEXT("Follow the west road to the old house."));
		EnterHouse();
		Stands(TEXT("In the hall"), Corner.Z);
		Do([this] { SavedAt(TEXT("The hall saves"), TEXT("House.Hall")); });
		Objective(TEXT("Find a way up to the lit window."));
		Fell(HallBones);
		Walk({{450, 360}, {780, 560}});
		Use(At(897, 560, 150), TEXT("Read the notice"));
		Reads(TEXT("Nobody is to open Eira's door"));
		Dismiss();
		Walk({{780, 360}, {1040, 360}});
		Fell(DiningShade);
		Walk({{1040, 520}, {1500, 530}});
		Use(At(1630, 520, 110), TEXT("Take Silver candlesticks"));
		Walk({{1260, 560}, {1260, 860}});
		Fell(KitchenBones);
		Walk({{1200, 1000}});
		Use(At(1065, 1000, 86), TEXT("Read the cook's diary"));
		Dismiss();
		// Down to the cellar and back.
		Walk({{1570, 1400}, {1570, 1560}, {1570, 2130}});
		Stands(TEXT("In the cellar"), At(0, 0, Below).Z);
		Fell(WestBones);
		Fell(EastBones);
		Walk({{1500, 2650}});
		Use(At(1640, 2720, Below + 46), TEXT("Take the letter from the toy chest"));
		Reads(TEXT("Halvar"));
		Dismiss();
		Walk({{1300, 2720}, {1100, 2660}, {1060, 2410}});
		Use(At(925, 2410, Below + 116), TEXT("Take Orm's sabre"));
		Holds(TEXT("OrmSabre"), 1);
		Walk({{1100, 2280}, {1570, 2200}, {1570, 2050}, {1570, 1480}});
		Stands(TEXT("Back in the kitchen"), Corner.Z);
		// Up the servants' stair and across the gallery.
		Walk({{1240, 1275}, {900, 1275}, {225, 1275}});
		Stands(TEXT("At the top of the stair"), At(0, 0, Upstairs).Z);
		Do([this] { SavedAt(TEXT("The stair saves"), TEXT("House.Gallery")); });
		Walk({{225, 1060}});
		Do([this] {
			LookAt(At(-15, 940, Upstairs + 110));
			Test.TestTrue(TEXT("The study is locked"), !TheHouse().StudyDoor->Offer().bAvailable);
		});
		Fell(GalleryShade);
		Fell(GalleryBones);
		Walk({{620, 960}});
		Use(At(620, 1164, Upstairs + 150), TEXT("Look at the portrait"));
		Dismiss();
		Walk({{840, 940}, {1010, 940}, {1150, 735}});
		AskEira();
		Reads(TEXT("You're not my father"));
		Choose(TEXT("Who is the dark man?"));
		Choose(TEXT("Ask something else"));
		Choose(TEXT("I'll look for him."));
		Dismiss();
		Holds(Candle, 1);
		Objective(TEXT("Look for Eira's father in the study."));
		Walk({{1010, 940}, {840, 940}, {110, 940}});
		Use(At(-15, 940, Upstairs + 110), TEXT("Open door"));
		Pause(1.5);
		Walk({{-160, 940}});
		Stands(TEXT("In the study"), At(0, 0, Upstairs).Z);
		Fell(VaultHouse::Orm);
		Do([this] {
			SavedAt(TEXT("The end of the fight saves"), TEXT("House.Study"));
			Test.TestEqual(TEXT("The steward falls with him"), Life(Steward).Health, 0);
		});
		Objective(TEXT("Talk to the dark man in the study."));
		AskOrm();
		Decide(true);
		Reads(TEXT("Father! You're home!"));
		Do([this] {
			Test.TestFalse(TEXT("They stand together"), TheHouse().Reunited->IsHidden());
			Test.TestTrue(TEXT("Eira has left her room"), TheHouse().Eira->IsHidden());
		});
		Dismiss();
		Do([this] {
			SavedAt(TEXT("The answer saves"), TEXT("House.Lit"));
			Test.TestTrue(TEXT("They have gone"),
			              TheHouse().Reunited->IsHidden() && TheHouse().Orm->IsHidden());
			Test.TestFalse(TEXT("The window is dark"), TheHouse().IsWindowLit());
		});
		Holds(Candle, 0);
		Objective(TEXT("Leave by the front door and tell Halvar at his shop."));
		// Over the edge, back into the hall.
		Put(-160, 940, Upstairs);
		Walk({{70, 940}, {70, 700}});
		Stands(TEXT("Down in the hall"), Corner.Z);
		Do([this] {
			Test.TestEqual(TEXT("The drop costs nothing"), Hero->Health(), Hero->Attributes().MaxHealth());
		});
		Walk({{450, 420}, {450, 110}});
		Use(At(450, 6, 112), TEXT("Go out to the west road"));
		Pause(.6);
		Objective(TEXT("Tell Halvar at his shop."));
		Path({{-5750, -480}, {-5400, -480}});
		SeeHalvar();
		Reads(TEXT("the window was dark"));
		Choose(TEXT("She and her father have gone together."));
		Reads(TEXT("nobody has to wait any more"));
		Dismiss();
		Ended(375);
		SeeHalvar();
		Reads(TEXT("The window is dark now"));
		Offers({TEXT("I found your letter to Eira in the cellar.")});
		Choose(TEXT("I found your letter to Eira in the cellar."));
		Reads(TEXT("perhaps I can stop asking myself that"));
		Dismiss();
		Holds(Letter, 0);
		Do([this] { Test.TestEqual(TEXT("All the XP"), Hero->Experience().XP - Before, 400); });
	}
};

// The other answer, the shortest way, and what people say on the way there.
class FKept final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		ReadyAtDoor();
		CountXP();
		SeeHalvar();
		Reads(TEXT("The door of the old house is open for you"));
		Offers({TEXT("Is it safe?"), TEXT("Who lived there?")});
		Choose(TEXT("Who lived there?"));
		Reads(TEXT("Eira was my best friend"));
		Dismiss();
		Put(1140, 740, Upstairs);
		AskEira();
		Dismiss();
		Objective(TEXT("Talk to Eira in her room."));
		SeeHalvar();
		Reads(TEXT("So it really is Eira up there"));
		Dismiss();
		GetCandle();
		AskEira();
		Reads(TEXT("Have you found my father yet?"));
		Offers({TEXT("Who is the dark man?")});
		Dismiss();
		Put(-140, 940, Upstairs);
		HearOrm();
		Offers({TEXT("Eira gave me her last candle."), TEXT("Who are the others in the house?")});
		Choose(TEXT("Who are the others in the house?"));
		Reads(TEXT("They were my servants"));
		Choose(TEXT("Ask something else"));
		Choose(TEXT("Eira gave me her last candle."));
		Choose(TEXT("Not yet"));
		Reads(TEXT("I'm in no hurry"));
		Dismiss();
		Objective(TEXT("Decide whether to light Eira's candle for Orm."));
		// He asks for the dark, and nothing else is left to fear.
		Put(-160, 1010, Upstairs);
		Do([this] {
			auto& Stand = LampNear(At(-120, 1110, Upstairs + 20));
			Test.TestFalse(TEXT("Orm's lamps stay dark"), Stand.IsLit());
			Test.TestFalse(TEXT("Nobody may light them"), Stand.Offer().bAvailable);
		});
		Put(1140, 740, Upstairs);
		AskEira();
		Reads(TEXT("Has the dark man gone away?"));
		Dismiss();
		AskOrm();
		Decide(false);
		Reads(TEXT("Then I'm very tired"));
		Dismiss();
		Do([this] {
			SavedAt(TEXT("The answer saves"), TEXT("House.Kept"));
			Test.TestTrue(TEXT("Orm has gone"), TheHouse().Orm->IsHidden());
			Test.TestTrue(TEXT("The window is lit"), TheHouse().IsWindowLit());
		});
		Holds(Candle, 0);
		Put(1140, 740, Upstairs);
		AskEira();
		Reads(TEXT("I can keep it burning all night"));
		Offers({});
		Dismiss();
		GoOut();
		SeeHalvar();
		Reads(TEXT("The window is still lit"));
		Choose(TEXT("Eira is still waiting for her father."));
		Reads(TEXT("I think I'll walk up there this evening"));
		Dismiss();
		Ended(190);
		SeeHalvar();
		Reads(TEXT("I go up to see Eira most evenings"));
		Offers({});
		Dismiss();
	}
};

// Three launches with one save folder.
class FReturn final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		if (ThisLaunch() == 1)
		{
			ReadyAtDoor();
			GetCandle();
			Put(-140, 940, Upstairs);
			Fell(VaultHouse::Orm);
			Do([this] { SavedAt(TEXT("Saved when he falls"), TEXT("House.Study")); });
			return;
		}
		Pause(.5);
		if (ThisLaunch() == 2)
		{
			Do([this] {
				Test.TestEqual(TEXT("Orm is still beaten"), Life(VaultHouse::Orm).Health, 0);
				Test.TestEqual(TEXT("So is the steward"), Life(Steward).Health, 0);
				Test.TestTrue(TEXT("The hall's bones are not"), Life(HallBones).Health > 0);
			});
			Holds(Candle, 1);
			AskOrm();
			Decide(true);
			// Quit at once. The answer has to survive.
			Do([this] { SavedAt(TEXT("Saved with the answer"), TEXT("House.Lit")); });
			return;
		}
		Do([this] {
			Test.TestFalse(TEXT("The window is dark for good"), TheHouse().IsWindowLit());
			Test.TestTrue(TEXT("Nobody is left"), TheHouse().Orm->IsHidden() && TheHouse().Eira->IsHidden() &&
			                                          TheHouse().Reunited->IsHidden());
		});
		Holds(Candle, 0);
		Objective(TEXT("Leave by the front door and tell Halvar at his shop."));
		GoOut();
	}
};

// What Game.ps1 Play -House -FromShop starts.
class FShop final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		Pause(.5);
		Objective(TEXT("Talk to Halvar at the provisions shop."));
		// Nobody can go in before Halvar has asked them to.
		Outdoors(Outside + FVector(0, 0, 92));
		Do([this] { LookAt(FrontDoor + FVector(0, -14, 110)); });
		Pause(.2);
		Do([this] {
			Test.TestTrue(TEXT("Locked, at ") + Where(),
			              HUD().InteractionPrompt().Contains(TEXT("Halvar at the shop may have the key")));
		});
		SeeHalvar();
		Choose(TEXT("Is anything else worrying you?"));
		Reads(TEXT("there's a light in one of the upstairs windows"));
		Choose(TEXT("Is it safe?"));
		Reads(TEXT("Light them as you go"));
		Dismiss();
		Objective(TEXT("Follow the west road to the old house."));
		Outdoors({-4200, -50, 700});
		Outdoors(Outside + FVector(0, 0, 92));
		EnterHouse();
		Stands(TEXT("In the hall"), Corner.Z);
	}
	void Outdoors(FVector Place)
	{
		Do([this, Place] { GoTo(Place); });
		Pause(.4);
	}
};

class FViews final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		Pause(1);
		View(TEXT("RoadEast"), {-4900, -640, 790}, FrontDoor + FVector(80, 0, 420));
		View(TEXT("RoadWest"), {-6500, -620, 1010}, FrontDoor + FVector(0, 0, 420));
		View(TEXT("Front"), {-5640, -860, 880}, FrontDoor + FVector(80, 0, 400));
		View(TEXT("Door"), Outside, FrontDoor + FVector(30, 0, 150));
		for (const FName Foe :
		     {HallBones, DiningShade, KitchenBones, GalleryShade, GalleryBones, WestBones, EastBones})
			Fell(Foe);
		Do([this] {
			for (TActorIterator<AVaultHouseLamp> Lamp(World); Lamp; ++Lamp)
				Lamp->SetLit(true);
		});
		Room(TEXT("Hall"), {450, 90, 0}, {450, 1000, 330});
		Room(TEXT("HallStair"), {700, 420, 0}, {60, 160, 90});
		Room(TEXT("HallBack"), {300, 1090, 0}, {600, 60, 200});
		Room(TEXT("Dining"), {980, 180, 0}, {1600, 600, 90});
		Room(TEXT("DiningBack"), {1640, 330, 0}, {960, 330, 110});
		Room(TEXT("Kitchen"), {1260, 880, 0}, {1500, 1450, 90});
		Room(TEXT("KitchenHearth"), {1250, 1180, 0}, {1660, 1160, 80});
		Room(TEXT("Stair"), {860, 1275, 0}, {300, 1275, 420});
		Room(TEXT("Gallery"), {225, 1080, Upstairs}, {900, 940, Upstairs + 110});
		Room(TEXT("Portrait"), {620, 960, Upstairs}, {620, 1166, Upstairs + 150});
		Room(TEXT("GalleryDown"), {120, 900, Upstairs}, {400, 100, 120});
		Room(TEXT("Eira"), {980, 960, Upstairs}, {1230, 560, Upstairs + 100});
		Room(TEXT("EiraClose"), {1170, 740, Upstairs}, {1210, 610, Upstairs + 125});
		Room(TEXT("EiraBed"), {1100, 600, Upstairs}, {1530, 1060, Upstairs + 50});
		Room(TEXT("Study"), {-80, 940, Upstairs}, {-800, 600, Upstairs + 110});
		Room(TEXT("StudyDesk"), {-300, 620, Upstairs}, {-480, 385, Upstairs + 80});
		Room(TEXT("CellarStair"), {1570, 1440, 0}, {1570, 2060, -220});
		Room(TEXT("Cellar"), {1570, 2120, Below}, {1000, 2560, Below + 90});
		Room(TEXT("CellarToys"), {1480, 2560, Below}, {1640, 2720, Below + 40});
		Room(TEXT("CellarSabre"), {1070, 2410, Below}, {925, 2410, Below + 120});
		GetCandle();
		Fell(VaultHouse::Orm);
		AskOrm();
		Pause(1.5);
		Shoot(TEXT("OrmTalk"));
		Choose(TEXT("Eira gave me her last candle."));
		Shoot(TEXT("OrmQuestion"));
		Choose(TEXT("Light the candle"));
		Pause(2);
		Shoot(TEXT("Together"));
		Dismiss();
		View(TEXT("FrontDark"), {-5640, -860, 880}, FrontDoor + FVector(80, 0, 400));
	}
	void Room(const TCHAR* Name, FVector Feet, FVector Aim)
	{
		View(Name, Corner + Feet, Corner + Aim);
	}
	void View(const TCHAR* Name, FVector Feet, FVector Aim)
	{
		Do([this, Feet, Aim] {
			GoTo(Feet + FVector(0, 0, 92));
			Player->SetControlRotation((Aim - Feet - FVector(0, 0, 154)).Rotation());
			Heal();
		});
		// Let the exposure settle.
		Pause(3.5);
		Shoot(Name);
	}
	void Shoot(const TCHAR* Name)
	{
		Pause(.4);
		Do([Name] {
			FScreenshotRequest::RequestScreenshot(FString(TEXT("House")) + Name + TEXT(".png"), false, false);
		});
		Pause(.3);
	}
};

class FDoorway final : public FHouse
{
	using FHouse::FHouse;
	void Prepare() override
	{
		Pause(.5);
		Do([this] {
			SavedAt(TEXT("Saved at once"), TEXT("House.Door"));
			Test.TestEqual(TEXT("Level"), Hero->Experience().Level(), 5);
			Test.TestTrue(TEXT("The mine is finished"), Hero->HasCompleted(VaultMineAdventure::Id));
			Test.TestTrue(TEXT("The window is lit"), TheHouse().IsWindowLit());
		});
		Objective(TEXT("Follow the west road to the old house."));
		EnterHouse();
		Stands(TEXT("In the hall"), Corner.Z);
	}
};
} // namespace HouseRoute

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseDoorwayTest, "HollowVault.HouseDoorway",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseDoorwayTest::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("CaptureRoutes")))
		ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FViews(*this))
	else
		ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FDoorway(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseShopTest, "HollowVault.HouseShop",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseShopTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FShop(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseRoutesTest, "HollowVault.HouseRoutes",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseRoutesTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FRoute(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseStoryTest, "HollowVault.HouseStory",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseStoryTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FKept(*this));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FHouseReturnTest, "HollowVault.HouseReturn",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FHouseReturnTest::RunTest(const FString&)
{
	ADD_LATENT_AUTOMATION_COMMAND(HouseRoute::FReturn(*this));
	return true;
}
#endif
