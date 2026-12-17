# Frame times

[All 96 results](Timings.csv) · [Decisions](README.md)

**48 of 48 revised p95 checks passed** at 16.67 ms. The highest was 11.32 ms at camp. No measured pack opening or switch exceeded budget. The revised build had 30 individual intervals above 16.67 ms across these segments versus 48 in the control. Treat the count as descriptive given the variation between runs.

## Method

Windows 11 Development, UE 5.9, D3D12, Epic, 2560 × 1440, TAA, both resolution scales 100%, dynamic resolution off, VSync off, uncapped. The control used dc42075 assets and b940fee measurement support. The revised package used 9f04d83. Later review work extracted the existing HUD texture lookup, added a separate fallback and reading fixture after the timed selection loop, and reorganised the generators. The timed runs predate that refactor. No asset payload changed. Compare the same machine with separate processes, three rounds per build, without capturing screenshots. Background CPU work, audio and cache warmth varied.

Use the existing ReviewVault functions and run DeepReview, Camp, Ferry and PackArt in that order with -ProfileVault. On b940fee use Inventory with -PortraitReview in place of PackArt. Measure wall-clock intervals using nearest-rank percentiles. Exclude setup segment 0 from Deep and Drain. Include the three HollowmereFrame groups for village, descent and climb, and all VaultFrame intervals in Camp. Pack1 opens the empty pack and Pack2 includes opening the populated pack and switching through the 14 designs. GPU memory is the sampled local RHI peak where the route emits it. Dashes mean unavailable.

## Original → revised

Each cell uses the maximum over the three runs, except counts which sum all runs. Times are in ms and memory in MiB.

| Segment | p95 | p99 | Worst | Over 16.67 | Peak |
| --- | --- | --- | --- | --- | --- |
| Armoury | 7.66 → 7.70 | 8.03 → 8.24 | 31.94 → 9.05 | 1 → 0 | 1303.20 → 1299.76 |
| Belfry | 7.96 → 7.92 | 8.46 → 8.46 | 26.96 → 29.95 | 1 → 2 | 1362.25 → 1414.95 |
| Bridge | 10.11 → 9.67 | 12.36 → 12.26 | 23.85 → 14.37 | 1 → 0 | 1368.32 → 1363.75 |
| Burial | 10.47 → 10.92 | 10.93 → 19.87 | 11.55 → 52.57 | 0 → 11 | 1469.12 → 1472.54 |
| Camp | 11.43 → 11.32 | 12.57 → 12.04 | 42.58 → 29.96 | 14 → 11 | – |
| Chapel | 7.48 → 7.46 | 7.88 → 7.81 | 10.40 → 8.38 | 0 → 0 | 1302.75 → 1299.40 |
| Cistern | 10.56 → 10.32 | 14.89 → 11.51 | 45.26 → 14.90 | 7 → 0 | 1363.02 → 1361.00 |
| Drain | 8.16 → 8.23 | 9.68 → 9.10 | 29.79 → 18.20 | 7 → 4 | 1385.58 → 1385.83 |
| Ferry | 7.41 → 7.44 | 8.08 → 7.84 | 31.85 → 11.56 | 3 → 0 | 1378.29 → 1375.77 |
| Hollowmere0 | 10.01 → 9.99 | 10.59 → 10.46 | 49.14 → 30.90 | 8 → 2 | – |
| Hollowmere1 | 10.83 → 10.88 | 11.89 → 13.15 | 14.37 → 16.35 | 0 → 0 | – |
| Hollowmere2 | 10.39 → 10.25 | 11.34 → 11.06 | 34.10 → 14.07 | 5 → 0 | – |
| Pack1 | 10.72 → 10.53 | 13.28 → 11.89 | 13.28 → 11.89 | 0 → 0 | – |
| Pack2 | 10.47 → 10.65 | 11.29 → 11.31 | 16.47 → 12.81 | 0 → 0 | – |
| Registry | 9.09 → 9.02 | 9.63 → 9.51 | 37.98 → 10.30 | 1 → 0 | 1403.92 → 1409.19 |
| Tollhouse | 10.10 → 10.05 | 10.96 → 11.04 | 11.49 → 11.69 | 0 → 0 | 1519.88 → 1517.34 |

## Long frames

The Burial segment has the largest p99 shift. Its eleven late frames all came from round two. The worst was 52.57 ms at 7.31 seconds, in the final Gate view. A recurring stall from the revised assets would be expected to repeat on that view. The other rounds peaked at 12.06 and 11.55 ms and the control peaked at 11.55 ms. The segment contains no directly edited design. The process logged an audio buffer underrun during the survey. There is insufficient evidence to assign the cause. Keep a watch on this turn and on the camp approach. No timing threshold or warning policy changed.

## Final pack check

After the HUD and fixture changes, three further runs on 04b0d48 passed [all six pack checks](FinalPack.csv). The highest p95 was 10.19 ms and the longest interval was 13.66 ms. No measured interval exceeded 16.67 ms.
