# Finding the bridge stair

[#177](https://github.com/barnabyg/fierceRPG/issues/177) · Codex · 15 December 2026 · [Asset history](../../asset-register.md#assessment-history)

## Trial 1

VLT-01 I5 Q3 P2, SCN-05 I4 Q3 P3, both targeting Q4. Started 18:58 UTC. The packaged [Return control](BeforeReturn.jpg) shows four nearly identical square supports. At 4.9 m the central shaft gives no clue where to turn for the bridge. The opening on the left is the locked bridge stair. From the [vestibule](BeforeBelfry.jpg) at 8.3 m the pair at the bell repeats the pair at the door. The existing tablet ornaments face one way only.

Give the pier on the stair side of the bell a forked outline. Follow the transverse beam and echo the bronze diamonds on the passenger tablets. From the bell, pass this support and turn left between the two bays for the stair. Preserve the return opening, bell, Warden and rope. Hold back [Rope](BeforeRope.jpg) for the interaction sightline. Check close passage on the return tracking shot. Require p95 ≤16.67 ms on each segment of all three integrated runs under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

## Reproduction and play

The rejected [runtime placement](../../../Source/HollowVault/VaultBelfry.cpp) at fc5858b used six nonblocking instances of the project’s existing cube. Centre the oak saddle at (5550, −1480, 280) cm in world space above the thin bronze band, bind it with iron and set a bronze stud on each exposed face. Tip two 267 cm oak braces 32° from vertical towards opposite ends of the beam. Existing materials and straight cuts suffice for the trial. No concept generation, purchases, UV edits, new imports, collision changes, light changes or save changes. Recompile and cook from source. Keep this fitting local to the 5.15 m beam height. Other piers and the camp ribs stay unchanged.

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows) and PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Belfry -Launch
```

Reach the Tollhouse, learn Edda’s rite and recover the passenger roll. Enter the Mourning Belfry and look right of the bell. Defeat the Warden and toll the bell. Turn back, walk past the pier on your left, turn left between the piers towards the Bridge of Names sign, descend through the opening and climb to the ferry stone. Read the inscription. Expect clear HUD prompts, no snag or blocked step and a clear distinction between the tollhouse route and the way to the bridge.

## Packaged results

Art165Base controls against d6f958b plus the placement, using the same [Deep cameras](../../../Source/HollowVault/DeepReviewTest.cpp). Windows Development at 2560 × 1440, D3D12 Epic, fixed 60 Hz. Images reduced to 1280 pixels wide. The packaged Belfry test passed entry, retries, Warden, bell, locked and open stair states, traversal and reading the ferry stone. DeepReview passed the 27-pose still survey with `pwsh -File ./Scripts/ReviewDeep.ps1 Views`.

| Check | Result |
| --- | --- |
| [Return before](BeforeReturn.jpg) and [after](Return.jpg) | The central shaft now forks above the gold band. The diamond catches warm light. The left doorway is clear in outline but still very dark. |
| [Belfry before](BeforeBelfry.jpg) and [after](Belfry.jpg) | The right support has a clear diagonal against the ceiling. The left brace looks pale and competes with the bell. The Warden, pull and central aisle stay visible. |
| [Rope before](BeforeRope.jpg) and [after](Rope.jpg) | The Warden and rope still separate from the tablets. The new timber is outside the frame. The bright bell lip and plain handle need their own VLT-15 assessment under [#185](https://github.com/barnabyg/fierceRPG/issues/185). |

Superseded by the blind review below. VLT-01 stays Q3 P2 and SCN-05 stays Q3 P3. The test verifies traversal and interaction. Human recognition of the turn remains untested. Before expanding, inspect the pale timber under the cool light and address weak contrast at the return portal. No other portal, stair or bay variants in this trial. Manual play, exact closest contact, independent grading against professional gameplay, blind pairs and integrated frame cost remain open under #165.

## Effort and pending checks

Estimated agent time in minutes. Control and design 1, implementation 1, comparison and records 2. No rework, repeat placement or human play. Overlapping machine times roughly 1 min waiting for GPU availability, 2.5 min package and Belfry test, 1 min stills, 10 s source checks. After another 1.5 min waiting for a motion slot, deferred both tracking shots to the integrated Deep motion run. Check the last six seconds, particularly the approaching pier and the close reverse at roughly 1.9 m from the pier centre. No purchases or commitments, £0 spend. Service costs unknown.

## Trial 2 · 19:46 UTC

Both blind reviews preferred the original Belfry. The bright oak competed with the Warden and bell. The diamond and braces suggested a usable object on Return while the doorway was difficult to spot. Reject the timber version. The **Bridge of Names** sign in the control identifies the left-hand opening as the stair. The first walkthrough incorrectly called this the tollhouse and gave the wrong turn.

Test a quieter silhouette and put the contrast at the destination. Two nonblocking ashlar courses replace the six pieces of timber and metal. At (5550, −1480) cm their centres sit at 423 and 459 cm. Their widths step from 134 to 182 cm below the existing capital. The existing stair lamp moves from (5100, −790, 237) to (5100, −1080, 246) cm to catch the sign and the door face. Same tint, power, radius and count. Rebuild and play as above. This combined revision tests focus in the room. It cannot isolate the contribution of each change.

The same packaged tests passed on 1f7ecb9 with this revision. [Belfry](StoneBelfry.jpg) restores the dark gap over the Warden. The new shoulder catches cool light but stays close to the shaft. In [Return](StoneReturn.jpg) the shoulder almost leaves the frame. The light picks out the sign, jamb and flagstones at left. The closed iron door shows a conspicuous circular glint. [Rope](StoneRope.jpg) keeps the handle clear of the Warden. Retain locally for review. VLT-01 Q3 P2, SCN-05 Q3 P3 held. Inspect glare while moving and the lower treads after the gate opens. Traversal passed but the stills cannot show the change in light there. Independent grading of this revision, timed runs, motion and manual play remain open.

Additional agent effort estimated at 1 minute rework and 1 minute comparison and records. Machine waits about 3.5 minutes packaging and Belfry test, 1 minute GPU queue, 40 seconds capture, 6 seconds overlapping source checks. No new spend.
