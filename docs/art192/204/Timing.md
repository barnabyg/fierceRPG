# Frame timing · #204

[Decisions](README.md) · [Every walk](Times.csv) · [All over-budget intervals](Spikes.csv)

**57 of 57 segment p95s passed** the 16.67 ms limit in the 01369e6 package. Highest p95 11.97 ms, highest p99 12.84 ms. No frame over 50 ms. Worst interval increased from 38.19 ms in Shop to 47.87 ms in Camp. Total breaches fell from 68 to 54. Peak graphics memory fell from 1517.31 to 1515.63 MiB. These aggregate changes include run-to-run variation.

Windows Development, Ryzen 5 7600, RTX 3090 driver 32.0.16.2147, D3D12 windowed at 2560 × 1440, Epic, 100% primary and secondary scale, TAA, dynamic resolution and VSync off, uncapped. Run [Journey](../../../Scripts/ReviewJourney.ps1), [Market](../../../Scripts/ReviewMarket.ps1) and [Deep](../../../Scripts/ReviewDeep.ps1) serially, three timed passes each, separate from fixed-step capture. [Consecutive frame intervals](../../../Source/HollowVault/VaultFrameTimes.h) include stalls regardless of cause. Deep measures the survey, not the live drain. Neither free turns nor every interaction is timed.

Use the fresh Quiet reference from 50fdf08 (only the register differs from aa0287a). A first Control set under load had 252 breaches including 11 over 50 ms, with p99 reaching 37.86 and a worst interval of 93.24 ms. Retain it for audit. Use Quiet throughout the comparison to reduce contention.

## Quiet → Final

Worst of three runs per metric in ms, total counts over 16.67 ms, largest graphics memory reading in MiB. CSV walk numbers preserve individual results. Spike times are interval ends in seconds from each segment start.

| Walk and segment | p95 | p99 | Worst | Count | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Journey · Square | 10.22 → 10.12 | 10.85 → 10.62 | 20.96 → 22.04 | 6 → 7 | 1310.04 → 1311.70 |
| Journey · Descent | 10.75 → 10.86 | 11.46 → 11.62 | 13.15 → 13.21 | 0 → 0 | 1368.64 → 1368.59 |
| Journey · Camp | 11.91 → 11.97 | 12.67 → 12.84 | 29.04 → 47.87 | 7 → 8 | 1503.46 → 1502.80 |
| Journey · Puzzle | 11.27 → 11.29 | 12.12 → 12.15 | 13.99 → 14.59 | 0 → 0 | 1488.08 → 1487.98 |
| Journey · Climb | 11.13 → 11.28 | 12.02 → 12.11 | 17.70 → 16.73 | 2 → 1 | 1481.79 → 1481.48 |
| Market · Road | 9.64 → 9.80 | 10.33 → 10.49 | 29.69 → 23.03 | 6 → 7 | 1292.85 → 1291.61 |
| Market · Row | 9.52 → 9.57 | 10.20 → 10.20 | 22.33 → 16.56 | 2 → 0 | 1319.86 → 1326.66 |
| Market · Ridge | 9.62 → 9.75 | 10.37 → 10.40 | 22.98 → 24.23 | 4 → 3 | 1308.10 → 1304.05 |
| Market · Fair | 9.99 → 10.19 | 10.73 → 10.86 | 26.57 → 22.66 | 13 → 10 | 1316.53 → 1313.42 |
| Market · Shop | 10.47 → 10.44 | 11.44 → 11.12 | 38.19 → 34.37 | 25 → 18 | 1344.79 → 1342.46 |
| Deep · Cistern | 10.26 → 10.34 | 10.94 → 11.21 | 11.92 → 13.49 | 0 → 0 | 1361.06 → 1358.61 |
| Deep · Armoury | 7.78 → 7.85 | 8.34 → 8.13 | 10.11 → 9.36 | 0 → 0 | 1300.85 → 1298.32 |
| Deep · Chapel | 7.57 → 7.60 | 8.23 → 7.97 | 15.79 → 8.55 | 0 → 0 | 1300.28 → 1297.57 |
| Deep · Bridge | 9.77 → 9.73 | 12.42 → 11.73 | 14.94 → 14.22 | 0 → 0 | 1366.85 → 1360.45 |
| Deep · Burial | 10.43 → 10.55 | 11.07 → 11.06 | 15.16 → 12.26 | 0 → 0 | 1472.45 → 1464.62 |
| Deep · Tollhouse | 10.10 → 10.20 | 11.10 → 10.73 | 12.79 → 11.76 | 0 → 0 | 1517.31 → 1515.63 |
| Deep · Registry | 9.08 → 9.13 | 9.73 → 9.75 | 32.67 → 11.38 | 3 → 0 | 1412.21 → 1399.66 |
| Deep · Ferry | 7.50 → 7.63 | 7.90 → 8.30 | 9.00 → 10.73 | 0 → 0 | 1376.29 → 1373.87 |
| Deep · Belfry | 8.02 → 8.02 | 8.55 → 8.58 | 9.22 → 9.38 | 0 → 0 | 1360.46 → 1357.63 |

## Recurrent spikes

[Historical Shop transition](../../art165/190/Retest.md) · window maxima in ms by run. Count every interval ending inside each window, including the frames below budget when finding the maximum.

| Build | 9.40–9.60 s | Breaches | 14.00–14.50 s | Breaches |
| --- | --- | --- | --- | --- |
| Control under load | 13.20 / 27.39 / 12.94 | 0 / 1 / 0 | 28.25 / 29.79 / 28.70 | 3 / 3 / 3 |
| Quiet | 13.10 / 22.92 / 20.35 | 0 / 1 / 1 | 30.42 / 38.19 / 32.75 | 3 / 3 / 3 |
| Final | 13.86 / 12.82 / 13.90 | 0 / 0 / 0 | 34.37 / 32.09 / 29.18 | 3 / 3 / 3 |

The 9.51 s problem occurs intermittently even in the fresh reference. It did not recur on the three combined runs. The 14.2 s cluster persists with the same count on every walk. Shop also exceeds budget near 6.36 and 17.05 s on every Quiet and Final walk.

Other repeated clusters on both builds occurred near Square 16.72 and 22.30 s, Camp 11.9 s, Road 8.61 s, Ridge 14.83 s and Fair start and 11.72 s. Road near 0.5 s went from two walks to three. Camp near 11.9 s peaked at 24.51 / 29.04 / 28.20 → 47.87 / 29.57 / 36.42 ms. Two extra spikes near 11.7 s appeared in Final. Ridge peaked at 21.11 / 20.93 / 22.98 → 23.64 / 23.41 / 24.23 ms. These warranted interleaved controls before deciding whether any new hitch reproduced.

## Interleaved retest

Retest Journey then Market with the same two packaged executables. Run Kept then Original for pairs one and three and reverse that order for pair two. Kept is the Final executable, Original is Quiet. Compare the same [Camp window used in #190](../../art165/190/Retest.md), including frames ending after 11.50 s through 12.10 s. The last column sums the portion above 16.67 ms of every breach in those windows.

| Set | Mean ms in each window | Frames | Excess ms |
| --- | --- | --- | ---: |
| Quiet | 10.2895 / 10.4219 / 10.3654 | 58 / 58 / 58 | 58.444 |
| Final | 10.8188 / 10.6239 / 10.7128 | 55 / 56 / 56 | 109.772 |
| Original | 10.5822 / 10.4910 / 10.5663 | 57 / 58 / 57 | 71.040 |
| Kept | 10.4445 / 10.2718 / 10.7192 | 58 / 58 / 56 | 60.691 |

The Camp increase reversed in the interleaved set. Kept had one 35.17 ms interval at 11.687 s on walk three. A 29.03 ms interval occurred at 11.68 s in #190. This remains a recurring transition with variable severity. The large first-set increase did not reproduce consistently.

### Original → Kept

All 30 additional segment p95s passed. Original had 50 breaches against 53 for Kept. Peak graphics memory 1503.12 → 1502.68 MiB. Same aggregation as above.

| Walk and segment | p95 | p99 | Worst | Count | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Journey · Square | 10.18 → 10.25 | 10.65 → 10.77 | 20.26 → 21.40 | 6 → 7 | 1313.60 → 1310.72 |
| Journey · Descent | 10.82 → 10.85 | 11.57 → 11.57 | 13.09 → 14.69 | 0 → 0 | 1369.80 → 1370.77 |
| Journey · Camp | 11.85 → 12.03 | 12.69 → 12.87 | 30.68 → 35.17 | 8 → 9 | 1503.12 → 1502.68 |
| Journey · Puzzle | 11.27 → 11.27 | 12.01 → 12.17 | 14.44 → 12.72 | 0 → 0 | 1487.73 → 1487.73 |
| Journey · Climb | 11.20 → 11.34 | 11.94 → 12.08 | 16.26 → 18.03 | 0 → 1 | 1481.91 → 1481.66 |
| Market · Road | 9.61 → 9.77 | 10.28 → 10.42 | 23.10 → 23.90 | 5 → 7 | 1294.23 → 1291.74 |
| Market · Row | 9.46 → 9.61 | 10.10 → 10.32 | 14.85 → 16.20 | 0 → 0 | 1320.86 → 1327.41 |
| Market · Ridge | 10.08 → 9.86 | 10.75 → 10.46 | 24.87 → 24.60 | 3 → 3 | 1307.06 → 1307.70 |
| Market · Fair | 9.99 → 10.18 | 10.71 → 10.74 | 21.52 → 21.28 | 11 → 10 | 1316.67 → 1314.48 |
| Market · Shop | 11.11 → 10.62 | 12.04 → 11.71 | 32.94 → 31.47 | 17 → 16 | 1346.16 → 1344.05 |

Shop 9.40–9.60 s maxima were 13.79 / 13.00 / 15.32 → 13.84 / 12.70 / 13.49 ms. No breach in six combined walks. At 14.00–14.50 s the maxima were 32.76 / 32.94 / 31.07 → 31.36 / 31.47 / 29.04 ms, still three breaches per walk. Ridge near 14.83 s kept one breach per walk with a slightly lower maximum on repeat.

Road near 0.48 s again breached in two reference walks and all three combined walks. Repeat peaks of 18.11 / 16.79 / 17.43 ms on Kept remained below the first Quiet maximum of 29.69 ms. The same opening turn breached in all three [earlier walks](../../art165/190/Retest.md) before this batch. Monitor its increased incidence and the existing Camp and Shop clusters. No new repeatable hitch identified for rollback. No claim of constant 60 fps.
