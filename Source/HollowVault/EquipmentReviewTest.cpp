#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "VaultWalk.h"
#include "VaultWalkSteps.h"

namespace
{
using namespace VaultWalk;
using S = EStep;
void QueueLessonViews(FAutomationTestBase& Test)
{
	QueueFirstSword(Test);
	static const FStep Day[] = {{S::View},
	                            {S::Wait, 1},
	                            {S::Record, 4, TEXT("Day")},
	                            {S::Draw},
	                            {S::Wait, 1},
	                            {S::Pack},
	                            {S::SelectItem, 0, TEXT("Iron sword")},
	                            {S::Wait, .6},
	                            {S::Pack},
	                            {S::Wait, .5},
	                            {S::Turn, 24},
	                            {S::Wait, 1},
	                            {S::View}};
	QueueSteps(Test, Day);
	const bool bTurn = FParse::Param(FCommandLine::Get(), TEXT("EquipmentTurn"));
	if (bTurn)
	{
		static const FStep DayTurn[] = {
		    {S::Record, 5, TEXT("DayTurn")}, {S::Pan, 360}, {S::Wait, 1}, {S::View}};
		QueueSteps(Test, DayTurn);
	}
	QueuePassage(Test);
	static const FStep Below[] = {{S::View},    {S::Wait, 1},  {S::Record, 4, TEXT("Below")},
	                              {S::Wait, 1}, {S::Pan, -50}, {S::View}};
	QueueSteps(Test, Below);
	if (bTurn)
	{
		static const FStep CampTurn[] = {
		    {S::Record, 5, TEXT("CampTurn")}, {S::Pan, 360}, {S::Wait, 1}, {S::View}};
		QueueSteps(Test, CampTurn);
	}
}
void QueueDungeonViews(FAutomationTestBase& Test)
{
	QueueFirstSword(Test);
	static const FStep Ready[] = {{S::Draw}};
	QueueSteps(Test, Ready);
	QueuePassage(Test);
	QueueApproach(Test);
	QueueHound(Test);
	static const FStep Pool[] = {{S::Y, 0},
	                             {S::X, 3200},
	                             {S::AimAt, 0, TEXT(""), {3260, -95, 79}},
	                             {S::Prompt, 0, TEXT("[E] Take Cistern dagger")},
	                             {S::Record, 6, TEXT("Pool")},
	                             {S::Wait, 1},
	                             {S::Use},
	                             {S::View},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Cistern dagger")},
	                             {S::Wait, .6},
	                             {S::Use},
	                             {S::Pack},
	                             {S::Draw},
	                             {S::Wait, 1.5},
	                             {S::Turn, 30},
	                             {S::Wait, 1},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Iron sword")},
	                             {S::Use},
	                             {S::Pack},
	                             {S::Draw},
	                             {S::View}};
	QueueSteps(Test, Pool);
	static const FStep Watch[] = {{S::X, 4000},
	                              {S::Y, 1730},
	                              {S::Record, 4, TEXT("Watch")},
	                              {S::X, 4520},
	                              {S::Fight, 0, TEXT("Oathbound sentinel")},
	                              {S::Wait, 1}};
	QueueSteps(Test, Watch);
	static const FStep Rack[] = {{S::Y, 1730},
	                             {S::X, 5150},
	                             {S::AimAt, 0, TEXT(""), {5140, 1940, 85}},
	                             {S::Record, 6, TEXT("Rack")},
	                             {S::Wait, .7},
	                             {S::View},
	                             {S::Y, 1855},
	                             {S::AimAt, 0, TEXT(""), {5090, 1940, 90}},
	                             {S::Prompt, 0, TEXT("[E] Take Hand axe")},
	                             {S::Wait, .5},
	                             {S::Use},
	                             {S::AimAt, 0, TEXT(""), {5190, 1940, 85}},
	                             {S::Prompt, 0, TEXT("[E] Take Round shield")},
	                             {S::Wait, .5},
	                             {S::Use},
	                             {S::Pack},
	                             {S::SelectItem, 0, TEXT("Hand axe")},
	                             {S::Wait, .6},
	                             {S::Use},
	                             {S::SelectItem, 0, TEXT("Round shield")},
	                             {S::Use},
	                             {S::Wait, 1},
	                             {S::Pack}};
	QueueSteps(Test, Rack);
	static const FStep Pair[] = {{S::View}, {S::Y, 1730}, {S::Turn, 145}, {S::Record, 4, TEXT("Pair")},
	                             {S::Draw}, {S::Wait, 1}, {S::Pan, 210}};
	QueueSteps(Test, Pair);
	if (FParse::Param(FCommandLine::Get(), TEXT("EquipmentReturn")))
	{
		static const FStep Exit[] = {{S::View}, {S::X, 4000}};
		QueueSteps(Test, Exit);
		QueueToSquare(Test);
		static const FStep Outside[] = {{S::View},    {S::Wait, 1},     {S::Record, 3, TEXT("Outside")},
		                                {S::Wait, 1}, {S::RaiseShield}, {S::Pan, 45}};
		QueueSteps(Test, Outside);
	}
}
} // namespace

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FEquipmentReview, "HollowVault.Equipment",
                                 EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)
bool FEquipmentReview::RunTest(const FString&)
{
	if (FParse::Param(FCommandLine::Get(), TEXT("EquipmentDungeon")))
		QueueDungeonViews(*this);
	else
		QueueLessonViews(*this);
	return true;
}
#endif
