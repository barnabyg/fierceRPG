# FX-02 · Flooded Lock reflections

16 December 2026 · Codex · [#220](https://github.com/barnabyg/fierceRPG/issues/220) · [Register](../../asset-register.md#assessment-history)

I3 Q2 P2 (6), aiming for Q4. Start 19:41 UTC. Shared packaged control from #219 on 55d4deb with only the GaugeBack camera added. The water trial also includes #221 timing support. At the original gauge, [Gauge](../219/Control/Gauge.mp4) frame 75 has a solid white oval below the rail. Break it into smaller, less intense reflections through both drops. Reject an extra bright line near the bank, obscured post bands or lost submerged stone. Keep the 416 × 1570 × 8 cm slab, supports, route, collision, tint, opacity and lighting. Reserve stern return. Target ≤16.67 ms p95 in each integrated segment.

Use the existing [pool study](../../art192/202/README.md) as a reference for broken highlights. Adapt its original project material only on the lock. Keep Wade and the wet steps as unchanged controls. Review the moving slab in Unreal, where the waterline meets the walls. No new art rights or purchase needed.

## Play

From the repository root on Windows with [project prerequisites](../../../README.md#play-on-windows), UE 5.9 and PowerShell 7, run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Ferry -HoundRoom -Launch
```

[Follow the crossing](../../art192/204/Play.md). Wade and turn slowly along the wet stair, then whip back towards the dry bridge. From the intake rail pause and sidestep 16 cm. Try the outfall first (blocked), shut intake (first drop, gate shut), then open outfall (second drop, gate rises). Turn through both drops, crouch by the towpath, board, inspect the stern and return. Look for clear tread edges, small moving flecks, an unbroken bank line, visible exposed marks and distinct deck repairs. Check retry and repeat.

## Rebuild

In a disposable checkout run `pwsh -File Scripts/BuildLockWater.ps1` before the play command. [LockWater.py](../../../Scripts/LockWater.py) duplicates the tracked M_Basin in an empty Unreal project. Only [the moving slab](../../../Source/HollowVault/VaultFloodedLock.cpp) gets /Game/Cistern/M_LockWater. No seed, mesh, texture, UV, scale or pivot changes. On the flat top (geometric world normal Z > 0.5) use the pool's [wave field in cm and seconds](../../../Scripts/Basin.py) and roughness 0.26. On the sides and underside use the geometric normal and 0.19. This split depends on hard edges. Test bevels or tilted meshes separately.

Same maker, second empty project. Compared both imports using MaterialEditingLibrary to follow Normal and Roughness into their sources. Identical selector code, waves SHA-256 `42a5d0bb689d3d45a20bfb0b9d989d01225870a04320c06935c6a8c22cfaa5bb`, WorldPosition and Time, pool roughness 0.26. Both world space, two-sided translucent, linear RGB (0.014, 0.072, 0.064), opacity 0.49 and specular 0.60. Only the first cooked here. Independent recreation and combined packaging belong to #215.

## Packaged views

For the water-only take use 8ef7683 (starting art on 55d4deb plus timing) with #219's second camera, original gauge and only this material change. Timing was off for all captures. Windows Development, D3D12 Epic, TAA, 100%, fixed 60 Hz. [Deep](../../../Source/HollowVault/DeepReviewTest.cpp) with -DeepWade and -DeepStills at 2560 × 1440, plus [Ferry](../../../Source/HollowVault/FerryTest.cpp) with -CaptureCrab -InspectLock. JPEGs resized to 1520 wide. Films from separate 1280 × 720 passes at 30 fps. Use -DeepSluices for both fixed banks and gate, -DeepWade for moving shots and Ferry for Drain. Match like modes since the survey pauses change wave time.

## Results

| Matched views | Starting art | Water only |
| --- | --- | --- |
| X 3454, X 3470, gate | [Near](../219/Control/Gauge.mp4) · [Far](../219/Control/GaugeBack.mp4) · [Gate](../219/Control/TowGate.mp4) | [Near](Water/Gauge.mp4) · [Far](Water/GaugeBack.mp4) · [Gate](Water/TowGate.mp4) |
| Wheels, first and last levels | [Drain](../219/Control/Drain.mp4) · [High](Control/High.jpg) · [Middle](../219/Control/Middle.jpg) · [Low](../219/Control/Low.jpg) | [Drain](Water/Drain.mp4) · [High](Water/High.jpg) · [Middle](Water/Middle.jpg) · [Low](Water/Low.jpg) |
| Banks and return | [Front](../219/Control/FrontHigh.jpg) · [Back](../219/Control/BackHigh.jpg) · [Lock](Control/Lock.mp4) · [Towpath](../219/Control/Towpath.jpg) | [Front](Water/FrontHigh.jpg) · [Back](Water/BackHigh.jpg) · [Lock](Water/Lock.mp4) · [Towpath](Water/Towpath.jpg) |
| Wet steps and dry exit | [Wade](Control/Wade.mp4) · [Steps](Control/Basin.mp4) · [Bridge](Control/Bridge.mp4) | [Wade](Water/Wade.mp4) · [Steps](Water/Basin.mp4) · [Bridge](Water/Bridge.mp4) |
| Arrival and reserved reverse | [Ferry](Control/Ferry.mp4) · [Stern](Control/Stern.mp4) · [Wreck](Control/Wreck.jpg) | [Ferry](Water/Ferry.mp4) · [Stern](Water/Stern.mp4) · [Wreck](Water/Wreck.jpg) |

At frames 8, 31, 75, 91 and 140 (high, falling, middle, falling, drained) I distinguish 1/1/2/3/3 exposed bands near and 1/1/2/2/2 far. The far rail still hides the last. The amber reflection to the right of the post breaks into short streaks clear of the marks. No new bank seam in these samples. Gate shut through middle and rising during the second drop. At Towpath the two hard spots break into ripples. The left cluster still catches the eye and the right sometimes looks angular.

For the moving white patch under the rail, crop 500 × 300 from (760,420) on each original PNG, convert with FFmpeg format=gray and take the maximum byte across each interval. Fixed region, no tracking. This misses amber reflections at the back and is not a perceptual grade.

| Frames inclusive | 3454 control → trial | 3470 control → trial |
| --- | --- | --- |
| 0–14 | 90 → 115 | 229 → 168 |
| 15–48 | 220 → 148 | 228 → 168 |
| 49–74 | 214 → 137 | 213 → 133 |
| 75–108 | 213 → 132 | 212 → 130 |
| 109–149 | 51 → 49 | 53 → 44 |

The high view near the rail gains faint reflected light. The peak falls in both drops. Retain for combined review. No reason found to change the pool. Stone courses, riser edge, dry parapet and stern patchwork remain legible. Render variation persists even at unchanged placements (Wade raw film RGBA PSNR 51.45 dB, Stern 48.02 dB versus Lock 38.51 dB).

Packaged Cistern (-ResourceRoom), Ferry (default), Deep and Ferry inspection passed, including the retry. Known identities and sampled frames only. The live Drain looks away during operation. Fixed views fill that gap. Continuous slow and fast turns, human free play, independent grades and blind preferences, clean combined correspondence and frame budget remain for [#215](https://github.com/barnabyg/fierceRPG/issues/215). Hold FX-02 provisional Q2 P2, SCN-05, VLT-02 and VLT-09 unchanged pending review. Next check the left cluster and far rail together.

## Effort

Agent estimates in minutes, overlapping waits. Setup and control inspection 2, first lock adaptation 2, second import and package checks 2, capture setup and comparison 3, review and record 2. One candidate, no rejected variants. First import about 15 s, package about 4 min, second import about 12 s, queue after packaging about 3 min, captures 8 min 20 s, conversion and checks about 1 min. Count control capture under #219 and integration separately. No measured human time. £0 purchases, quotes or recurring commitments. Service cost unknown. Reuse of existing work has no incremental licence charge.
