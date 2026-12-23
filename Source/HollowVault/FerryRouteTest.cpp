#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalkSteps.h"
#include "VaultWalk.h"
#include "Misc/AutomationTest.h"

// Prototype. Walk the ferry rooms from the cistern to the keeper without tolling the bell.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FFerryRouteTest, "HollowVault.FerryRoute",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FFerryRouteTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	static const FStep Arm[] = {{S::AimAt, 0, TEXT(""), {3200, 0, 3}},
	                            {S::Prompt, 0, TEXT("[E] Take Sunbrand")},
	                            {S::Use},
	                            {S::Draw},
	                            {S::View},
	                            {S::X, 3250},
	                            {S::AimAt, 0, TEXT(""), {3370, -95, 82}},
	                            {S::Capture, 0, TEXT("NewRouteShield.png")},
	                            {S::Prompt, 0, TEXT("[E] Take Round shield")},
	                            {S::Use},
	                            {S::View}};
	QueueSteps(*this, Arm);
	QueueHound(*this);
	static const FStep Collapse[] = {
	    {S::View},          {S::Y, 0},    {S::X, 4520},  {S::Capture, 0, TEXT("NewRouteCollapse.png")},
	    {S::Blocked, 4825}, {S::X, 4000}, {S::Y, -1390}, {S::X, 4050},
	    {S::Y, -1870},      {S::X, 4250}, {S::Y, -2790}};
	QueueSteps(*this, Collapse);
	QueueInkMoth(*this, false);
	static const FStep Edda[] = {{S::View},
	                             {S::X, 4250},
	                             {S::Y, -3410},
	                             {S::X, 5060},
	                             {S::Y, -2520},
	                             {S::EyeHeight, 520},
	                             {S::AimAt, 0, TEXT(""), {5090, -2330, 450}},
	                             {S::Capture, 0, TEXT("NewRouteEdda.png")},
	                             {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                             {S::Prompt, 0, TEXT("[E] Talk to Edda")},
	                             {S::View},
	                             {S::Y, -2300},
	                             {S::AimAt, 0, TEXT(""), {5900, -1750, 200}},
	                             {S::Capture, 0, TEXT("NewRouteBelfry.png")},
	                             {S::View},
	                             {S::Y, -2220},
	                             {S::X, 4770},
	                             {S::Y, -1900},
	                             {S::EyeHeight, 160},
	                             {S::AimAt, 0, TEXT(""), {4900, -2290, 260}},
	                             {S::Capture, 0, TEXT("NewRouteStair.png")},
	                             {S::View},
	                             {S::Y, -1750},
	                             {S::X, 4590},
	                             {S::Turn, 180},
	                             {S::Prompt, 0, TEXT("[E] Open the door to the Tollhouse")},
	                             {S::View},
	                             {S::X, 4900},
	                             {S::Y, -1150},
	                             {S::X, 5100},
	                             {S::Y, -200},
	                             {S::AimAt, 0, TEXT(""), {4600, 0, 160}},
	                             {S::Capture, 0, TEXT("NewRouteLookBack.png")},
	                             {S::View},
	                             {S::X, 6080},
	                             {S::Fight, 0, TEXT("Vault hound")},
	                             {S::View},
	                             {S::X, 6250},
	                             {S::Y, 565},
	                             {S::EyeHeight, 480},
	                             {S::Turn, 90},
	                             {S::Prompt, 0, TEXT("[E] Lift chapel bar")},
	                             {S::Capture, 0, TEXT("NewRouteBar.png")},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 7500}};
	QueueSteps(*this, Edda);
	return true;
}
#endif
