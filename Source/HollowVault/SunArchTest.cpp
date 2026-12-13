#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSunArchTest, "HollowVault.SunArch",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FSunArchTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	static const FStep ArchApproach[] = {
	    {S::View},
	    {S::Y, 0},
	    {S::X, -1350},
	};
	// Walk at the centre, then sprint and jump at opposite edges of the opening.
	static const FStep Refused[] = {
	    {S::Use},
	    {S::Blocked, -1245},
	    {S::X, -1580},
	    {S::Y, 72},
	    {S::Sprint},
	    {S::Blocked, -1245},
	    {S::Walk},
	    {S::X, -1580},
	    {S::Y, -72},
	    {S::Sprint},
	    {S::JumpAtX, -1390},
	    {S::Wait, 1},
	    {S::Blocked, -1245},
	    {S::Walk},
	    {S::X, -1630},
	    {S::Y, 0},
	};
	static const FStep New[] = {{S::Prompt, 0, TEXT("Speak to the blacksmith by the well.")}};
	static const FStep Accepted[] = {{S::Prompt, 0, TEXT("Buy an iron ingot at the smith's counter.")}};
	static const FStep Bought[] = {{S::Prompt, 0, TEXT("Use the anvil beside the forge.")}};
	QueueSteps(*this, ArchApproach);
	QueueSteps(*this, New);
	QueueSteps(*this, Refused);
	QueueAcceptLesson(*this);
	QueueSteps(*this, ArchApproach);
	QueueSteps(*this, Accepted);
	QueueSteps(*this, Refused);
	QueuePurchaseIngot(*this);
	QueueSteps(*this, ArchApproach);
	QueueSteps(*this, Bought);
	QueueSteps(*this, Refused);

	QueueForgeSword(*this);
	static const FStep Open[] = {
	    {S::X, -1350}, {S::Prompt, 0, TEXT("[E] Open sun arch")}, {S::Use}, {S::Wait, 1.2}, {S::Prompt},
	};
	QueueSteps(*this, Open);
	// Opening the arch alone does not release the lesson sword for sale.
	QueueEnterShop(*this);
	static const FStep Protect[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1   Equipped")},
	    {S::ReadText, 0, TEXT("sun arch")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   8 marks")},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	QueueSteps(*this, Protect);
	QueueLeaveShop(*this);
	static const FStep Cross[] = {
	    {S::X, 0},
	    {S::EyeHeight, 155},
	    {S::Pack},
	    {S::Hand, 1, TEXT("Iron sword")},
	    {S::ReadText, 0, TEXT("Stowed.")},
	    {S::Pack},
	    {S::Draw},
	    {S::Wait, .8},
	    {S::Pack},
	    {S::ReadText, 0, TEXT("Drawn.")},
	    {S::Pack},
	};
	QueueSteps(*this, Cross);
	QueueEnterShop(*this);
	static const FStep After[] = {
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1   Equipped")},
	    {S::ReadText, 0, TEXT("Change equipment")},
	};
	QueueSteps(*this, After);
	return true;
}
#endif
