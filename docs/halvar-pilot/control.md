# Provisions control · 14 December 2026

[Trial brief](../halvar-art-pilot.md) · [Effort](control.csv) · [Build hashes](baseline/build.csv) · [Market poses](baseline/Poses.txt) · [Visit poses](baseline/VisitPoses.txt) · [Three walks](baseline/FrameTimes.csv)

## Reproduce the comparison

Use the [Windows prerequisites](../../README.md#play-on-windows), FFmpeg and PowerShell 7. Run from the repository root. For a control with the supplemental camera path use the #138 commit. For the candidate use the same commands on the revised shop. Start each run with an empty `Saved/Checks/Market` directory. Retain any previous captures before starting.

```powershell
$destination = 'Saved/Checks/HalvarPilot/00-baseline'
if (Test-Path $destination) { throw 'Choose a new run ID' }
New-Item -ItemType Directory $destination -ErrorAction Stop
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
if ($LASTEXITCODE) { throw 'Package failed' }
pwsh -File ./Scripts/ReviewMarket.ps1
$reviewExit = $LASTEXITCODE
Copy-Item Saved/Checks/Market "$destination/Market" -Recurse -ErrorAction Stop
if ($reviewExit) { throw 'Inspect the saved Market run before continuing' }
pwsh -File ./Scripts/ReviewMarket.ps1 -Visit
$visitExit = $LASTEXITCODE
Copy-Item Saved/Checks/Market/* "$destination/Market" -Force -ErrorAction Stop
if ($visitExit) { throw 'Inspect the saved visit' }
```

Keep clean and HUD PNGs, poses, logs, both films and timings together. Compare the pose text files before attributing differences to art. The reserved frame is for final review only. For interim packaged stills use `-Preview` alone in a fresh run directory and skip the visit. Keep timing serial and free of competing GPU work.

The scripted visit substitutes for hand-steered capture. It faces Provisions by the well, walks forward through the opening door, talks, checks the trade prompt and turns to walk back to the square. The recorder ends before a second approach to the left jamb. This tests the same route reproducibly but leaves manual control feel unverified. For a human check run `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch` from the root and follow the [shop walk](../shop.md). Check the sign, wait for the door to clear, follow the runner, talk, dismiss, lower aim and confirm the trade prompt. Exit and return without spending.

## Build and camera

The main control used clean `65ba2cbe96f6c5841597ec39ac2613ef479d08b6`, Windows Development, Unreal 5.9.0-61469031. The supplemental path adds automation only. Hardware was a Ryzen 5 7600, 96 GB installed class (95.62 GB reported) and GeForce RTX 3090 (driver 621.47) under Windows 11 26H2 build 26300.10251.

- Default `/Engine/Maps/Entry`, runtime Hollowmere, normal village start and daylight. Auto exposure bias −1.7, motion blur amount 0. The unchanged [shop lights](../../Source/HollowVault/VaultShop.cpp) use intensities 7500 at the door, 8400 near the counter and 4800 at the side, with radii 525, 430 and 620 cm.
- D3D12 offscreen, 2560 × 1440, scalability 3, primary and secondary screen percentages 100, TAA 2, dynamic GI method 0, virtual shadows off, Nanite enabled, dynamic resolution off, VSync off and no frame cap. Capture at fixed 60 Hz after 4 s warm-up, plus 1 s at each still. HUD is captured first, clean frame on the next tick. Pose logs record eye coordinates in centimetres, orientation and FOV in degrees. The 30 fps films sample every other tick and exclude timing.
- Profiling starts new processes after capture. Each warms for 4 s. [ReviewMarket](../../Scripts/ReviewMarket.ps1) requires every segment in each walk to meet p95 ≤ 16.67 ms. Counts above budget use 1000/60 ms.

## Measured control

The original package passed HollowVault.Market at 21:14 UTC. The [Market film](baseline/Market.mp4) and paired stills completed before the three profile runs, which ended at 21:26 UTC. JPEGs are full-size review copies. Retain the original PNGs and raw logs locally under `Saved/Checks/HalvarPilot/00-baseline/Market`, with the separate visit under `00-baseline-visit2/Market`. The first attempt (`00-baseline-visit`) recorded the full exit but stalled on the second approach against the jamb at X = −2667.101 cm. Move the target from −2650 to −2667 cm to stay inside the measured collision boundary.

| Shop walk | Frames | p95 ms | p99 ms | Worst ms | Above 1000/60 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 2764 | 9.21 | 9.67 | 19.40 | 2 |
| 2 | 2683 | 9.51 | 10.06 | 19.97 | 2 |
| 3 | 2492 | 10.13 | 10.64 | 21.11 | 2 |

All 15 segments passed. The largest segment p95 was Fair at 10.16 ms on walk 3. Every segment slowed on that walk. Keep all runs in the comparison and account for drift before attributing sub-millisecond differences to art. Other hardware remains unverified.

[Clean approach](baseline/Clean-Approach.jpg) · [Approach with HUD](baseline/Approach.jpg) · [Continuous visit](baseline/Visit.mp4) · [Supplement build hashes](baseline/visit-build.csv)

The supplemental build passed at 21:37 UTC. The only changed hash was the executable. All five content containers matched. The visit contains 663 frames at 30 fps (22.1 s at 2560 × 1440). The sign is legible, the doorway opens onto a dim interior and exposure recovers towards the counter. The prompt changes from talk to trade before the turn back towards daylight. The diagonal still is saved as Reserved with a Clean- counterpart, kept out of the design review.

## Reference board

Use the original Skyrim as the visual benchmark. The coordinator found these gameplay examples on 14 December. Camera distances are relative estimates from framing. Edition, installed mods and exact distances remain unverified, so this set cannot establish a controlled comparison with unmodified 2011 gameplay. No third-party images are bundled.

| Reference | Distance | Compare |
| --- | --- | --- |
| [Belethor’s General Goods](https://www.giantbomb.com/belethors-general-goods/3035-3989/) | Across room | How rafters, rug and daylight lead through the space |
| [Lucan at the counter](https://genapilot.ru/wp-content/uploads/2021/11/best-skyrim-merchants-12.jpg) | At counter | Local warmth amongst stocked shelves |
| [Belethor in trade](https://res.cloudinary.com/ddbybfkod/image/upload/v1737992924/blogs/Roman/where-to-sell-stuff-in-skyrim/img1_b2itmg.jpg) | Conversation | Changes in height and spacing behind the speaker |

## Findings before changing the room

| Rank | Evidence and likely cause | Cheapest check and expected result |
| --- | --- | --- |
| 1 | [Goods](baseline/Clean-Goods.jpg) · The five large pale diamonds and two bright lamps read before the relatively dark, small figure. The runner already points to him. Repeated high contrast across the counter competes with that cue. | Compare a reduced-contrast counter trim at the same exposure, first in thumbnail. Halvar should be identifiable before the repeated panels, with the green and gold identity still clear. |
| 2 | [Scale](baseline/Clean-Scale.jpg) and [Merchant](baseline/Clean-Merchant.jpg) · Pastel pots repeat the same straight cream bands and flat caps. Two matching shelf rows behind the speaker amplify the effect. The nearest blue vessel has a faceted shoulder without a clear lid joint. | Replace that vessel alone, retaining position and light. Check for a distinct stepped lid against the rear stock at Goods and a rounded rim, foot contact and believable glaze at Scale. Check the cropped edge in Merchant. |
| 3 | [Scale](baseline/Clean-Scale.jpg) · Strong parallel grain and repeated dark knots run through the exchange area. The front edge changes abruptly between painted strips and a short pale section. The current wear does little to explain where hands or coins pass. | Soften and polish a short irregular stretch beside the pan, under fixed light. The edge should read as handled wood at arm’s length without a bright stripe competing with the bronze. |

Keep the pan centred and unobstructed. The speaker’s hands are clear but rigid in the baseline. Keep character quality separate. [ExitShop](baseline/Clean-ExitShop.jpg) shows a bright square and dark doorway with a visible route. Treat that transition as a regression check. HUD counterparts are [Goods](baseline/Goods.jpg), [Merchant](baseline/Merchant.jpg), [Scale](baseline/Scale.jpg) and [ExitShop](baseline/ExitShop.jpg).

**Frozen sample.** Retain the [seven proposed IDs](../halvar-art-pilot.md#3-run-a-small-production-trial) without substitutions. F01 covers profiles, finishes and the family study. P01 starts with the large blue pot immediately left of the pan as seen by the player. Check the single replacement before P02 (bottle) and P03 (open crock). T01 is a direct counter adaptation. D01 is folded wrapping beside the existing book. Charge groupings, repeated placements and any light trial to S01. Keep the generator’s random draws stable when replacing existing stock. The shop exports as Provisions with a separate trade pan.

## Entrance concepts

Built-in image generation used the control's clean Goods PNG, one opaque landscape edit per variant. The shared prompt and endings below are the recorded inputs. No seed, model revision or sampler control was available. Treat the generated images as design studies only.

| A · [Daylight](Daylight.png) · selected | B · [Amber](Amber.png) |
| --- | --- |
| ![Quiet flanks in daylight](Daylight.png) | ![Warm light and busier flanks](Amber.png) |

Choose A. Keep **three features** in the playable version.

1. **Quiet flanks.** Group related supplies with gaps of dark wood. Keep the light plaster around Halvar’s outline clear. B’s glowing lanterns and orange ceiling pull attention overhead.
2. **Glazed shoulders.** Break up the bands of bright ceramic with deep pine glaze over warm clay, varied heights and readable lids.
3. **Handled timber.** Lower the contrast of repeating gold panels and wear the counter lip selectively where money changes hands.

Discard the invented window arrangement, enlarged merchant, shifted camera and any extra ledges or cloth that would obscure the pan. Do not bake the generated diagonal sun streaks into textures. Keep the existing casement and evaluate light separately after dressing.

**Shared prompt**

> Redesign this original game's shop screenshot into an attainable high-quality realistic game environment concept. EXACT camera, geometry footprint, doorway view, shelves, ceiling, merchant, green and gold motifs, runner, open ledger, bronze pan and props positions. Keep seated merchant clearly the focus. Replace painted toy-like details with believable worn wood joinery, clay stock with deep green glazed shoulders and ochre body, aged brass, textured linen. No HUD, no added people.

**Ending A**

> Cool casement daylight raking from right, quiet flanks, groups of necessities, pale plaster behind merchant.

**Ending B**

> Warm amber lanterns softly illuminating the counter, rich dark recesses, bustling late-afternoon wrapping and trade.

## Family concept

![Generated pottery study](Pottery.png)

Text-only built-in image generation, one opaque landscape image. Seed and sampling controls unavailable. Keep a readable foot, rounded rims and a clear lid joint. Use the stated heights as proposals, subject to actual counter clearance. Discard the mechanically identical motifs and avoid painting highlights into colour.

> Original game art model sheet, landscape. Three utilitarian stoneware vessels from a single valley workshop, on neutral grey in raking daylight. First: squat 28 cm ochre clay provisions jar, distinct stepped fitted lid, dark knob and low foot. Second: 34 cm narrow bottle. Third: 26 cm broad open storage crock. Thin, pooled deep pine-green glaze at shoulders over honey stoneware, restrained pale slip rings and a single hand-painted small sun diamond motif. Mostly quiet clay, wheel lines, subtle firing freckles, sturdy rounded rims. Side by side at matching scales, clear silhouettes. No labels or background props. Realistic attainable game asset design.

## Control spending and attribution

No new purchase or subscription was requested or made. Actual asset outlay £0, new recurring obligations £0. Reuse the project’s existing generator and engine. Image generation charges are unknown and excluded from asset spend. No vendor quote, seat, receipt or licence change applies. Require explicit approval for any later purchase.

[Control intervals](control.csv) are estimates for agent work, with machine waits recorded separately. Generation times use observed waits and approximate start times. Do not sum time across overlapping actors to infer elapsed time.
