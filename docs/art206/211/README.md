# Resting hands · NPC-01

Codex · 16 December 2026 · [#211](https://github.com/barnabyg/fierceRPG/issues/211) · [Register](../../asset-register.md#assessment-history)

## Prediction · 13:55 UTC

The [settled pose](../../art192/199/README.md) carries weight over the forward thigh but the fingers look straight at greeting distance. Predict a softer outline at the first greeting and more daylight between thumb and index from above if the middle joints bend more distinctly, the fingertips follow different arcs and the linen narrows against the wrist. Keep the uneven wrists, knees, 40 cm crate, early gaze, conversation framing and both stations fixed. Check frontal rest, closest high view, anvil side, greeting, interruption and return. Reserve the counter side for review and the lesson trial. Keep NPC-01 at I5 Q2 P1 towards Q4 and SCN-02 at provisional Q3 pending review.

Reuse the [licensed base](../../runa-rig.md#authoring) and [seated reference and fit](../../art192/199/README.md#brief--0821-utc). The unequal reaches and drape over the knees matter here. A replacement pose would disturb the shoulder line and seat. No generated concept or new third-party input.

In the fresh 850fb3f Journey preview at 13:58 UTC the right thumb merges into the index silhouette at BrynGreeting and the three central fingers run nearly parallel. The existing trouser fit already places all ten tips within 2.5 mm of the surface. Aim to preserve that contact.

## Fit and reproduction

| Trial | Result | Decision |
| --- | --- | --- |
| Spread thumbs, deepen the last two bends, taper the linen by 4–5 mm at its lip | Right thumb floated about 14 mm and a ring finger sank 11 mm. | Refit the first joints. |
| Lift knuckles to let the tips curl down | Right thumb middle section still cut approximately 3 mm into the thigh. | Ease the first bend and curl the tip further. |
| Settle right thumb pad | All ten tips within about 0.5 mm, worst thumb overlap about 1 mm. Sleeve minima unchanged at −2.5 and −2.3 mm. | Test in play. |

These are bind-pose estimates from the lowest vertical clearance over each trouser surface, excluding raised seams. No face intersections detected between adjacent fingers when restricted to faces weighted predominantly to a single digit. This omits webbing and says nothing about motion.

Only [Bryn](../../../Scripts/Humans/Bryn.json) uses the settled pose. In [resting.py](../../../Scripts/Humans/resting.py) spread and bend are X and Z directions relative to −1 Y for each segment, with the thumb’s lateral reach set independently. Lip radii are in cm. Keep the [existing axes, seed, rig, placement and station clearances](../../art192/199/README.md#reproduce). With Blender 5.2.2, UE 5.9 and [Windows prerequisites](../../../README.md#play-on-windows), run from the repository root twice in PowerShell 7.2+.

~~~powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn Hands
~~~

Retain only Content/Bryn/Hands/Hands.uasset from the second pass. Restore unchanged material and texture assets from the original checkout. Two fresh exports and two imports completed. Both Blender meshes gave matching SHA-256 hashes for vertex positions, indexed faces with assigned slots, UV coordinates and weights. All ten texture hash prefixes matched. Compared with the old generated mesh the cuff taper changes its procedural UVs. Face indices, weights and material slots remain unchanged. No other character, seat, collision or workshop asset regenerated. Independent reproduction remains unverified.

## Play

Use the same Windows prerequisites. From the repository root in PowerShell 7.2+ prepare and launch with

~~~powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
~~~

Walk from the well around the anvil. Look down over each knee from both sides. Expect unequal wrists, softly bent fingers and thumb pads touching cloth without clipping the sleeves. Press E, choose **Leave** immediately and return. Expect early eye contact, hands steady against the knees and legible choices. Choose **Teach me**, ask again and follow the prompt. Buy an ingot at MATERIALS and forge a sword. Buy two hides and craft leather armour at the bench. Watch for jumps in pose or hitches during quick turns.

## Matched packaged check

Both packages used the 850fb3f code, daylight and smithy. Only the generated Hands package differs. Use [Invoke-Walk](../../../Scripts/ReviewVault.ps1) on Smithy with -UseFixedTimeStep -FPS=60 -nosound -JourneyViews -BrynViews. Epic DX12, 2560 × 1440, 100% scale. All 31 JourneyPose entries matched exactly. Full frames below are 1600 × 900 with HUD. The paired details use native pixels, with the prompt hidden for inspection outside dialogue. Repeated filenames retain the final visit.

| View | Control | Trial | Maker’s observation |
| --- | --- | --- | --- |
| Well | [Old](Control/Smithy.jpg) | [New](Curled/Smithy.jpg) | The anvil obscures the hands. Check the sign, fire and path here. |
| First greeting | [Old](Control/BrynFirst.jpg) | [New](Curled/BrynFirst.jpg) | More space beside the forward thumb. The other thumb still overlaps the index in projection. |
| Re-entry | [Old](Control/BrynAgain.jpg) | [New](Curled/BrynAgain.jpg) | Dialogue clears the lap. Check movement between the two greetings separately. |
| Near, 0.97 m horizontally | [Old](Control/BrynNear.jpg) | [New](Curled/BrynNear.jpg) | Talk prompt masks the wrist and the forward fingers fall below frame. The right thumb separates clearly in the detail. |
| Above, anvil side, 1.45 m | [Old](Control/BrynAnvil.jpg) | [New](Curled/BrynAnvil.jpg) | Bent fingers wrap the knee on both sides. The brass straps stay clear of the legs. |
| Reserved counter side, 1.22 m | [Old](Control/BrynSide.jpg) | [New](Curled/BrynSide.jpg) | Strongest change to the silhouette. Both sets of fingers turn down earlier. No obvious opening under the cuffs or shift on the crate. Repeat this angle after the lesson. |
| Return, 1.76 m | [Old](Control/Bryn.jpg) | [New](Curled/Bryn.jpg) | Modest change at walking distance. The anvil objective remains visible. |
| Reminder | [Old](Control/BrynGreeting.jpg) | [New](Curled/BrynGreeting.jpg) | Both hands still visible beside the panel. The longer forward fingers remain quite straight head-on. |

Ruff format and lint passed on resting.py. Mypy passed across 108 sources. Packaged Smithy passed, including the extra views. Packaged AnvilLesson, AnvilTrade and LeatherBench passed without graphics. No human play or candidate film in this trial. Immediate Leave, continuous gaze, contact during movement, three serial 1440p runs with p95 ≤16.67 ms per segment, tail latency, spikes, memory, independent reproduction and final lighting remain for the lesson and combined review.

## Decision

The coordinating agent graded the resting hands and workplace Q3 provisional before seeing the pairs. Asymmetric weight and the bend over the knee read best from the side. Cuffs hold. At close range the right fingers still look evenly spaced and the thumb pointed. The seat reads as smooth bars and the prompt can cover fingertips.

Randomised pairs below, left A and right B. The reviewer did not have the key but could recognise details after grading. All five preferences favoured the trial, two narrowly. No ties or losses.

| Pair | Choice | Reason |
| --- | --- | --- |
| [First](PairBrynFirst.png) | A | Softer fingers and thumb gap |
| [Anvil](PairBrynAnvil.png) | A | Looser curl |
| [Near](PairBrynNear.png) | A narrowly | Distinct thumb |
| [Reserved side](PairBrynSide.png) | B | Drapes over the knee |
| [Return](PairBryn.png) | A narrowly | Softer fan |

Keep the trial for Bryn alone. NPC-01 remains provisional Q2 P1 overall pending the interaction and full-speed review. SCN-02 holds Q3 P2. Retain the early greeting for the lesson test. No Q4 claim.

Estimated active agent minutes from 13:55 UTC. Brief and setup 2, first fit 1, revisions 1, reproduction and package setup 2, comparison and documentation 3. No adaptation, human play or separate integration here. Machine time overlapped active work. Approximately 0.5 min for fit diagnostics, 0.7 min for both rebuilds, 3 min for packaging, 3.3 min for station scenarios, 7.5 min queued for GPU and 1.8 min for the capture. Shared control, independent review and integration count in the batch. Existing assets and licences only. £0 purchases and recurring commitments, no new proposals, service charges unknown.
