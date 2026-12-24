#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using namespace VaultWalk;
using S = EStep;

void QueueCounter(FAutomationTestBase& Test)
{
	QueueEnterShop(Test);
	static const FStep Pan[] = {{S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	                            {S::Prompt, 0, TEXT("[E] Trade with Halvar")}};
	QueueSteps(Test, Pan);
}
void QueueFirstDescent(FAutomationTestBase& Test)
{
	QueueLeaveShop(Test);
	QueueFirstSword(Test);
	QueuePassage(Test);
	static const FStep Camp[] = {
	    {S::Pack},
	    {S::Purse, 0, TEXT("0 marks")},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Hand, 2, TEXT("Iron sword")},
	    {S::MissingItem, 0, TEXT("Iron ingot")},
	    {S::Pack},
	};
	QueueSteps(Test, Camp);
	QueueCisternWithSupplies(Test);
}
} // namespace

void VaultWalk::QueueBuyLessonIngot(FAutomationTestBase& Test)
{
	QueueAcceptLesson(Test);
	QueuePurchaseIngot(Test);
}

void VaultWalk::QueuePurchaseIngot(FAutomationTestBase& Test)
{
	static const FStep Buy[] = {
	    {S::View},
	    {S::Y, 177},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Prompt, 0, TEXT("[E] Buy materials")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron ingot   x1")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("anvil")},
	    {S::Dismiss},
	};
	QueueSteps(Test, Buy);
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeIronTest, "HollowVault.TradeIron",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeIronTest::RunTest(const FString&)
{
	QueueBuyLessonIngot(*this);
	static const FStep Leave[] = {{S::View}, {S::Y, 0}};
	QueueSteps(*this, Leave);
	QueueEnterShop(*this);
	static const FStep Shop[] = {
	    {S::Use},
	    {S::ReadText, 0, TEXT("anvil")},
	    {S::Dismiss},
	    {S::AimAt, 0, TEXT(""), VillageAim::BronzePan},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron ingot   x1")},
	    {S::ReadText, 0, TEXT("anvil")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   8 marks")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::Dismiss},
	    {S::ChooseRow, 0, TEXT("Buy")},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	    {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	    {S::Enter},
	    {S::ReadText, 0, TEXT("Purse   0 marks")},
	    {S::Dismiss},
	    {S::Dismiss},
	    {S::Pack},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::Pack},
	};
	QueueSteps(*this, Shop);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeReserveTest, "HollowVault.TradeReserve",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeReserveTest::RunTest(const FString&)
{
	QueueCounter(*this);
	static const FStep Reserve[] = {
	    {S::Use},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   2 marks")},
	    {S::Dismiss},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   6 marks")},
	    {S::Dismiss},
	    {S::ChooseRow, 0, TEXT("Buy")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Stamina draught   x1")},
	    {S::ReadText, 0, TEXT("6 marks each")},
	    {S::ReadText, 0, TEXT("2 marks reserved")},
	    {S::ReadText, 0, TEXT("spend your reserve")},
	    {S::ReadText, 0, TEXT("iron ingot")},
	    {S::Enter},
	    {S::ReadText, 0, TEXT("Purse   6 marks")},
	    {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	QueueSteps(*this, Reserve);
	QueueLeaveShop(*this);
	QueueBuyLessonIngot(*this);
	static const FStep Pack[] = {{S::Pack},
	                             {S::Purse, 0, TEXT("4 marks")},
	                             {S::MissingItem, 0, TEXT("Rowan tonic")},
	                             {S::MissingItem, 0, TEXT("Stamina draught")},
	                             {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	                             {S::Pack}};
	QueueSteps(*this, Pack);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeBuyTest, "HollowVault.TradeBuy",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeBuyTest::RunTest(const FString&)
{
	QueueCounter(*this);
	static const FStep Counter[] = {{S::Use},
	                                {S::ReadText, 0, TEXT("Purse   10 marks")},
	                                {S::Use},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                {S::ReadText, 0, TEXT("8 marks each")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Pack},
	                                {S::Purse, 0, TEXT("10 marks")},
	                                {S::MissingItem, 0, TEXT("Rowan tonic")},
	                                {S::Pack},
	                                {S::Use},
	                                {S::Use},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::ReadText, 0, TEXT("Sold out")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("0 in stock")},
	                                {S::NextItem},
	                                {S::ReadText, 0, TEXT("Need more marks")},
	                                {S::Enter},
	                                {S::ReadText, 0, TEXT("Purse   2 marks")},
	                                {S::ReadText, 0, TEXT("1 in stock")},
	                                {S::Dismiss},
	                                {S::Dismiss},
	                                {S::Pack},
	                                {S::Purse, 0, TEXT("2 marks")},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MissingItem, 0, TEXT("Stamina draught")},
	                                {S::Pack}};
	QueueSteps(*this, Counter);
	QueueFirstDescent(*this);
	// Both the purchased dose and the free camp dose can heal a wound.
	static const FStep Drink[] = {{S::Y, 0},
	                              {S::X, 4000},
	                              {S::Y, -1390},
	                              {S::X, 4050},
	                              {S::Y, -1870},
	                              {S::X, 4250},
	                              {S::Y, -2790},
	                              {S::RememberHealth},
	                              {S::Exposed, 0, TEXT("The moth wounds the explorer")},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Rowan tonic")},
	                              {S::MenuRow, 0, TEXT("Rowan tonic   x2")},
	                              {S::Use},
	                              {S::TonicDoses, 1},
	                              {S::Pack},
	                              {S::RememberHealth},
	                              {S::Exposed, 0, TEXT("A second dive leaves a wound for the last tonic")},
	                              {S::Pack},
	                              {S::SelectItem, 0, TEXT("Rowan tonic")},
	                              {S::Use},
	                              {S::Drank}};
	QueueSteps(*this, Drink);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeSaleTest, "HollowVault.TradeSale",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeSaleTest::RunTest(const FString&)
{
	QueueGreeting(*this);
	static const FStep Journal[] = {{S::X, 590}, {S::Y, -90},
	                                {S::Camp},   {S::Prompt, 0, TEXT("[E] Take Field journal")},
	                                {S::Use},    {S::View}};
	QueueSteps(*this, Journal);
	QueueCisternWithSupplies(*this);
	static const FStep Salvage[] = {{S::Y, 0},
	                                {S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	                                {S::Use},
	                                {S::View}};
	QueueSteps(*this, Salvage);
	QueueTakeAxe(*this);
	static const FStep Leave[] = {{S::View}, {S::Y, 1730}, {S::X, 4000}};
	QueueSteps(*this, Leave);
	QueueToSquare(*this);
	QueueCounter(*this);
	static const FStep Sell[] = {{S::Use},
	                             {S::ReadText, 0, TEXT("Purse   8 marks")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                             {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Field journal   x1")},
	                             {S::ReadText, 0, TEXT("Quest item")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Field journal   x1")},
	                             {S::ChooseRow, 0, TEXT("Iron sword   x1   Equipped")},
	                             {S::ReadText, 0, TEXT("Equipped")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Iron sword   x1   Equipped")},
	                             {S::ReadText, 0, TEXT("Purse   8 marks")},
	                             {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("5 marks each")},
	                             {S::Dismiss},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("0 in stock")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   13 marks")},
	                             {S::ChooseRow, 0, TEXT("Hand axe   x1")},
	                             {S::ReadText, 0, TEXT("Offers 13 marks each.")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   26 marks")},
	                             {S::MissingRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Buy")},
	                             {S::Use},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   18 marks")},
	                             {S::ReadText, 0, TEXT("0 in stock")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Rowan tonic   x2")},
	                             {S::ReadText, 0, TEXT("4 marks each")},
	                             {S::Use},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::ReadText, 0, TEXT("Purse   22 marks")},
	                             {S::ReadText, 0, TEXT("1 in stock")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Cistern dagger")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	                             {S::ReadText, 0, TEXT("Offers 1 mark each.")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   23 marks")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Buy")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::ReadText, 0, TEXT("20 marks each")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   3 marks")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Use},
	                             {S::MenuRow, 1, TEXT("Cistern dagger   x1   Equipped")},
	                             {S::Pack},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Sell")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::ReadText, 0, TEXT("10 marks each")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   13 marks")},
	                             {S::MenuRow, 0, TEXT("Cistern dagger   x1   Equipped")},
	                             {S::MissingRow, 0, TEXT("Cistern dagger   x1")},
	                             {S::Dismiss},
	                             {S::ChooseRow, 0, TEXT("Buy")},
	                             {S::Use},
	                             {S::ChooseRow, 0, TEXT("Stamina draught   x1")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   7 marks")},
	                             {S::ReadText, 0, TEXT("0 in stock")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::Hand, 4, TEXT("Cistern dagger")},
	                             {S::Pack}};
	QueueSteps(*this, Sell);
	QueueLeaveShop(*this);
	QueueToCistern(*this);
	static const FStep EmptyPlinth[] = {{S::X, 3200},
	                                    {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                    {S::Prompt},
	                                    {S::Use},
	                                    {S::Pack},
	                                    {S::Purse, 0, TEXT("7 marks")},
	                                    {S::MissingItem, 0, TEXT("Iron sword")},
	                                    {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                                    {S::MenuRow, 0, TEXT("Field journal   x1")},
	                                    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                    {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                    {S::MenuRow, 0, TEXT("Cistern dagger   x1   Equipped")},
	                                    {S::Pack}};
	QueueSteps(*this, EmptyPlinth);
	QueueToSquare(*this);
	QueueCounter(*this);
	static const FStep Revisit[] = {{S::Use},
	                                {S::ReadText, 0, TEXT("Purse   7 marks")},
	                                {S::Use},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                                {S::MenuRow, 0, TEXT("Stamina draught   x0")},
	                                {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                {S::Dismiss},
	                                {S::Dismiss}};
	QueueSteps(*this, Revisit);
	QueueLeaveShop(*this);
	static const FStep Replace[] = {
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron ingot   x4")},
	    {S::Use},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Iron sword added to pack.")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Purse, 0, TEXT("5 marks")},
	    {S::MissingItem, 0, TEXT("Iron ingot")},
	    {S::MenuRow, 0, TEXT("Iron sword   x1")},
	    {S::Hand, 5, TEXT("Cistern dagger")},
	    {S::Pack},
	};
	QueueSteps(*this, Replace);
	return true;
}
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTradeRetryTest, "HollowVault.TradeRetry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FTradeRetryTest::RunTest(const FString&)
{
	QueueCounter(*this);
	static const FStep Buy[] = {{S::Use},
	                            {S::Use},
	                            {S::ReadText, 0, TEXT("Purse   10 marks")},
	                            {S::Enter},
	                            {S::ReadText, 0, TEXT("Purse   2 marks")},
	                            {S::MenuRow, 0, TEXT("Rowan tonic   x0")},
	                            {S::Dismiss},
	                            {S::Dismiss}};
	QueueSteps(*this, Buy);
	QueueFirstDescent(*this);
	static const FStep Aisle[] = {{S::Y, 0}};
	QueueSteps(*this, Aisle);
	QueueToBridge(*this);
	QueueBridgeGuard(*this);
	static const FStep ReachKeeper[] = {{S::X, 7500}};
	QueueSteps(*this, ReachKeeper);

	// Check the landing, world pickup, clerk and counter before trading, then the trade after each retry.
	static const FStep Cistern[] = {{S::Pack},
	                                {S::Purse, 0, TEXT("0 marks")},
	                                {S::Hand, 2, TEXT("Iron sword")},
	                                {S::MissingItem, 0, TEXT("Iron ingot")},
	                                {S::MenuRow, 0, TEXT("Rowan tonic   x2")},
	                                {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                                {S::MissingItem, 0, TEXT("Cistern dagger")},
	                                {S::Pack},
	                                {S::X, 3200},
	                                {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")}};
	static const FStep Collect[] = {{S::Use},
	                                {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                                {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                                {S::Use},
	                                {S::Pack},
	                                {S::SelectItem, 0, TEXT("Cistern dagger")},
	                                {S::Use},
	                                {S::Hand, 4, TEXT("Cistern dagger")},
	                                {S::Pack}};
	static const FStep Visit[] = {{S::View},     {S::X, 4000},
	                              {S::Y, -1390}, {S::X, 4050},
	                              {S::Y, -1600}, {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                              {S::Use},      {S::ReadText, 0, TEXT("Look at my boarding tally")},
	                              {S::Dismiss},  {S::View},
	                              {S::Y, -1390}, {S::X, 4000}};
	static const FStep CheckStock[] = {{S::Use},
	                                   {S::Use},
	                                   {S::ReadText, 0, TEXT("Purse   0 marks")},
	                                   {S::MenuRow, 0, TEXT("Rowan tonic   x0")},
	                                   {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	                                   {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	                                   {S::Dismiss},
	                                   {S::ChooseRow, 0, TEXT("Sell")},
	                                   {S::Use},
	                                   {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	                                   {S::ReadText, 0, TEXT("Offers 1 mark each.")},
	                                   {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                                   {S::ReadText, 0, TEXT("0 in stock")}};
	static const FStep Sell[] = {{S::Use},
	                             {S::MissingRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                             {S::ReadText, 0, TEXT("Purse   5 marks")},
	                             {S::ChooseRow, 0, TEXT("Rowan tonic   x2")},
	                             {S::Use},
	                             {S::ReadText, 0, TEXT("Purse   9 marks")},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::ReadText, 0, TEXT("1 in stock")},
	                             {S::Dismiss},
	                             {S::Dismiss},
	                             {S::Pack},
	                             {S::Purse, 0, TEXT("9 marks")},
	                             {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                             {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                             {S::Pack}};
	static const FStep ReadAndFall[] = {{S::X, 4000},
	                                    {S::Y, -1390},
	                                    {S::X, 4210},
	                                    {S::AimAt, 0, TEXT(""), {4210, -1490, 95}},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("Twelve strokes")},
	                                    {S::Dismiss},
	                                    {S::View},
	                                    {S::X, 4050},
	                                    {S::Y, -1600},
	                                    {S::AimAt, 0, TEXT(""), {4210, -1600, 100}},
	                                    {S::Use},
	                                    {S::ReadText, 0, TEXT("twelve fares")},
	                                    {S::Dismiss},
	                                    {S::View},
	                                    {S::Y, -1390},
	                                    {S::X, 4000},
	                                    {S::Y, 0}};
	static const FStep FallAtKeeper[] = {{S::X, 7750},
	                                     {S::AwaitRetry, 0, TEXT("[Enter] Retry from the keeper approach")},
	                                     {S::Enter},
	                                     {S::Wait, 1}};
	static const FStep Smith[] = {
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Leather   x4")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x4")},
	    {S::Dismiss},
	    {S::View},
	    {S::Y, 0},
	};
	// The trip home saved the trade, and so did the keeper approach on the way back.
	static const FStep Traded[] = {{S::Pack},
	                               {S::Purse, 0, TEXT("9 marks")},
	                               {S::Hand, 3, TEXT("Cistern dagger")},
	                               {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                               {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	                               {S::Pack}};
	static const FStep Emptied[] = {{S::X, 3200}, {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	                                {S::Prompt},  {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                                {S::Prompt},  {S::View}};
	static const FStep Stock[] = {{S::Use},
	                              {S::Use},
	                              {S::ReadText, 0, TEXT("Purse   9 marks")},
	                              {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	                              {S::Dismiss},
	                              {S::ChooseRow, 0, TEXT("Sell")},
	                              {S::Use},
	                              {S::MissingRow, 0, TEXT("Salvaged ferry fitting   x1")},
	                              {S::ChooseRow, 0, TEXT("Rowan tonic   x1")},
	                              {S::ReadText, 0, TEXT("1 in stock")}};
	QueueBridgeHome(*this);
	QueueSteps(*this, Cistern);
	QueueSteps(*this, Collect);
	QueueSteps(*this, Visit);
	QueueToSquare(*this);
	QueueSteps(*this, Smith);
	QueueCounter(*this);
	QueueSteps(*this, CheckStock);
	QueueSteps(*this, Sell);
	QueueLeaveShop(*this);
	QueueToCistern(*this);
	QueueSteps(*this, ReadAndFall);
	QueueBridgeByDoor(*this);
	for (int32 Fall = 0; Fall < 2; ++Fall)
	{
		QueueSteps(*this, FallAtKeeper);
		QueueSteps(*this, Traded);
	}
	QueueBridgeHome(*this, true);
	QueueSteps(*this, Emptied);
	QueueToSquare(*this);
	QueueSteps(*this, Smith);
	QueueCounter(*this);
	QueueSteps(*this, Stock);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLeatherRetryTest, "HollowVault.LeatherRetry",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FLeatherRetryTest::RunTest(const FString&)
{
	QueueFirstSword(*this);
	QueueLeatherArmour(*this);
	QueuePassage(*this);

	// Sell the free dose before the mural so neither counter starts at its default stock.
	static const FStep CampDose[] = {
	    {S::X, 590}, {S::Y, -90}, {S::Tonic}, {S::Prompt, 0, TEXT("[E] Take Rowan tonic")},
	    {S::Use},    {S::View},   {S::Y, 0},
	};
	QueueSteps(*this, CampDose);
	QueueCounter(*this);
	static const FStep SellDose[] = {
	    {S::Use},     {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},     {S::ChooseRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Use},     {S::ReadText, 0, TEXT("Purse   6 marks")},
	    {S::Dismiss}, {S::Dismiss},
	};
	QueueSteps(*this, SellDose);
	QueueLeaveShop(*this);
	static const FStep Materials[] = {
	    {S::View},
	    {S::X, VillageAim::MaterialsCounter.X},
	    {S::Y, 177},
	    {S::AimAt, 0, TEXT(""), VillageAim::MaterialsCounter},
	    {S::Prompt, 0, TEXT("[E] Buy materials")},
	};
	static const FStep Prepare[] = {
	    {S::Use},  {S::ChooseRow, 0, TEXT("Iron ingot   x4")},
	    {S::Use},  {S::ChooseRow, 0, TEXT("Leather   x2")},
	    {S::Use},  {S::Dismiss},
	    {S::Pack}, {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},  {S::Pack},
	    {S::View}, {S::Y, 0},
	    {S::X, 0}, {S::EyeHeight, 155},
	};
	QueueSteps(*this, Materials);
	QueueSteps(*this, Prepare);
	QueueApproach(*this);

	static const FStep Landing[] = {
	    {S::FullHealth},
	    {S::Pack},
	    {S::Hand, 4, TEXT("Iron sword")},
	    {S::OffHand, 0, TEXT("Empty")},
	    {S::Body, 0, TEXT("Leather armour")},
	    {S::MenuRow, 0, TEXT("Iron sword   x1   Equipped")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1   Worn")},
	    {S::MenuRow, 0, TEXT("Iron ingot   x1")},
	    {S::MenuRow, 0, TEXT("Leather   x1")},
	    {S::Purse, 0, TEXT("1 mark")},
	    {S::Pack},
	    {S::X, 3200},
	    {S::AimAt, 0, TEXT(""), {3289, -80, 82}},
	    {S::Prompt, 0, TEXT("[E] Take Salvaged ferry fitting")},
	    {S::Use},
	    {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	    {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	    {S::Use},
	    {S::Pack},
	    {S::SelectItem, 0, TEXT("Cistern dagger")},
	    {S::Use},
	    {S::SelectItem, 0, TEXT("Leather armour")},
	    {S::Use},
	    {S::Body, 0, TEXT("Empty")},
	    {S::Hand, 6, TEXT("Cistern dagger")},
	    {S::Pack},
	};
	static const FStep Halvar[] = {
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Buy")},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x2")},
	    {S::MenuRow, 0, TEXT("Stamina draught   x1")},
	    {S::MenuRow, 0, TEXT("Cistern dagger   x1")},
	    {S::Dismiss},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::ReadText, 0, TEXT("0 in stock")},
	    {S::ReadText, 0, TEXT("Offers 1 mark each.")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::ReadText, 0, TEXT("0 in stock")},
	    {S::ReadText, 0, TEXT("Offers 3 marks each.")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Salvaged ferry fitting   x1")},
	    {S::ReadText, 0, TEXT("0 in stock")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   10 marks")},
	    {S::Dismiss},
	    {S::Dismiss},
	};
	static const FStep Revisit[] = {
	    {S::ReadText, 0, TEXT("My forge is yours to use.")},
	    {S::MissingRow, 0, TEXT("Teach me")},
	    {S::Dismiss},
	    {S::View},
	    {S::Y, 177},
	};
	static const FStep Replace[] = {
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Iron ingot   x3")},
	    {S::ChooseRow, 0, TEXT("Leather   x1")},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Leather   x0")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::Anvil.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::Anvil},
	    {S::Use},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Iron sword added to pack.")},
	    {S::Dismiss},
	    {S::View},
	    {S::X, VillageAim::LeatherBench.X},
	    {S::AimAt, 0, TEXT(""), VillageAim::LeatherBench},
	    {S::Use},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Leather armour added to pack.")},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Hand, 3, TEXT("Cistern dagger")},
	    {S::Body, 0, TEXT("Empty")},
	    {S::MenuRow, 0, TEXT("Iron sword   x1")},
	    {S::MenuRow, 0, TEXT("Leather armour   x1")},
	    {S::Purse, 0, TEXT("7 marks")},
	    {S::Pack},
	    {S::View},
	    {S::Y, 0},
	};
	static const FStep Exchange[] = {
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Iron sword   x1")},
	    {S::ReadText, 0, TEXT("1 in stock")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Leather armour   x1")},
	    {S::ReadText, 0, TEXT("1 in stock")},
	    {S::Use},
	    {S::ReadText, 0, TEXT("Purse   11 marks")},
	    {S::Dismiss},
	    {S::ChooseRow, 0, TEXT("Buy")},
	    {S::Use},
	    {S::ChooseRow, 0, TEXT("Rowan tonic   x2")},
	    {S::Use},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Dismiss},
	    {S::Dismiss},
	    {S::Pack},
	    {S::Hand, 2, TEXT("Cistern dagger")},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Purse, 0, TEXT("3 marks")},
	    {S::Pack},
	};
	static const FStep Defeat[] = {
	    {S::X, 3570},        {S::AwaitRetry, 0, TEXT("[Enter] Retry from Bell Cistern")},
	    {S::Enter},          {S::Wait, 1},
	    {S::Restored, 3100},
	};

	// The arch and the landing both save on the way back, so the trade stands after every fall.
	static const FStep Traded[] = {
	    {S::FullHealth},
	    {S::Pack},
	    {S::Hand, 2, TEXT("Cistern dagger")},
	    {S::Body, 0, TEXT("Empty")},
	    {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::MissingItem, 0, TEXT("Iron sword")},
	    {S::MissingItem, 0, TEXT("Leather armour")},
	    {S::MissingItem, 0, TEXT("Iron ingot")},
	    {S::MissingItem, 0, TEXT("Leather")},
	    {S::MissingItem, 0, TEXT("Salvaged ferry fitting")},
	    {S::Purse, 0, TEXT("3 marks")},
	    {S::Pack},
	};
	static const FStep Stock[] = {
	    {S::Use},     {S::ChooseRow, 0, TEXT("Buy")},
	    {S::Use},     {S::MenuRow, 0, TEXT("Rowan tonic   x1")},
	    {S::Dismiss}, {S::ChooseRow, 0, TEXT("Sell")},
	    {S::Use},     {S::ChooseRow, 0, TEXT("Cistern dagger   x1   Equipped")},
	    {S::Dismiss}, {S::Dismiss},
	};
	static const FStep Remaining[] = {
	    {S::Use}, {S::MenuRow, 0, TEXT("Iron ingot   x3")}, {S::MenuRow, 0, TEXT("Leather   x0")}};
	QueueSteps(*this, Landing);
	QueueToSquare(*this);
	QueueCounter(*this);
	QueueSteps(*this, Halvar);
	QueueLeaveShop(*this);
	QueueMeetSmith(*this);
	QueueSteps(*this, Revisit);
	QueueSteps(*this, Materials);
	QueueSteps(*this, Replace);
	QueueCounter(*this);
	QueueSteps(*this, Exchange);
	QueueLeaveShop(*this);
	QueueToCistern(*this);
	for (int32 Fall = 0; Fall < 2; ++Fall)
	{
		QueueSteps(*this, Defeat);
		QueueSteps(*this, Traded);
	}
	// Both counters keep the stock that matches the pack.
	QueueToSquare(*this);
	QueueCounter(*this);
	QueueSteps(*this, Stock);
	QueueLeaveShop(*this);
	QueueSteps(*this, Materials);
	QueueSteps(*this, Remaining);
	return true;
}
#endif
