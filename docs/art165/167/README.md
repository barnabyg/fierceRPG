# Provisions · reflected light

[Assessment history](../../asset-register.md#assessment-history)

[SHOP-01, SCN-03](../../asset-register.md#provisions) · [#167](https://github.com/barnabyg/fierceRPG/issues/167) · Codex · 15 December 2026

## Brief and control

The current [packaged counter](../../equipment/refinement/Counter.jpg) shows two oxblood displays after #164. The left rim disappears against the backing and the bottle shoulders beneath merge into the shadow. The [turn at frame 435](../../equipment/refinement/Turn.jpg) faces the other display. It can catch a regression there but cannot prove a gain on the left. Judge the left on approach from about 5 m, at Counter from about 2.5 m and as the pan leaves view. Hold back the diagonal Reserved view.

Keep the [daylight study’s](../../halvar-second-pass.md) separation of metal, timber and clay. Retain Halvar’s face as first focus, a darker recess under the shelf, contact under the stock, both cabinet fronts and a clear trade prompt. No redesign, new study or purchase needed. Preserve door clearance, eye height, stock, camera, interactions and global exposure. Baseline SHOP-01 I4 Q2 → Q4, 8 P1. SCN-03 and SHOP-19 Q3 → Q4, 4 P3 each.

## Investigating the hitch before editing

The [#164 Market control](../../equipment/refinement/Market.csv) supplied for e7c97ec uses the final shop before a dungeon-only finish edit. It is historical evidence. Three dedicated 2560 × 1440 Epic walks on RTX 3090 show five intervals over 16.67 ms in every Shop segment. Values below are in ms except memory.

| Walk | p95 | p99 | ~6.37 s | ~14.22 s, including worst | ~17.06 s | Peak MiB |
| --- | ---: | ---: | ---: | --- | ---: | ---: |
| 1 | 10.65 | 11.46 | 22.69 | 31.57, 18.65, 20.04 | 19.40 | 1345 |
| 2 | 10.27 | 10.86 | 21.59 | 29.09, 20.90, 19.35 | 18.85 | 1346 |
| 3 | 10.35 | 10.91 | 22.15 | 28.85, 18.39, 18.83 | 19.31 | 1344 |

A reveal on entering the shop alone cannot explain the spikes. The [walk](../../../Source/HollowVault/MarketTest.cpp) resets yaw to zero after opening the door, after Scale and after facing the exit. Working back from the ~21.2 s finish at 280 cm/s, the final 890 cm walk, input settling and eye check put the last reset near 17 s. The preceding 265 cm walk, turn and holds put the Scale reset near 14.2 s. Each exposes the +X wall abruptly. This is a timing inference. [Frame sampling](../../../Source/HollowVault/VaultFrameTimes.h) records elapsed time by segment without per-action markers or CPU/GPU attribution. A residency or shadow cost remains possible. Keep the light count fixed. Reject new repeatable stalls even if all three walks pass the per-segment p95 limit of 16.67 ms. Compare p99, worst intervals, counts and peak memory separately from filming.

## Trial

| View | Change in world cm and prediction |
| --- | --- |
| Counter and Goods | Lower the −X bay light from 504 to 450 cm and offset it 25 cm toward the outer rim and 25 cm forward. Set intensity 2850 → 4750 and radius 165 → 180 cm. The shelf lip should cast a shorter shadow over jars without lighting the pan centre. |
| Turn | Move the +X light 11 cm toward the pots, 26 cm toward the book end and 3 cm up. Increase intensity 3200 → 3700 and radius 210 → 235 cm to preserve the window end. Look for separation between the left vessels and the dark recess. |

## Build and play

Retune two existing movable points in [BuildShop](../../../Source/HollowVault/VaultShop.cpp) for one placement. At yaw −90°, camera right is +X. The left display and the dimmer half of [Turn at 15.5 s](../../shop02/left/Turn.jpg) lie on different walls. Both trials keep the original tints and shadow casting. No shared light helper changes, generated files, asset imports or paid sources. From the repository root on [Windows with UE 5.9 and PowerShell 7](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk to Provisions by the well. Open the door, approach Halvar and talk. Dismiss the greeting, aim at the bronze pan and buy the Rowan tonic for 8 marks. Expect 2 marks and one dose. Turn to the left shelves, scan across both displays and walk out. Check for lost prompts, popping shadows and shelves that go black at an angle. Manual play unverified.

## Packaged trial

After the package command above without `-Launch`, run `pwsh -File ./Scripts/ReviewMarket.ps1 -Preview`. The Development package passed HollowVault.Market and the separate 19-pose walk. These 1520 px JPEGs come from 2560 × 1440 HUD captures. The four poses match the [earlier room record](../../halvar-pilot/correction/Poses.txt) within 0.001° and 0.01 cm. The older room has different furnishings. The #164 Counter is a closer angle than Goods, so these observations cannot establish preference.

- [Goods](Goods.jpg) shows the lower left rim catching a warm highlight. The large pot under it separates from the backing. The shelf still casts a narrow dark band. The book end and both cabinet fronts remain readable. The outer crock shelf is muddy and the corner beyond the crate is black. The lanterns compete with the face at this distance.
- [Merchant](Merchant.jpg) retains a distinct lit cheek and dark beard. The dialogue is legible over the jars. [Scale](Scale.jpg) keeps a bright pan lip and unobstructed trade prompt. [ExitShop](ExitShop.jpg) shows an open path back to the well.
- Keep for integrated review only. Check whether the rim glint distracts during movement, the left shelf survives the turn at frame 465, and the far window end holds its contrast. The automated walk checks opening the door, conversation, camera return, trade prompt and exit. A purchase, matching post-#164 motion, held-back diagonal, independent absolute assessment against [professional gameplay references](../../halvar-pilot/control.md#reference-board), blind pairs and the three timed walks remain open here.

[Register](../../asset-register.md#provisions) grades held pending review. No evidence yet for Q4 or reuse outside Provisions.

## Effort

17:45 UTC start. Control review and timing investigation about 3 agent minutes. Light setup and coordinate correction ~1.5 agent minutes. Corrected the side assignment before rendering by checking the [original turn study](../../halvar-pilot/review.md#shelf-light-correction--14-december-2026). Review and record ~2 agent minutes. Machine waits ~0.2 min lint, ~2.6 min package and focused test, ~1.3 min preview. Shared GPU queue ~3.5 min. No purchase, human intervention or repeat placement. Service costs unknown.

## Rear corner follow-up

15 December 2026, 18:55 UTC. Same brief, budget and room references. [#176 Turn](../176/Turn.jpg) at frame 465 shows a black void behind the right crate at about 4 m. At 1520 px width, mean display luma in the 90 × 85 patch starting at (460, 350) is 1.93/255. Look for visible plaster around the crate with a darker recess under the shelf. Check the window end, frame 435, Goods and the face, then inspect Reserved for clipping across the opposite books and sacks. Reuse the +X light and move it 38 cm towards the rear. Increasing radius from 235 to 420 cm should include the [wall sample](../176/README.md#packaged-assessment) at 278 cm while leaving Halvar near the falloff edge. Hold intensity, tint and shadow settings.

Windows Development d6f958b plus this light change. Package as above, then run `pwsh -File Scripts/ReviewMarket.ps1 -Visit` and `pwsh -File Scripts/ReviewMarket.ps1 -Preview`. Packaged Market, both Visit poses and all 19 Preview poses passed. The last four preview poses match the first trial exactly. Epic, 2560 × 1440, fixed 60 Hz. [Visit](rear/Visit.mp4) covers 663 frames at 30 fps reduced to 720p. Stills from the original PNGs reduced to 1520 px. The [earlier comparison](../references.md#first-blind-still-review) predates both this light adjustment and the fir fix.

- [Turn at 465](rear/Turn.jpg) shows plaster and a diagonal shadow behind the crate. The wall patch rises to 11.72/255. The strip under the shelf (724, 485, 190 × 14) stays dark at 4.42 against 3.88 before. These are mean JPEG code values using 0.2126 R + 0.7152 G + 0.0722 B. Compression limits precision. The cabinet drawers separate more clearly. The recess beyond the upright still falls to black and the window-end bottles rely on rim light. Against the [Riverwood Trader reference](../references.md) there is less texture at the dark end.
- [Shelf at 435](rear/Shelf.jpg) retains the gap between the display and the stock. Both rims remain visible at [185](rear/Counter.jpg), though the left is dim. [Merchant](rear/Merchant.jpg) keeps clear eyes and a shaded beard. At [395](rear/Pan.jpg) the trade prompt is clear and the counter shadow still cuts across the wood. [Goods](rear/Goods.jpg) and the held-back [Reserved](rear/Reserved.jpg) show the book row and all three sack necks clear of fir needles, unlike the [earlier diagonal](../176/Reserved.jpg).
- Keep the wider bounce here. SHOP-01 Q3 provisional, score 4 P3. SCN-03 Q3 held. One-second samples and the selected frames cover entry to exit. Full-speed shimmer, independent grades, manual purchase and integrated timings remain open. No new lights, assets or spend. About 2 agent minutes for diagnosis and adjustment, 3 for review and notes. Package and test about 2.4 minutes, GPU queue 5, Visit 5.2 and Preview 1.2.

## Shop timing correction · 15 December 2026

After Goods the integrated room exceeded 16.67 ms near 9.51 s on three consecutive walks. Removing shadow casting from the +X shelf bounce should avoid the extra work as the view changes. Reduce its radius from 420 to 340 cm to stop at the front and rear inner walls. Preserve position, intensity, colour, light count and gameplay. This tests the combined change. It cannot separate shadow cost from radius or prove GPU attribution.

Package as above without `-Launch`. From the repository root run `pwsh -File Scripts/ReviewMarket.ps1 -Benchmark`, then `pwsh -File Scripts/ReviewMarket.ps1 -Visit` separately. Same Epic settings and machine as above. Each cell lists three Shop walks in order. The window maximum uses intervals ending between 9.40 and 9.60 s by summing JourneyFrame 5 milliseconds in each MarketTime log.

| Package | Window max ms | Over budget | p95 ms | p99 ms | Worst ms | Peak MiB |
| --- | --- | --- | --- | --- | --- | --- |
| Fresh e7c97ec | 13.06 / 13.19 / 13.69 | 5 / 4 / 6 | 10.22 / 10.24 / 10.28 | 11.02 / 10.95 / 11.03 | 29.76 / 28.97 / 28.96 | 1347 / 1349 / 1347 |
| Integrated before | 19.06 / 19.05 / 21.08 | 6 / 7 / 7 | 10.38 / 10.31 / 10.85 | 11.25 / 10.96 / 11.49 | 29.17 / 30.87 / 30.39 | 1368 / 1364 / 1370 |
| [96d61dc plus bounce](bounce/Market.csv) | 12.68 / 12.33 / 13.87 | 5 / 5 / 5 | 10.04 / 10.12 / 10.36 | 10.61 / 10.73 / 11.06 | 28.60 / 31.61 / 28.87 | 1345 / 1344 / 1344 |

The repeat after Goods disappeared. The existing clusters at 6.36, 14.21 and 17.04 s remain. Walk two also took 18.60 ms at 12.067 s once. All segments passed p95. The 19 poses matched the integrated capture exactly. [Goods](bounce/Goods.jpg), Merchant, Scale and ExitShop retain a clear counter, face and prompts. No obvious light spill in Croft or at the door.

The 663-frame visit and both poses passed. Compare [435](bounce/Shelf.jpg) and [465](bounce/Turn.jpg) with [the previous turn](rear/Turn.jpg). The jars and books are easier to distinguish. The shelf loses depth and the diagonal behind the crate disappears. Using the same JPEG samples as above, the plaster patch falls from 11.72 to 5.03, still above the original 1.93. The recess rises from 4.42 to 37.32. The shaded sides of the pots and the drawer fronts still read. Reserved keeps the sacks clear of the herbs. Keep for the timing recovery and stock separation. Hold SHOP-01 and SCN-03 at provisional Q3. Full-speed shimmer and manual purchase remain unverified.

Started 21:44 UTC. About 5 agent minutes for diagnosis, change and review. Build and cook about 4 minutes, GPU queue 21, benchmark including preview 6.5 and visit 5. No new assets or spend.
