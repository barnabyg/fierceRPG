#if WITH_DEV_AUTOMATION_TESTS
#include "VaultWalkSteps.h"
#include "VaultWalk.h"
#include "Misc/AutomationTest.h"

using S = VaultWalk::EStep;

void VaultWalk::QueueToBridge(FAutomationTestBase& Test, bool bMothFallen)
{
	static const FStep Gallery[] = {{S::View},    {S::Y, 0},     {S::X, 4000}, {S::Y, -1390},
	                                {S::X, 4050}, {S::Y, -1870}, {S::X, 4250}, {S::Y, -2790}};
	QueueSteps(Test, Gallery);
	if (!bMothFallen)
		QueueInkMoth(Test, false);
	// Wait out the first pulse behind the stair, then cross while the Warden recovers.
	static const FStep Stair[] = {{S::View},     {S::X, 4250},  {S::Y, -3410}, {S::X, 5060},
	                              {S::Y, -2220}, {S::X, 4770},  {S::Wait, 3},  {S::Y, -1750},
	                              {S::X, 4900},  {S::Y, -1150}, {S::X, 5100},  {S::Y, 0}};
	QueueSteps(Test, Stair);
}
void VaultWalk::QueueBridgeHome(FAutomationTestBase& Test, bool bDoorOpen)
{
	// The west pier shelters this corner from the first pulse.
	static const FStep Belfry[] = {{S::View},     {S::Y, 0},    {S::X, 5100},  {S::Y, -1150}, {S::X, 4950},
	                               {S::Y, -1400}, {S::Wait, 3}, {S::Y, -1750}, {S::X, 4590}};
	QueueSteps(Test, Belfry);
	static const FStep Unlatch[] = {{S::Turn, 180},
	                                {S::Prompt, 0, TEXT("[E] Open the door to the Tollhouse")},
	                                {S::Use},
	                                {S::Wait, 1.3},
	                                {S::View}};
	if (!bDoorOpen)
		QueueSteps(Test, Unlatch);
	static const FStep Hall[] = {{S::X, 4050}, {S::Y, -1390}, {S::X, 4000}, {S::Y, 0}};
	QueueSteps(Test, Hall);
}
void VaultWalk::QueueBridgeFromBelfry(FAutomationTestBase& Test)
{
	static const FStep Cross[] = {{S::View},    {S::Y, -1750}, {S::X, 4910}, {S::Y, -1960},
	                              {S::Wait, 3}, {S::Y, -1150}, {S::X, 5100}, {S::Y, 0}};
	QueueSteps(Test, Cross);
}
void VaultWalk::QueueBridgeByDoor(FAutomationTestBase& Test)
{
	static const FStep Hall[] = {{S::View}, {S::Y, 0}, {S::X, 4000}, {S::Y, -1390}, {S::X, 4050}};
	QueueSteps(Test, Hall);
	QueueBridgeFromBelfry(Test);
}
void VaultWalk::QueueBridgeGuard(FAutomationTestBase& Test)
{
	static const FStep Duel[] = {
	    {S::View}, {S::X, 6080}, {S::Fight, 0, TEXT("Oathbound sentinel")}, {S::View}, {S::Y, 0}};
	QueueSteps(Test, Duel);
}
void VaultWalk::QueueTakeShield(FAutomationTestBase& Test)
{
	static const FStep Take[] = {{S::View},
	                             {S::Y, 0},
	                             {S::X, 3300},
	                             {S::AimAt, 0, TEXT(""), {3370, -95, 98}},
	                             {S::Prompt, 0, TEXT("[E] Take Round shield")},
	                             {S::Use},
	                             {S::View}};
	QueueSteps(Test, Take);
}

// Walk the ferry rooms from the cistern to the keeper without tolling the bell.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRouteFerryTest, "HollowVault.RouteFerry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FRouteFerryTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	static const FStep Arm[] = {{S::AimAt, 0, TEXT(""), {3200, 0, 3}},
	                            {S::Prompt, 0, TEXT("[E] Take Sunbrand")},
	                            {S::Use},
	                            {S::Draw},
	                            {S::View},
	                            {S::X, 3250},
	                            {S::AimAt, 0, TEXT(""), {3370, -95, 98}},
	                            {S::Capture, 0, TEXT("RouteFerryShield.png")},
	                            {S::Prompt, 0, TEXT("[E] Take Round shield")},
	                            {S::Use},
	                            {S::View},
	                            {S::X, 3400},
	                            {S::AimAt, 0, TEXT(""), {3437, -110, 114}},
	                            {S::Prompt, 0, TEXT("[E] Read watch orders")},
	                            {S::Use},
	                            {S::ReadText, 0, TEXT("The hound keeps the crossing")},
	                            {S::ReadText, 0, TEXT("No relief is coming")},
	                            {S::Dismiss},
	                            {S::View}};
	QueueSteps(*this, Arm);
	QueueHound(*this);
	static const FStep Collapse[] = {
	    {S::View},          {S::Y, 0},    {S::X, 4520},  {S::Capture, 0, TEXT("RouteFerryCollapse.png")},
	    {S::Blocked, 4855}, {S::X, 4000}, {S::Y, -1390}, {S::X, 4050},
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
	                             {S::Capture, 0, TEXT("RouteFerryEdda.png")},
	                             {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                             {S::Prompt, 0, TEXT("[E] Talk to Edda")},
	                             {S::View},
	                             {S::Y, -2300},
	                             {S::AimAt, 0, TEXT(""), {5900, -1750, 200}},
	                             {S::Capture, 0, TEXT("RouteFerryBelfry.png")},
	                             {S::View},
	                             {S::Y, -2220},
	                             {S::X, 4770},
	                             {S::Y, -1900},
	                             {S::EyeHeight, 160},
	                             {S::AimAt, 0, TEXT(""), {4900, -2290, 260}},
	                             {S::Capture, 0, TEXT("RouteFerryStair.png")},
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
	                             {S::Capture, 0, TEXT("RouteFerryLookBack.png")},
	                             {S::View},
	                             // The ravine is a detour with steps back, closed below the landing.
	                             {S::Y, -380},
	                             {S::X, 5850},
	                             {S::Y, -560},
	                             {S::X, 5100},
	                             {S::EyeHeight, -346},
	                             {S::Turn, -90},
	                             {S::Blocked, 5100},
	                             {S::EyeHeight, -346},
	                             {S::View},
	                             {S::X, 5850},
	                             {S::Y, -390},
	                             {S::X, 5100},
	                             {S::Y, -200},
	                             {S::X, 6080},
	                             {S::Fight, 0, TEXT("Oathbound sentinel")},
	                             {S::View},
	                             {S::X, 6250},
	                             {S::Y, 565},
	                             {S::EyeHeight, 480},
	                             {S::Turn, 90},
	                             {S::Prompt, 0, TEXT("[E] Lift chapel bar")},
	                             {S::Capture, 0, TEXT("RouteFerryBar.png")},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::X, 7500}};
	QueueSteps(*this, Edda);
	return true;
}
#endif
