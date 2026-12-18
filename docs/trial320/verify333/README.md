# Loose pail performance · 18 December 2026

[Verification #333](https://github.com/barnabyg/fierceRPG/issues/333) · [Trial controls](../README.md) · [Placement checks and movies](../game332/README.md)

## What ran

O is the installed game. R shares the wood and rock textures with the wagon barrels. I adds an independent atlas. Both B revisions use the original three library meshes in the game. The showroom measures each revised bucket alone at three copy counts. It excludes the installed game-only bucket. No game, plugin or pin changed in this verification.

[SHA-256 inventory](Inventory.csv) covers all 48 files per Win64 Development install, excluding runtime Saved data. SR and SI identify the showroom builds. All copies matched their archives. Each game's inner executable and five containers matched [O](../Package.csv) or [R and I](../game332/Packages.csv). The retained pins, O source bucket and every pinned file matched too. Each showroom selection matched its game counterpart by package, file list and content hashes. I's original showroom pin omitted the four dependency names in metadata. The integrated manifest and game pin list them explicitly. The material and three textures were present and identical throughout. Do not substitute a fresh cook on the strength of a matching version number.

| Install | Plugin with pin, bytes | Five containers, bytes | Packaged install, bytes | Change from O, bytes |
| --- | ---: | ---: | ---: | ---: |
| O | 21,800,061 | 396,575,404 | 1,238,674,985 | 0 |
| R | 22,177,466 | 394,381,186 | 1,236,560,814 | −2,114,171 |
| I | 34,810,736 | 402,944,149 | 1,245,116,019 | +6,441,034 |
| SR | 18,605,261 | 158,772,710 | 990,585,862 | — |
| SI | 13,010,749 | 147,403,265 | 979,216,146 | — |

Plugin bytes are pre-cook sizes including descriptor. Adding R to the trio costs 375,883 new asset bytes, 377,405 including metadata. I adds 13,009,505 and 13,010,675 respectively. [Cooked plugin entry additions](../game332/README.md#installation-and-fit) were 366,316 and 8,933,398 bytes. The two game builds also drop the previous loose pail from the cook. R saves space in this game despite a larger standalone install.

## Timing

[Game results](Results.csv) · [Intervals ≥20 ms](Hitches.csv) · [Showroom results](Showroom.csv)

Same [pilot PC and performance protocol](../../pilot302/303/README.md#performance-protocol). UE 5.9.0-61469031, Ryzen 5 7600, RTX 3090 driver 621.47. Reserved GPU throughout. Each measurement started a fresh process offscreen at 2560 × 1440, DX12 Epic 3, TAA 2, both scales 100%, dynamic resolution, VSync and cap off. No fixed step, recording, screenshots or extra profiler. The game uses its built-in frame and local GPU memory counters. Market and Journey wait four seconds before timed segments. Vault starts after inventory and pause checks. The showroom discards 300 ticks then samples 1,200 real intervals. The camera pulls back for larger groups.

Game order was O R I, R I O, I O R. Run Market, Journey and Vault in that order per build. Showroom order was R I, I R, R I with 1, 12 then 64 copies per build. Compare every segment and load separately to **p95 ≤ 16.67 ms**. Percentiles below are maxima of per-run nearest ranks. Worst and peak are maxima, counts are totals. Vault has no memory counter.

All 126 game segments passed. The worst interval was on O. The [hitch list](Hitches.csv) gives one-based sample number and cumulative end time within each segment.

| Game | Walk | p95 ms | p99 ms | Worst ms | >16.67 ms | ≥20 ms | Frames | Peak MiB |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| O | Market | 10.149 | 10.813 | 29.478 | 28 | 13 | 38,003 | 1,428.28 |
| R | Market | 10.064 | 10.748 | 28.651 | 31 | 14 | 37,598 | 1,381.21 |
| I | Market | 10.600 | 11.370 | 28.703 | 29 | 14 | 37,263 | 1,430.92 |
| O | Journey | 11.125 | 11.742 | 42.306 | 13 | 7 | 29,932 | 1,538.30 |
| R | Journey | 11.148 | 11.709 | 36.249 | 13 | 8 | 29,734 | 1,539.24 |
| I | Journey | 11.139 | 11.666 | 36.578 | 13 | 9 | 29,766 | 1,539.12 |
| O | Vault | 10.718 | 11.289 | 25.621 | 11 | 3 | 15,658 | — |
| R | Vault | 10.744 | 11.268 | 26.341 | 10 | 3 | 15,614 | — |
| I | Vault | 10.747 | 11.247 | 26.054 | 9 | 3 | 15,632 | — |

**Hitches.** All nine passes per walk repeat the pilot's ≥20 ms intervals around Market Road 8.6 s, Ridge 14.8 s and Shop 6.4 and 14.2 s, Journey Square 22.3 s and Vault Camp 8.5 s. Journey Camp 11.9 s crossed the threshold on all builds but missed it once each on O and R. Journey Descent 4.7 s spiked once per build. Fair 11.8 s repeated twice on R and once on O. No new recurring location unique to a candidate.

**Small changes.** Comparing the same round, I's largest p95 increase was Shop at +0.628 ms. It reversed in round two (−0.062 ms). Journey Camp p95 rose in all pairs but median changes were +0.029 ms for R and +0.014 ms for I. Most of the first round's increase also occurred away from camp. Sample sizes and the changing baseline preclude attributing such small differences to the pail.

**Memory.** Shop local peaks in MiB follow. Each delta compares the same round to O.

| Game | First | Second | Third | Spread | Paired changes | Median change |
| --- | ---: | ---: | ---: | ---: | --- | ---: |
| O | 1,424.80 | 1,428.28 | 1,426.47 | 3.48 | — | — |
| R | 1,373.82 | 1,380.61 | 1,381.21 | 7.40 | −50.99, −47.67, −45.26 | −47.67 |
| I | 1,423.93 | 1,429.95 | 1,430.92 | 6.99 | −0.88, +1.67, +4.45 | +1.67 |

R reversed most of the [earlier Shop increase](../shop322/README.md). Its repeatable drop is consistent with avoiding a temporary heap allocation. The shared finish already exists in O and I, so this cannot measure bytes saved by texture reuse. I also dipped by 57.64 MiB on Road once, while its other two deltas stayed within 1 MiB. No inference of sustained savings. Journey Camp peaks rose by 0.94–3.69 MiB for R and 0.81–3.38 for I. The largest increase on any segment was 10.68 MiB on Ridge, well below the earlier 64 MiB investigation threshold. No new trace taken.

## Showroom

All 18 loads passed. The showroom applies Epic with motion blur disabled by its project settings. The log therefore labels post-processing custom. As in the game, the 100% resolution override is explicit. The measurements use the showroom timing mode with the game display overrides, so compare within this series. The only load with an interval above 16.67 ms was I with one copy in round one. Its worst interval was 19.731 ms, then 6.056 and 4.633 in repeats. The showroom logs summary statistics only. No interval reached 20 ms.

| Build | Copies | p95 ms | p99 ms | Worst ms | Resident bytes at end, each round |
| --- | ---: | ---: | ---: | ---: | ---: |
| R | 1 | 4.033 | 4.229 | 4.546 | 22,544,384 |
| R | 12 | 4.084 | 4.288 | 4.427 | 1,572,864 |
| R | 64 | 4.105 | 4.418 | 4.885 | 376,832 |
| I | 1 | 4.101 | 4.330 | 19.731 | 11,272,192 |
| I | 12 | 4.175 | 4.339 | 5.071 | 786,432 |
| I | 64 | 4.102 | 4.336 | 5.519 | 188,416 |

**Geometry and textures.** Each copy logged one LOD. R used 13,456 triangles and I 13,508 against a 20,000 limit. End snapshots sum resident mips of plugin textures once, up to 21.5 MiB R and 10.75 MiB I. Wider framing uses smaller mips. These are snapshots of bucket dependencies only. For the whole family, six 2048² shared maps and three 1024² crate maps at 8 bits per pixel with complete mip chains give about 36 MiB. R reuses them. I adds three 2048² maps, another 16 MiB at the same conservative rate. Both estimates fit the 64 MiB texture limit before allocation overhead. Peak simultaneous physical residency remains unmeasured.

**Effort.** Shared benchmark time 10:30:56–11:25:21 UTC game and 11:25:21–11:27:58 showroom. No benchmark retries. Roughly six active agent minutes across preparation, checks and reporting, partly overlapping waits. No purchases or new licences. Human review and service costs unknown.

## Repeat

Use PowerShell 7 on Windows with [game prerequisites](../../../README.md#play-on-windows). From the game root use the [one-command sessions and player route](../game332/README.md#repeat-by-hand). The revised games require owner access to the retained trial workspace. Match its Windows folders to the inventory above. Leave the archives untouched by running measurements on local copies.

For the private showroom, use the integrated fierceAssets root with Python 3.12, Unreal 5.9 and the Win64 C++ toolchain. Use one command per candidate on a fresh checkout. Expect an upright, empty vessel with a raised bail, seated bottom and fitted bands. Inspect both sides, interior and attachment points. These are fresh builds. For the historical measurements use the archived SR and SI Windows folders matching the inventory.

```powershell
python -m showroom bucket
python independent/build.py
```

To repeat the measurements, follow the [pilot walk commands and segment mapping](../../pilot302/303/README.md#performance-protocol). Set `$exe` to the selected inner executable after loading [ReviewVault](../../../Scripts/ReviewVault.ps1) with `-FunctionsOnly`. Use a separate `-UserDir` per build. For each showroom run substitute the copy count and use the same display and settings variables from ReviewVault with [Invoke-Step](../../../Scripts/Checks.ps1) under the same GPU reservation. For example from the game root with a clean SR Windows copy under Saved/SR and a new output directory, run the following for one load.

```powershell
$root = $PWD.Path
$logs = (New-Item -ItemType Directory ./Saved/MeasureSR).FullName
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try {
    Invoke-Step SR1 "$root/Saved/SR/Studio/Binaries/Win64/Studio.exe" ($display + @(
        '-Subject=/FierceAssets/Containers/Bucket', '-unattended', '-RenderOffscreen',
        "-abslog=$logs/SR1.log", '-Timing', '-Copies=1', "-UserDir=$logs/User",
        "-ExecCmds=$settings,Scalability,r.ScreenPercentage,r.SecondaryScreenPercentage.GameViewport,r.DynamicRes.OperationMode,r.AntiAliasingMethod,r.VSync,t.MaxFPS"
    )) 15
    Select-String -Path "$logs/SR1.log" -Pattern 'triangles=|Samples='
}
finally { $gpu.Dispose() }
```

Expect one triangle count per copy and a single 1,200-sample result. Recheck the runtime log for warnings and settings. The automated walks exercise the shop, camp and the well's unchanged Namesake prompt. Separate [Stores and Wagon checks](../game332/README.md#packaged-checks) cover collision, both aisle directions, Runa, the Field journal, Rowan tonic and exit. Live human turns and interaction remain unverified. Timing cannot establish visual quality, rights or readiness to adopt.
