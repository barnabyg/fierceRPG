# Frame times · #223

[Decision](README.md) · [All passes](Runs.csv) · [Every breach](Breaches.csv) · [Protocol](../221/README.md#measurement-boundary)

16 December 2026. Original art on 8ef7683 for Market and Deep and [1c5810a for Drain](../221/README.md#original-art--16-december-2026), all with #221 timing. Final art on 4cf8a3e. Windows Development, UE 5.9, Ryzen 5 7600 and RTX 3090. Three serial runs in separate processes per test and build, apart from capture. D3D12 offscreen, Epic, 2560 × 1440, TAA, both scales 100%, uncapped, dynamic resolution and VSync off. Deep measures the survey. Drain starts with intake use and ends with the gate fully open.

To repeat after packaging, run [ReviewMarket](../../../Scripts/ReviewMarket.ps1) with `-Benchmark`, then [ReviewDeep](../../../Scripts/ReviewDeep.ps1) with `-Pass Time` and separately `-Pass Drain`. Keep builds and captures idle. Save reports before changing build. Match segment IDs using [ReviewVault](../../../Scripts/ReviewVault.ps1). The Market walk visits Fair before Ridge. Exclude Deep setup ID 0.

All **45 final segment p95s** passed ≤ 16.67 ms. Recalculated nearest-rank p95 and p99, worst and counts from individual logged intervals, including [original Drain](../221/Intervals.csv). Original → final, maxima across the three runs except counts summed strictly above 16.67 ms. Peak is sampled RHI local memory.

| Segment | p95 ms | p99 ms | Worst ms | Count | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Road | 9.76 → 9.99 | 10.20 → 10.82 | 24.34 → 24.17 | 5 → 6 | 1294.74 → 1296.43 |
| Row | 9.51 → 9.67 | 10.30 → 10.50 | 15.22 → 16.71 | 0 → 1 | 1329.35 → 1330.73 |
| Ridge | 9.52 → 10.20 | 10.16 → 10.86 | 22.88 → 25.25 | 3 → 3 | 1307.11 → 1310.41 |
| Fair | 10.09 → 10.34 | 10.79 → 11.08 | 21.69 → 22.11 | 9 → 12 | 1316.30 → 1317.71 |
| Shop | 10.14 → 10.99 | 11.14 → 11.97 | 33.61 → 32.06 | 16 → 16 | 1345.78 → 1347.07 |
| Cistern | 10.28 → 10.28 | 11.12 → 10.77 | 12.27 → 11.64 | 0 → 0 | 1359.59 → 1359.33 |
| Armoury | 7.74 → 7.85 | 8.16 → 8.44 | 9.71 → 11.92 | 0 → 0 | 1298.82 → 1299.38 |
| Chapel | 7.55 → 7.64 | 8.05 → 8.05 | 8.87 → 8.88 | 0 → 0 | 1298.38 → 1298.62 |
| Bridge | 9.83 → 9.81 | 12.49 → 12.32 | 14.57 → 14.37 | 0 → 0 | 1363.18 → 1363.74 |
| Burial | 10.50 → 10.55 | 11.08 → 11.18 | 11.88 → 13.32 | 0 → 0 | 1464.96 → 1465.78 |
| Tollhouse | 10.15 → 10.01 | 10.86 → 11.06 | 11.62 → 11.94 | 0 → 0 | 1515.50 → 1515.94 |
| Registry | 9.09 → 9.12 | 9.52 → 9.65 | 13.83 → 10.91 | 0 → 0 | 1399.54 → 1410.90 |
| Ferry | 7.54 → 7.59 | 8.03 → 7.99 | 10.03 → 8.86 | 0 → 0 | 1373.75 → 1375.05 |
| Belfry | 8.00 → 7.97 | 8.64 → 8.51 | 9.05 → 9.21 | 0 → 0 | 1357.96 → 1358.81 |
| Drain | 8.13 → 8.14 | 9.03 → 9.12 | 19.41 → 18.65 | 5 → 4 | 1383.39 → 1387.39 |

## Recurrence

Times mark interval ends since segment start. Compare clusters repeated on at least two runs at the same point (within 0.1 s). No new recurring cluster.

* Shop exceeded budget 16 times on each build. All six runs spiked near 6.36, 14.2 and 17.05 s. At 14.2 s the longest intervals were 30.15, 33.61 and 31.99 ms before, 29.57, 30.33 and 32.06 ms after. Extra final spikes at 12.11 and 15.08 s occurred once each. Check this turn in human play. The higher final Shop p95 and p99 warrant monitoring.
* Road at 0.48 s rose from two runs to three. Road 8.61 s, Ridge 14.84 s, Fair start and Fair 11.74 s recurred throughout. Row 14.56 and Fair 3.10 s were single breaches. Market breaches rose from 33 to 38. Peak memory rose 1.29 MiB.
* Neither Deep survey exceeded budget. Peak increased 0.44 MiB at Tollhouse, though Registry rose 11.36 MiB locally. Drain breached around 6.33 s on every pass, plus 0.30 s twice before and once after. No attribution of these stalls to particular rendering work.
