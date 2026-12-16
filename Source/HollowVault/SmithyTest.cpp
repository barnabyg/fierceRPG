#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using S = VaultWalk::EStep;
}

static void QueueSmithVisit(FAutomationTestBase& Test, bool bAcceptLesson)
{
	using namespace VaultWalk;
	static const FStep SmithyApproach[] = {
	    {S::View},
	    {S::X, -2450},
	    {S::AimAt, 0, TEXT(""), {-1950, 390, 466}},
	    {S::Capture, 0, TEXT("Smithy.png")},
	};
	QueueSteps(Test, SmithyApproach);
	// Only the motion pass lingers to inspect the iron bands and post foot.
	FString Take;
	if (FParse::Value(FCommandLine::Get(), TEXT("-CastSmithyPan="), Take))
	{
		static const FStep Inspect[] = {{S::Pan, 92, TEXT(""), {}, TEXT("SmithyPan")}};
		QueueSteps(Test, Inspect);
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("JourneyViews")))
	{
		static const FStep Wear[] = {{S::AimAt, 0, TEXT(""), {-2600, 155, 330}},
		                             {S::Capture, 0, TEXT("Runoff.png")},
		                             {S::AimAt, 0, TEXT(""), {-2160, 305, 328}},
		                             {S::Capture, 0, TEXT("Charcoal.png")}};
		QueueSteps(Test, Wear);
	}
	static const FStep Visit[] = {
	    {S::View},
	    {S::X, -1950},
	    {S::Y, 220, TEXT(""), {}, TEXT("Bryn")},
	    {S::AimAt, 0, TEXT(""), {-1950, 390, 407}},
	    {S::Prompt, 0, TEXT("[E] Talk to Bryn the blacksmith")},
	    {S::Capture, 0, TEXT("Bryn.png")},
	    {S::Use},
	    {S::Wait, .7},
	    {S::Portrait, 0, TEXT(""), {-1950, 390, 417}},
	    {S::Capture, 0, TEXT("BrynGreeting.png")},
	};

	static const FStep Accept[] = {
	    {S::ChooseRow, 0, TEXT("Teach me")}, {S::Use},     {S::ReadText, 0, TEXT("iron ingot")},
	    {S::ReadText, 0, TEXT("counter")},   {S::Dismiss}, {S::Objective, 0, TEXT("iron ingot")},
	};
	// Keep the exchange in one latent command so the recorder spans both pages.
	static const auto Lesson = [] {
		TArray<FStep> Steps(Visit, UE_ARRAY_COUNT(Visit));
		if (FParse::Param(FCommandLine::Get(), TEXT("BrynViews")))
			Steps.Add(FStep{S::Record, 5, TEXT("Lesson")});
		Steps.Append(Accept, UE_ARRAY_COUNT(Accept));
		return Steps;
	}();
	if (bAcceptLesson)
		QueueSteps(Test, Lesson);
	else
		QueueSteps(Test, Visit);
}

void VaultWalk::QueueMeetSmith(FAutomationTestBase& Test)
{
	QueueSmithVisit(Test, false);
}

void VaultWalk::QueueAcceptLesson(FAutomationTestBase& Test)
{
	QueueSmithVisit(Test, true);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSmithyTest, "HollowVault.Smithy",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSmithyTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Arrival[] = {
	    {S::Capture, 0, TEXT("RoadControls.png")},
	    {S::Use},
	    {S::IntroControls},
	    {S::Objective, 0, TEXT("blacksmith by the well")},
	    {S::Pause, 0, TEXT("blacksmith by the well")},
	};
	static const FStep Early[] = {
	    {S::View},
	    {S::X, VillageAim::LeatherBench.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::LeatherBench},
	    {S::Prompt, 0, TEXT("[E] Use leather bench")},
	    {S::Capture, 0, TEXT("LeatherBench.png")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("blacksmith")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Prompt, 0, TEXT("[E] Use anvil")},
	    {S::Capture, 0, TEXT("Anvil.png")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("blacksmith")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Prompt, 0, TEXT("[E] Buy materials")},
	    {S::Capture, 0, TEXT("Materials.png")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("blacksmith")},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("blacksmith by the well")},
	};
	static const FStep Decline[] = {
	    {S::ReadText, 0, TEXT("Runa")},
	    {S::ReadText, 0, TEXT("fire")},
	    {S::ReadText, 0, TEXT("promised")},
	    {S::MenuRow, 0, TEXT("Teach me")},
	    {S::ChooseRow, 0, TEXT("Leave")},
	    {S::Enter},
	    {S::Prompt, 0, TEXT("[E] Talk to Bryn the blacksmith")},
	};
	static const FStep Leave[] = {
	    {S::View},
	    {S::Y, 0},
	    {S::X, -2700},
	    {S::Prompt},
	};
	static const FStep Resume[] = {
	    {S::MissingRow, 0, TEXT("Teach me")},        {S::ReadText, 0, TEXT("iron ingot")},
	    {S::ReadText, 0, TEXT("counter")},           {S::Dismiss},
	    {S::CompactControls, 0, TEXT("iron ingot")}, {S::Capture, 0, TEXT("LessonObjective.png")},
	    {S::Pause, 0, TEXT("iron ingot")},           {S::CompactControls, 0, TEXT("iron ingot")},
	};
	QueueSteps(*this, Arrival);
	QueueSteps(*this, Early);
	QueueSteps(*this, Leave);
	QueueMeetSmith(*this);
	if (FParse::Param(FCommandLine::Get(), TEXT("BrynViews")))
	{
		static const FStep Greeting[] = {
		    {S::Record, 10, TEXT("Interruption")},
		    {S::Capture, 0, TEXT("BrynFirst.png")},
		    {S::Wait, .6},
		};
		// Keep the recorder running across Leave and the immediate second greeting.
		static const auto Interrupted = [] {
			TArray<FStep> Steps(Greeting, UE_ARRAY_COUNT(Greeting));
			Steps.Append(Decline, UE_ARRAY_COUNT(Decline));
			Steps.Add(FStep{S::Use});
			Steps.Add(FStep{S::Wait, 1.1});
			Steps.Add(FStep{S::Capture, 0, TEXT("BrynAgain.png")});
			Steps.Append(Decline, UE_ARRAY_COUNT(Decline));
			Steps.Add(FStep{S::Wait, 1.4});
			return Steps;
		}();
		QueueSteps(*this, Interrupted);
	}
	else
		QueueSteps(*this, Decline);
	if (FParse::Param(FCommandLine::Get(), TEXT("BrynViews")))
	{
		static const FStep Close[] = {
		    {S::View},
		    {S::Y, 300},
		    {S::AimAt, 0, TEXT(""), {-1950, 390, 407}},
		    {S::Prompt, 0, TEXT("[E] Talk to Bryn the blacksmith")},
		    {S::Capture, 0, TEXT("BrynNear.png")},
		    {S::View},
		    {S::X, -1870},
		    {S::AimAt, 0, TEXT(""), {-1950, 390, 407}},
		    {S::Capture, 0, TEXT("BrynSide.png")},
		    {S::View},
		    {S::Y, 250},
		    {S::X, -2005},
		    {S::AimAt, 0, TEXT(""), {-1950, 390, 378}},
		    {S::Capture, 0, TEXT("BrynAnvil.png")},
		};
		QueueSteps(*this, Close);
	}
	QueueSteps(*this, Leave);
	QueueAcceptLesson(*this);
	QueueSteps(*this, Leave);
	QueueMeetSmith(*this);
	if (FParse::Param(FCommandLine::Get(), TEXT("BrynViews")))
	{
		static const auto Reminder = [] {
			TArray<FStep> Steps = {{S::Record, 6, TEXT("Reminder")}, {S::Wait, 1.5}};
			Steps.Append(Resume, UE_ARRAY_COUNT(Resume));
			return Steps;
		}();
		QueueSteps(*this, Reminder);
	}
	else
		QueueSteps(*this, Resume);
	static const FStep Buy[] = {
	    {S::View},
	    {S::Y, 177},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Use},
	    {S::ReadText, 0, TEXT("iron ingot at the smith's counter")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Prompt, 0, TEXT("[E] Buy materials")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   10 marks")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::MissingRow, 0, TEXT("Sell")},
	    {S::NextItem},
	    {S::MenuRow, 1, TEXT("Iron ingot   x1")},
	    {S::ReadText, 0, TEXT("2 marks each")},
	    {S::ReadText, 0, TEXT("1 in stock")},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("iron ingot")},
	    {S::Pack},
	    {S::MissingItem, 0, TEXT("Iron ingot")},
	    {S::Purse, 0, TEXT("10 marks")},
	    {S::Pack},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::Enter},
	    {S::ReadText, 0, TEXT("Purse   8 marks")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x0")},
	    {S::ReadText, 0, TEXT("anvil")},
	    {S::Enter},
	    {S::Dismiss},
	    {S::Use},
	    {S::ReadText, 0, TEXT("anvil")},
	    {S::Use},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("anvil")},
	    {S::Pack},
	    {S::Purse, 0, TEXT("8 marks")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::Pack},
	};
	QueueSteps(*this, Buy);
	QueueSteps(*this, Leave);
	QueueMeetSmith(*this);
	static const FStep Return[] = {{S::ReadText, 0, TEXT("anvil")}, {S::Dismiss}};
	QueueSteps(*this, Return);
	// Keep the four matched takes intact. Watch the anvil reminder from the counter side.
	FString SideTake;
	if (FParse::Value(FCommandLine::Get(), TEXT("-CastBrynSide="), SideTake))
	{
		static const FStep Side[] = {
		    {S::View},
		    {S::Y, 300},
		    {S::X, -1870},
		    {S::AimAt, 0, TEXT(""), {-1950, 390, 407}},
		    {S::Prompt, 0, TEXT("[E] Talk to Bryn the blacksmith")},
		    {S::Record, 7, TEXT("BrynSide")},
		    {S::Wait, 2},
		    {S::Use},
		    {S::Wait, 1},
		    {S::ReadText, 0, TEXT("anvil")},
		    {S::Dismiss},
		    {S::Objective, 0, TEXT("anvil")},
		};
		QueueSteps(*this, Side);
	}
	static const FStep Inspect[] = {
	    {S::View},
	    {S::Y, 177},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Prompt, 0, TEXT("[E] Use anvil")},
	    {S::Use},
	    {S::NextItem},
	    {S::MenuRow, 1, TEXT("Leave")},
	    {S::ChooseRow, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Iron ingot   1 owned / 1 required")},
	    {S::Capture, 0, TEXT("SwordRecipe.png")},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("anvil")},
	    {S::Pack},
	    {S::Purse, 0, TEXT("8 marks")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::MissingItem, 0, TEXT("Iron sword")},
	    {S::Pack},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Iron sword")},
	    {S::ChooseRow, 0, TEXT("Leave")},
	    {S::Enter},
	    {S::Objective, 0, TEXT("anvil")},
	    {S::Prompt, 0, TEXT("[E] Use anvil")},
	};
	QueueSteps(*this, Inspect);
	return true;
}

void VaultWalk::QueueFirstSword(FAutomationTestBase& Test)
{
	QueueBuyLessonIngot(Test);
	QueueForgeSword(Test);
}

void VaultWalk::QueueForgeSword(FAutomationTestBase& Test)
{
	static const FStep Forge[] = {
	    {S::View},
	    {S::Y, 177},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Prompt, 0, TEXT("[E] Use anvil")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword")},
	    {S::Enter},
	    {S::ReadText, 0, TEXT("Runa")},
	    {S::ReadText, 0, TEXT("Iron sword equipped. Press R to draw.")},
	    {S::Capture, 0, TEXT("FirstSword.png")},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("Find Runa in the barrow.")},
	    {S::View},
	    {S::Y, 0},
	    {S::X, -2700},
	};
	QueueSteps(Test, Forge);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAnvilLessonTest, "HollowVault.AnvilLesson",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAnvilLessonTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	QueueEnterShop(*this);
	static const FStep Tonic[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   2 marks")},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	QueueSteps(*this, Tonic);
	QueueLeaveShop(*this);
	QueueFirstSword(*this);
	static const FStep Sword[] = {
	    {S::Pack},
	    {S::Hand, 2, TEXT("Iron sword")},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::MissingItem, 0, TEXT("Iron ingot")},
	    {S::Purse, 0, TEXT("0 marks")},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1   Equipped")},
	    {S::ReadText, 0, TEXT("20 quick damage, 45 power damage")},
	    {S::ReadText, 0, TEXT("Stowed.")},
	    {S::Pack},
	    {S::Draw},
	    {S::Wait, .8},
	    {S::Pack},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::Pack},
	    {S::Draw},
	    {S::Wait, .8},
	    {S::Pack},
	    {S::ReadText, 0, TEXT("Stowed.")},
	    {S::Pack},
	};
	QueueSteps(*this, Sword);
	QueueMeetSmith(*this);
	static const FStep Return[] = {
	    {S::MissingRow, 0, TEXT("Teach me")},
	    {S::ReadText, 0, TEXT("Runa")},
	    {S::Dismiss},
	    {S::View},
	    {S::Y, 0},
	};
	QueueSteps(*this, Return);
	QueueEnterShop(*this);
	static const FStep Visit[] = {
	    {S::Use},  {S::ReadText, 0, TEXT("Runa")},   {S::Dismiss},
	    {S::Pack}, {S::Hand, 2, TEXT("Iron sword")}, {S::Purse, 0, TEXT("0 marks")},
	    {S::Pack},
	};
	QueueSteps(*this, Visit);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FAnvilTradeTest, "HollowVault.AnvilTrade",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FAnvilTradeTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	QueueFirstSword(*this);
	static const FStep Return[] = {
	    {S::X, VillageAim::Anvil.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Iron ingot   0 owned / 1 required")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Need 1 more")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Hand, 1, TEXT("Iron sword")},
	    {S::Purse, 0, TEXT("8 marks")},
	    {S::Pack},
	    {S::Draw},
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather   x4")},
	    {S::ReadText, 0, TEXT("3 marks each")},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Leather   x3")},
	    {S::ChooseRow, 0, TEXT("Iron ingot   x4")},
	    {S::Use},
	    {S::Enter},
	    {S::MenuRow, 1, TEXT("Iron ingot   x2")},
	    {S::ReadText, 0, TEXT("Purse   1 mark.")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Iron ingot   2 owned / 1 required")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Iron sword added to pack.")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Hand, 4, TEXT("Iron sword")},
	    {S::MenuRow, 0, TEXT("Leather   x1")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::Purse, 0, TEXT("1 mark")},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1   Equipped")},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::Use},
	    {S::Pack},
	    {S::View},
	    {S::Y, 0},
	};
	QueueSteps(*this, Return);
	QueueEnterShop(*this);
	static const FStep Sell[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::ReadText, 0, TEXT("sun arch")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   1 mark.")},
	    {S::Dismiss},
	    {S::Dismiss},
	    {S::Pack},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::Use},
	    {S::Pack},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::ReadText, 0, TEXT("Offers 1 mark each.")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   2 marks")},
	    {S::MissingRow, 0, TEXT("Iron sword   x1")},
	    {S::MenuRow, 0, TEXT("Iron sword   x1   Equipped")},
	};
	QueueSteps(*this, Sell);
	return true;
}

void VaultWalk::QueueLeatherArmour(FAutomationTestBase& Test)
{
	static const FStep Counter[] = {
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather   x4")},
	    {S::ReadText, 0, TEXT("3 marks each")},
	    {S::Use},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::LeatherBench.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::LeatherBench},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Leather   1 owned / 2 required")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Need 1 more")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::MenuRow, 0, TEXT("Leather   x1")},
	    {S::MissingItem, 0, TEXT("Leather armour")},
	    {S::Purse, 0, TEXT("5 marks")},
	    {S::Pack},
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather   x3")},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Leather   x2")},
	    {S::Dismiss},
	};
	static const FStep Bench[] = {
	    {S::View},
	    {S::X, VillageAim::LeatherBench.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::LeatherBench},
	    {S::Prompt, 0, TEXT("[E] Use leather bench")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather armour")},
	    {S::MissingRow, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Leather   2 owned / 2 required")},
	    {S::ReadText, 0, TEXT("2 less damage")},
	    {S::Capture, 0, TEXT("LeatherRecipe.png")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::MenuRow, 0, TEXT("Leather   x2")},
	    {S::MissingItem, 0, TEXT("Leather armour")},
	    {S::Pack},
	    {S::Use},
	    {S::Enter},
	    {S::ReadText, 0, TEXT("Leather armour added to pack.")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Hand, 2, TEXT("Iron sword")},
	    {S::Purse, 0, TEXT("2 marks")},
	    {S::MissingItem, 0, TEXT("Leather")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1")},
	    {S::Pack},
	    {S::View},
	    {S::Y, 0},
	    {S::X, -2700},
	};
	QueueSteps(Test, Counter);
	QueueSteps(Test, Bench);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLeatherBenchTest, "HollowVault.LeatherBench",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FLeatherBenchTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	QueueFirstSword(*this);
	QueueLeatherArmour(*this);
	static const FStep Wear[] = {
	    {S::Draw},
	    {S::Wait, .8},
	    {S::Pack},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::Body, 0, TEXT("Empty")},
	    {S::ItemCategory, 0, TEXT("Equipment")},
	    {S::ReadText, 0, TEXT("2 less damage per unblocked hit")},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Leather armour   x1   Worn")},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::Capture, 0, TEXT("LeatherPack.png")},
	    {S::SelectItem, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Enter},
	    {S::MenuRow, 1, TEXT("Leather armour   x1")},
	    {S::Body, 0, TEXT("Empty")},
	    {S::SelectItem, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::Pack},
	};
	QueueSteps(*this, Wear);
	QueueEnterShop(*this);
	static const FStep Sell[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   2 marks")},
	    {S::ReadText, 0, TEXT("Remove")},
	    {S::Dismiss},
	    {S::Dismiss},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::Pack},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::ReadText, 0, TEXT("Offers 3 marks each.")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   5 marks")},
	    {S::MissingRow, 0, TEXT("Leather armour   x1")},
	};
	QueueSteps(*this, Sell);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLeatherGuardTest, "HollowVault.LeatherGuard",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FLeatherGuardTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	QueueFirstSword(*this);
	QueueLeatherArmour(*this);
	static const FStep Wear[] = {
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::SelectItem, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Stowed.")},
	    {S::Pack},
	    {S::Draw},
	};
	QueueSteps(*this, Wear);
	QueuePassage(*this);
	QueueApproach(*this);
	static const FStep Fall[] = {
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::Body, 0, TEXT("Empty")},
	    {S::Pack},
	    {S::X, 3570},
	    {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	    {S::Enter},
	    {S::Wait, 1},
	    {S::Restored, 3100},
	    {S::Pack},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::Pack},
	};
	QueueSteps(*this, Fall);
	QueueHound(*this);

	// Trade the cistern find for enough leather to wear a second suit.
	static const FStep Salvage[] = {
	    {S::Y, 0}, {S::X, 3200}, {S::AimAt, 0, TEXT(""), {3260, -95, 79}}, {S::Use}};
	QueueSteps(*this, Salvage);
	QueueToSquare(*this);
	QueueEnterShop(*this);
	static const FStep Sell[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	    {S::Use},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	QueueSteps(*this, Sell);
	QueueLeaveShop(*this);
	static const FStep Spare[] = {
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather   x2")},
	    {S::Use},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Leather   x0")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::LeatherBench.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::LeatherBench},
	    {S::Use},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Leather armour added to pack.")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::Use},
	    {S::MenuRow, 1, TEXT("Leather armour   x1   Worn")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1")},
	    {S::Pack},
	};
	QueueSteps(*this, Spare);
	QueueToCistern(*this);
	static const FStep Rack[] = {
	    {S::Y, 0},
	    {S::X, 4000},
	    {S::Y, 1730},
	    {S::X, 4520},
	    {S::Fight, 0, TEXT("Oathbound sentinel")},
	    {S::Y, 1730},
	    {S::X, 5150},
	    {S::Y, 1855},
	    {S::AimAt, 0, TEXT(""), {5090, 1940, 90}},
	    {S::Use},
	    {S::AimAt, 0, TEXT(""), {5190, 1940, 85}},
	    {S::Use},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Hand axe")},
	    {S::Use},
	    {S::SelectItem, 0, TEXT("Round shield")},
	    {S::Use},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::Use},
	    {S::Hand, 5, TEXT("Hand axe")},
	    {S::OffHand, 0, TEXT("Round shield")},
	    {S::Body, 0, TEXT("Empty")},
	    {S::Use},
	    {S::OffHand, 0, TEXT("Round shield")},
	    {S::SelectItem, 0, TEXT("Iron sword")},
	    {S::Use},
	    {S::SelectItem, 0, TEXT("Round shield")},
	    {S::Use},
	    {S::OffHand, 0, TEXT("Empty")},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::Use},
	    {S::Pack},
	    {S::Draw},
	    {S::View},
	};
	QueueSteps(*this, Rack);
	static const FStep Seedlight[] = {
	    {S::Y, 1750},
	    {S::X, 5630},
	    {S::Y, 1625},
	    {S::X, 6150},
	    {S::AimAt, 0, TEXT(""), {6150, 1100, 400}},
	    {S::RememberHealth},
	    {S::Exposed, 12, TEXT("Carried armour gives no protection")},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::Pack},
	    {S::RememberHealth},
	    {S::Exposed, 10, TEXT("Worn armour softens the next seed")},
	    {S::Pack},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::Use},
	    {S::Pack},
	    {S::RememberHealth},
	    {S::Exposed, 10, TEXT("Changing suits cannot stack protection")},
	    {S::Pack},
	    {S::Use},
	    {S::Pack},
	    {S::RememberHealth},
	    {S::Exposed, 12, TEXT("Removing the armour restores normal damage")},
	    {S::Pack},
	    {S::Use},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::Pack},
	    {S::Guard},
	    {S::BlockSeed, 140},
	};
	QueueSteps(*this, Seedlight);
	return true;
}
#endif
