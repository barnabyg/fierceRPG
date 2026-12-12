#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using S = VaultWalk::EStep;
}

void VaultWalk::QueueMeetSmith(FAutomationTestBase& Test)
{
	static const FStep Visit[] = {
	    {S::View},
	    {S::X, -2450},
	    {S::AimAt, 0, TEXT(""), {-1950, 390, 466}},
	    {S::Capture, 0, TEXT("Smithy.png")},
	    {S::View},
	    {S::X, -1950},
	    {S::Y, 220},
	    {S::AimAt, 0, TEXT(""), {-1950, 390, 407}},
	    {S::Prompt, 0, TEXT("[E] Talk to Bryn the blacksmith")},
	    {S::Capture, 0, TEXT("Bryn.png")},
	    {S::Use},
	    {S::Wait, .7},
	    {S::Portrait, 0, TEXT(""), {-1950, 390, 417}},
	    {S::Capture, 0, TEXT("BrynGreeting.png")},
	};
	QueueSteps(Test, Visit);
}

void VaultWalk::QueueAcceptLesson(FAutomationTestBase& Test)
{
	static const FStep Accept[] = {
	    {S::ChooseRow, 0, TEXT("Teach me")}, {S::Use},     {S::ReadText, 0, TEXT("iron ingot")},
	    {S::ReadText, 0, TEXT("counter")},   {S::Dismiss}, {S::Objective, 0, TEXT("iron ingot")},
	};
	QueueMeetSmith(Test);
	QueueSteps(Test, Accept);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSmithyTest, "HollowVault.Smithy",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSmithyTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Arrival[] = {
	    {S::Objective, 0, TEXT("blacksmith by the well")},
	    {S::Pause, 0, TEXT("blacksmith by the well")},
	};
	static const FStep Early[] = {
	    {S::View},
	    {S::X, -2290},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), {-2290, 350, 392}},
	    {S::Prompt, 0, TEXT("[E] Use leather bench")},
	    {S::Capture, 0, TEXT("LeatherBench.png")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("blacksmith")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, -2120},
	    {S::AimAt, 0, TEXT(""), {-2120, 280, 390}},
	    {S::Prompt, 0, TEXT("[E] Use anvil")},
	    {S::Capture, 0, TEXT("Anvil.png")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("blacksmith")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, -1630},
	    {S::AimAt, 0, TEXT(""), {-1630, 350, 398}},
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
	    {S::MissingRow, 0, TEXT("Teach me")}, {S::ReadText, 0, TEXT("iron ingot")},
	    {S::ReadText, 0, TEXT("counter")},    {S::Dismiss},
	    {S::Pause, 0, TEXT("iron ingot")},
	};
	QueueSteps(*this, Arrival);
	QueueSteps(*this, Early);
	QueueSteps(*this, Leave);
	QueueMeetSmith(*this);
	QueueSteps(*this, Decline);
	QueueSteps(*this, Leave);
	QueueAcceptLesson(*this);
	QueueSteps(*this, Leave);
	QueueMeetSmith(*this);
	QueueSteps(*this, Resume);
	static const FStep Buy[] = {
	    {S::View},
	    {S::Y, 177},
	    {S::X, -1630},
	    {S::AimAt, 0, TEXT(""), {-1630, 350, 398}},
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
	return true;
}
#endif
