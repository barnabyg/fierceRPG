# Live drain control · #221

[Parent #215](https://github.com/barnabyg/fierceRPG/issues/215) · [Walk](../../../Source/HollowVault/FerryTest.cpp) · [Timing](../../../Source/HollowVault/PuzzleTest.cpp) · [Settings](../../../Scripts/ReviewVault.ps1)

## Repeat

Use [Windows, Unreal Engine 5.9 and C++ tools](../../../README.md#play-on-windows) with PowerShell 7.2+ at the repository root. For manual play, prepare and launch with

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Ferry -Launch
```

Follow the [camp and seal walk](../../art165/190/Play.md) through Bell Cistern to the [Tollhouse crossing](../../tollhouse.md#flooded-lock-and-ferry-grave). Check the blocked towpath. Press E at the outfall first. Expect refusal and no water change. Shut the intake, turn to see the first drop and confirm the gate stays down. Walk to the outfall, open it and watch the second drop and gate rise. Cross to the wreck. Record any pause and where it occurs.

For timing at either revision, close any running game and leave other builds and captures idle. Start in the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Ferry && pwsh -File ./Scripts/ReviewDeep.ps1 -Pass Drain
```

The package check runs the full Ferry regression including checkpoint retry. Drain runs the first Ferry crossing three times in separate processes. No room override, fixed step, screenshot or video readback. The normal Deep survey remains a distinct `-Pass Time` run with its own FrameTimes.csv. Preserve Saved/Checks/Deep/DrainTimes.csv and DrainTime1–3.txt before repeating.

## Measurement boundary

Start immediately before the intake keypress after outfall refusal. Include the first drop, the player's look and walk between wheels, the outfall keypress and second drop through the first frame with the gate fully up. Exclude the approach, refusal, subsequent crossing, conversations and retry. The lower-water prompt alone would stop the clock too early.

Check actual component heights in cm. Water moves from −8 to −52 with gate centre at 121. During the second fall the gate passes through intermediate heights and finishes at 388 with water at −125. Reject skipped transitions, nonconsecutive game frames, missing peak memory, missing or duplicate completion, mismatched frame count and runs shorter than the two drops alone (2.2 s allowing frame rounding). Durations are wall-clock intervals between game frames. Percentiles use nearest rank. Over budget means strictly above 16.67 ms. Peak is maximum sampled RHI local memory during this interval.

## Original art · 16 December 2026

Control **1c5810a**, only the timing extension on 55d4deb. Windows 11 Development, UE 5.9, Ryzen 5 7600, RTX 3090 driver 32.0.16.2147, D3D12 windowed offscreen 2560 × 1440, Epic, primary and secondary 100%, TAA, dynamic resolution and VSync disabled, uncapped. Exclusive review slot with other team builds and captures paused. [Run summaries](DrainTimes.csv) · [Every interval in order](Intervals.csv).

| Run | Frames | Seconds | p95 ms | p99 ms | Worst ms | Over 16.67 ms | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 1000 | 6.440 | 7.85 | 8.65 | 17.37 | 1 | 1379.14 |
| 2 | 983 | 6.424 | 8.11 | 8.69 | 19.41 | 2 | 1383.39 |
| 3 | 979 | 6.439 | 8.13 | 9.03 | 18.54 | 2 | 1383.21 |

All three p95s passed ≤ 16.67 ms. Every run had a late spike at 6.333–6.344 s (17.37, 19.41, 18.54 ms). Runs 2 and 3 also crossed budget at 0.303 and 0.302 s (17.94 and 17.18 ms). Times mark interval ends from intake use. Compare both windows on the combined package. The timing alone cannot attribute these stalls to specific rendering work.

The full packaged Ferry test passed, including the blocked path, refusal, ordered operation, crossing, shortcut and second crossing after retry. All three real-time runs passed the live transition checks and crossed the towpath. No human session or independent motion assessment. A truncated report failed before parser support and the rejection test passed after implementation. Portable source checks passed.

Estimated agent effort for shared timing only, about 6 min active (1 min planning, 3 min implementation and checks, 2 min review and evidence). Machine waits included 6 min 9 s for build, queue, package and Ferry, about 6 min for the GPU slot and 9 min 25 s for serial passes. No human labour recorded, purchases, new licences or external services. Incremental spend £0. Reuse the same command for the combined package.
