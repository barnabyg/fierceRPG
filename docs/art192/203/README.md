# Combined crossing · 16 December 2026

[#203](https://github.com/barnabyg/fierceRPG/issues/203) · Codex · [Register](../../asset-register.md#assessment-history)

Review the [gantries and rail](../201/README.md) and [pool](../202/README.md) in one Windows Development package. VLT-14 and FX-02 each start at I3 Q2 P2, SCN-05 I4 Q3 P3. All aim for Q4. Reuse both designs and the linked controls, references, dimensions, clearances and material assignments. No new art, lights or collision. Watch for a rail masking the middle mark, highlights crossing step edges or the water cut appearing on the vertical lock faces. Reserve the stern and dry bridge for regression. Require 16.67 ms p95 or less on each segment of each of three uncapped Deep runs.

## Play

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows), PowerShell 7 and UE 5.9 run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Ferry -HoundRoom -Launch
```

[Clear the bell crossing](../../cistern.md#the-fight-and-the-checkpoint). Wade by the lowest step, turn across the dry bridge and return. Descend to the Tollhouse, read the marks and clear the crab. Try the outfall first. Expect a shut gate. Shut the intake and look back at the stripes through the rails. Open the outfall and turn towards the stairs. Only now should the gate rise and reveal the descent. Inspect the stern from shore, visit Tor, collect the passenger roll and unbar the freight hatch. Pass both ways. Die and retry from Bell Cistern. Expect the roll gone and the wheels and gate reset. Repeat the crossing.

## Rebuild

Independent worktree at e2e5aa5. Blender 5.2.2 LTS and UE 5.9 from the same machine as the original makers. Run the following before the play command in a disposable checkout.

```powershell
pwsh -File Scripts/BuildLock.ps1
pwsh -File Scripts/BuildBasin.ps1
```

No manual adjustments. Compared the generated FBXs with the last #201 export by calling [compare](../../../Scripts/Village/check_grain.py) on each pair inside Blender. All 2,572 faces per frame and 9,580 rail faces matched by position, corner UV and material. No normals or tint comparison. Lock packages differ in size by −32, +22 and +13 bytes for intake, return and rail. The 9,716-byte pool and tracked copy both embed the [same shader](../202/README.md#checks-and-limits), checked against the generator’s UTF-8 string and SHA-256. Keep the tracked packages. Judge rendered correspondence here. The imports are not byte-identical.

## Capture

Windows Development, DX12 Epic, TAA, 100%, 90° survey, fixed 60 Hz. Same lighting and exposure as [#201](../201/README.md) and [#202](../202/README.md). Stills from 2560 × 1440 reduced to 1520 wide. Clips from 1280 × 720 every other tick at 30 fps. Run after packaging with the game closed. Preserve each run under Saved before repackaging.

```powershell
$root = $pwd.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try {
    $fixed = '-UseFixedTimeStep','-FPS=60','-nosound'
    Invoke-Walk Deep DeepReview ($fixed + '-DeepWade' + '-DeepStills')
    Invoke-Walk Ferry Ferry ($fixed + '-CaptureCrab' + '-InspectLock')
    $display = '-windowed','-ForceRes','-ResX=1280','-ResY=720','-d3d12','-NoVSync'
    $clips = foreach ($n in 'Basin','Wade','Bridge','Cistern','Lock','Ferry','Stern') {
        "-Cast$n=$([guid]::NewGuid())"
    }
    Invoke-Walk Basin DeepReview ($fixed + '-DeepWade' + $clips)
    Invoke-Walk Drain Ferry ($fixed + "-CastDrain=$([guid]::NewGuid())")
    Invoke-Walk Gauge DeepReview ($fixed + '-DeepSluices' + "-CastGauge=$([guid]::NewGuid())" + "-CastTowGate=$([guid]::NewGuid())")
} finally { $gpu.Dispose() }
```

For the earlier GaugeBack view only, set the Gauge eye X to 3470 instead of 3454 in DeepReviewTest.cpp before packaging. Look under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows. Encode Cast subfolders with FFmpeg from %04d.png in libx264 yuv420p at CRF 17, 19 for Drain. Expect 60 frames per tracking shot, 270 Drain, 150 per fixed observation. These are unsuitable for timing.

## Matched comparisons

Common control from 1b2bde7. The first four rows isolate #202, the remaining rows #201. Compare across each row, still with still and film with film. The Deep still and movie surveys have different dwell times. Ferry keeps the second stop after retry for the stills and the first Drain sequence. The additional observations below have no matching control.

| View | Control | Isolated | Combined |
| --- | --- | --- | --- |
| Basin | [View](../202/Before/Basin.jpg) [Film](../202/Before/Basin.mp4) | [View](../202/After/Basin.jpg) [Film](../202/After/Basin.mp4) | [View](Basin.jpg) [Film](Basin.mp4) |
| Wade | [View](../202/Before/Wade.jpg) [Film](../202/Before/Wade.mp4) | [View](../202/After/Wade.jpg) [Film](../202/After/Wade.mp4) | [View](Wade.jpg) [Film](Wade.mp4) |
| Bridge | [View](../202/Before/Bridge.jpg) [Film](../202/Before/Bridge.mp4) | [View](../202/After/Bridge.jpg) [Film](../202/After/Bridge.mp4) | [View](Bridge.jpg) [Film](Bridge.mp4) |
| Cistern | [View](../202/Before/Cistern.jpg) [Film](../202/Before/Cistern.mp4) | [View](../202/After/Cistern.jpg) [Film](../202/After/Cistern.mp4) | [View](Cistern.jpg) [Film](Cistern.mp4) |
| Lock | [View](../201/Before/Lock.jpg) [Film](../201/Before/Lock.mp4) | [View](../201/After/Lock.jpg) [Film](../201/After/Lock.mp4) · [Pool only](../202/After/Lock.jpg) | [View](Lock.jpg) [Film](Lock.mp4) |
| Ferry | [View](../201/Before/Ferry.jpg) [Film](../201/Before/Ferry.mp4) | [View](../201/After/Ferry.jpg) [Film](../201/After/Ferry.mp4) | [View](Ferry.jpg) [Film](Ferry.mp4) |
| Stern | [View](../201/Before/Stern.jpg) [Film](../201/Before/Stern.mp4) | [View](../201/After/Stern.jpg) [Film](../201/After/Stern.mp4) | [View](Stern.jpg) [Film](Stern.mp4) |
| FrontHigh | [View](../201/Before/FrontHigh.jpg) | [View](../201/After/FrontHigh.jpg) | [View](FrontHigh.jpg) |
| FrontLow | [View](../201/Before/FrontLow.jpg) | [View](../201/After/FrontLow.jpg) | [View](FrontLow.jpg) |
| BackHigh | [View](../201/Before/BackHigh.jpg) | [View](../201/After/BackHigh.jpg) | [View](BackHigh.jpg) |
| BackLow | [View](../201/Before/BackLow.jpg) | [View](../201/After/BackLow.jpg) | [View](BackLow.jpg) |
| NearHigh | [View](../201/Before/NearHigh.jpg) | [View](../201/After/NearHigh.jpg) | [View](NearHigh.jpg) |
| FarLow | [View](../201/Before/FarLow.jpg) | [View](../201/After/FarLow.jpg) | [View](FarLow.jpg) |
| Joint | [View](../201/Before/Joint.jpg) | [View](../201/After/Joint.jpg) | [View](Joint.jpg) |
| High | [View](../201/Before/High.jpg) | [View](../201/After/High.jpg) | [View](High.jpg) |
| Middle | [View](../201/Before/Middle.jpg) | [View](../201/After/Middle.jpg) | [View](Middle.jpg) |
| Low | [View](../201/Before/Low.jpg) | [View](../201/After/Low.jpg) | [View](Low.jpg) |
| Towpath | [View](../201/Before/Towpath.jpg) | [View](../201/After/Towpath.jpg) | [View](Towpath.jpg) |
| Drain | [Film](../201/Before/Drain.mp4) | [Film](../201/After/Drain.mp4) | [Film](Drain.mp4) |

## Fixed observations

[Gauge at the rail](Gauge.mp4) · [16 cm farther back](GaugeBack.mp4) · [Towpath gate](TowGate.mp4)

[DeepReview](../../../Source/HollowVault/DeepReviewTest.cpp) resets the lock high for each stationary view. It starts the intake after frame 15 and the outfall after frame 75 via [Work](../../../Source/HollowVault/VaultFloodedLock.cpp). The water surface should go from −4 cm to −48 cm and then −121 cm. The gate should rise only on the second drop, clearing 267 cm over roughly 1.11 s. This bypasses interaction, so retain [Ferry](../../../Source/HollowVault/FerryTest.cpp) to check the prompts, operation order, movement and retry.

The gate stays down through the first drop. The second reveals the warm landing under the moving boards and leaves the whole opening clear. The bright spot on the left drops with the water. On the bank at X 3470 the first and second bands separate but the rail masks the third. The dark timber merges into the wall. At X 3454, the limit used for the contact test, all three bands emerge in sequence. This is an existing sightline problem. The top two bands are dim even when clear of the iron. Keep the wheel feedback. Try more contrast on the gauge before changing shared lighting.

## Rebuild comparison

All 28 Deep still poses matched the control and pool trial, all 27 shared poses matched the lock trial. All 420 Deep motion and 270 Drain frame records matched the control by index, position, rotation and FOV. The 60 Lock and 240 pool trial motion records and 270 isolated Drain frames matched too. Compare against the corrected #201 Ferry control. Its discarded predecessor shows the outfall wheel at Low. No direct shader clock measurement or pose log for the Ferry stills. Those match by fixed step and inspection.

Full-frame PSNR in dB against the combined rebuild, using FFmpeg planar RGB on original PNGs and encoded clips, averaged over all movie frames. Higher means closer. The same unchanged dry scene can vary between captures. Use these numbers to detect large rebuild differences, not to grade art.

| Frame or clip | Control | Lock only | Pool only |
| --- | ---: | ---: | ---: |
| Lock still | 23.56 | 51.25 | 23.58 |
| Lock film | 21.44 | 42.64 | — |
| FrontHigh | 24.31 | 78.07 | — |
| BackLow | 28.15 | 65.30 | — |
| High | 27.54 | 68.28 | — |
| Middle | 25.24 | Identical pixels | — |
| Low | 27.21 | 62.17 | — |
| Towpath | 30.26 | 66.69 | — |
| Drain | 30.06 | 42.77 | — |
| Basin still | 39.60 | 39.20 | 48.49 |
| Basin film | 38.87 | — | 42.57 |
| Wade still | 33.76 | — | 50.88 |
| Wade film | 31.03 | — | 43.00 |
| Bridge film | 41.97 | — | 42.06 |
| Stern still | 57.00 | 50.89 | — |

## Review

[Separate first grades and blind review](../204/README.md) for the source trials. VLT-14 provisional Q3 for supported braces, distinct fasteners and grain. The reviewer preferred all ten revised views, including five sampled frames per film, with no gauge gain seen on return or during the drain. FX-02 provisional Q3 at Wade for a smaller, rounder glint and readable steps. Both pool stills and both sampled films preferred, Bridge, Cistern and Lock tied. Combined evidence was seen with identities known. No second blind test here.

- VLT-14 provisional Q3 P3. Both frames lose the striped appearance of the near post. In Joint the raised centre and small heads clear the grain. The entrance brace is very bright in FrontHigh and the gauge is hard to pick out at Middle. The far post still reads at low water on return.
- FX-02 provisional Q3 P3 at the pool. In Wade the broad square becomes separated bright streaks. In Basin the parallel bars near the right edge break up. The riser and submerged blocks remain visible. The moving lock uses the original material throughout, including the sides. Two sharp bright spots remain at Towpath. No quality gain claimed there.
- SCN-05 holds Q3 P3. The dark bell and bright opening separate on arrival. The parapet leads to the warm door without a new wet sheen. The shore view retains the lit stern ribs. The stern sightline along the deck stays clear with blur towards the edges. No reason found to revise the room or lighting for this combination. VLT-02 and VLT-09 hold Q3.

Packaged HollowVault.Cistern passed after the last camera adjustment. Packaged HollowVault.Ferry passed with and without inspection, including barred access, wrong order, both wheel prompts, the blocked gate, descent, Tor and roll, shortcut both ways, death, restored inventory and second crossing. Low inspection follows the second return. This confirms passage with the original blockers, not that every bevel matches collision. Manual play and normal-speed human review remain unverified. Use the [batch record](../204/README.md) for combined timing and final acceptance.

## Effort

Started 10:49 UTC. Estimated active agent time. Machine time overlaps it. No human time measured, purchases, quotes, recurring fees, new references or outside assets. Service cost unknown. Count isolated trials, independent ratings and final timing separately.

| Attempt | Active minutes | Machine time and result |
| --- | ---: | --- |
| Reproduce both assets and compare exports | 1.5 | About 45 s of imports. All mapped faces and HLSL matched. |
| Clean package | 0.5 | About 1 min to expose C4459 in the unity build. Renamed the shadowing inspection array. |
| Check missing observation | 1 | About 3 min to rebuild and pass Ferry. About 35 s GPU queue and 40 s to verify the survey produced no Gauge frames. |
| Fixed views and combined test | 2 | About 2 min to package. About 35 s GPU queue and 7.5 min for five captures. No gameplay or art change. |
| Compare and record | 4 | About 1 min for encoding, image comparisons and sampled film frames. |
| Expose the third mark | 1 | About 1.5 min to repackage, 5.4 min in the GPU queue and 40 s to repeat both views. Retain both gauge angles and the first gate film. |
