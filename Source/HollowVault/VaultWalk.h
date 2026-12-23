#pragma once
#if WITH_DEV_AUTOMATION_TESTS
class FAutomationTestBase;
namespace VaultWalk
{
// Fall to the first sentinel in the practice room and retry at its entrance.
void QueueArmouryRetry(FAutomationTestBase& Test);
// Visit Halvar from the village start or square. Return after dismissing his menu.
void QueueEnterShop(FAutomationTestBase& Test);
void QueueLeaveShop(FAutomationTestBase& Test);
// From the village start or square, open the smith's conversation.
void QueueMeetSmith(FAutomationTestBase& Test);
// Start at the square and finish facing Bryn with the lesson accepted.
void QueueAcceptLesson(FAutomationTestBase& Test);
// From Bryn or the road beside the counter after accepting the lesson.
void QueuePurchaseIngot(FAutomationTestBase& Test);
// From the square, accept the lesson and buy the first ingot. End facing the counter, menu closed.
void QueueBuyLessonIngot(FAutomationTestBase& Test);
// From the village start or square, finish the lesson and return to the square with the sword stowed.
void QueueFirstSword(FAutomationTestBase& Test);
// After the lesson, spend six marks on leather and return to the square with the armour in the pack.
void QueueLeatherArmour(FAutomationTestBase& Test);
// From the materials counter or road beside it, forge the lesson sword and return to the square.
void QueueForgeSword(FAutomationTestBase& Test);
// From the square after the lesson, open the sun arch and descend to camp.
void QueuePassage(FAutomationTestBase& Test);
// From arrival, complete the lesson and descend to camp with the iron sword stowed.
void QueueDescent(FAutomationTestBase& Test);
// Descend from Hollowmere, visit Runa and return to the centre aisle.
void QueueGreeting(FAutomationTestBase& Test);
// Fresh camp through two deaths, backtracking and victory. Ends inside the treasury facing +X.
void QueueRetryVictory(FAutomationTestBase& Test);
// Between the Bell Cistern aisle and the centre of the square, via the solved mural.
void QueueToSquare(FAutomationTestBase& Test);
void QueueToCistern(FAutomationTestBase& Test);
// From the Tollhouse entrance aisle (4000, -1390), recover the passenger roll and return there via the hatch.
void QueueFerry(FAutomationTestBase& Test, bool bGuardSnap = false);
// Stand in the attack path and compare a held guard with a fresh tap on the next strike.
void QueueSnapGuards(FAutomationTestBase& Test);
void QueueDiveGuards(FAutomationTestBase& Test);
void QueuePulseGuards(FAutomationTestBase& Test);
// From the cistern plinth, take the dagger, win the armoury fight and take the hand axe.
void QueueTakeAxe(FAutomationTestBase& Test);
// From the intake marks with a sword drawn, evade the pincer and cut the flank.
void QueueCrab(FAutomationTestBase& Test, bool bReviewSnap);
// Fresh approach from camp, facing +X. Ends inside the solved seal.
void QueueApproach(FAutomationTestBase& Test);
// From the cistern landing with a sword drawn. Evade, counterattack and inspect the award.
void QueueHound(FAutomationTestBase& Test);
void QueueDaggerHound(FAutomationTestBase& Test);
// From the landing, test the treasury lock and return to camp before drawing a sword.
void QueueEncounter(FAutomationTestBase& Test);
// Dodge the marked dive in the Registry gallery and counterattack.
void QueueInkMoth(FAutomationTestBase& Test, bool WatchRise);
// Enter the bell floor, shelter against the pulse and defeat its guardian.
void QueueBellWarden(FAutomationTestBase& Test);
// From the Tollhouse entrance aisle. Learn the rite and ride the lift back to the same aisle.
void QueueRegistry(FAutomationTestBase& Test, bool WatchRise = false, bool bGuardDive = false,
                   bool bMothFallen = false);
// From the cistern aisle with a sword drawn. Pass Mara, cross the Registry and Edda's landing,
// then stop at the west end of the bridge, facing +X. Shelters from the Warden on the way.
void QueueToBridge(FAutomationTestBase& Test, bool bMothFallen = false);
// Between the bridge and the cistern through the Belfry. The first trip home opens the Tollhouse door.
void QueueBridgeHome(FAutomationTestBase& Test, bool bDoorOpen = false);
void QueueBridgeByDoor(FAutomationTestBase& Test);
// From the Belfry checkpoint, or anywhere in its vestibule, to the west end of the bridge.
void QueueBridgeFromBelfry(FAutomationTestBase& Test);
// From the bridge, defeat its guard and return to the centre line.
void QueueBridgeGuard(FAutomationTestBase& Test);
// Take the round shield from the watch post. Start and finish on the cistern aisle.
void QueueTakeShield(FAutomationTestBase& Test);
// From the keeper landing with a sword drawn. Ends inside the treasury facing +X.
void QueueVictory(FAutomationTestBase& Test);
// Compare axe and dagger guard costs at the restored sparring checkpoint.
void QueueGuardPairs(FAutomationTestBase& Test);
// Take the double gate from the treasury and return the Namesake at the well.
void QueueDeparture(FAutomationTestBase& Test, bool bRestored = false);
} // namespace VaultWalk
#endif
