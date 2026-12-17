# Frame times · 17 December 2026

[Decisions](README.md) · [All 150 checks](Timings.csv) · [Long frames](Spikes.csv)

**75 of 75 final p95 checks passed at ≤ 16.67 ms.** The highest final p95 was 11.39 ms in Journey Camp. The highest p99 was 12.52 ms. One Puzzle interval reached 82.67 ms. That spike did not recur at the same magnitude.

## Measurement

Original packaged game at d424d5c and revised cook at 837bbc2. Source and Content are identical from that revision through a7c1766. Windows 11 Development, UE 5.9 D3D12 offscreen, Ryzen 5 7600, RTX 3090 driver 621.47, Epic, 2560 × 1440, TAA, both resolution scales 100%, uncapped, dynamic resolution and VSync off. Three sequential rounds per build, each route in its own process, without screenshot capture. Background editor checks and builds overlapped some rounds. Clock rates, shader residency and background load were uncontrolled. Do not infer speedups or exact memory savings from these differences.

Use the [packaged walk runner](../../../Scripts/ReviewVault.ps1) after packaging. Load Checks and ReviewVault with FunctionsOnly as in [Reproduction](Reproduction.md#capture-controls), reserve the GPU and call Invoke-Walk in this order each round. Use -ProfileVault throughout. Run Camp with -Journey, Market, DeepReview, then ordinary Camp and Gate. Keep distinct logs. Measure consecutive wall-clock intervals. Use Get-ReviewTiming for Journey, Market and Deep with setup segment 0 excluded. Use Get-Timing at 16.67 ms for Vault and Gate. Nearest-rank percentiles use unrounded samples.

## Original → revised

Maximum over the three runs except counts, which are summed. Frame times are in milliseconds. Peak is sampled RHI local memory in MiB. The Vault and Gate runner does not emit peak memory. Vault Hollowmere0–2 cover the village, descent and climb. Vault2 in Gate covers the part after E and is a subset of Gate.

| Walk, segment | p95 | p99 | Worst | Above 16.67 | Peak |
| --- | ---: | ---: | ---: | ---: | ---: |
| Deep, Armoury | 7.68 → 7.12 | 8.11 → 7.71 | 9.31 → 11.66 | 0 → 0 | 1300.66 → 1331.1 |
| Deep, Belfry | 7.81 → 7.52 | 8.42 → 8.07 | 18.01 → 9.05 | 1 → 0 | 1361.66 → 1362.59 |
| Deep, Bridge | 9.63 → 9.3 | 12.37 → 12.33 | 14.03 → 13.46 | 0 → 0 | 1362.1 → 1365.78 |
| Deep, Burial | 10.32 → 9.91 | 10.9 → 10.37 | 12.93 → 11.28 | 0 → 0 | 1467.78 → 1468.84 |
| Deep, Chapel | 7.38 → 6.95 | 7.78 → 7.37 | 8.4 → 7.76 | 0 → 0 | 1300.28 → 1302.05 |
| Deep, Cistern | 10.09 → 9.81 | 10.96 → 10.48 | 23.08 → 11.49 | 2 → 0 | 1360.78 → 1363.91 |
| Deep, Ferry | 7.47 → 6.93 | 7.85 → 7.15 | 8.57 → 7.8 | 0 → 0 | 1377.1 → 1378.41 |
| Deep, Registry | 8.78 → 8.56 | 9.38 → 9.17 | 17.48 → 10.45 | 1 → 0 | 1402.45 → 1403.64 |
| Deep, Tollhouse | 9.84 → 9.72 | 10.53 → 10.53 | 15.26 → 11.32 | 0 → 0 | 1518.44 → 1519.38 |
| Gate, Gate | 11.31 → 11.22 | 13.29 → 12.02 | 18.47 → 21.07 | 4 → 4 | — → — |
| Gate, Vault2 | 11.53 → 11.33 | 14.83 → 12.03 | 18.47 → 18.46 | 4 → 3 | — → — |
| Journey, Camp | 11.94 → 11.39 | 13.26 → 12.52 | 28.3 → 27.11 | 13 → 11 | 1803.22 → 1505.37 |
| Journey, Climb | 11.6 → 10.81 | 14.06 → 11.34 | 21.22 → 15.84 | 9 → 0 | 1482.48 → 1484.86 |
| Journey, Descent | 10.66 → 10.55 | 11.44 → 11.79 | 24.5 → 26.2 | 1 → 4 | 1369.38 → 1423.62 |
| Journey, Puzzle | 11.14 → 11 | 11.77 → 11.7 | 14.57 → 82.67 | 0 → 4 | 1509.6 → 1490.33 |
| Journey, Square | 10.11 → 9.73 | 12.27 → 10.42 | 22.83 → 26.04 | 16 → 8 | 1362.55 → 1314.84 |
| Market, Fair | 10.07 → 9.69 | 10.76 → 10.27 | 21.82 → 20.91 | 12 → 8 | 1330.48 → 1319.42 |
| Market, Ridge | 9.59 → 9.63 | 10.31 → 10.13 | 25.38 → 24.01 | 7 → 3 | 1306.4 → 1312.41 |
| Market, Road | 10.26 → 9.41 | 19.49 → 10.06 | 60.66 → 22.86 | 24 → 6 | 1300.84 → 1298.61 |
| Market, Row | 9.51 → 9.04 | 13.52 → 9.63 | 64.22 → 16.27 | 16 → 0 | 1466.93 → 1332.79 |
| Market, Shop | 10.18 → 10.14 | 11.41 → 11.08 | 35.28 → 29.52 | 16 → 14 | 1345.8 → 1348.71 |
| Vault, Hollowmere0 | 10.06 → 9.55 | 10.82 → 10.23 | 40.08 → 13.08 | 2 → 0 | — → — |
| Vault, Hollowmere1 | 10.81 → 10.18 | 11.67 → 11.55 | 13.97 → 12.79 | 0 → 0 | — → — |
| Vault, Hollowmere2 | 10.08 → 9.8 | 12.1 → 10.35 | 28.03 → 20.61 | 1 → 2 | — → — |
| Vault, Vault | 11.35 → 10.85 | 12.83 → 11.77 | 41.88 → 29.71 | 17 → 9 | — → — |

## Long frames

- [Spikes](Spikes.csv) lists 142 original and 73 final intervals over 16.67 ms. Count the Gate subset only once. EndSec is cumulative within a numbered segment. Market and Journey share the Journey log prefix. Market logs Fair as 4 before Ridge as 3. Gate and Camp record individual Vault stages.
- The first revised Puzzle run spiked 2.73 s into the segment between a 9.56 ms frame and a 1.61 ms frame. The log also records audio starvation near this time. The second and third runs peaked at 21.62 and 12.94 ms. The corresponding original segment peaked at 14.57 ms. The cause remains unknown. Repeat this interaction during free play and collect a trace if it recurs.
- The Shop hitch around 14.2 s appears on all six runs, as in [the earlier walk](../../art215/223/Timing.md). It reached 31.51–34.94 ms there originally and 29.29–29.52 ms after. The three original intervals over 50 ms were on Road and Row. No final Deep segment exceeded 16.67 ms on any frame. The survey covers a moving camera with encounters at rest. It cannot establish cost during live combat.
