# Hollowmere beyond the square · #130

[Player walk](Market.mp4) · [Greyscale](Values.jpg) · [Control poses](BeforePoses.txt) · [Revised poses](AfterPoses.txt) · [Control timing](BeforeFrameTimes.csv) · [Revised timing](AfterFrameTimes.csv)

## Play

Use Windows 11, PowerShell 7.2 or newer, Unreal Engine 5.9, DX12 and the [C++ toolchain](../../README.md#play-on-windows). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

1. Look left and right at the bench and barrel cart. Walk west to the bank, turn back and circle behind the well. Expect to stop at the rocks and boarded cottage and to cross between the wagons and well. The forge should remain easy to spot.
2. Face Provisions and look above its roof. Open the door with **E**, greet Halvar, then press **Esc**. Look down at the bronze pan and press **E**. Check Buy and Sell, then back out without spending Bryn’s lesson money.
3. Follow [Bryn’s lesson and either branch](../routes.md). Check the arch, ask Runa for her clue, then bring the Namesake back. Expect the prompt over the well and the handover to finish normally.

## Read the comparisons

Left shows the #129 pilot at `bbb8571`. Right shows the rollout. Both packaged games ran the same Market test and fixed 60 Hz simulation. The test moves with player input, waits one second per view and records the camera, a HUD frame and a clean frame. The contact sheets use the clean frames. Against the cottage the new window trim stops the player 1 cm earlier. The following four views differ by at most 1 cm and 0.024° until the west bank resets the position. Normal play can differ in smoke, flame, blink and gesture timing.

* [Road](Road.jpg) — bench from the starting point, view toward the market, [projecting loft](Jetty.jpg), then [the closed cottage](Casement.jpg) on return. The short drip edge leaves the bench in view. The tall house projects beyond its lower posts, and timber boards now close the sky gaps between the rafters. Alternating cool and honey panes break up the old orange blocks.
* [Market row](Row.jpg) — [shutters](Shutters.jpg), taller stack, reverse view along the stalls, then the high stone foot. The red stall and fir frame the taller house. The chimney stones darken below the cap. The opposite cottage keeps its gable but adds a course of dressed stone along the wet bank.
* [Distant manors](Ridge.jpg) — over Provisions, looking west, [at the bank](WestRidge.jpg), then looking back over the shop.
* [Perimeter and market](Fair.jpg) — [produce stall](Fruit.jpg), carts across the road and the well. The barrel and log loads replace the crates that intersected the casks. The cart ruts cut breaks in the taller grass. Straps and the exposed log ends stand out on the approach to the shutters. The underside of the well now shows timber, with the moving pail still separate.
* [Shop](Shop.jpg) — shelf stock, [greeting](Merchant.jpg), [trade prompt](Scale.jpg) and exit. The dialogue camera widens from 58° to 65° to include Halvar’s resting hands. The merchant keeps his green mantle and russet beard. His cuffs and clasp show more wear. Turned edges and two ears distinguish the trade pan from the previous bronze cylinder. The new pan mesh itself receives the interaction. The shots immediately before and after it are independent checks on the player's eye.

## What changed after the first walk

On the first pass the solid pantry windows read as blue rectangles up close. The revised [glass](../../Scripts/Village/Leadlight.ush) uses a curved reflection of the sky and a grain mask for grime at the edge. This is a direction-based approximation for closed houses. Provisions keeps its transparent casement, so the actual jars and shelves remain visible through the window. The other houses have no interiors or interaction prompts.

The original road ended with the player looking into a boulder. Lowering the stones at the saddle leaves the same stopping point but opens a gap in front of the western hall. Both remote houses sit on stepped masonry. The first attempt still left the rear gables nearly black and the twin chimney pots hidden behind the shop. Two short-range fills now reach the upper walls and the southern terrace is 2.28 m higher.

From directly outside Provisions the two roofs briefly align. On the return the rear gable separates to the left, with its panes and pots visible against the hills. In greyscale the lime panels read against the braces, and the cuffs and fingers separate from Halvar’s knees. The fir branches still hide part of the western hall, and the near rock fills the bottom of the frame at the stop. The corners beyond the stalls stay very dark.

The 25 s film cuts at 4, 8, 12 and 16 s. At 18 s Halvar turns into the greeting. The dialogue panel leaves both hands in view. Dismissing the greeting near 23.6 s snaps back to the original aim. This existing camera cut is the largest change in luminance between adjacent frames. Checks used sampled frames and luminance differences across all 750 frames, so subtle shimmer at playback speed remains a manual check. The captures are silent. Unreal logged audio starvation during simultaneous fixed-step captures and builds. Those passes did not contribute frame timings.

## Gameplay and performance

The Windows Development package passed Market, Camp, Shop, TradeBuy, TradeSale, TradeReserve, TradeIron, TradeRetry, Smithy, AnvilLesson, AnvilTrade, LeatherBench, LeatherGuard, LeatherRetry, SunArch, RouteDirect and RouteChapel. These are input-driven tests. They cover perimeter and well movement, the door in both directions, conversation and restored aim, buying and selling, both workstations, the arch, both puzzle routes and the return. They do not establish what an unfamiliar player would notice.

Market uses the [pilot settings](../journey-review/README.md#reference-package) on Ryzen 5 7600 and RTX 3090, DX12 at 2560 × 1440, Epic, 100%, TAA, dynamic resolution off, uncapped and VSync off. The checks use the nearest-rank p95 of wall-clock frame intervals and a 16.67 ms limit for each segment on every measured walk. The linked CSV files also give count, mean, p50, p99, worst, over-budget count, over 50 ms and peak local graphics memory in MiB. Numbers for one segment include everything visible while traversing it.

The first [control run](Overlap.csv) shared the GPU with another capture. Road and Row missed at 17.48 and 18.32 ms. The other capture stopped before the second walk. The control table uses the next three serial, GPU-exclusive walks (2–4). Some CPU-only gameplay tests ran near the end of walk 3 and start of 4. No frames on those three walks exceeded 50 ms.

The first [revised walk](AfterOverlap.csv) also overlapped another capture for its first 13 seconds. Road reached 17.70 ms p95. The table compares walks 2–4 of each build, with a dedicated GPU throughout each walk. P95 values are in run order. The other columns show maxima or the combined count across the three revised runs.

| Section | Control p95 ms | Revised p95 ms | Revised max p99 ms | Worst ms | Frames over 16.67 ms | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Road | 8.49 / 8.41 / 8.42 | 8.67 / 8.94 / 9.64 | 10.31 | 24.32 | 3 | 1218.2 |
| Row | 9.52 / 9.35 / 10.70 | 9.19 / 9.26 / 10.28 | 10.86 | 15.86 | 0 | 1290.0 |
| Ridge | 9.17 / 9.01 / 9.46 | 8.95 / 9.00 / 9.57 | 10.09 | 23.36 | 5 | 1274.1 |
| Fair | 10.06 / 9.89 / 10.99 | 9.68 / 9.64 / 10.50 | 11.16 | 21.48 | 5 | 1283.7 |
| Shop | 10.15 / 9.99 / 9.38 | 9.74 / 9.65 / 10.29 | 10.82 | 22.79 | 6 | 1287.1 |

All 15 revised p95 readings pass. The road has the clearest regression, with its largest p95 climbing from 8.49 to 9.64 ms and its worst frame from 19.17 to 24.32 ms. All six walks had a single over-budget frame about three quarters of the way along this segment. The ridge had five over-budget frames across the revised walks against three before. Its two extra spikes occurred late on walk 3 and did not recur on walk 4. Both builds have two spikes per shop visit. Overall the count moved from 20 to 19, with no frames above 50 ms. Timing traces alone cannot isolate the cost of one mesh or light.

## Reproduce

These assets were generated in fresh temporary projects and imported before the Windows cook. The control used a Git archive of the pilot plus the new review files. The source export also requires Blender 5.2 and Python 3.12 as described in the [build notes](../../README.md). The full review needs FFmpeg with libx264 on PATH. Run from a clean checkout. Each generator exports to a fresh project below Saved.

```powershell
pwsh -File ./Scripts/Village/Build.ps1
pwsh -File ./Scripts/RebuildShop.ps1
pwsh -File ./Scripts/Humans/Rebuild.ps1 Halvar
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
pwsh -File ./Scripts/ReviewMarket.ps1
```

Use `-Preview` for stills only, `-FilmOnly` for stills and motion, or `-Benchmark` for stills and three serial timing walks without a film. The film joins four 4 s pans and a separate 9 s conversation take. The two captures run separately to keep portrait readback out of the exchange. Evidence goes to `Saved/Checks/Market`. To recreate the control, put the same MarketTest.cpp, Game.ps1, ReviewMarket.ps1 and ReviewVault.ps1 into a clean copy of `bbb8571` and run only the last two commands with `-Benchmark` on the review.

All added meshes and surface treatments are original project work. The [village](../hollowmere.md#art-and-audio), [frontage](../frontage-materials.md), [shop](../shop.md) and [human source records](../runa-rig.md#source-and-rights) cover the reused Poly Haven materials and MakeHuman base under CC0. No third-party content was added. The project gives no separate redistribution licence for its original art. Unreal terms still apply.
