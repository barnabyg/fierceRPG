# Hollowmere to Runa, combined pilot

[Stage 0](../journey-review/README.md) · [Daylight trial](../journey-daylight/README.md) · [Pilot film](Journey.mp4) · [Timings](FrameTimes.csv) · [Rollout inventory](#rollout-inventory)

## Walk the pilot

Use Windows, PowerShell 7.2+, Unreal Engine 5.9, a DX12 GPU and the [C++ build tools](../../README.md#play-on-windows). From the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

1. Find the forge from the road, circle the well and walk through the provisions door. Press **E** at the bronze pan, look through **Buy**, then back out with **Esc**. Save your marks for the smithy.
2. Ask Bryn to teach you. Buy an ingot, use the anvil and open the sun arch. Turn back halfway down the stairs. Look for the anvil sign immediately, then walk up to the threshold and pause. The well and shop should come into view without a flash of white.
3. Descend to the fire. Ask Runa about the passage. Check her fingers against the linen and the fire against the cool shaft. Open the gate, read the mural, then retrace the path to the well. Check that **Esc** restores the controls once the introductory panel disappears. The [route walkthrough](../routes.md) continues through the seal to the handover.

## What changed on the walk

Windows Development, 13 December 2026. The two visual passes used `4cb93de`. A separate cook includes the timing correction below. [Pass A](PosesA.txt) and [pass B](PosesB.txt) agree on 24 poses. Fifteen of the [16 originals](../journey-review/PosesA.txt) match exactly. The intentional exception is Bryn’s greeting. The camera sits 23 cm farther back, aims lower and opens from 61° to 67°. Compare the approach for a fixed view of Bryn. The eight extra stops below have no stage 0 counterpart.

The gallery pairs stage 0 with pass A. Open **Clear** for the same 2560 × 1440 frame dimensions without the HUD. Each view settles for one second before the HUD shot. The next frame hides the HUD, so mobile objects can shift. In each greyscale sheet, read across in pairs, earlier on the left.

### Street

[Greyscale pairs](village-grey.jpg) show Road and Square, Paving and Shop, Doorway and Smithy, Bryn and FirstSword.

| Stop | Stage 0 | Pilot | Observation |
| --- | --- | --- | --- |
| Road | [HUD](../journey-review/Road.jpg) · [Clear](../journey-review/Clean-Road.jpg) | [HUD](Road.jpg) · [Clear](Clean-Road.jpg) | Pale peaks separate from the firs and the strip left of the arch has gone. The flame is easier to pick out than the dark well in front of it. |
| Square | [HUD](../journey-review/Square.jpg) · [Clear](../journey-review/Clean-Square.jpg) | [HUD](Square.jpg) · [Clear](Clean-Square.jpg) | The projecting anvil and fire bracket the well. The roof still overlaps part of the forge. |
| Paving | [HUD](../journey-review/Paving.jpg) · [Clear](../journey-review/Clean-Paving.jpg) | [HUD](Paving.jpg) · [Clear](Clean-Paving.jpg) | Islands of gravel and leaves break the old straight edge. Individual plant blades look angular up close. |
| Shop | [HUD](../journey-review/Shop.jpg) · [Clear](../journey-review/Clean-Shop.jpg) | [HUD](Shop.jpg) · [Clear](Clean-Shop.jpg) | The canopy and finial distinguish the shop. The cooler panes show stock. The adjacent cottages still have repeated orange grids. |
| Doorway | [HUD](../journey-review/Doorway.jpg) · [Clear](../journey-review/Clean-Doorway.jpg) | [HUD](Doorway.jpg) · [Clear](Clean-Doorway.jpg) | The open leaf clears the runner. Shutter edges stand out against the plaster and a dark room lies behind the panes. |
| Smithy | [HUD](../journey-review/Smithy.jpg) · [Clear](../journey-review/Clean-Smithy.jpg) | [HUD](Smithy.jpg) · [Clear](Clean-Smithy.jpg) | Grain follows the post down to the iron band and raised stone base. The band stays nearly black. |
| Bryn | [HUD](../journey-review/Bryn.jpg) · [Clear](../journey-review/Clean-Bryn.jpg) | [HUD](Bryn.jpg) · [Clear](Clean-Bryn.jpg) | The darker coat clears the forge. Vegetation fills the old skyline gap behind the work area. |
| FirstSword | [HUD](../journey-review/FirstSword.jpg) · [Clear](../journey-review/Clean-FirstSword.jpg) | [HUD](FirstSword.jpg) · [Clear](Clean-FirstSword.jpg) | The confirmation still names Runa. Charcoal collects to the right of the anvil. |

### Passage and camp

[Greyscale pairs](camp-grey.jpg) show Descent and Arrival, Runa and Arches, Chamber and Climb, Home and BrynGreeting.

| Stop | Stage 0 | Pilot | Observation |
| --- | --- | --- | --- |
| Descent | [HUD](../journey-review/Descent.jpg) · [Clear](../journey-review/Clean-Descent.jpg) | [HUD](Descent.jpg) · [Clear](Clean-Descent.jpg) | The steps are darker, but each riser and the right lantern remain distinct. |
| Arrival | [HUD](../journey-review/Arrival.jpg) · [Clear](../journey-review/Clean-Arrival.jpg) | [HUD](Arrival.jpg) · [Clear](Clean-Arrival.jpg) | The entrance still crops the near stone. The cool arc over the fire separates from the dark gate arch. |
| Runa | [HUD](../journey-review/Runa.jpg) · [Clear](../journey-review/Clean-Runa.jpg) | [HUD](Runa.jpg) · [Clear](Clean-Runa.jpg) | The supporting fingers stand out against bright linen. The hood still throws a hard shadow across one cheek. |
| Arches | [HUD](../journey-review/Arches.jpg) · [Clear](../journey-review/Clean-Arches.jpg) | [HUD](Arches.jpg) · [Clear](Clean-Arches.jpg) | The side light reveals courses below the diamond and a second pier beyond the fire. The sun stays clear. |
| Chamber | [HUD](../journey-review/Chamber.jpg) · [Clear](../journey-review/Clean-Chamber.jpg) | [HUD](Chamber.jpg) · [Clear](Clean-Chamber.jpg) | The three gold marks retain their contrast against the cool recess. |
| Climb | [HUD](../journey-review/Climb.jpg) · [Clear](../journey-review/Clean-Climb.jpg) | [HUD](Climb.jpg) · [Clear](Clean-Climb.jpg) | The anvil and trees now read through the haze. The top step still hides the well from here. |
| Home | [HUD](../journey-review/Home.jpg) · [Clear](../journey-review/Clean-Home.jpg) | [HUD](Home.jpg) · [Clear](Clean-Home.jpg) | The signs face each other across a broken edge of earth and stone. The well sits just behind the anvil sign. |
| BrynGreeting | [HUD](../journey-review/BrynGreeting.jpg) · [Clear](../journey-review/Clean-BrynGreeting.jpg) | [HUD](BrynGreeting.jpg) · [Clear](Clean-BrynGreeting.jpg) | Both hands and the headband fit beside the panel. The wider framing makes the face smaller. |

### Additional stops

| Stop | Pilot | Observation |
| --- | --- | --- |
| Sill | [HUD](Sill.jpg) · [Clear](Clean-Sill.jpg) | The tracked patch reaches the door. Fruit beside the threshold still looks faceted. |
| Runoff | [HUD](Runoff.jpg) · [Clear](Clean-Runoff.jpg) | The coil rests beside the pail. The wet streak extends beyond the shadow, where it is easiest to read. |
| Charcoal | [HUD](Charcoal.jpg) · [Clear](Clean-Charcoal.jpg) | The dark scatter sits outside the clear approach to the anvil. |
| Runner | [HUD](Runner.jpg) · [Clear](Clean-Runner.jpg) | Fringe and a buckle catch the fire. The far end of the roll is hard to see in shade. |
| Soot | [HUD](Soot.jpg) · [Clear](Clean-Soot.jpg) | The dark patch follows the rib above the fire and stops short of the gate. |
| Seep | [HUD](Seep.jpg) · [Clear](Clean-Seep.jpg) | Cool streaks run down the wall between the piers. |
| Pier | [HUD](Pier.jpg) · [Clear](Clean-Pier.jpg) | The raised diamond and worn edges stand out. The far wall remains dark. |
| Return | [HUD](Return.jpg) · [Clear](Clean-Return.jpg) | Two projecting arcs break the light shaft. The stair mouth remains visible past the fire. |

[Native-size details](close.jpg) show the post foot, shop window and climb above Bryn’s hands, Runa’s grip and the return arch. The rim of the post cap is continuous. The jars show through the lower blue panes. Runa’s clasp still has a strong highlight. A small crease remains near Bryn’s thumb.

## Motion and gameplay

The [25-second film](Journey.mp4) samples alternate frames at a fixed 60 Hz, downscaled to 1280 × 720 for playback at 30 fps. The [earlier film](../journey-review/Journey.mp4) covers the first three pans. Footage and stills include readback stalls and cannot establish frame rate.

- **0–8 s** · Both directions across the square. The well roof masks part of the anvil on each pass. The broken paving stays continuous as the vegetation changes sides. The sampled turns show no obvious straight planting row or large scenery pop.
- **8–12 s** · Camp. The cool shaft and lit gate remain separate through the opening. The fire stays clear of the near pier.
- **12–16 s** · Smithy. The nearest post moves across the forge. Its stone foot remains grounded and the cap holds its outline against the brighter grass.
- **16–25 s** · The lantern and risers stay visible on the way down. At 18.8 s the player turns 180° in one step. The anvil and firs are visible in the first outward view. The top tread initially hides the well. Once high enough, the player sees the well, forge and shop without waiting. At the threshold the view darkens gradually. FFmpeg `signalstats` on stair frames downscaled to 640 × 360 shows mean luma falling from 82.2 to 69.7 over stair frames 164–197 (21.47–22.57 s), then rising on the way out. There is a visible adjustment, with no repeated pulsing in the hold. The opening remains hazy. No light leak was apparent in the samples.

[Speaker exchanges](../speaker-motion/README.md) and [glove reversals](../gloves/README.md) have their own earlier recordings. Those include the response animations and draw motion absent from this film. The [two-resolution check](../speaker-light/README.md) shows the earlier dialogue framing. These are visual observations from recorded frames. A human still needs to judge subtle shimmer and hand contact at normal speed, and an uncoached player needs to try discovering the controls and completing the lesson at both resolutions.

The Windows package passed Shop, TradeBuy, Smithy, LeatherBench, AnvilLesson, Dialogue, Camp, Puzzle, RouteDirect and RouteChapel. Camp includes the well circuit and both interaction targets. The graphics walk goes inside the shop, finishes the lesson, asks Runa for her clue, reaches **Turn stone - Waves** and returns to the square. The separate puzzle and adventure walks solve the mural. Both routes continue through the treasury to the well handover.

### Unresolved objective text

Returning after learning the clue but before solving the mural leaves “Find Runa in the barrow” on [Home](Home.jpg), as it did in [stage 0](../journey-review/Home.jpg). The lesson is playable. The objective text needs a separate quest-state review.

## Frame times

Use the [stage 0 procedure](../journey-review/README.md#reproduce-on-windows) and FFmpeg with libx264. The reference PC used a Ryzen 5 7600, RTX 3090, driver 621.47 and UE 5.9.0. All runs used offscreen DX12 at 2560 × 1440, Epic, 100% primary and secondary resolution, temporal AA, Nanite on, virtual shadows and dynamic GI off, uncapped with VSync and dynamic resolution off.

The visual passes warmed the caches. A fresh preview confirmed the same poses after the timing correction. Three fresh processes then walked serially with a four-second road hold and no capture or fixed step. The [segment definitions](../journey-review/README.md#gameplay-and-timing) are unchanged. The square includes the shop, the smithing lesson is outside the timers and the climb includes the return from the mural. [Raw results](FrameTimes.csv) give frame counts and unrounded values. Times below are milliseconds. Late counts intervals strictly above 16.67 ms. Peak is sampled local graphics memory in MiB. Cached driver stats may miss very short spikes.

| Walk | Segment | p95 | p99 | Worst | Late | Peak |
| ---: | --- | ---: | ---: | ---: | ---: | ---: |
| 1 | Square | 10.05 | 10.64 | 21.37 | 2 | 1222.01 |
| 1 | Descent | 11.01 | 11.60 | 12.62 | 0 | 1330.14 |
| 1 | Camp | 12.39 | 12.96 | 24.44 | 1 | 1403.68 |
| 1 | Puzzle | 11.99 | 12.69 | 13.74 | 0 | 1388.73 |
| 1 | Climb | 11.40 | 12.10 | 16.77 | 1 | 1381.01 |
| 2 | Square | 10.38 | 11.03 | 23.96 | 2 | 1225.11 |
| 2 | Descent | 11.31 | 12.00 | 12.90 | 0 | 1337.73 |
| 2 | Camp | 12.28 | 13.12 | 25.52 | 2 | 1408.84 |
| 2 | Puzzle | 11.85 | 12.61 | 13.88 | 0 | 1393.80 |
| 2 | Climb | 11.44 | 12.15 | 15.28 | 0 | 1384.20 |
| 3 | Square | 9.94 | 10.43 | 22.16 | 2 | 1225.92 |
| 3 | Descent | 11.02 | 11.66 | 13.15 | 0 | 1338.39 |
| 3 | Camp | 12.29 | 13.04 | 27.35 | 2 | 1409.50 |
| 3 | Puzzle | 11.60 | 12.42 | 13.80 | 0 | 1394.67 |
| 3 | Climb | 11.60 | 12.24 | 16.14 | 0 | 1387.20 |

All 15 segments met 16.67 ms p95. The highest p95 rose from 12.03 to 12.39 ms. For the square alone the highest p95 rose from 9.57 to 10.38 ms. Peak memory across the five segments fell from 1,462 to 1,410 MiB. These are observations from three runs per build on this PC.

### Late frames near the shop and Runa

The corrected walks had 12 late frames versus nine at stage 0. All three had a small miss 16.70–16.73 s into the square (16.84–17.41 ms) and a larger one at 22.29–22.32 s (21.37–23.96 ms). The earlier daylight trial had the first miss once. The larger stall exceeds the stage 0 square worst of 20.86 ms. Camp had five late frames near Runa at 11.70–11.94 s. The worst, 27.35 ms, stayed below the earlier 28.03 ms. One climb missed at 0.06 s by about 0.10 ms. The other two climbs stayed under budget.

The repeatable locations warrant checking again after the rollout. The square stalls coincide with the door and crossing part of the walk. No matching load flush or new graphics pipeline message appeared there in the second walk. The timing logs cannot separate rendering from game-thread or host stalls. Keep measuring both points even when p95 passes.

### Restoring the shop visit to the timer

The [discarded series](ShortWalk.csv) stopped recording the square at the doorway. Its first sample spanned 21.99 s, which omitted the shop crossing and made the recurring late frame near 22.25 s appear to have disappeared. The other four segments covered 13.61, 18.87, 10.50 and 19.94 s, consistent with stage 0. Grouping the shop visit with its approach restores the original timing boundary. The corrected square spans 27.63–27.67 s. Both adventure routes and all 24 preview poses passed again with the timing fix. [TestJourney](../../Scripts/TestJourney.ps1) now rejects short segments based on frame count times mean duration. The lower bounds check coverage. Only p95 determines the performance result. Two discarded passes also overlapped a clean CPU build, with isolated 56.89 ms and 61.50 ms stalls. Neither the missing shop hitch nor these outliers establish a rendering change. The table uses three new serial walks after this correction.

## Rebuild and rights

Use a disposable checkout with Blender 5.2 and Python 3.12 on PATH as well as the game prerequisites. The generators overwrite content and some refresh whole kits. Run these commands in order at its root, with the game closed.

```powershell
pwsh -File ./Scripts/Village/Build.ps1
pwsh -File ./Scripts/RebuildShop.ps1
pwsh -File ./Scripts/RebuildSmithy.ps1
pwsh -File ./Scripts/RebuildCampRibs.ps1
pwsh -File ./Scripts/RebuildLodgings.ps1
pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn
pwsh -File ./Scripts/Humans/Rebuild.ps1 Runa
pwsh -File ./Scripts/Hands/Rebuild.ps1
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -JourneyPreview
```

The scratch project started from a Git archive of the same source, config, art and scripts without previous build products. Both generated presentation headers and fitted definitions matched. The scratch cook passed both routes. All 24 poses matched the checked-in package. [Twelve pairs](Scratch.jpg) show checked-in art on the left and the scratch cook on the right. The glazing, post foot, pail, clothing, stonework and runner agree at these views. Fire and other moving elements can differ.

The original glove importer attempted shader compilation while importing. Twice the engine reported FXC X3000 in the Niagara ribbon shader for its level-colour debug material. Switching to the null renderer alone failed because the importer still requested compilation. The revised importer saves both material graphs unconditionally and leaves compilation to the cook. Normal and optional `-Variant` imports now run with the same diagnostic checks as the other kits. Packaged Inventory passed on both builds. Compare the [checked-in gloves](Grip.jpg) and [rebuilt pair](RebuiltGrip.jpg) at 1440p. The fingertip silhouettes, leather grain and textured folds remain visible against the fire and dark stone. Repeat with `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Inventory -CaptureInventory` and inspect `Ready.png` under `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`.

- **Village.** Reuse [daylight and the stair blend](../daylight.md), [surface scales and glazing](../frontage-materials.md), [joinery](../frontage-profiles/README.md), [road falloff](../road/README.md), [sheltered growth](../planting/README.md) and [local wear](../square/README.md). Keep the moving pail separate from the static well.
- **Vault.** Vary [rib cuts](../camp-ribs/README.md) over the existing collision, use [grazing light](../camp-light/README.md) to separate the courses and anchor [belongings and stains](../camp-lodgings/README.md) to furnishings, heat and water. Keep the gold contrast for clues.
- **People.** Rebuild individual [presentation definitions](../speaker-presentation.md) and inspect [contact in motion](../speaker-motion/README.md). Preserve a speaker’s own gesture and working pose. The [gloves](../gloves/README.md) use their own copy of the dye.
- **Sources.** The generated art is original project work using existing [village](../hollowmere.md#art-and-audio), [vault](../architecture.md#source-and-rights), [camp](../camp.md#sources-and-rights) and [equipment](../equipment.md#content-and-rights) assets. Those records cover the CC0 Poly Haven materials and props. [MakeHuman source data and checksums](../runa-rig.md#source-and-rights) cover the CC0 human base. No new external assets were introduced. Original work has no separate redistribution licence. Unreal terms still apply.

## Rollout inventory

Treat the proposals as starting points for the two rollouts. Keep successful silhouettes, borrow the material response and place wear where use explains it. Recheck the pilot, both ordinary routes and the return after shared changes. Record approach, reverse view, motion, gameplay and separate timings per group before accepting it.

### Effort basis

The two frontages took three shared art changes (#114, #115, #119) plus shared ground and planting. One camp bay took three (#122–124). The two seated speakers took two shared changes (#125–126). The estimates below count comparable passes through authoring, export and visual review. Reusing a finish or varying a roof can share a pass across sites. Fresh geometry, new light and contact adjustments need separate passes. These ranges exclude rework and the final route review.

The [scratch run](#rebuild-and-rights) measured 37 s for village export and import, 27 s for shop, 23 s for smithy, 12 s each for ribs and lodgings, 24 s for Bryn, 32 s for Runa and 12 s for gloves. The clean build and cook to archive took about 201 s. Some rebuilds overlapped capture, so treat those as machine-time estimates. No artist timesheet is available.

### Village · #130

The [market placements](../../Source/HollowVault/VaultVillageArt.cpp) identify the seven houses by X and Y in centimetres. Five face the playable perimeter. Judge the two beyond it from inside the boundary.

| Group | Treatment and checks | Passes |
| --- | --- | ---: |
| Road pair | Low cottage (−3870, −971) with a short drip edge. Tall manor (−3850, 1160) with a projecting loft. Vary panes, check bench clearance and the view between roofs. | 1–2 |
| Market row | Cottage (−2820, 1450) with shutters, manor (−1740, 1480) with a dark chimney side, cottage (−1660, −1330) on a high stone foot. Preserve the forge and arch sightlines. | 1–2 |
| Distant manors | Vary the ridge at (−5280, 423) and chimney at (−2710, −2460). Check gaps through trees on approach and return. | 1 |
| Perimeter and market | Vary the two stalls, wagon loads and bench contact. Thin growth where wheels pass, cluster it at banks. Walk the edges and the well circuit. | 1–2 |
| Halvar and shop interior | Retain the counter and stock seen through the window. Check face, hands, greeting and two-way trade. Recheck Bryn’s stations and the handover at the well after shared material changes. | 1–2 |

### Vault · #131

| Group | Treatment and checks | Passes |
| --- | --- | ---: |
| Mural exit and Bell Cistern | Follow water around the basin with damp stone. Keep the raised seal, bronze bell, side lantern, dagger and hound readable. | 1–2 |
| Collapsed Armoury | Blacken stone near the forge. Keep the sentinel’s wind-up and rack release clear. | 1 |
| Root Chapel and overlook | Let roots interrupt the masonry. Preserve the wisp trail, shrine and barred shortcut. | 1 |
| Bridge of Names and ravine | Vary chipped tablets and wear at the stair feet. Check hound and sentinel with wisp from the deck and overlook, then walk the recovery stair. | 1–2 |
| Burial arch, keeper and treasury | Separate the arch from the keeper’s silhouette. Lead worn paving to the Namesake and double gate. Check the return and both endings. | 1–2 |
| Tollhouse and Mara | Put handling wear by the tally. Keep the cap, spectacles and ledger clear during replies. | 1–2 |
| Registry, shaft and Edda | Vary tablet recesses. Preserve moth shadows, lift access, the brass band and the two plaits. Check the rite clue. | 1–2 |
| Flooded lock, ferry and Tor | Mark the waterline on the towpath and wreck. Check both water levels, crab silhouette, passenger roll and Tor’s eyes beneath the brim. | 1–2 |
| Mourning Belfry | Concentrate wear at the bell. Leave the Warden pulse and rope readable. Test both quest orders. | 1–2 |

The camp, stair, well, Bryn and Runa stay as reference points. Check mobile enemies in their own encounters before deciding whether any model needs work. The [branch walkthrough](../routes.md) covers the crossings, return and endings.
