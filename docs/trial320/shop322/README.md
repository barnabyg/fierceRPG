# Shop memory investigation · 18 December 2026

[Game #322](https://github.com/barnabyg/fierceRPG/issues/322) · [Trial #320](../README.md) · [Pilot result](../../pilot302/317/README.md#investigating-the-tails)

**Keep the current pin.** The 50.93 MiB median peak increase is brief. Streaming Halvar's textures appears to trigger a temporary 64 MiB heap allocation. The duplicate finishes use 3.50 MiB throughout Shop and may reduce the space available for that upload.

## Timing control

A is pre-pilot `6b678ad` and B the frozen [#321 installation](../Package.csv) at `9b17dc1` with v0.2.2. The five containers and inner exe matched the [A fingerprints](../../art286/300/FinalPackage.csv) and B respectively. Reused both archived Development builds in separate directories without Saved. No changes to assets. One Windows 11 26H2 host, Ryzen 5 7600, RTX 3090 driver 621.47, UE 5.9.0 CL 61469031. Reserved the GPU for serial runs, one process per walk.

Before the first pair finished we chose to investigate intervention for a median paired rise of at least 64 MiB exceeding A's spread, sustained for at least five seconds in a trace, or reproducible memory pressure or new hitches. This is a working trigger for this PC, comparable to one read-only texture heap. The trial's separate 64 MiB family budget is for shared resident textures. The segment p95 limit is 16.67 ms.

[Timings](Timings.csv) include warm-up A0 B0, three alternating rounds A1 B1 A2 B2 A3 B3 and a reversed sensitivity pair B4 A4. Below are rounds 1–3 only, worst per-round percentiles and frames, total misses, process-local video memory peak range. Runs were uncapped without screen capture, CSV profiling or a fixed step.

| Segment | Build | p95 ms | p99 ms | Worst ms | >16.67 ms | Peak MiB |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| Road | A | 9.98 | 10.44 | 23.01 | 4 | 1328.43–1329.55 |
| Road | B | 9.90 | 10.56 | 25.05 | 3 | 1310.39–1330.80 |
| Row | A | 9.61 | 10.00 | 14.84 | 0 | 1362.85–1363.98 |
| Row | B | 9.59 | 10.06 | 16.68 | 1 | 1358.73–1365.73 |
| Fair | A | 10.23 | 10.80 | 20.52 | 7 | 1349.80–1351.65 |
| Fair | B | 10.23 | 10.76 | 20.91 | 8 | 1345.36–1352.61 |
| Ridge | A | 9.94 | 10.57 | 24.89 | 3 | 1336.00–1341.52 |
| Ridge | B | 9.67 | 10.25 | 25.04 | 3 | 1336.60–1343.11 |
| Shop | A | 10.60 | 11.17 | 31.08 | 14 | 1379.34–1380.36 |
| Shop | B | 10.26 | 10.78 | 29.07 | 13 | 1424.72–1431.29 |

Shop peaks rose by 45.38, 50.93 and 51.01 MiB. The reversed pair rose 49.76 MiB. The pilot's +48.38 MiB falls within this range. A spread was 1.02 MiB, B 6.57 MiB. [Intervals ≥20 ms](Hitches.csv) recur on both builds around Road 8.6 s, Ridge 14.8 s and Shop 6.4 and 14.2 s. Fair at 11.7 s crossed 20 ms twice on B and once on A, also on A4. Every segment passed p95. No new consistent hitch.

## Installation and cooked maps

The 48-file Windows tree excluding Saved grew from 1,217,771,427 to 1,238,674,985 bytes (+20,903,558). The pilot's narrower measure, five containers plus the inner executable, grew from 719,773,105 to 740,510,892 bytes (+20,737,787). The frozen exe is 512 bytes larger than #317. The [24 plugin entries](../../pilot302/316-fix/Cooked.csv) still match the UnrealPak listing by size and hash. Their 23,681,786 bytes include 19,918,230 for the six wood and rock maps and associated bulk. The local Vault versions remain.

Compared extracted `*_nor_dx.ubulk` from both archives again. The Vault wood and rock in B match A. Compared with A's local wood, rock and Camp crate, B's plugin copies change respectively 31 and 19 bytes in 5,586,944 each and seven in 1,392,640. Those changes touch 12, nine and two 16-byte BC5 blocks. They change values within the same format and dimensions, with no extra mip or larger allocation. They cannot account for the rise by a size change. [Matching source photographs](../../pilot302/317/README.md#installation-and-cook) do not establish why the cooked bits differ or guarantee identical shading. Do not silently substitute normals.

## What changes at Halvar

**The uncapped diagnostic reproduces the gap.** A peaks at 1,380.13 MiB and B at 1,430.24 MiB. In [B's peak window](Peak.csv) the local counter steps up by 64.06 MiB at CSV frame 11916, then down by 64.00 at 11943. About 228 ms elapsed across those 27 frames. Frame 11941 lacks a GPU sample, with 26 positive readings above 1,400 MiB. Pending stream-ins rise to over 9 MiB then subside. A has no comparable 64 MiB step. The two maxima come from different moments, which explains why the difference between peaks is smaller than the step.

Only [25 Halvar textures](Growth.csv) increase between frames 11760 and 12000 in either build, by 14,576 KiB each build. The largest are SkinNormal, Complexion and SkinRoughness. The textures are already loaded when the camera moves closer. Render target totals move with the view, but at frame 12000 both runs show 180.438 MiB 2D and 186.438 MiB cube. The absolute 2D texture counter settles at 124.625 vs 128.125 MiB. The 1,000 MiB configured texture pool and 23,554 MiB DXGI local budget have ample room. After walking out, frames 200–1399 past the end give local medians 1,340.54 and 1,341.03 MiB.

**The extra textures are already there.** [Tracked RHI resources](Allocations.csv) join owner paths to current dimensions. Both Vault trios reach full 2048² in both builds. B additionally holds the plugin wood trio at 1024² (2.75 MiB) and rock at 512² (0.75 MiB). The six plugin copies also total 3.50 MiB at every uncapped Shop snapshot. The crate moves from Camp to plugin and stays at 64² here. Mip counts from current widths assume complete chains down to 1². D3D allocation dumps include resident textures with corresponding dimensions and mip counts, but some names are absent. RHI ownership and streaming estimates identify resources. Physical page ownership cannot be inferred by adding possibly aliased or partially resident allocations.

**Cadence matters.** [Trace windows](Trace.csv) at fixed 60 Hz simulation align the poses. This run misses the spike. Texture2D stays just under 128 MiB on B. Diagnostic peaks are 1,378.96 and 1,379.90 MiB. Turning on D3D tracking separately yields 1,377.59 and 1,377.46. Tracking adds allocations and fixed steps change streaming behaviour. Neither substitutes for the real-time walk.

| Fixed frame | View | Median local A MiB | Median local B MiB |
| ---: | --- | ---: | ---: |
| 4800 | Ridge | 1332.73 | 1334.93 |
| 5280 | Door | 1338.39 | 1337.82 |
| 5520 | Goods | 1340.20 | 1341.01 |
| 5760 | Counter | 1348.66 | 1349.61 |
| 6000 | Looking out from inside | 1341.97 | 1343.04 |
| 6120 | Walking out | 1336.05 | 1337.50 |
| 6600 | Stationary outside | 1339.05 | 1340.87 |

**Allocator check.** UE 5.9's read-only D3D12 texture pool defaults to 67,108,864 bytes per heap. The short step fits one extra heap while new and old mips overlap. To test that interpretation we temporarily changed only that startup setting to 83,886,080 bytes in a separate uncapped pair. The logged values matched. Shop peaks became 1,412.19 and 1,413.03 MiB. Neither showed the step. Larger heaps themselves cost about 32 MiB on A. Texture2D is a logical counter that does not measure exact heap occupancy. This experiment supports an allocation boundary but cannot assign every byte to a package or isolate the copies from other changes between builds.

## Recommendation

Keep the v0.2.2 pin and the default allocator. The short peak does not meet the intervention trigger on this hardware. The six additional mip chains use enough space to plausibly push Halvar's upload across a heap boundary. For [#323](https://github.com/barnabyg/fierceRPG/issues/323), test one reversible shared dependency in isolation. Start with the duplicated Timber colour and ARM maps with matching cooked data. Preserve the distinct normals. Measure the same route uncapped and verify both consumers and rollback before considering migration. Do not assume an equivalent saving on another GPU.

Shared investigation only. About 34 min elapsed including ten timing walks, eight diagnostic walks and one discarded diagnostic. Estimated 12 min agent activity overlapping machine time, no human test time logged, no purchases, service cost unknown.

## Reproduction

Use [Windows prerequisites](../../../README.md#play-on-windows) and a clean checkout at each revision. From each checkout root this command cooks and launches the player check.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Walk past the wagon and well, enter the shop with E, approach Halvar, talk, dismiss and walk out. Expect the scale prompt and free passage back. Close the game before measurement. Human play was outside this investigation.

1. Preserve each Saved/Package/Windows tree separately excluding Saved. Check hashes and count bytes before launch. For each HollowVault-Windows.utoc run UnrealPak with `-List` and separately `-Extract <directory> -Filter=*_nor_dx.ubulk`. Compare equal-length extracts bytewise by matching basename and package root. Count distinct differing offsets divided by 16 rounded down for affected blocks.
2. From the B checkout in PowerShell 7 use [ReviewVault](../../../Scripts/ReviewVault.ps1) with the [GPU lock](../../../Scripts/Checks.ps1). For example with package folders A and B under Saved/Shop, each containing HollowVault and Engine, run the following. Keep the default offscreen 2560 × 1440 D3D12 Epic 3, TAA 2, scales 100%, dynamic resolution, VSync and cap off, dynamic GI and virtual shadows off, Nanite on.

```powershell
$ErrorActionPreference = 'Stop'
$root = $PWD.Path
$logs = "$root/Saved/Shop"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$lock = Enter-GpuReview
try {
    foreach ($walk in 'A0','B0','A1','B1','A2','B2','A3','B3','B4','A4') {
        $exe = "$logs/$($walk[0])/HollowVault/Binaries/Win64/HollowVault.exe"
        Invoke-Walk $walk Market '-ProfileVault'
        Get-ReviewTiming "$logs/$walk.txt" Market $walk
    }
}
finally { $lock.Dispose() }
```

3. For diagnostics use the same Invoke-Step arguments as Invoke-Walk, including `-ProfileVault`. Replace TestExit with the single argument `-TestExit=CSV finalize time` to observe the player outside. Add `d3d12.PoolAllocator.ReadOnlyTextureVRAMPoolSize` to ExecCmds before Scalability query. Add `-csvCategories=GPUMem,TextureStreaming`, `-csvCaptureFrames=N` and one comma-separated `-csvExecCmds=` argument. Use `rK:getall CharacterMovementComponent LastUpdateLocation,rK:getall PlayerController ControlRotation` and at every selected frame F append `F:ListTextures -CSV -ALPHASORT,F:rhi.DumpMemory`, substituting numbers. Require Market Success and CSV completion. The initial A exploratory capture with `-ExitAfterCsvProfiling` returned 777003 at shutdown despite Market success. Discarded it and used TestExit throughout.
4. Free uses N=15500, K=60, F=1800, 3600, 6000, 8400, 9600 then 9960 through 14520 every 120. Heap adds only `-ini:Engine:[ConsoleVariables]:d3d12.PoolAllocator.ReadOnlyTextureVRAMPoolSize=83886080`. Gpu adds `-UseFixedTimeStep -FPS=60` to default settings with N=7700, K=15, F=900, 1800, 3000, 4200, 4800 then 4920 through 7200 every 120. Tracked repeats Gpu with `-ini:Engine:[ConsoleVariables]:D3D12.TrackAllAllocations=1` and at each F adds `F:D3D12.DumpTrackedAllocations,F:rhi.DumpResourceMemory all Transient=all -csv`.
5. Use the final header from Saved/Profiling/CSV and number data rows from 1. Match CSV events to logs by order and game frame modulo 1000. Use JourneySegment and JourneyPeak to bound segments. Frames vary by host, so align by position and yaw. Trace shows RHI snapshots at F and medians of positive GPUMem and TextureStreaming samples over F through F+119, except for peak local, maximum pending and minimum loaded percentage. Omitted zero placeholders can miss brief events. MiB throughout. Allocations lists initial readings and changes only. Peak.csv retains individual counter readings around the step. See UE 5.9 RHIStats.cpp, DXGIUtilities.cpp and D3D12Allocation.cpp for the counters and allocator. Raw logs and profiles are local scratch. No public binary or asset changes.
