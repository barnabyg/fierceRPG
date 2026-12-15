# SHOP-02 · Independent review

15 December 2026 · [#151](https://github.com/barnabyg/fierceRPG/issues/151) · Codex · clean tracked checkout at b231d98, matching codex/asset-workflow · [Register history](../../asset-register.md#assessment-history)

## Blind comparison

| Matched packaged views | A | B | Independent pick and reason |
| --- | --- | --- | --- |
| Goods | [Control](../Goods.jpg) | [Both](../left/Goods.jpg) | **B**. Halvar under the banner first in both, then the bright right lantern and display. Uprights across the boards and shadowed joints give the side counters depth. |
| Reserved diagonal | [Both](Completed-Reserved.jpg) | [Control](Control-Reserved.jpg) | **A**, narrowly. The left front belongs with the neighbouring furniture. Shadow nearly hides the change. |
| Visit | [Control](../Visit.mp4) | [Both](../left/Visit.mp4) | **B**, modestly. Strongest under the linen on approach at frames 145–160. At 465 the post closes to a slit. Compare [old Turn](../Turn.jpg) and [new Turn](../left/Turn.jpg). |
| Scale | [Control](../Scale.jpg) | [Both](../left/Scale.jpg) | Tie. Clear pan and painted relief. Neither cabinet front is in frame. |
| Merchant | [Control](Control-Merchant.jpg) | [Both](Completed-Merchant.jpg) | Tie. Face, clothing and shelves still separate. |
| ExitShop | [Both](Completed-ExitShop.jpg) | [Control](Control-ExitShop.jpg) | Tie. The bright way out remains obvious. |

A fresh Codex reviewer saw only anonymous A/B copies, Goods first. I shuffled each pair independently with PowerShell Get-Random and kept the key separate until the reviewer reported all picks. The coordinator supplied the frozen [control](../README.md#reproduce-the-control) and [completed](../left/README.md) captures. All 19 [still poses](../Poses.txt) and two [visit poses](../VisitPoses.txt) matched. Review used clean PNGs, linked here as full-size FFmpeg JPEGs at quality 2. Goods and Scale conversions and both MP4s matched their tracked copies by SHA-256.

The reviewer sampled frames 50, 110, 145, 150, 155, 160, 210, 290, 370, 450, 465 and 480. No obvious new occlusion, repetition or jump. Continuous flicker and shimmer remain unverified.

## Decision after reveal

**Defer placement acceptance and reuse.** The blind reviewer preferred the revised room in the views showing the fronts, with no loss of focus or trade clarity. Q3 describes the observed result at play distance. Keep b231d98 as the candidate and 9f515fe as the fallback.

**Independent cabinet reference assessment unverified.** The generated study specifies the design. The blind comparison measures preference within this project. Neither establishes the external gameplay standard. Before deciding, follow the [production guide](../../environment-art.md) with three to five directly inspected comparable gameplay references. Record source, distance and presentation limits, then rank the three largest differences in construction, surface response and detail.

**Control limit.** The untouched left design in the right-only trial controls for construction. Reimport changed grain there and on the counter too. The views compare whole builds and cannot isolate the visual benefit of the new joinery from texture placement. Keep shared UV mapping fixed during this review.

- **Cabinets Q2 → Q3, target Q4 partial.** After seeing the [study](../Study.png) the reviewer identified two fields of three horizontal boards per wing with grain following each member. The timber looks paler and edges sharper than the target. The right post reads like a black gap at Turn. The [follow-up views](#near-comparison) show the post but leave a strong shadow along its edge.
- **Room Q3 held, target Q4 partial.** Against [Daylight](../../halvar-pilot/Daylight.png), the rug, counter and shelves establish depth and Halvar keeps focus. The left shelves disappear into shadow and the right lacks warm angled light. Test reflected light separately. The [earlier gameplay reference check](../../halvar-refinement/README.md#reference-check) supplies context only.
- **Other placements.** Keep the counter and Heartwood grades pending review of grain drift. The tie at Scale covers the counter in this room only. See [register](../../asset-register.md#provisions).

## Performance

**Met.** I repeated the [control protocol](../README.md#reproduce-the-control) through Package and ReviewMarket -Benchmark at b231d98. The 19 poses matched. Three warmed, uncapped serial walks without recording passed all [15 segment checks](FrameTimes.csv) at nearest-rank p95 ≤16.67 ms. The [control](../FrameTimes.csv) Shop p95 ranged from 9.33 to 10.51 ms with four slow frames per pass. The new worst frame was slower than the control’s 22.02 ms. These runs establish budget compliance only.

| Shop walk | Frames | p95 ms | Worst ms | Over budget | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 2,615 | 9.42 | 21.14 | 4 | 1,331.47 |
| 2 | 2,311 | 10.49 | 24.81 | 4 | 1,328.63 |
| 3 | 2,375 | 10.29 | 23.06 | 4 | 1,332.66 |

## Near comparison

Follow-up after reveal on 15 December 2026. Same review harness based on 13f5964 throughout. Only the tracked Provisions.uasset varied between packages. These are additional observations outside the blind review and the Market benchmark.

| Front | Control 9f515fe | Right only d830159 | Both b231d98 |
| --- | --- | --- | --- |
| Left under sacks | [Control](Control-Left.jpg) | [First](First-Left.jpg) | [Both](Completed-Left.jpg) |
| Right under linen | [Control](Control-Right.jpg) | [First](First-Right.jpg) | [Both](Completed-Right.jpg) |

Both revised fronts show the three rows either side of the upright. Under the linen the post has a lit face and a hard black line down its left edge in both trials. Under the sacks the shadow is softer and the outside bay partly hidden by the shelving. No obvious open joints in the exposed boards. Knots shift even on the left between control and first. The dark line still needs inspection through the turn.

**Movement passed within the reachable lane.** [HollowVault.Cabinets](../../../Source/HollowVault/ShopTest.cpp) entered, walked beside each front in both directions and exited in all three packages. World targets in cm at Y −1175 were X −2945 → −3032 → −2945 on the left and −2455 → −2368 → −2455 on the right. The [walk](../../../Source/HollowVault/PuzzleTest.cpp) allows 13 cm per axis and fails after 20 seconds on a stalled leg. This checks approach to the centre posts and return, without proving exact contact. At this depth the [side shelves](../../../Scripts/Village/shop.py) start 370.5 cm from the aisle centre. A 34 cm radius capsule has nominal clearance to 336.5 cm, short of the far edge of the stile at 337.5 cm. The player cannot clear the whole post to traverse the outer bay on this line.

**Matched poses.** Both views face the front from a step back, Y −1086.811, Z 458.150 cm. Left X −2950.000, pitch −37.851274°, yaw −124.981348°. Right X −2448.595, pitch −38.007298°, yaw −55.482535°. Roll 0°, FOV 90°. All eight logged poses matched across builds. Same [display settings and JPEG conversion](../README.md#reproduce-the-control), with the shop entry route instead of the Market approach. Reproduce in PowerShell 7 from the repository root with the selected asset in a clean test checkout, one package at a time.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Cabinets
if ($LASTEXITCODE) { throw 'Cabinet check failed' }
$root = (Get-Location).Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try { Invoke-Walk Near Cabinets @('-JourneyViews', '-UseFixedTimeStep', '-FPS=60') }
finally { $gpu.Dispose() }
Select-String -Path "$logs/Near.txt" -Pattern 'JourneyPose'
Get-ChildItem "$game/Saved/Screenshots/Windows/Clean-*Cabinet.png"
```

## Player check

**Gameplay partial.** Packaged HollowVault.Market passed at b231d98. It covers access, conversation, restoring aim, the trade prompt and exit. The final asset also passed packaged HollowVault.Shop (two greetings, door operation and return), TradeIron (all three Buy rows) and TradeReserve (buy and sell a tonic, 10 → 2 → 6 marks). These ran separately at fixed 60 Hz without rendering. Manual play, continuous shimmer and the feel of movement against the posts remain unverified.

With the [Windows prerequisites](../../../README.md#play-on-windows) installed and the game and editor closed, run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter from the well. Expect Halvar to catch the eye first. Walk sideways along each cabinet in both directions and turn close to each post. Look for snagging, open joints, clipping and shimmer. Talk to Halvar, dismiss and aim down at the pan. Expect the trade prompt, three Buy items and 10 marks. Inspect Sell, leave without buying, exit and close the door. Return for another greeting.

## What transferred

The [first maker](../right/README.md) added exact package selection after 19 generated files changed and simplified seed handling on reimport. The [second maker](../left/README.md) followed the repaired recipe from d830159 without coaching or further repair, checked the original right side before adapting the left, then checked it again. Both makers had a supplied checkout. File access and text encoding retries affected records only.

**Independent reproduction partial.** Construction and material assignments transferred. The second maker isolated the geometry change to the left infill. Adding UV coordinates to the polygon comparison left 26,736 unmatched faces in the first trial, 26,136 on reproduction and 5,760 in the final pair. A knot moved on the painted counter. Matching seeds and bounds alone cannot protect adjoining finishes. Check the whole room again after any projection repair.

Minutes from the linked ledgers. Active agent time is estimated. Rework is part of direct time. Machine columns separate build, comparison and capture waits from engineering checks. Overlaps prevent reading these sums as elapsed time.

| Stage | Setup | Direct | Rework | Placement | Review | Record | Active | Machine | Engineering |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [Shared brief and control](../README.md#effort-and-decision) | 0.7 | 0.4 | 0 | 0 | 2.7 | included | 3.8 | 14.41 | — |
| First maker, right | 0.5 | 1.4 | 0.4 | 0 | 1.4 | 1.6 | 4.9 | 13.02 | 4.05 |
| Second maker, reproduce right | 0.5 | 0.4 | 0 | 0 | 1.4 | — | 2.3 | 12.43 | 4.15 |
| Second maker, adapt left and record both | — | 0.7 | 0 | 0 | 1.0 | 1.8 | 3.5 | 12.45 | 3.12 |

Final adjudication is separate from maker totals. Allow roughly 4 agent minutes for evidence preparation, assessment and records plus 1 minute for the independent reviewer. Package took 1.90 machine minutes and the benchmark 6.53. The first anonymous copy attempt required worktree write access and succeeded on retry.

No human production minutes or interventions recorded. **£0 additional asset purchases** across the brief and both maker logs, consistent with the existing Heartwood material and unchanged asset dependencies. No subscription or proposed purchase. Generation and compute charges unknown.

The left placement reused finished geometry, the same cabinet dimensions and one room’s constraints. Its seams read less clearly in shadow. Its shorter direct time alone cannot show an efficiency gain. Two cabinets give no evidence about another room, a different asset family or a human handoff. Repeat at comparable quality in a different setting before wider adoption.
