# Provisions at gameplay distance · #144 · 14 December 2026

[Shelf light follow-up](#shelf-light-correction--14-december-2026) · [Control](control.md) · [Candidate](scene.md) · [Effort](review.csv) · [Trial brief](../halvar-art-pilot.md)

| View | Control | Candidate |
| --- | --- | --- |
| Goods | [![Control Goods](baseline/Clean-Goods.jpg)](baseline/Clean-Goods.jpg) [With HUD](baseline/Goods.jpg) | [![Candidate Goods](final/Clean-Goods.jpg)](final/Clean-Goods.jpg) [With HUD](final/Goods.jpg) |
| Scale | [![Control Scale](baseline/Clean-Scale.jpg)](baseline/Clean-Scale.jpg) [With HUD](baseline/Scale.jpg) | [![Candidate Scale](final/Clean-Scale.jpg)](final/Clean-Scale.jpg) [With HUD](final/Scale.jpg) |
| Merchant | [![Control Merchant](baseline/Clean-Merchant.jpg)](baseline/Clean-Merchant.jpg) [With HUD](baseline/Merchant.jpg) | [![Candidate Merchant](final/Clean-Merchant.jpg)](final/Clean-Merchant.jpg) [With HUD](final/Merchant.jpg) |
| Reserved | [![Control Reserved](baseline/Clean-Reserved.jpg)](baseline/Clean-Reserved.jpg) [With HUD](baseline/Reserved.jpg) | [![Candidate Reserved](final/Clean-Reserved.jpg)](final/Clean-Reserved.jpg) [With HUD](final/Reserved.jpg) |
| Approach | [![Control Approach](baseline/Clean-Approach.jpg)](baseline/Clean-Approach.jpg) [With HUD](baseline/Approach.jpg) | [![Candidate Approach](final/Clean-Approach.jpg)](final/Clean-Approach.jpg) [With HUD](final/Approach.jpg) |
| ExitShop | [![Control ExitShop](baseline/Clean-ExitShop.jpg)](baseline/Clean-ExitShop.jpg) [With HUD](baseline/ExitShop.jpg) | [![Candidate ExitShop](final/Clean-ExitShop.jpg)](final/Clean-ExitShop.jpg) [With HUD](final/ExitShop.jpg) |

## First impressions

**Visual quality partially met.** The candidate won both required stills, Goods and Scale, and lost none. The turn away from the counter reveals a material loss of detail on the side wall. The professional standard remains unmet. Repeat the lighting and surface pass in Provisions before moving on.

A fresh agent received the brief, [reference links](control.md#reference-board) and six clean, full-resolution pairs. Each pair used a separate random A/B draw. The implementation, concept, costs and key were withheld. The final pair was the reserved view. This is one independent agent judgement. Human preference remains unknown.

| Pair | Candidate | Preference | First focus and evidence |
| --- | --- | --- | --- |
| 01 Approach | A | Tie | Sign then door. B suggested more stock. |
| 02 Goods | A | A | Merchant then pan. Lanterns and diamonds dominated B. A dimmed the scales and left shelves. |
| 03 Merchant | B | B | Face and cloak stood out. Varied pots felt more convincing, though the left looked less plentiful. Pan out of frame. |
| 04 Scale | B | B | Pan unmistakable but faceted. Bright counter lip and pale parcel pulled attention right. |
| 05 ExitShop | A | Tie | Clear line to the well. Both showed seams at the right doorpost and above the window. |
| 06 Reserved | B | B | Runner led to Halvar. Pan easy to miss, left shelves sparse and similar jars used for different goods. |

The three largest distractions were the repeated rows of raised dots across the beams, ceiling, counter and floor in Goods and Reserved, the angular pastel bunches at upper left against a flat target-like runner in Reserved, and the smooth pale edge beside the angular white parcel in Scale.

**Reference judgement.** The reviewer found the mirrored displays and repetitive timber too rigid, with little sense of what travellers need to buy. The reviewer could not independently inspect the reference images and had only a description of the Lucan example. Treat this as a qualitative shortfall. A direct comparison with verified original gameplay remains open.

## The visit

[Control walk](baseline/Visit.mp4) · [Candidate walk](final/Visit.mp4)

Self-review of both 22.1 s films sampled at 0.5 s intervals. The sign reads on approach. As the door opens the runner leads into a dark room, then the merchant becomes clearer. His face and hands remain unobstructed in conversation. The pan stays distinct from the new ochre pieces as the prompt changes. The exit blooms white briefly in both builds before the square resolves. These samples cannot rule out brief flicker.

**Weakest moving view.** At 15.5 s, turning right from the pan, the side stock almost disappears against the dark wall. Several upper vessels read as floating crescents. The shelf edges and floor still guide the way out. This loss of stock readability merits a local lighting test before extending the approach to a second location.

| [Control at 15.5 s](final/Turn-baseline.jpg) | [Candidate at 15.5 s](final/Turn-final.jpg) |
| --- | --- |
| ![Pale stock on dark shelves](final/Turn-baseline.jpg) | ![Lost upper shelf outlines](final/Turn-final.jpg) |

**Playability met in automation. Manual visit unverified.** The packaged Market, Shop, TradeBuy, TradeSale, TradeRetry, TradeIron, TradeReserve, RouteDirect and RouteChapel scenarios all passed. The eight focused checks ran serially against the same package with the [game script’s](../../Scripts/Game.ps1) headless arguments and named success checks. Shop verifies two visits, conversation, return to the prior view, trade prompt and untouched purse. The [trade checks](../shop.md#repeat-the-walk) exercise transactions and retries.

The first manual launch timed out. On the second attempt the coordinator saw the road, sign and HUD in the #143 package. Clicking to steer pitched the camera down and the desktop controller could not sustain movement and relative look together. The remaining hand-steered route and menu checks are outstanding.

### Repeat by hand

Install the [Windows prerequisites](../../README.md#play-on-windows). From the repository root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

At Hollowmere’s well turn left to the green Provisions sign. Press **E** within 2 m of the handle, wait for the door to clear and follow the runner. **E** on Halvar should open his greeting. Dismiss with **Esc** and lower aim until the prompt changes to trade. Press **E**, open **Buy** and check for three items and 10 marks. Back out to **Sell**, inspect it without selling, then leave the menus without spending. Return outside, close the door, reopen it and check the second greeting. Watch for obstructions, glare and prompts that mask the intended target.

## Frame times

[Control runs](baseline/FrameTimes.csv) · [Candidate runs](final/FrameTimes.csv)

**Performance met on this machine.** All 15 segments in each build passed p95 ≤ 16.67 ms. Every Shop run had two frames above 1000/60 ms. Occasional hitches remain.

| Shop run | Frames | p95 ms | p99 ms | Worst ms | Over budget |
| --- | ---: | ---: | ---: | ---: | ---: |
| Control 1 | 2764 | 9.21 | 9.67 | 19.40 | 2 |
| Candidate 1 | 2820 | 9.02 | 9.50 | 19.34 | 2 |
| Control 2 | 2683 | 9.51 | 10.06 | 19.97 | 2 |
| Candidate 2 | 2498 | 10.02 | 10.61 | 22.91 | 2 |
| Control 3 | 2492 | 10.13 | 10.64 | 21.11 | 2 |
| Candidate 3 | 2560 | 9.79 | 10.51 | 23.16 | 2 |

Shop p95 increased by 0.51 ms on walk 2 but fell on walks 1 and 3. The worst Shop frame increased by 2.05 ms across the sets. Elsewhere, walk 2 Ridge p95 rose 0.78 ms and Fair rose 0.22 ms. Ridge also had slower worst frames on walks 2 and 3. Road and Row p95 fell in all three comparisons. Each segment’s count above budget stayed the same. Drift affected several segments, so these runs cannot isolate a cost for the art changes. Other hardware remains unverified.

## Capture conditions

Use clean `aa0a6a35f48ff01a62f88e6ee3bed668eaf89846` for the candidate. The [package hashes](final/build.csv) identify the actual Win64 Development game and cooked content. The [control setup](control.md#build-and-camera) applies to both builds, including the Ryzen 5 7600, RTX 3090, Windows 11, map, daylight, exposure, 2560 × 1440 D3D12 rendering and settling intervals. The [counter light](../../Source/HollowVault/VaultShop.cpp) moved to (−2640, −1240, 483) cm with colour (1, 0.91, 0.8), intensity 7350 and radius 265 cm. The other two lights are unchanged.

All 19 [Market poses](final/Poses.txt) and both [visit poses](final/VisitPoses.txt) matched the control line for line, including 65° FOV at Merchant and 90° in the other five views. Approach and the reserved left-jamb diagonal use the scripted supplement. The candidate film has 663 frames at 30 fps, matching the control.

To repeat, install FFmpeg as well. Follow the [control commands](control.md#reproduce-the-comparison) with a new destination, here `Saved/Checks/HalvarPilot/06-final`. Replace the first plain ReviewMarket call with `pwsh -File ./Scripts/ReviewMarket.ps1 -Benchmark`. This skips the village montage and separate greeting take, retaining all paired stills and three serial warmed walks without recording during profiling. Run `-Visit` afterwards for the continuous shop film. Reserve the GPU throughout. Local evidence includes PNGs, raw logs, timing CSV and film. The linked stills are full-resolution JPEGs.

No purchases or new recurring fees. Metered service costs unknown. [Effort](review.csv) includes the failed manual launch with approximate start and unknown duration. Agent intervals are estimates, including the blinded minute and manual retry. Machine waits overlap active work. No human intervention recorded.

## Shelf light correction · 14 December 2026

The original comparison and verdict above stand as the first trial. This follow-up tests the loss of vessel outlines on the turn with the [same shop geometry](scene.md) and counter light. One new warm point light at (−2435, −1016, 465) cm, tint (1, 0.85, 0.68), intensity 3200 and radius 210 cm reaches the two bays on the right as the player turns from the pan. Its radius stops short of the pan and the front casements. It has no visible fixture.

| Original control | First candidate | Shelf light |
| --- | --- | --- |
| ![Control at 15.5 s](final/Turn-baseline.jpg) | ![First candidate at 15.5 s](final/Turn-final.jpg) | ![Corrected turn at 15.5 s](correction/Turn.jpg) |
| [Control visit](baseline/Visit.mp4) | [First visit](final/Visit.mp4) | [Corrected visit](correction/Visit.mp4) |

**Self-review.** Sampling the corrected turn every 0.5 s from 14 to 17.5 s shows the ochre bodies and green lids sitting on the upper board. The central post and folded cloth now separate the two bays. The outer bottles remain dark. The route to the bright exit stays clear. Brief flicker between samples is unverified.

The top row’s mean brightness rose from 11.1 to 26.5, still below the pale control’s 45.4. The face in Goods changed from 100.7 to 100.4 and the pan from 88.8 to 88.7. Use the [display formula and Goods rectangles](scene.md#decision) on the linked JPEGs, sampling every second pixel along each axis from the upper left. At 15.5 s use (1210, 578) to (1960, 670) exclusive. These are brightness checks with compression error. They cannot establish first focus.

### Second blind review

**Five wins and two ties against the original control.** A second independent agent saw seven full-size pairs, independently randomised, before the key. Only the matched turn frames include the HUD. The reserved pose came last. The reviewer could not access the references and judged the benchmark from memory. Human preference remains unknown.

**Visual quality remains partially met.** The reviewer found plausible scale but mirrored groupings, uneven materials and uncertain construction. The largest distractions were the angular bunches above the window and left shelves in Turn and Reserved, the target-like rug pierced by studs in Goods and Reserved, and repeated studs across the room. Keep the light. Revisit these surfaces and the way the ceiling brace meets the boards before extending the trial.

| Pair | Control | Shelf light | Corrected side | Preference |
| --- | --- | --- | --- | --- |
| 01 Approach | [Clean](baseline/Clean-Approach.jpg) | [Clean](correction/Clean-Approach.jpg) · [HUD](correction/Approach.jpg) | A | Tie. Sign then door, plausible approach. |
| 02 Goods | [Clean](baseline/Clean-Goods.jpg) | [Clean](correction/Clean-Goods.jpg) · [HUD](correction/Goods.jpg) | A | A. Face then pan. Convincing candle frames and pottery. Left scale fades into shadow. |
| 03 Merchant | [Clean](baseline/Clean-Merchant.jpg) | [Clean](correction/Clean-Merchant.jpg) · [HUD](correction/Merchant.jpg) | A | A. Face first. Gaps make stock easier to lift but look less abundant. |
| 04 Scale | [Clean](baseline/Clean-Scale.jpg) | [Clean](correction/Clean-Scale.jpg) · [HUD](correction/Scale.jpg) | B | B. Pan then face. Parcel and lip compete. Reach unclear. |
| 05 ExitShop | [Clean](baseline/Clean-ExitShop.jpg) | [Clean](correction/Clean-ExitShop.jpg) · [HUD](correction/ExitShop.jpg) | A | Tie. Clear route to well. Bright seams at right jamb and above window. |
| 06 Turn | [Film frame](final/Turn-baseline.jpg) | [Film frame](correction/Turn.jpg) | B | B. Candle then shelves. Central upright and goods clearer. Some dark pots, mixed stock. |
| 07 Reserved | [Clean](baseline/Clean-Reserved.jpg) | [Clean](correction/Clean-Reserved.jpg) · [HUD](correction/Reserved.jpg) | B | B. Rug then merchant. Small pan, sparse stock and brace ending against ceiling boards. |

### Repeat the correction

Use the [control conditions](control.md#build-and-camera) and an empty Saved/Checks/Market. From the repository root at revision 71f954a, run these commands in order. Stop on any failure. Reserve the GPU throughout.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
if ($LASTEXITCODE) { throw 'Package failed' }
pwsh -File ./Scripts/ReviewMarket.ps1 -Visit
if ($LASTEXITCODE) { throw 'Visit failed' }
pwsh -File ./Scripts/ReviewMarket.ps1 -Benchmark
if ($LASTEXITCODE) { throw 'Benchmark failed' }
```

[Package hashes](correction/build.csv) identify the actual Development build. [19 Market poses](correction/Poses.txt) and [two visit poses](correction/VisitPoses.txt) matched the control. The 2560 × 1440 film has 663 frames at 30 fps. Frame 465 gives the comparison above. Save the raw Market directory separately before any other run. A subsequent `pwsh -File ./Scripts/ReviewMarket.ps1 -FilmOnly` checked the shared encoder inputs by producing the full 750-frame Market montage at 1280 × 720 and 30 fps. The eight [focused gameplay scenarios](#the-visit) also passed in this package using isolated player data and headless rendering. The [manual route](#repeat-by-hand), human preference and unmodified external reference comparison remain unverified.

### Corrected performance

[Three serial warmed walks](correction/FrameTimes.csv) · [Separate follow-up effort](correction/effort.csv)

**Performance met on the same machine.** All 15 segments passed. Across the Shop runs, p95 changed by +0.13, −0.39 and +0.19 ms versus the first candidate. Each still had two frames above budget. The worst Shop frame was 21.23 ms, down from 23.16 ms in the first candidate and up from 21.11 ms in the control.

| Shop walk | Frames | p95 ms | p99 ms | Worst ms | Over budget |
| --- | ---: | ---: | ---: | ---: | ---: |
| 1 | 2783 | 9.16 | 9.78 | 20.06 | 2 |
| 2 | 2633 | 9.63 | 10.29 | 21.20 | 2 |
| 3 | 2564 | 9.98 | 10.58 | 21.23 | 2 |

Outside the shop, Road and Fair on walk 2 and Row and Fair on walk 3 each had one more frame over budget than either previous build. On walk 3 all five p95 values rose against the first candidate. Row rose most (+1.81 ms to 10.42 ms) and Fair reached the highest p95 (10.84 ms). This variation limits attribution to lighting. Other hardware remains unverified.
