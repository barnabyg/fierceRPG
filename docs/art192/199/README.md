# Bryn rests beside the anvil

NPC-01 · SCN-02 · Codex · 16 December 2026 · [#199](https://github.com/barnabyg/fierceRPG/issues/199) · [Register and history](../../asset-register.md#assessment-history)

## Brief · 08:21 UTC

Improve the [existing smith](../../art165/174/README.md) from I5 Q2 P1 towards Q4. The [wide conversation](../../art165/174/fir/BrynGreeting.jpg) shows spread fingers on both knees and squared shoulders. Aim for a diagonal across the sleeves visible from the well and a relaxed curl of each finger near the anvil. Hold back the counter side. Keep the red coat, braid, brass fillet and seated silhouette in the same daylight and firelight. Preserve station access and the lesson. Keep SCN-02 separate at provisional Q3.

The batch reference is the [seated smith in Skyrim](https://www.pcgames.de/screenshots/1280x/2011/09/Skyrim_PC_looks_great-23.jpg). Study forward weight, unequal wrist angles and fingertips draped over support. Retain Bryn’s two planted boots, with her left leg farther forward. Adapt the existing [rig and licensed base](../../runa-rig.md#authoring). A new figure or purchased pose would need fitting to the same crate, costume and conversation. No generated reference, new external art, licence or purchase. £0 spent, no commitments, service cost unknown.

## Fit

[Control](Control/BrynGreeting.jpg) uses the assets and runtime at 50fdf08, unchanged from aa0287a. The only walkthrough addition is the [opposite side](../../../Source/HollowVault/SmithyTest.cpp) behind `-BrynViews`. The art experiments used the earlier matched greeting and local measurements while this control built. No conversational movement change.

| Trial | Question and adjustment | Outcome |
| --- | --- | --- |
| 1 | Could she rest over one leg? Shift the upper body 4.2 cm left and angle her right hand across the thigh. Curl the left fingers. | The left ring finger sank about 10 mm into the knee and the right index finger floated more than 20 mm. Refit. |
| 2 | Roll the right palm inwards and ease the left ring finger. | Most fingers met cloth, but the right thumb came too close to the index and its tip floated about 13 mm. |
| 3 | Open the thumb and carry the elbows apart, with the left farther forward. | Thumb still about 12 mm high. Change the bend. |
| 4 | Curl the thumb and refine individual tips. | The right thumb was within 2 mm by nearest surface. A vertical check still gave a 3 mm gap and showed the left cuff about 11 mm into the cloth. |
| 5 | Increase thumb flexion and compress the underside of the left cuff by 8% of its diameter. | Thumb reached the thigh. Sleeve inside the cuff still crossed the cloth by about 5 mm. |
| 6 | Taper the sleeve underneath and use 9% compression. | Keep for play. Both sleeves meet the trousers with about 2.5 mm overlap at their deepest point. The lowest clearance for each fingertip was within about 2.5 mm either side of the cloth. |

Measurements are estimates on the generated bind pose. Compare skin and sleeve vertices to the top of the trouser surface along Z, excluding raised stitching. A nearest-face test alone gave misleading signs at the folded side of the knee. No claim of collision simulation.

## Reproduce

Use [Windows prerequisites](../../../README.md#play-on-windows), Blender 5.2.2, Unreal 5.9 and the [rig instructions](../../runa-rig.md#authoring). Run from the repository root.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn
```

Start with [Bryn.json](../../../Scripts/Humans/Bryn.json). The `settled` pose fits the coat alone. Use the existing crate top at 40 cm and knees at −47 and −36 cm along Y. In Blender +X is anatomical left, −Y forward and +Z up. Keep the origin below the seat. Lean 7 cm and rise 0 give a forward reach. [Resting](../../../Scripts/Humans/resting.py) sets the shoulder slope, elbow and wrist positions in cm, sleeve shift and three directions per digit. [Body](../../../Scripts/Humans/body.py) applies the pose to the rig and fitted eyes. [Outfit](../../../Scripts/Humans/outfit.py) fits the sleeves before adding seams. Preserve the existing procedural seeds. Keep the three skeletal meshes and Outfit_Skeleton under /Game/Bryn, the fitted JSON and the generated presentation header. Restore unchanged texture and material packages after import. No placement edit. The [smithy](../../../Source/HollowVault/VaultVillageArt.cpp) places Bryn at (−1950, 390, 301) cm with yaw −90°, between the anvil and the counter.

## Play

From the repository root in PowerShell 7 with the Windows prerequisites above run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
```

Walk from the well to the anvil. Turn across the seated smith. Expect the left hand to hang down over the forward knee, the right hand to angle inwards and the seat to support both hips. Press E, choose **Leave**, walk close from either side, then return from the well and choose **Teach me**. The hands should stay against the cloth and clear of the text. Buy one ingot at MATERIALS. Craft at the anvil, buy two hides and craft at the leather bench. Expect a sword and leather armour, with a distinct prompt at each station.


## Packaged comparison

Use the [station walkthrough](../../art165/169/README.md#packaged-comparison) with `-JourneyViews -BrynViews` replacing `-CaptureRoutes`. Repeat with `-CastBryn=<new GUID>` in place of both view flags. Use Epic, DX12, 2560 × 1440, 100% scale, fixed 60 Hz and no sound for both runs. The extracts are 1600 × 900 with motion at 30 fps. Only the close and two side views suppress the HUD. The portrait is 67° and the walking view 90°. BrynFirst preserves the initial conversation. Bryn and BrynGreeting are the last return in the same walkthrough.

The added inspection first stalled at X −2016.4 cm on the way to −2030. Step back into the aisle at Y 250 before moving to X −2005. That puts the camera about 1.45 m horizontally from Bryn, 12 cm above its usual height. The control now passes. The previous walk already covered the opposite side, the well approach, a close frontal look at about 0.97 m and the return prompt at about 1.76 m. No collision or route change in ordinary play.

Two full exports and two fresh Unreal imports passed. For each of Head, Hands and Outfit the two Blender meshes had identical SHA-256 hashes for vertex coordinates, UVs and indexed faces with material slots. Exported PNG hashes matched. The second import supplied the new packaged character. Repeating the Hands and Outfit generators for Edda, Halvar, Mara, Runa and Tor against a 50fdf08 archive gave matching positions, faces, UVs, assignments and skin weights on all ten parts. The leather bench still uses the original Bryn leather swatch. No second placement or character adaptation. Independent recreation and packaged review of a further reimport remain open.

Packaged Smithy, AnvilLesson, AnvilTrade and LeatherBench passed. The latter three ran without graphics. [#192](https://github.com/barnabyg/fierceRPG/issues/192) requires three dedicated 1440p Epic walks with p95 ≤16.67 ms per segment, checking tails, repeated spikes and peak graphics memory separately. Timings, randomised pairs, full-speed human review, free play and combined daylight checks are unverified here.


All 30 still camera records and 81 motion camera records matched exactly between runs. The captures isolate the pose before the [fir integration](../196/README.md).

| View | Control | Settled | Maker’s assessment |
| --- | --- | --- | --- |
| Well approach | [Old](Control/Smithy.jpg) | [New](Settled/Smithy.jpg) | The sign and fire remain prominent. The anvil hides most of the seated figure from here. |
| First conversation | [Old](Control/BrynFirst.jpg) | [New](Settled/BrynFirst.jpg) | Shoulder line now slopes towards the forward knee. The other elbow opens away from the waist. Both hands clear the settled text panel. |
| Close | [Old](Control/BrynNear.jpg) | [New](Settled/BrynNear.jpg) | The right thumb folds in towards the inner thigh. The far edge cuts off the opposite fingertips. |
| Anvil | [Old](Control/BrynAnvil.jpg) | [New](Settled/BrynAnvil.jpg) | Both boots look planted below the crate. Her weight lies over the longer reach. The right wrist looks narrow against the cuff. |
| Held-back counter side | [Old](Control/BrynSide.jpg) | [New](Settled/BrynSide.jpg) | The hands follow the two different slopes of the knees without an obvious gap. The face still turns to a strong sideways stare. |
| Return | [Prompt](Control/Bryn.jpg) · [reminder](Control/BrynGreeting.jpg) | [Prompt](Settled/Bryn.jpg) · [reminder](Settled/BrynGreeting.jpg) | The angle across the lap survives the return. The forward fingers still look straight where the tips turn away from the camera. |
| Approach | [Old](Control/Motion.mp4) | [New](Settled/Motion.mp4) | In samples of the 2.7 s take, the prompt appears before the framing changes. The hands stay on the knees in the portrait. The panel briefly masks part of the body as the camera moves. |

## Decision and effort

Prefer the revision here. The first independent still review before comparison gave the seated pose provisional Q3 for the diagonal shoulders and different wrist angles, with convincing contact. Check the forward fingers and eyes in motion against the reference. Hold the register at NPC-01 Q2 P1 and SCN-02 Q3 P2 pending the combined review. Do not transfer this fit to another figure without checking its sleeves, thumb and seat.

Estimated agent minutes from 08:21 UTC including overlapping work. Brief and walkthrough setup 3, first fit 2, fitting revisions 3, route repair 1, reproduction and shared speaker checks 2, comparison and record 5. No second placement, purchase or manual play. Machine time overlapped this work. About 7 minutes for the initial build and package with build queue, 1.5 for the corrected control, 1 for the revision and station tests, 1 for repeated exports and imports, 1 for the failed walk and 6 for successful capture. GPU waits were about 6, 14 and 10 minutes. Shared reference review, independent comparisons and timing work belong to the batch.
