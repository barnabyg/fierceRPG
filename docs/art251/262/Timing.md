# Frame timing · Deep landmarks

**All 30 final p95 checks passed** the 16.67 ms budget. The highest p95 was 10.35 ms in Burial. [Full measurements for both builds](Timings.csv).

Three uncapped runs per build used the same Windows 11 machine, UE 5.9 Development, Epic, D3D12, 2560 × 1440, TAA, both resolution scales 100%, dynamic resolution off and VSync off. Each round ran the ordinary DeepReview survey then the live Ferry drain with profiling enabled. No screenshot capture, film encoding or concurrent GPU review. CPU load and cache warmth varied. Use the repository’s review timing calculation, excluding setup intervals and retaining the existing segment duration and drain completion checks.

The original package used f79e213 content with the new capture route at c85c018. The final package used the integrated assets and local flue lighting committed through ca6bbcd. The subsequent change at 995ee15 shortens only the fixed-step Eclipse take. It does not affect the ordinary timed route.

Each value shows original → final. Times are milliseconds. Use the maximum of three runs per column except for counts, which are summed. Memory is the sampled local graphics peak in MiB.

| Segment | p95 | p99 | Worst | Over 16.67 | Peak |
| --- | --- | --- | --- | --- | --- |
| Armoury | 7.69 → 7.70 | 8.12 → 8.03 | 36.48 → 9.26 | 1 → 0 | 1298.79 → 1335.64 |
| Belfry | 7.95 → 7.94 | 8.45 → 8.49 | 9.75 → 9.14 | 0 → 0 | 1358.52 → 1393.38 |
| Bridge | 9.67 → 9.64 | 12.25 → 12.16 | 14.05 → 13.39 | 0 → 0 | 1361.88 → 1399.20 |
| Burial | 10.65 → 10.35 | 12.83 → 10.99 | 22.79 → 11.35 | 5 → 0 | 1500.54 → 1500.46 |
| Chapel | 7.55 → 7.51 | 8.36 → 7.87 | 35.96 → 8.32 | 1 → 0 | 1354.82 → 1334.97 |
| Cistern | 10.27 → 10.00 | 11.05 → 10.51 | 12.43 → 11.17 | 0 → 0 | 1359.20 → 1403.61 |
| Drain | 8.18 → 8.12 | 9.07 → 8.82 | 18.15 → 18.60 | 6 → 5 | 1387.71 → 1415.77 |
| Ferry | 7.52 → 7.39 | 7.77 → 7.82 | 8.63 → 8.66 | 0 → 0 | 1374.35 → 1409.25 |
| Registry | 9.20 → 9.02 | 9.63 → 9.41 | 11.35 → 9.84 | 0 → 0 | 1410.15 → 1435.04 |
| Tollhouse | 10.23 → 9.99 | 11.49 → 10.83 | 13.65 → 12.06 | 0 → 0 | 1514.91 → 1551.09 |

The prior 52.57 ms Burial spike from #249 did not recur. All three revised Burial runs peaked at or below 11.35 ms. The five late intervals in the revised game all occurred in the live drain. Two occurred at sample 38 and three within the last 14 samples. All six control overruns in that segment occurred at the same points within a few frames. The longest revised interval was 18.60 ms. Watch the transitions during future lock work. The data do not isolate the cause.

The largest increase in sampled memory was 44.41 MiB in Cistern. The overall observed peak rose by 36.18 MiB in Tollhouse. The package contains higher-detail meshes, but these measurements include other resident resources and cannot assign the increase to individual assets.
