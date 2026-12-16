# Combined timing · 96d61dc

[Acceptance](README.md) · [Individual runs and controls](Timings.csv) · [Over-budget frames](Spikes.csv)

Three serial runs per route, timed separately from capture. Windows 11, Ryzen 5 7600, RTX 3090, driver 32.0.16.2147, Windows Development, D3D12, 2560 × 1440 Epic, 100%, TAA, dynamic resolution off, uncapped without VSync. Same settings as the control walks. Journey uses Art165Base at e7c97ec. [Market](../../equipment/refinement/Market.csv) and [Deep](../../equipment/refinement/Deep.csv) use the published [#164 results](../../equipment/refinement/README.md) on this machine. These earlier runs are historical comparisons. Workload, thermal state and shader residency were not paired between runs.

[Journey](../../../Scripts/ReviewJourney.ps1) and [Market](../../../Scripts/ReviewMarket.ps1) follow scripted interactions. [Deep](../../../Scripts/ReviewDeep.ps1) times the camera survey only. None establishes free-play cost for all interactions or equipment combinations. [Wall-clock intervals](../../../Source/HollowVault/VaultFrameTimes.h) measure consecutive frames. They cannot identify GPU, CPU or streaming causes. Spike times are cumulative ends within a segment, rounded to 0.1 ms. Spikes.csv includes all candidate runs and the Journey control. Market control spike positions are documented separately for Shop in [#167](../167/README.md#investigating-the-hitch-before-editing).

Control → integrated. Frame times in ms. Median of three p95 values shows the typical walk. Other time columns report the highest across walks. Counts sum all three runs. Peak graphics memory in MiB is the highest reported in each segment. Gate on each unrounded p95 ≤ 16.67 ms, independent of tail findings.

| Walk and segment | Median p95 | Max p95 | Max p99 | Worst | >16.67 | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Journey · Square | 9.44 → 10.06 | 10.27 → 10.11 | 10.84 → 10.6 | 23.02 → 21.76 | 7 → 6 | 1311.94 → 1319.79 |
| Journey · Descent | 10.03 → 10.73 | 11.07 → 10.76 | 11.64 → 11.33 | 12.43 → 20.95 | 0 → 1 | 1369.79 → 1369.36 |
| Journey · Camp | 11.3 → 11.66 | 12.23 → 11.84 | 12.99 → 12.45 | 27.7 → 35.06 | 6 → 6 | 1503.62 → 1503.59 |
| Journey · Puzzle | 10.64 → 11.11 | 11.65 → 11.15 | 12.29 → 12.04 | 14.03 → 13.9 | 0 → 0 | 1488.58 → 1488.55 |
| Journey · Climb | 10.62 → 11.05 | 11.5 → 11.13 | 12.19 → 11.95 | 17.13 → 17.12 | 1 → 1 | 1483.04 → 1482.85 |
| Market · Road | 9.07 → 9.64 | 9.47 → 9.65 | 10.08 → 10.18 | 23.87 → 24.57 | 3 → 5 | 1291.88 → 1293.46 |
| Market · Row | 9.59 → 9.49 | 9.9 → 9.51 | 10.56 → 10.21 | 15.12 → 15.65 | 0 → 0 | 1318.45 → 1320.42 |
| Market · Ridge | 9.45 → 9.44 | 9.75 → 9.8 | 10.4 → 10.44 | 24.25 → 24.42 | 3 → 3 | 1305.94 → 1308.34 |
| Market · Fair | 10.2 → 10.04 | 10.54 → 10.17 | 11.18 → 10.81 | 20.99 → 22.15 | 10 → 11 | 1314.25 → 1316.54 |
| Market · Shop | 10.35 → 10.38 | 10.65 → 10.85 | 11.46 → 11.49 | 31.57 → 30.87 | 15 → 20 | 1346.16 → 1369.58 |
| Deep · Cistern | 9.7 → 10.15 | 9.82 → 10.26 | 10.39 → 10.89 | 11.29 → 13.01 | 0 → 0 | 1362.28 → 1359.57 |
| Deep · Armoury | 7.31 → 7.75 | 7.41 → 7.78 | 7.71 → 8.31 | 9.36 → 9.86 | 0 → 0 | 1300.69 → 1299.56 |
| Deep · Chapel | 7.07 → 7.51 | 8.47 → 7.57 | 8.85 → 7.94 | 9.06 → 9.37 | 0 → 0 | 1300.3 → 1299.18 |
| Deep · Bridge | 9.02 → 9.75 | 10.39 → 9.84 | 11.96 → 12.06 | 13.82 → 14.45 | 0 → 0 | 1362.39 → 1364.09 |
| Deep · Burial | 10.54 → 10.41 | 11.17 → 10.46 | 11.66 → 10.92 | 12.49 → 11.61 | 0 → 0 | 1467.21 → 1465.74 |
| Deep · Tollhouse | 10.01 → 9.95 | 10.52 → 9.98 | 11.19 → 10.92 | 12.48 → 11.91 | 0 → 0 | 1514.03 → 1516.24 |
| Deep · Registry | 8.96 → 8.91 | 9.51 → 8.98 | 10.07 → 9.51 | 10.57 → 10.22 | 0 → 0 | 1401.71 → 1410 |
| Deep · Ferry | 7.56 → 7.48 | 8.16 → 7.54 | 8.61 → 7.88 | 8.9 → 9.17 | 0 → 0 | 1377.2 → 1375.16 |
| Deep · Belfry | 7.88 → 7.9 | 8.34 → 7.97 | 8.78 → 8.43 | 9.38 → 9.06 | 0 → 0 | 1332.86 → 1359.59 |

All 57 p95 values pass. No measured frame exceeded 50 ms. The new Shop stall triggered a separate investigation.

**Journey.** Maximum p95 and p99 fall across all five segments while all five median p95s rise. Square retains clusters around 16.7 and 22.3 s. Descent has one new isolated 20.95 ms frame. Camp still has two spikes around 11.9 s every time. Worst per walk 27.59 / 20.64 / 27.70 → 35.06 / 30.47 / 23.19 ms. A higher maximum on two walks warrants checking the Runa approach and dialogue transitions under replay. Timing alone does not isolate the seat light. Climb has one early outlier in each set. Pair sums 55.11 / 41.12 / 53.26 → 56.46 / 60.04 / 43.59 ms. The third improves. No new sustained stall established. [Speaker, dismissal and view reset](../../../Source/HollowVault/CampTest.cpp) remain on the same path. The longer Flicker branch is off in profiles. The [added light](../180/README.md) casts no shadow. No per-action markers to assign the spikes.

**Market.** The 14.2 s Shop cluster remains three frames every walk. Its worst interval falls from 31.57 to 30.87 ms. The problem is broader. Every walk now crosses budget near 9.51 s, and two walks have a second breach near 17.05 s. Peak Shop memory rises 23.42 MiB. The unchanged route has four [view resets](../../../Source/HollowVault/MarketTest.cpp) including the one immediately after Goods, between the door and Scale. Their order makes this a plausible transition cost. No action markers, matched same-session ablation or residency data establish the cause. The 9.51 s finding blocks acceptance even with p95 passing.

| Shop walk | ~6.37 s | ~9.51 s | ~14.2 s | ~17.05 s | Frames over budget |
| --- | ---: | ---: | --- | --- | ---: |
| Control 1 | 22.69 | — | 31.57, 18.65, 20.04 | 19.40 | 5 |
| Control 2 | 21.59 | — | 29.09, 20.90, 19.35 | 18.85 | 5 |
| Control 3 | 22.15 | — | 28.85, 18.39, 18.83 | 19.31 | 5 |
| Integrated 1 | 21.67 | 19.06 | 29.17, 22.55, 17.87 | 19.14 | 6 |
| Integrated 2 | 21.63 | 19.05 | 30.87, 22.02, 19.11 | 19.65, 17.32 | 7 |
| Integrated 3 | 22.41 | 21.08 | 30.39, 21.13, 18.30 | 19.50, 23.76 | 7 |

Outside Shop, Road exceeds budget around 8.6 s, Fair near 11.7 s and Ridge near 14.8 s in every walk. Road also breaches near 0.5 s twice. See the fresh control below. The published baseline reports counts without individual outdoor timestamps.

**Deep.** No over-budget frames in the nine measured segments on any run. The initial stage 0 is excluded by the [benchmark](../../../Scripts/ReviewVault.ps1). The highest individual frame is 14.45 ms on Bridge. Its median p95 rises 0.73 ms even as the maximum falls. Cistern and Armoury both have higher maxima at p95 and p99. Peak Belfry memory rises 26.73 MiB, while the highest memory anywhere on Deep rises only 2.21 MiB at Tollhouse. Check Bell, Basin and Bridge under interaction before extrapolating to free play.

## Rebuilt control · e7c97ec

A [fresh Market control](MarketControl.csv) on the same host confirms the Shop regression on 96d61dc. The three control walks record 5, 4 and 6 over-budget frames in Shop. None crosses at 9.51 s. All three still have spikes at 6.37, 14.2 and 17.05 s. The control itself sometimes has only two at 14.2 or a second at 17.05. Peak Shop memory 1,348.61 MiB, maximum p95 10.28 ms, maximum p99 11.03 ms, worst 29.76 ms. Road also breaches at 8.6 s, Fair at 11.7 s and Ridge at 14.8 s in every fresh control, plus two Road breaches near 0.5 s in walk two.
