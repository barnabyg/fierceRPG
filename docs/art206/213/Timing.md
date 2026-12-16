# Frame timing · 16 December 2026

[Decision](README.md) · [All timed passes](Times.csv) · [Over-budget intervals](Spikes.csv)

**All 30 candidate segment p95s passed the 16.67 ms limit.** Across three runs of each walk, 51 → 54 breaches and no interval above 50 ms. Worst p95 11.77 → 11.89 ms, p99 12.67 → 12.71 ms, longest interval 44.17 → 30.90 ms and peak graphics memory 1,502.80 → 1,502.99 MiB. No control run repeated the Descent outlier. The fall in maximum does not establish a speedup.

[Same protocol as #204](../../art192/204/Timing.md). Windows Development on Ryzen 5 7600 and RTX 3090. D3D12 windowed, 2560 × 1440 Epic, primary and secondary 100%, TAA, uncapped, VSync and dynamic resolution off. Serial passes on quiet hardware apart from capture, [Journey](../../../Scripts/ReviewJourney.ps1) and [Market](../../../Scripts/ReviewMarket.ps1). Compare [intervals](../../../Source/HollowVault/VaultFrameTimes.h) by segment, with times measured at the end of each frame from the segment start. These walks cannot measure free play or identify a CPU or GPU cause.

## Starting main 850fb3f → candidate fcecd24

Worst of three passes in ms, summed counts and maximum graphics memory. CSV counts, maxima and over-budget totals checked against raw frame logs.

| Walk and segment | p95 | p99 | Worst | Over 16.67 ms | Over 50 ms | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Journey · Square | 10.16 → 10.19 | 10.66 → 10.79 | 21.80 → 21.66 | 6 → 8 | 0 → 0 | 1310.88 → 1311.28 |
| Journey · Descent | 10.80 → 10.80 | 11.66 → 11.46 | 44.17 → 13.00 | 1 → 0 | 0 → 0 | 1370.08 → 1369.29 |
| Journey · Camp | 11.77 → 11.89 | 12.67 → 12.71 | 30.65 → 28.32 | 8 → 7 | 0 → 0 | 1502.80 → 1502.99 |
| Journey · Puzzle | 11.16 → 11.23 | 11.90 → 11.97 | 13.91 → 18.56 | 0 → 1 | 0 → 0 | 1487.57 → 1487.95 |
| Journey · Climb | 11.10 → 11.26 | 11.89 → 11.93 | 19.18 → 15.78 | 2 → 0 | 0 → 0 | 1481.23 → 1482.73 |
| Market · Road | 9.75 → 10.01 | 10.43 → 10.66 | 22.32 → 24.63 | 5 → 5 | 0 → 0 | 1291.18 → 1294.61 |
| Market · Row | 9.56 → 9.64 | 10.38 → 10.38 | 15.26 → 17.26 | 0 → 1 | 0 → 0 | 1326.60 → 1329.66 |
| Market · Ridge | 9.63 → 9.67 | 10.26 → 10.33 | 23.91 → 23.69 | 3 → 3 | 0 → 0 | 1304.88 → 1309.18 |
| Market · Fair | 10.13 → 10.26 | 10.78 → 10.92 | 22.18 → 20.87 | 10 → 11 | 0 → 0 | 1312.99 → 1316.42 |
| Market · Shop | 10.36 → 10.36 | 11.07 → 11.17 | 30.39 → 30.90 | 16 → 18 | 0 → 0 | 1343.36 → 1346.21 |

**Recurring clusters.** Both builds breach near Square 16.7 and 22.3 s, Camp 11.9 s, Road 0.48 and 8.61 s, Ridge 14.83 s, Fair at the start and 11.73 s, Shop 6.36, 14.2 and 17.05 s. Additional candidate events at Puzzle 4.52, Row 14.56, Fair 2.18 and Shop 12.06 s each occur on just one pass. At Shop 14.2 s each build has three intervals per run. Candidate peaks 30.90, 28.30 and 29.51 ms compare with 30.39, 29.51 and 30.22 ms.

**Shop 17.05 s.** There is one breach per run in all [15 earlier Market rows for this event](../../art192/204/Spikes.csv) and all three fresh controls. Two candidate frames exceed budget here on passes 1 and 3, one on pass 2. The largest reaches 29.11 ms on pass 3. Use three additional alternating matched pairs to check whether this repeats.

## Shop retest

[Additional Market passes 4–6](TimesExtra.csv) · [Additional spikes](SpikesExtra.csv)

Alternated builds across three fresh pairs. At 17.05 s the candidate had one breach each time (20.42, 20.03 and 17.75 ms). Control had two in pass 4 and one each in passes 5 and 6. The double interval can occur on either build. At 14.2 s, control recorded nine breaches and candidate eight. The largest of those rose from 31.32 to 32.52 ms. Keep tracking this existing cluster. The additional candidate event at Ridge 0.94 s only occurred on pass 6.

All 15 extra candidate segment p95s passed. Worst p95 10.77 → 10.55 ms, p99 11.62 → 11.23 ms, total breaches 35 → 32, peak 1,343.88 → 1,345.40 MiB. No new repeatable hitch identified across the two sets. Keep the candidate.
