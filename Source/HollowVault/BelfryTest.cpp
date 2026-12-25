#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace BelfryWalk
{
using namespace VaultWalk;
using S = EStep;
const FStep Return[] = {{S::View}, {S::X, 4050}, {S::Y, -1390}, {S::X, 4000}};
const FStep Enter[] = {
    {S::Prompt, 0, TEXT("[E] Enter the Mourning Belfry")}, {S::Use}, {S::View}, {S::Wait, 1.2}, {S::X, 4650}};
const FStep Rite[] = {{S::Use},
                      {S::Prompt, 0, TEXT("The last crossing has been tolled")},
                      {S::Use},
                      {S::View},
                      {S::X, 4350},
                      {S::Y, -1670},
                      {S::AimAt, 0, TEXT(""), {4410, -1550, 145}},
                      {S::Prompt, 0, TEXT("[E] Sound the restored bell rope")},
                      {S::Use},
                      {S::View},
                      {S::X, 4050},
                      {S::Y, -1600},
                      {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
                      {S::Prompt, 0, TEXT("[E] Talk to Mara")},
                      {S::Capture, 0, TEXT("BelfryMara.png")},
                      {S::Use},
                      {S::ReadText, 0, TEXT("Ivar")},
                      {S::ReadText, 0, TEXT("Pull this rope")},
                      {S::Dismiss}};
const FStep Stair[] = {{S::View},
                       {S::Y, -1750},
                       {S::X, 5300},
                       {S::Y, -1170},
                       {S::X, 5100},
                       {S::Y, -150},
                       {S::X, 5500},
                       {S::AimAt, 0, TEXT(""), {5500, -254, 190}},
                       {S::Prompt, 0, TEXT("[E] Read ferry stone")},
                       {S::Use},
                       {S::ReadText, 0, TEXT("Signe, Bera")},
                       {S::ReadText, 0, TEXT("Ivar")},
                       {S::Dismiss},
                       {S::View},
                       {S::Y, 0}};

// Enter from the Tollhouse aisle with the lift lowered and return to the Belfry door.
void QueueEdda(FAutomationTestBase& Test, bool bTolled)
{
	static const FStep RideUp[] = {{S::View},
	                               {S::X, 4050},
	                               {S::Y, -1870},
	                               {S::X, 4250},
	                               {S::Y, -2490},
	                               {S::X, 4870},
	                               {S::AimAt, 0, TEXT(""), {4805, -2375, 114}},
	                               {S::Prompt, 0, TEXT("[E] Raise lift")},
	                               {S::Use},
	                               {S::Wait, 3.3},
	                               {S::View},
	                               {S::X, 5100},
	                               {S::AimAt, 0, TEXT(""), {5180, -2370, 458}},
	                               {S::Prompt, 0, TEXT("[E] Talk to Edda")}};
	QueueSteps(Test, RideUp);
	static const FStep Heard[] = {{S::Use}, {S::ReadText, 0, TEXT("I heard the last stroke")}};
	static const FStep Waiting[] = {{S::Use}, {S::ReadText, 0, TEXT("You know the rite")}};
	QueueSteps(Test, bTolled ? MakeArrayView(Heard) : MakeArrayView(Waiting));
	static const FStep RideDown[] = {{S::Dismiss},
	                                 {S::View},
	                                 {S::X, 4870},
	                                 {S::AimAt, 0, TEXT(""), {4805, -2375, 466}},
	                                 {S::Prompt, 0, TEXT("[E] Lower lift")},
	                                 {S::Use},
	                                 {S::Wait, 3.3},
	                                 {S::View},
	                                 {S::X, 4250},
	                                 {S::Y, -1870},
	                                 {S::X, 4050},
	                                 {S::Y, -1750}};
	QueueSteps(Test, RideDown);
}
// Return to the wreck through the open freight hatch and hear Tor after the last stroke.
void QueueTor(FAutomationTestBase& Test)
{
	static const FStep Visit[] = {{S::View},
	                              {S::X, 3750},
	                              {S::Y, -2160},
	                              {S::X, 2090},
	                              {S::Y, -2750},
	                              {S::X, 2250},
	                              {S::Y, -3530},
	                              {S::AimAt, 0, TEXT(""), {2250, -3680, 18}},
	                              {S::Prompt, 0, TEXT("[E] Talk to Tor")},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("The last was mine")},
	                              {S::Dismiss},
	                              {S::View},
	                              {S::Y, -2750},
	                              {S::X, 2090},
	                              {S::Y, -2160},
	                              {S::X, 3750},
	                              {S::Y, -1750},
	                              {S::X, 4050}};
	QueueSteps(Test, Visit);
}
// Start and finish on the barrow's centre line, east or west of the fire.
void QueueRuna(FAutomationTestBase& Test, TConstArrayView<FStep> Reading)
{
	static const FStep Approach[] = {
	    {S::View}, {S::X, 710}, {S::Y, -220}, {S::Speaker}, {S::Prompt, 0, TEXT("[E] Talk to Runa")},
	    {S::Use}};
	static const FStep Leave[] = {{S::Dismiss}, {S::View}, {S::Y, 0}};
	QueueSteps(Test, Approach);
	QueueSteps(Test, Reading);
	QueueSteps(Test, Leave);
}
const FStep RunaWithRelic[] = {{S::Wait, .2},
                               {S::ReadText, 0, TEXT("mother's hand")},
                               {S::ReadText, 0, TEXT("well")},
                               {S::MissingRow, 0, TEXT("How do I open the passage?")},
                               {S::Use},
                               {S::ReadText, 0, TEXT("my brother Ivar")},
                               {S::ReadText, 0, TEXT("Tollhouse")},
                               {S::Use},
                               {S::ReadText, 0, TEXT("mother's hand")}};
const FStep RelicFirst[] = {{S::X, 9680},
                            {S::AimAt, 0, TEXT(""), {9675, -148, 129}},
                            {S::Prompt, 0, TEXT("[E] Take Namesake relic")},
                            {S::Use},
                            {S::Pack},
                            {S::SelectItem, 0, TEXT("Namesake relic")},
                            {S::ReadText, 0, TEXT("mother's hand")},
                            {S::Pack},
                            {S::View},
                            {S::Pause, 0, TEXT("well in Hollowmere")},
                            {S::Prompt, 0, TEXT("[E] Open gate to Hollowmere")},
                            {S::Use},
                            {S::Wait, 1.2},
                            {S::ForwardToX, -2700},
                            {S::EyeHeight, 455},
                            {S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
                            {S::Prompt, 0, TEXT("[E] Return the Namesake")}};
const FStep RunaAfterRite[] = {{S::Wait, .2},
                               {S::ReadText, 0, TEXT("Thirteen strokes")},
                               {S::ReadText, 0, TEXT("Look for Ivar on the rim")},
                               {S::ReadText, 0, TEXT("well")},
                               {S::MissingRow, 0, TEXT("How do I open the passage?")}};
// Once the tally is read, Runa no longer sends the player to it.
const FStep RunaAfterTally[] = {
    {S::Wait, .2}, {S::Use}, {S::Wait, .2}, {S::ReadText, 0, TEXT("only count him")}};
void QueueRite(FAutomationTestBase& Test, bool bVisitEdda = false)
{
	FString Peal;
	if (FParse::Value(FCommandLine::Get(), TEXT("-CastBellPeal="), Peal))
	{
		// Watch two changes of direction from the pull before returning to the normal route.
		static const FStep Watch[] = {{S::Record, 4, TEXT("BellPeal")},
		                              {S::Wait, .6},
		                              {S::Use},
		                              {S::AimAt, 0, TEXT(""), {6070, -1750, 364}},
		                              {S::Wait, 3.5},
		                              {S::AimAt, 0, TEXT(""), {6070, -1750, 145}},
		                              {S::Wait, .25}};
		QueueSteps(Test, Watch);
		QueueSteps(Test, MakeArrayView(Rite).RightChop(1));
	}
	else if (FParse::Param(FCommandLine::Get(), TEXT("CaptureBelfry")))
	{
		// Hold the reply until Mara has finished turning back to the player.
		QueueSteps(Test, MakeArrayView(Rite).LeftChop(1));
		static const FStep Revisit[] = {
		    {S::Wait, 1.2}, {S::Capture, 0, TEXT("BelfryGreeting.png")}, {S::Dismiss}};
		QueueSteps(Test, Revisit);
	}
	else
		QueueSteps(Test, Rite);
	if (bVisitEdda)
	{
		QueueEdda(Test, true);
		QueueTor(Test);
	}
	QueueSteps(Test, Stair);
}
void QueueThreshold(FAutomationTestBase& Test)
{
	static const FStep Approach[] = {
	    {S::X, 4050}, {S::Y, -1750}, {S::X, 4350}, {S::AimAt, 0, TEXT(""), {4500, -1750, 150}}};
	QueueSteps(Test, Approach);
}
void QueueBell(FAutomationTestBase& Test)
{
	QueueBellWarden(Test);
	static const FStep Approach[] = {{S::AimAt, 0, TEXT(""), {6070, -1750, 145}},
	                                 {S::Prompt, 0, TEXT("[E] Read the roll and toll the burial bell")}};
	QueueSteps(Test, Approach);
}
} // namespace BelfryWalk

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FGuardCues, "HollowVault.GuardCues",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FGuardCues::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	QueueFerry(*this, true);
	QueueRegistry(*this, false, true);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	static const FStep Aisle[] = {{S::X, 5080}};
	QueueSteps(*this, Aisle);
	QueuePulseGuards(*this);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBelfryTest, "HollowVault.Belfry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBelfryTest::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	QueueFerry(*this);
	QueueThreshold(*this);
	static const FStep MissingLesson[] = {
	    {S::Prompt, 0, TEXT("Learn the burial rite from Edda in the Counterweight Shaft")}};
	QueueSteps(*this, MissingLesson);
	QueueSteps(*this, Return);
	QueueRegistry(*this);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	static const FStep Exposed[] = {{S::X, 4900},
	                                {S::Pause},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Iron sword")},
	                                {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
	                                {S::Enter},
	                                {S::Wait, .4}};
	QueueSteps(*this, Exposed);
	for (int Attempt = 0; Attempt < 2; ++Attempt)
	{
		QueueBell(*this);
		QueueRite(*this, Attempt == 0);
		static const FStep LoseRite[] = {{S::Y, -108},
		                                 {S::X, 6590},
		                                 {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
		                                 {S::Enter},
		                                 {S::Wait, .4},
		                                 {S::X, 4350},
		                                 {S::Y, -1670},
		                                 {S::AimAt, 0, TEXT(""), {4400, -1550, 138}},
		                                 {S::Prompt, 0, TEXT("The bell rope hangs slack")},
		                                 {S::View},
		                                 {S::Y, -1750},
		                                 {S::X, 4650}};
		QueueSteps(*this, LoseRite);
		if (Attempt == 0)
		{
			QueueEdda(*this, false);
			static const FStep ReturnToWarden[] = {{S::X, 4650}};
			QueueSteps(*this, ReturnToWarden);
		}
	}
	QueueBell(*this);
	QueueRite(*this);
	// Tell Runa before going on for the relic.
	QueueBridgeHome(*this, true);
	static const FStep ToCamp[] = {{S::X, 2730}, {S::Y, 270}, {S::X, 2270}, {S::Y, 0}};
	QueueSteps(*this, ToCamp);
	QueueRuna(*this, RunaAfterRite);
	QueueToCistern(*this);
	QueueBridgeByDoor(*this);
	QueueBridgeGuard(*this);
	static const FStep Bridge[] = {{S::X, 7500},
	                               {S::X, 7750},
	                               {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	                               {S::Enter},
	                               {S::Wait, .4}};
	QueueSteps(*this, Bridge);
	QueueVictory(*this);
	QueueDeparture(*this, true);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBelfryRelicTest, "HollowVault.RelicBelfry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FBelfryRelicTest::RunTest(const FString&)
{
	using namespace BelfryWalk;
	QueueTollhouse(*this);
	static const FStep Aisle[] = {{S::Y, 0}};
	QueueSteps(*this, Aisle);
	QueueToBridge(*this);
	QueueBridgeGuard(*this);
	static const FStep Landing[] = {{S::X, 7500}};
	QueueSteps(*this, Landing);
	QueueVictory(*this);
	QueueSteps(*this, RelicFirst);
	// Both greetings should point home before the objective reappears.
	QueueEnterShop(*this);
	static const FStep Shop[] = {
	    {S::Prompt, 0, TEXT("[E] Talk to Halvar")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Namesake")},
	    {S::ReadText, 0, TEXT("well")},
	    {S::Dismiss},
	};
	QueueSteps(*this, Shop);
	QueueLeaveShop(*this);
	QueueMeetSmith(*this);
	static const FStep Forge[] = {
	    {S::ReadText, 0, TEXT("Namesake")},
	    {S::ReadText, 0, TEXT("well")},
	    {S::MissingRow, 0, TEXT("Teach me")},
	    {S::Dismiss},
	    {S::Objective, 0, TEXT("Return the Namesake at the well.")},
	    {S::View},
	    {S::Y, 0},
	};
	QueueSteps(*this, Forge);
	static const FStep Home[] = {{S::Pack},
	                             {S::Body, 0, TEXT("Empty")},
	                             {S::SelectItem, 0, TEXT("Namesake relic")},
	                             {S::ReadText, 0, TEXT("mother's hand")},
	                             {S::Pack}};
	QueueSteps(*this, Home);
	QueueRuna(*this, RunaWithRelic);
	QueueToCistern(*this);
	static const FStep Tollhouse[] = {{S::X, 4000}, {S::Y, -1390}};
	QueueSteps(*this, Tollhouse);
	QueueRegistry(*this, false, false, true);
	static const FStep ToCamp[] = {{S::Y, 0}, {S::X, 2730}, {S::Y, 270}, {S::X, 2270}, {S::Y, 0}};
	QueueSteps(*this, ToCamp);
	QueueRuna(*this, RunaAfterTally);
	QueueToCistern(*this);
	QueueSteps(*this, Tollhouse);
	QueueThreshold(*this);
	static const FStep MissingRoll[] = {{S::Prompt, 0, TEXT("Find the passenger roll in the Ferry Grave")}};
	QueueSteps(*this, MissingRoll);
	QueueSteps(*this, Return);
	QueueFerry(*this);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	// The old keeper landing is already behind us. Bank the relic and both leads before the Warden.
	QueueSteps(*this, Return);
	QueueToSquare(*this);
	QueueSteps(*this, Home);
	static const FStep NotYet[] = {{S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	                               {S::Prompt, 0, TEXT("[E] Return the Namesake")},
	                               {S::Use},
	                               {S::Wait, .2},
	                               {S::ReadText, 0, TEXT("can never be restored")},
	                               {S::ChooseRow, 0, TEXT("Not yet")},
	                               {S::Enter},
	                               {S::Prompt, 0, TEXT("[E] Return the Namesake")}};
	QueueSteps(*this, NotYet);
	QueueToCistern(*this);
	QueueBridgeByDoor(*this);
	// The trip to Hollowmere made every checkpoint count again. Save at the keeper, then at the Belfry.
	static const FStep Keeper[] = {{S::X, 7500}, {S::X, 7000}};
	QueueSteps(*this, Keeper);
	QueueBridgeHome(*this, true);
	QueueBridgeByDoor(*this);
	// Change the gate *after* the Belfry checkpoint. A retry must reopen both leaves.
	static const FStep ShutGate[] = {
	    {S::X, 7000},       {S::X, 9680},   {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::Use},           {S::Wait, 1.2}, {S::Prompt, 0, TEXT("[E] Open gate to Hollowmere")},
	    {S::Blocked, 9800}, {S::X, 7000}};
	QueueSteps(*this, ShutGate);
	QueueBridgeHome(*this, true);
	static const FStep Fall[] = {{S::X, 4000},
	                             {S::Y, 1730},
	                             {S::X, 4670},
	                             {S::AwaitRetry, 0, TEXT("[Enter] Retry from the Mourning Belfry")},
	                             {S::Enter},
	                             {S::Wait, .4},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Namesake relic")},
	                             {S::ReadText, 0, TEXT("mother's hand")},
	                             {S::Pack}};
	QueueSteps(*this, Fall);
	QueueBell(*this);
	QueueRite(*this);
	static const FStep Leave[] = {
	    {S::X, 9680},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Namesake relic")},
	    {S::ReadText, 0, TEXT("Ivar")},
	    {S::Pack},
	    // Retry at the Belfry restored the open gate. Walk through without using it again.
	    {S::Prompt, 0, TEXT("[E] Close door")},
	    {S::ForwardToX, -2700},
	    {S::EyeHeight, 455},
	    {S::Objective, 0, TEXT("Return the Namesake at the well.")}};
	QueueSteps(*this, Leave);
	// The restored name matters more to Runa than the relic in the pack.
	QueueRuna(*this, RunaAfterRite);
	static const FStep Finish[] = {{S::X, 0},
	                               {S::X, -2700},
	                               {S::EyeHeight, 455},
	                               {S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	                               {S::Prompt, 0, TEXT("[E] Return the Namesake")},
	                               {S::Use},
	                               {S::ReadText, 0, TEXT("Ivar")},
	                               {S::ReadText, 0, TEXT("well")}};
	QueueSteps(*this, Finish);
	return true;
}

// One continuous story for a reader who has never seen the game. Finds the ferry quest before the relic,
// then carries the relic past the well, finishes the crossing and comes home.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FStoryTest, "HollowVault.Story",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FStoryTest::RunTest(const FString&)
{
	using namespace BelfryWalk;
	static const FStep Arrival[] = {{S::Wait, 2}, {S::Capture, 0, TEXT("StoryArrival.png")}};
	QueueSteps(*this, Arrival);
	QueueGreeting(*this);
	static const FStep AskRuna[] = {{S::Y, -220},
	                                {S::Speaker},
	                                {S::Use},
	                                {S::NextItem},
	                                {S::Use},
	                                {S::Wait, .2},
	                                {S::ReadText, 0, TEXT("my brother")},
	                                {S::Dismiss},
	                                {S::View},
	                                {S::Y, 0}};
	QueueSteps(*this, AskRuna);
	QueueCisternWithSupplies(*this);
	static const FStep MeetMara[] = {{S::Y, 0},
	                                 {S::X, 4000},
	                                 {S::Y, -1390},
	                                 {S::X, 4050},
	                                 {S::Y, -1600},
	                                 {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                                 {S::Prompt, 0, TEXT("[E] Talk to Mara")},
	                                 {S::Use},
	                                 {S::Wait, .2},
	                                 {S::ReadText, 0, TEXT("clerk for the ferry")},
	                                 {S::Use},
	                                 {S::Wait, .2},
	                                 {S::ReadText, 0, TEXT("Registry")},
	                                 {S::Dismiss},
	                                 {S::View},
	                                 {S::Y, -1390},
	                                 {S::X, 4210},
	                                 {S::AimAt, 0, TEXT(""), {4210, -1490, 95}},
	                                 {S::Prompt, 0, TEXT("[E] Read boarding tally")},
	                                 {S::Use},
	                                 {S::Wait, .2},
	                                 {S::ReadText, 0, TEXT("passenger roll")},
	                                 {S::Dismiss},
	                                 {S::View},
	                                 {S::X, 4000}};
	QueueSteps(*this, MeetMara);
	QueueFerry(*this);
	static const FStep Aisle[] = {{S::Y, 0}};
	QueueSteps(*this, Aisle);
	QueueToBridge(*this);
	static const FStep Bridge[] = {{S::X, 5500},
	                               {S::Y, -150},
	                               {S::AimAt, 0, TEXT(""), {5500, -254, 190}},
	                               {S::Prompt, 0, TEXT("[E] Read ferry stone")},
	                               {S::Use},
	                               {S::Wait, .2},
	                               {S::ReadText, 0, TEXT("blank")},
	                               {S::Dismiss},
	                               {S::View},
	                               {S::Capture, 0, TEXT("StoryBridge.png")},
	                               {S::Y, 0},
	                               {S::X, 6080},
	                               {S::Fight, 0, TEXT("Oathbound sentinel")},
	                               {S::Y, 0},
	                               {S::X, 7500},
	                               {S::Capture, 0, TEXT("StoryKeeper.png")}};
	QueueSteps(*this, Bridge);
	QueueVictory(*this);
	QueueSteps(*this, RelicFirst);
	// The tally is already read, so she no longer names the Tollhouse.
	static const FStep RunaKnowsTally[] = {{S::Wait, .2}, {S::ReadText, 0, TEXT("mother's hand")},
	                                       {S::Use},      {S::ReadText, 0, TEXT("only count him")},
	                                       {S::Use},      {S::ReadText, 0, TEXT("mother's hand")}};
	QueueRuna(*this, RunaKnowsTally);
	QueueToCistern(*this);
	static const FStep Tollhouse[] = {{S::X, 4000}, {S::Y, -1390}};
	QueueSteps(*this, Tollhouse);
	QueueRegistry(*this, false, false, true);
	QueueThreshold(*this);
	QueueSteps(*this, Enter);
	static const FStep Belfry[] = {{S::Capture, 0, TEXT("StoryBelfry.png")}};
	QueueSteps(*this, Belfry);
	QueueBell(*this);
	QueueRite(*this, true);
	QueueBridgeHome(*this, true);
	static const FStep ToCamp[] = {{S::X, 2730}, {S::Y, 270}, {S::X, 2270}, {S::Y, 0}};
	QueueSteps(*this, ToCamp);
	QueueRuna(*this, RunaAfterRite);
	static const FStep Home[] = {
	    {S::X, 0}, {S::X, -2700}, {S::EyeHeight, 455},           {S::AimAt, 0, TEXT(""), {-2650, 180, 369}},
	    {S::Use},  {S::Wait, .2}, {S::ReadText, 0, TEXT("Ivar")}};
	QueueSteps(*this, Home);
	return true;
}

#endif
