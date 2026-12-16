# Reading the lock · #219

Codex · 16 December 2026 · 19:15 UTC · [#219](https://github.com/barnabyg/fierceRPG/issues/219) · [VLT-14](../../asset-register.md#assessment-history) I3 Q2 provisional P2 → Q4 target. SCN-05 I4 Q3 P3.

At X 3470 the lower stripe disappears behind the rail. Moving 16 cm closer reveals it, but even the top two look dim [in the last package](../../art192/203/README.md#fixed-observations). Extend [the existing joinery](../../art192/201/README.md) and use its references and licences. Retain the dark wet foot, restrained reflections and pinned supports. Compare local metal and wood contrast before opening any sightline. Reject lost marks at either original eye, floating iron, glare or lost wheel access. Preserve the heights, gate, blockers, water and lighting. Reserve Towpath for review. Require p95 ≤ 16.67 ms per segment in each of three uncapped 1440p Epic passes, including live drain.

## Play

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows), PowerShell 7 and Unreal 5.9 run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Ferry -HoundRoom -Launch
```

[Cross Bell Cistern](../../cistern.md#the-fight-and-the-checkpoint) and clear the crab. From each side of the winding drum, look up at the braces and bearing pins. Look across the rail towards the gauge. Step back a little and watch the waterline. Try the outfall first, then shut the intake. Expect the middle mark to emerge while the gate stays shut. Open the outfall. The lowest mark should emerge and the gate should clear the stairs. Walk through, turn back towards the lock, then [retry the crossing](../../art192/204/Play.md).

## Packaged observations

Control from 55d4deb plus one fixed observation in [DeepReview](../../../Source/HollowVault/DeepReviewTest.cpp). For each package follow [#203 capture](../../art192/203/README.md#capture) with `"-CastGaugeBack=$([guid]::NewGuid())"` added to the Gauge arguments. This restores the 3470 eye with the original aim in the same pass as 3454. All three observations start high. No survey or timing camera changes. DX12 Epic, 100%, TAA, fixed 60 Hz. 1280 × 720, 30 fps for motion, 2560 × 1440 downsampled to 1520 wide for Ferry inspection. Treat the fixed observations as visual checks only. The Ferry scenario uses the actual interaction path.

| View | Original | Contrast only | Gauge and rail |
| --- | --- | --- | --- |
| Gauge | [Control](Control/Gauge.mp4) | [Contrast](Contrast/Gauge.mp4) | [GaugeOnly](GaugeOnly/Gauge.mp4) |
| GaugeBack | [Control](Control/GaugeBack.mp4) | [Contrast](Contrast/GaugeBack.mp4) | [GaugeOnly](GaugeOnly/GaugeBack.mp4) |
| TowGate | [Control](Control/TowGate.mp4) | [Contrast](Contrast/TowGate.mp4) | [GaugeOnly](GaugeOnly/TowGate.mp4) |
| Drain | [Control](Control/Drain.mp4) | — | [GaugeOnly](GaugeOnly/Drain.mp4) |
| Lock | [Control](../220/Control/Lock.mp4) | — | [GaugeOnly](GaugeOnly/Lock.mp4) |
| Stern | [Control](../220/Control/Stern.mp4) | — | [GaugeOnly](GaugeOnly/Stern.mp4) |
| FrontHigh | [Control](Control/FrontHigh.jpg) | — | [GaugeOnly](GaugeOnly/FrontHigh.jpg) |
| BackHigh | [Control](Control/BackHigh.jpg) | — | [GaugeOnly](GaugeOnly/BackHigh.jpg) |
| FrontLow | [Control](Control/FrontLow.jpg) | — | [GaugeOnly](GaugeOnly/FrontLow.jpg) |
| BackLow | [Control](Control/BackLow.jpg) | — | [GaugeOnly](GaugeOnly/BackLow.jpg) |
| NearHigh | [Control](Control/NearHigh.jpg) | — | [GaugeOnly](GaugeOnly/NearHigh.jpg) |
| Joint | [Control](Control/Joint.jpg) | — | [GaugeOnly](GaugeOnly/Joint.jpg) |
| Middle | [Control](Control/Middle.jpg) | — | [GaugeOnly](GaugeOnly/Middle.jpg) |
| Low | [Control](Control/Low.jpg) | — | [GaugeOnly](GaugeOnly/Low.jpg) |
| Towpath | [Control](Control/Towpath.jpg) | — | [GaugeOnly](GaugeOnly/Towpath.jpg) |

Count **exposed horizontal bands**. A muted stripe seen through the water or the two narrow returns above a hidden face do not count. Sample frames 0010, 0065, 0095 and 0140, respectively high, middle, second drop and drained. The water surface sits at −4, −48 and −121 cm when stationary. The gate should stay down until the second drop.

| Trial | X 3454 | X 3470 |
| --- | --- | --- |
| Original | 1 / 2 / 3 / 3 | 1 / 2 / 2 / 2 |
| Contrast only | 1 / 2 / 3 / 3 | 1 / 2 / 2 / 2 |
| Gauge and rail | 1 / 2 / 3 / 3 | 1 / 2 / 3 / 3 |

### Why change the rail

The control shows pale vertical streaks against a near-black post. The local trial replaces that post with the [ferry timber projection](../../../Scripts/Ferry.py) and wraps it in bevelled brass, with a lighter upper lip. The finish adds a small constant colour contribution (0.04 × tint) in shade. This also reveals the location of the submerged bands through the water. Their faces brighten as the water passes. Check for premature cues in play.

In the original PNGs at frame 0140, average FFmpeg grey level across x 622–657 at X 3454 rose from 18 to 148, 12 to 139 and 8 to 135 on the three bands (y 321, 384, 435). The timber 12 pixels below each went from 9, 4, 1 to 61, 35, 23. At X 3470, the bottom centre (y 432) still measured 7 in both builds. The near-black iron crosses the brass face. No colour treatment there will clear it.

[Lower just that span](../../../Scripts/CarveLock.py) from centre z 108 to 95 cm with a 40 cm return on either side of the 140 cm dropped section. The continuous bar returns to both original pins. Keep the blocker in its old position, 13 cm above the visible middle at the deepest bend. The bottom bar and upper handrail do not move. This is a local solution for the two views. Check wider approaches separately.

## Rebuild

In a disposable checkout with the play prerequisites and Blender 5.2.2 LTS on PATH run twice from the root

```powershell
pwsh -File Scripts/BuildLock.ps1
```

[Blender](../../../Scripts/CarveLock.py) uses seed 2219, centimetres, +Z up, pivot (3115, −2800, 0) and the [previous rail recipe](../../art192/201/README.md#rebuild-and-placement) centred at (3410, −3100, 0). The gauge occupies ±17 cm on X and Y, −145 to 44 cm vertically. Each 6 cm band starts at its old Z of −82, −43 or −2 cm. [Placement](../../../Source/HollowVault/VaultFerry.cpp) retains the original blocking boxes hidden. [Unreal import](../../../Scripts/ImportLock.py) adds LockGauge and M_GaugeBrass under Content/Crab and replaces LockRail. Keep the original LockIntake and LockReturn binaries after comparison. No texture, lighting, shared material or water edits.

Two fresh export and import stages agreed on bounds and [mapped faces](../../../Scripts/Village/check_grain.py) by material, vertex position and UV, including all 272 gauge faces, 9,804 rail faces and 2,572 per gantry. Compared with contrast only, 51 removed and 275 added faces all belonged to iron between 90 and 113 cm. All other surfaces matched. Bounds unchanged on the rail. This checks FBX correspondence and import bounds, without comparing normals, tint bytes or binary package identity. Same maker. Independent reconstruction and combined review remain separate.

## Verdict

Keep for combined comparison. At X 3470 the bottom band now reads 133 at y 432. All three faces clear the iron. At Middle a dim third band remains visible **under** the water. At Low the return angle cuts across the post between stripes. The reserved Towpath view shows all three from the stairs and the bends return to the pins. Two water glints remain. The front brace still catches too much light. From behind, the gold teeth separate from the dark drum. The central joint head reads against the two side pins. The Stern samples retain the warm deck and pale repairs.

Both packages passed Ferry with and without inspection. The intake prompt changes to the middle state, the outfall becomes usable and the gate clears the path to the towpath. TowGate confirms no lift on the first drop. Ferry also exercises blocked access, order, roll, shortcut and checkpoint retry. The control and gauge-only packages matched on all 28 still poses and 1,140 logged motion frame poses including Drain and the three fixed observations. No pose log for Ferry inspection stills. Contrast only passed Ferry and the three fixed observations. Review here used sampled frames with identities known. Retain provisional Q2 P2 for VLT-14 until combined review, including human checks for premature reading, independent motion assessment, rebuild and timing. No change proposed to SCN-05, SHOP-04, VLT-02 or VLT-09 from this test.

## Effort

Estimated active agent minutes, with overlapping machine waits. Human time unmeasured. Existing project resources only. No purchases, proposals or recurring charges (£0). Service cost unknown.

| Attempt | Active minutes | Machine or queue time |
| --- | ---: | --- |
| Shared controls, second eye and capture setup | 4 | 5 min packaging, 17 min queue, 8 min capture. Count this control once across #215. |
| Gauge contrast, rail fixed | 2 | 2 min build and import, 1 min queue, 1 min capture. Rejected as insufficient at X 3470. |
| Local iron bend and repeated export and import | 1.5 | 1.5 min rebuild and packaging. |
| Gauge-only checks, evidence and review | 3 | 7 min queue, 8 min capture and about 1 min encoding and comparison. |
