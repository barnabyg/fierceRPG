# Combined retest · 9b2e5b1

[Acceptance](README.md) · [Individual walks](Retest.csv) · [Over-budget interval ends](RetestSpikes.csv) · [First integration](Timing.md)

**57 of 57 segment p95s passed.** Maximum 11.90 ms at Camp. Zero frames above 50 ms in the measured segments. Worst interval 35.16 ms in Shop. These results come from three serial timings per walk, separate from captures. [Settings and sampling](Timing.md) unchanged. The [fresh e7c97ec Market control](MarketControl.csv) replaces historical #164 Market in this comparison. Journey uses the e7c97ec Art165Base run. Deep retains #164. The spike file uses seconds from segment start. All over-budget intervals from these controls and the retest are included.

Control → corrected package. Time in ms. Median across three p95s, maxima for other times and peak graphics memory, total frame count above 16.67 ms. The decision uses unrounded values for every run.

| Walk and segment | Median p95 | Max p95 | Max p99 | Worst | >16.67 | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Journey · Square | 9.44 → 9.99 | 10.27 → 10.05 | 10.84 → 10.5 | 23.02 → 21.66 | 7 → 6 | 1311.94 → 1306.79 |
| Journey · Descent | 10.03 → 10.72 | 11.07 → 10.73 | 11.64 → 11.5 | 12.43 → 12.36 | 0 → 0 | 1369.79 → 1369.5 |
| Journey · Camp | 11.3 → 11.74 | 12.23 → 11.9 | 12.99 → 12.55 | 27.7 → 34.86 | 6 → 7 | 1503.62 → 1500.12 |
| Journey · Puzzle | 10.64 → 11.12 | 11.65 → 11.17 | 12.29 → 12.02 | 14.03 → 15.08 | 0 → 0 | 1488.58 → 1485.16 |
| Journey · Climb | 10.62 → 11.05 | 11.5 → 11.15 | 12.19 → 11.84 | 17.13 → 17.05 | 1 → 1 | 1483.04 → 1479.48 |
| Market · Road | 9.67 → 9.56 | 9.7 → 9.61 | 10.29 → 10.19 | 23.79 → 25.06 | 5 → 7 | 1295.06 → 1294.91 |
| Market · Row | 9.53 → 9.51 | 9.54 → 9.53 | 10.13 → 10.05 | 15.87 → 14.78 | 0 → 0 | 1321.51 → 1321.42 |
| Market · Ridge | 9.44 → 9.35 | 9.44 → 9.45 | 9.96 → 10.11 | 24.66 → 23.81 | 3 → 3 | 1307.88 → 1309.15 |
| Market · Fair | 10.15 → 10 | 10.16 → 10.02 | 10.76 → 10.65 | 19.85 → 21.6 | 10 → 10 | 1316.03 → 1315.17 |
| Market · Shop | 10.24 → 10.13 | 10.28 → 10.14 | 11.03 → 11.07 | 29.76 → 35.16 | 15 → 15 | 1348.61 → 1346.79 |
| Deep · Cistern | 9.7 → 10.25 | 9.82 → 10.28 | 10.39 → 10.88 | 11.29 → 11.72 | 0 → 0 | 1362.28 → 1357.81 |
| Deep · Armoury | 7.31 → 7.76 | 7.41 → 7.8 | 7.71 → 8.1 | 9.36 → 9.68 | 0 → 0 | 1300.69 → 1298.2 |
| Deep · Chapel | 7.07 → 7.56 | 8.47 → 7.57 | 8.85 → 7.88 | 9.06 → 8.3 | 0 → 0 | 1300.3 → 1297.44 |
| Deep · Bridge | 9.02 → 9.76 | 10.39 → 9.86 | 11.96 → 12.43 | 13.82 → 14.36 | 0 → 0 | 1362.39 → 1359.88 |
| Deep · Burial | 10.54 → 10.44 | 11.17 → 10.51 | 11.66 → 11.04 | 12.49 → 12.33 | 0 → 0 | 1467.21 → 1463.99 |
| Deep · Tollhouse | 10.01 → 9.96 | 10.52 → 10.04 | 11.19 → 10.68 | 12.48 → 11.82 | 0 → 0 | 1514.03 → 1514.5 |
| Deep · Registry | 8.96 → 8.94 | 9.51 → 8.98 | 10.07 → 9.48 | 10.57 → 12.72 | 0 → 0 | 1401.71 → 1409.21 |
| Deep · Ferry | 7.56 → 7.56 | 8.16 → 7.58 | 8.61 → 7.97 | 8.9 → 8.46 | 0 → 0 | 1377.2 → 1373.16 |
| Deep · Belfry | 7.88 → 7.92 | 8.34 → 7.93 | 8.78 → 8.41 | 9.38 → 9.06 | 0 → 0 | 1332.86 → 1357.13 |

## Market

The **Shop hitch after Goods cleared**. With both corrections applied, maximum intervals ending in the 9.40–9.60 s window are 12.63 / 13.85 / 14.39 ms. On the [first combined build](Timing.md) all three breached budget. Shop peak memory is 1.82 MiB below the fresh control. Over-budget counts are back to 15 against 15 in the fresh control.

| Shop | ~6.36 s | 9.4–9.6 s max | ~14.2 s | ~17.05 s | Other >16.67 |
| --- | ---: | ---: | --- | --- | --- |
| Fresh control 1 | 21.11 | 13.06 | 29.76, 17.23, 19.54 | 18.94 | — |
| Fresh control 2 | 20.93 | 13.19 | 28.97, 19.82 | 18.93 | — |
| Fresh control 3 | 22.39 | 13.69 | 28.96, 16.99, 19.34 | 19.35, 19.32 | — |
| Retest 1 | 22.30 | 12.63 | 28.32, 18.81, 20.07 | 18.72 | 18.89 at 15.05 s |
| Retest 2 | 22.54 | 13.85 | 31.78, 18.62 | 17.57 | — |
| Retest 3 | 21.75 | 14.39 | 35.16, 32.99, 17.65 | 18.98 | — |

The original 14.2 s cluster recurs with the same 3 / 2 / 3 over-budget counts as the fresh control. Walk three has two long intervals. The isolated maximum exceeds both the control and the [shelf trial](../167/README.md#shop-timing-correction--15-december-2026). No new spike at 15.05 s on the other two walks. The cluster remains a target for transition profiling. Road at 0.5 s now breaches on all three runs, four frames versus two in one fresh control and two across two initial integrated walks. The 8.6 s Road, 11.7 s Fair and 14.8 s Ridge clusters persist.

## Journey

All Journey segments show higher median p95 but lower maximum p95 and p99 than Art165Base. Square retains the 16.7 and 22.3 s clusters. The isolated Descent breach did not repeat. **Camp needs attention.** Seven breaches replace six, mostly at 11.89–11.96 s. Walk one also has a 29.03 ms frame at 11.68 s. Maximum rises from 27.70 to 34.86 ms. Across three walks, excess time above the 16.67 ms allowance for each breached frame totals 49.47 ms in the control, 60.07 ms on 96d61dc and 71.92 ms here. The worst outlier shifts between walks and the [timed route](Timing.md) cannot isolate the light from camera transitions.

## Deep

No frame over budget in any measured segment. Bridge has the highest interval at 14.36 ms. Its median p95 rises 0.74 ms and maximum p99 rises 0.47 ms. Cistern and Armoury show higher p95s in both integrated sets. [Basin changes](../178/README.md) are local to the cistern. The unchanged armoury also shifts, and Registry’s maximum rises while its maximum p99 falls. There is no isolated measure of the cost of any single change. Peak Belfry memory rises 24.27 MiB while peak memory across Deep rises 0.47 MiB. Keep the survey separate from combat, tolling or drain costs.

## Follow-up runs

[Additional measurements](FollowUp.csv) · [All over-budget intervals](FollowUpSpikes.csv). Another three timed Journey walks on e7c97ec and three Market walks on 9b2e5b1. These supplement the first comparison. No captures in timing runs.

### Camp

To control for the single worst interval, compare the same 600 ms window in each walk. Include frames ending after 11.50 s through 12.10 s of Camp. Excess sums only the part of each interval above 16.67 ms, over all three walks. All measured Camp overages fall inside this window.

| Run | Frames in window | Window mean ms by walk | Max ms | Excess ms |
| --- | --- | --- | ---: | ---: |
| Initial e7c97ec | 61 / 61 / 56 | 9.86 / 9.85 / 10.72 | 27.70 | 49.47 |
| 96d61dc | 58 / 56 / 59 | 10.32 / 10.73 / 10.20 | 35.06 | 60.07 |
| 9b2e5b1 | 57 / 57 / 58 | 10.39 / 10.53 / 10.46 | 34.86 | 71.92 |
| Repeated e7c97ec | 56 / 56 / 57 | 10.59 / 10.71 / 10.54 | 41.05 | 78.66 |

Both 9b2e5b1 and the repeated control have seven overages. The repeated control has higher mean time in this window in all three walks. The worst interval and excess grow on the old build as well. The cluster remains real. These runs do not establish a reproducible Camp regression from the art pass. The repeat control also had one isolated 42.06 ms Descent frame.

### Market

All 30 supplementary p95s pass. In Shop the 9.40–9.60 s maxima are 12.91 / 13.04 / 13.09 ms. **No repeat of the 9.51 s hitch in six final walks.** The 14.2 s cluster peaks at 30.02 ms on repeat. Shop totals 6 / 6 / 5 breaches, including 25.33 ms near 12 s in walk one and 17.47 ms near 15 s in walk two. Continue monitoring those intermittent transitions alongside the original clusters. Road exceeds budget near the opening turn on just one repeat, at 0.48 s. No consistent new breach at that position.
