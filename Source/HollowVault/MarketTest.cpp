#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMarketTest, "HollowVault.Market",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FMarketTest::RunTest(const FString&)
{
	using namespace VaultWalk;
	using S = EStep;
	static const FStep Warm[] = {{S::Wait, 4}};
	static const FStep Road[] = {{S::Segment, 1, TEXT("Road")},
	                             {S::AimAt, 0, TEXT(""), {-3870, -971, 577}},
	                             {S::Capture, 0, TEXT("Bench.png")},
	                             {S::View},
	                             {S::X, -3450},
	                             {S::Turn, 66},
	                             {S::Capture, 0, TEXT("Loft.png")},
	                             {S::Pan, 163, TEXT(""), {}, TEXT("LoftPan")},
	                             {S::View},
	                             {S::Y, 565},
	                             {S::AimAt, 0, TEXT(""), {-3850, 1160, 628}},
	                             {S::Capture, 0, TEXT("Jetty.png")},
	                             {S::View}};
	static const FStep Row[] = {{S::Segment, 2, TEXT("Row")},
	                            {S::AimAt, 0, TEXT(""), {-2820, 1450, 562}},
	                            {S::Capture, 0, TEXT("Shutters.png")},
	                            {S::View},
	                            {S::X, -2660},
	                            {S::Turn, 103},
	                            {S::Pan, 4, TEXT(""), {}, TEXT("RowPan")},
	                            {S::AimAt, 0, TEXT(""), {-1740, 1480, 680}},
	                            {S::Capture, 0, TEXT("Stack.png")},
	                            {S::View},
	                            {S::X, -1840},
	                            {S::Turn, 150},
	                            {S::Capture, 0, TEXT("RowBack.png")},
	                            {S::View},
	                            {S::Y, -485},
	                            {S::AimAt, 0, TEXT(""), {-1660, -1330, 532}},
	                            {S::Capture, 0, TEXT("Croft.png")},
	                            {S::View}};
	static const FStep Fair[] = {{S::Segment, 4, TEXT("Fair")},
	                             {S::X, -2110},
	                             {S::Turn, -38},
	                             {S::Capture, 0, TEXT("Fruit.png")},
	                             {S::View},
	                             {S::X, -3380},
	                             {S::Y, -870},
	                             {S::Turn, 180},
	                             {S::Blocked, -3438},
	                             {S::Capture, 0, TEXT("Casement.png")},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::Turn, 75},
	                             {S::Capture, 0, TEXT("Cart.png")},
	                             {S::Pan, 6, TEXT(""), {}, TEXT("FairPan")},
	                             {S::View},
	                             {S::X, -2760},
	                             {S::Turn, 68},
	                             {S::Capture, 0, TEXT("Fair.png")},
	                             {S::View}};
	static const FStep Ridge[] = {{S::Segment, 3, TEXT("Ridge")},
	                              {S::AimAt, 0, TEXT(""), {-2710, -2460, 1130}},
	                              {S::Capture, 0, TEXT("HighRoof.png")},
	                              {S::Turn, -63},
	                              {S::Pan, -121, TEXT(""), {}, TEXT("RidgePan")},
	                              {S::Turn, 180},
	                              {S::ForwardToX, -3480},
	                              {S::AimAt, 0, TEXT(""), {-5280, 423, 796}},
	                              {S::Capture, 0, TEXT("FarRoof.png")},
	                              {S::Turn, 180},
	                              {S::ForwardToX, -4190},
	                              {S::Blocked, -4355},
	                              {S::AimAt, 0, TEXT(""), {-5280, 423, 796}},
	                              {S::Capture, 0, TEXT("WestRidge.png")},
	                              {S::View},
	                              {S::X, -3170},
	                              {S::AimAt, 0, TEXT(""), {-2710, -2460, 1130}},
	                              {S::Capture, 0, TEXT("BackRoof.png")},
	                              {S::View}};
	static const FStep Shop[] = {{S::Segment, 5, TEXT("Shop")},
	                             {S::X, -2700},
	                             {S::Y, -546},
	                             {S::Turn, -90},
	                             {S::Prompt, 0, TEXT("[E] Open door")},
	                             {S::Use},
	                             {S::Wait, 1.2},
	                             {S::View},
	                             {S::Y, -890},
	                             {S::Turn, -90},
	                             {S::Capture, 0, TEXT("Goods.png")},
	                             {S::View},
	                             {S::Y, -1155},
	                             {S::AimAt, 0, TEXT(""), VillageAim::Halvar},
	                             {S::Prompt, 0, TEXT("[E] Talk to Halvar"), {}, TEXT("Halvar")},
	                             {S::Use},
	                             {S::Wait, .7},
	                             {S::ReadText, 0, TEXT("bronze pan")},
	                             {S::Capture, 0, TEXT("Merchant.png")},
	                             {S::Dismiss},
	                             {S::ViewRestored},
	                             {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	                             {S::Prompt, 0, TEXT("[E] Trade with Halvar")},
	                             {S::Capture, 0, TEXT("Scale.png")},
	                             {S::View},
	                             {S::Y, -890},
	                             {S::Turn, 90},
	                             {S::Capture, 0, TEXT("ExitShop.png")},
	                             {S::View},
	                             {S::Y, 0},
	                             {S::EyeHeight, 455}};
	QueueSteps(*this, Warm);
	if (FParse::Param(FCommandLine::Get(), TEXT("Chimneys")))
	{
		static const FStep Roofs[] = {{S::X, -3450},
		                              {S::AimAt, 0, TEXT(""), {-3733, 1326, 1240}},
		                              {S::Record, 19, TEXT("Smoke")},
		                              {S::Wait, 10},
		                              {S::PanTo, 0, TEXT(""), {-1640, 1654, 1330}},
		                              {S::PanTo, 0, TEXT(""), {-3733, 1326, 1240}},
		                              {S::Wait, 1},
		                              {S::Capture, 0, TEXT("Chimneys.png")}};
		QueueSteps(*this, Roofs);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("Sills")))
	{
		// Approach the flower box outside the timed walk.
		static const FStep Close[] = {{S::X, -3450},
		                              {S::Y, 565},
		                              {S::AimAt, 0, TEXT(""), {-3850, 1160, 628}},
		                              {S::Capture, 0, TEXT("Jetty.png")},
		                              {S::View},
		                              {S::X, -3840},
		                              {S::Turn, 90},
		                              {S::Record, 3, TEXT("Sill")},
		                              {S::ForwardToY, 690},
		                              {S::Wait, 3},
		                              {S::AimAt, 0, TEXT(""), {-3750, 790, 420}},
		                              {S::Capture, 0, TEXT("Sill.png")}};
		QueueSteps(*this, Close);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("FirBase")))
	{
		// Walk between the log cart and manor, outside the timed route.
		static const FStep Alley[] = {{S::X, -3450},
		                              {S::Y, 565},
		                              {S::AimAt, 0, TEXT(""), {-2820, 1450, 562}},
		                              {S::Capture, 0, TEXT("Shutters.png")},
		                              {S::Turn, 90},
		                              {S::Record, 4, TEXT("Alley")},
		                              {S::ForwardToY, 1460},
		                              {S::Wait, 3},
		                              {S::EyeHeight, 455},
		                              {S::AimAt, 0, TEXT(""), {-3330, 1530, 343}},
		                              {S::Capture, 0, TEXT("FirBase.png")},
		                              {S::AimAt, 0, TEXT(""), {-3052, 1450, 553}},
		                              {S::Capture, 0, TEXT("Eaves.png")}};
		QueueSteps(*this, Alley);
		if (FParse::Param(FCommandLine::Get(), TEXT("AlleyReturn")))
		{
			// Look into the recess, turn out into daylight and check back from the road.
			static const FStep Return[] = {{S::Record, 9, TEXT("AlleyReturn")},
			                               {S::AimAt, 0, TEXT(""), {-3330, 1730, 343}},
			                               {S::Wait, 1},
			                               {S::Turn, -90},
			                               {S::ForwardToY, 0},
			                               {S::Wait, .22},
			                               {S::Turn, 90},
			                               {S::Wait, 2},
			                               {S::EyeHeight, 455}};
			QueueSteps(*this, Return);
		}
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("WellVisit")))
	{
		// Inspect the well and both stands without changing the timed Fair segment.
		static const FStep Visit[] = {{S::X, -2810},
		                              {S::AimAt, 0, TEXT(""), {-2650, 255, 430}},
		                              {S::Capture, 0, TEXT("WellApproach.png")},
		                              {S::View},
		                              {S::Y, 255},
		                              {S::AimAt, 0, TEXT(""), {-2662, 255, 401}},
		                              {S::Prompt, 0, TEXT("Bring the Namesake")},
		                              {S::Capture, 0, TEXT("Pail.png")},
		                              {S::Record, 3, TEXT("Pail")},
		                              {S::Wait, 3.2},
		                              {S::View},
		                              {S::Y, 0},
		                              {S::X, -2110},
		                              {S::Y, -485},
		                              {S::Turn, -38},
		                              {S::Capture, 0, TEXT("Fruit.png")},
		                              {S::View},
		                              {S::Record, 3, TEXT("Stock")},
		                              {S::X, -1810},
		                              {S::AimAt, 0, TEXT(""), {-1550, -667, 405}},
		                              {S::Wait, 2},
		                              {S::Capture, 0, TEXT("Basket.png")},
		                              {S::View},
		                              {S::Y, 565},
		                              {S::X, -2330},
		                              {S::AimAt, 0, TEXT(""), {-2330, 893, 403}},
		                              {S::Capture, 0, TEXT("Apples.png")},
		                              {S::View},
		                              {S::X, -1840},
		                              {S::Y, 0},
		                              {S::X, -2760},
		                              {S::Turn, 68},
		                              {S::Capture, 0, TEXT("Fair.png")}};
		QueueSteps(*this, Visit);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("Roadside")))
	{
		// Inspect the ground from the moving player's eye without lengthening timed walks.
		static const FStep Verge[] = {{S::X, -3700},
		                              {S::AimAt, 0, TEXT(""), {-3700, -147, 301}},
		                              {S::Capture, 0, TEXT("Verge.png")},
		                              {S::View},
		                              {S::Y, -285},
		                              {S::EyeHeight, 455},
		                              {S::AimAt, 0, TEXT(""), {-3700, -385, 330}},
		                              {S::Capture, 0, TEXT("Seat.png")},
		                              {S::View},
		                              {S::Y, 0},
		                              {S::EyeHeight, 455}};
		QueueSteps(*this, Verge);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("ProvisionsVisit")))
	{
		// Keep stills outside the continuous take. Each queued walk owns its recorder.
		static const FStep Approach[] = {
		    {S::View}, {S::X, -2700}, {S::Turn, -90}, {S::Capture, 0, TEXT("Approach.png")}};
		static const FStep Visit[] = {{S::Record, 30, TEXT("Visit")},
		                              {S::ForwardToY, -546},
		                              {S::Prompt, 0, TEXT("[E] Open door")},
		                              {S::Use},
		                              {S::Wait, 1.2},
		                              {S::ForwardToY, -1155},
		                              {S::AimAt, 0, TEXT(""), VillageAim::Halvar},
		                              {S::Prompt, 0, TEXT("[E] Talk to Halvar")},
		                              {S::Use},
		                              {S::Wait, 2},
		                              {S::ReadText, 0, TEXT("bronze pan")},
		                              {S::Dismiss},
		                              {S::ViewRestored},
		                              {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
		                              {S::Prompt, 0, TEXT("[E] Trade with Halvar")},
		                              {S::Wait, 1},
		                              {S::Pan, 90},
		                              {S::ForwardToY, 0},
		                              {S::EyeHeight, 455}};
		static const FStep Reserved[] = {{S::Turn, -90},
		                                 {S::ForwardToY, -795},
		                                 {S::View},
		                                 {S::X, -2667},
		                                 {S::AimAt, 0, TEXT(""), {-2840, -1250, 413}},
		                                 {S::Capture, 0, TEXT("Reserved.png")}};
		QueueSteps(*this, Approach);
		QueueSteps(*this, Visit);
		QueueSteps(*this, Reserved);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("ShelfTurns")))
	{
		QueueEnterShop(*this);
		// Pan ends at an absolute yaw. Start both turns facing the same cabinet.
		static const FStep Turns[] = {{S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
		                              {S::Prompt, 0, TEXT("[E] Trade with Halvar")},
		                              {S::View},
		                              {S::Record, 12, TEXT("Shelves")},
		                              {S::Pan, -360},
		                              {S::View},
		                              {S::Pan, 360},
		                              {S::Wait, .5}};
		QueueSteps(*this, Turns);
		return true;
	}
	if (FParse::Param(FCommandLine::Get(), TEXT("ShelfVisit")))
	{
		// Left and right as seen from the door. Keep the inspection outside timed Market.
		QueueEnterShop(*this);
		static const FVector Left{-3095, -1102, 452}, Right{-2305, -1102, 452};
		static const FStep Shelves[] = {
		    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
		    {S::Prompt, 0, TEXT("[E] Trade with Halvar")},
		    {S::Record, 45, TEXT("Shelves")},
		    {S::Pan, -360},
		    {S::AimAt, 0, TEXT(""), Left},
		    {S::Capture, 0, TEXT("LeftCounter.png")},
		    {S::AimAt, 0, TEXT(""), Right},
		    {S::Capture, 0, TEXT("RightCounter.png")},
		    {S::View},
		    {S::Y, -1102},
		    {S::X, -2910},
		    {S::AimAt, 0, TEXT(""), Left},
		    {S::Capture, 0, TEXT("LeftAisle.png")},
		    {S::View},
		    {S::X, -3036},
		    {S::AimAt, 0, TEXT(""), Left},
		    {S::Capture, 0, TEXT("LeftFront.png")},
		    {S::View},
		    {S::Y, -1046},
		    {S::AimAt, 0, TEXT(""), Left},
		    {S::Capture, 0, TEXT("LeftAngle.png")},
		    {S::View},
		    {S::X, -2490},
		    {S::Y, -1102},
		    {S::AimAt, 0, TEXT(""), Right},
		    {S::Capture, 0, TEXT("RightAisle.png")},
		    {S::View},
		    {S::X, -2364},
		    {S::AimAt, 0, TEXT(""), Right},
		    {S::Capture, 0, TEXT("RightFront.png")},
		    {S::View},
		    {S::Y, -1046},
		    {S::AimAt, 0, TEXT(""), Right},
		    {S::Capture, 0, TEXT("RightAngle.png")},
		    {S::View},
		    {S::X, -2700},
		    {S::Y, -861},
		    {S::AimAt, 0, TEXT(""), Left},
		    {S::Capture, 0, TEXT("LeftExit.png")},
		    {S::AimAt, 0, TEXT(""), Right},
		    {S::Capture, 0, TEXT("RightExit.png")},
		};
		QueueSteps(*this, Shelves);
		return true;
	}
	QueueSteps(*this, Road);
	QueueSteps(*this, Row);
	QueueSteps(*this, Fair);
	QueueSteps(*this, Ridge);
	QueueSteps(*this, Shop);
	return true;
}
#endif
