# VIL-17 · Hollowmere daylight

[Assessment history](../../asset-register.md#assessment-history)

Codex · 15 December 2026 · [#170](https://github.com/barnabyg/fierceRPG/issues/170) · [register](../../asset-register.md)

## Target before editing

18:29 UTC. VIL-17 and SCN-01 each I5 Q3 to Q4, 5 P2. On the [packaged Market walk](../166/Shutters.jpg) the fir at 9.8 m has no visible footing. Shade consumes the side windows and roof supports between the shuttered house and the manor. Inspect the alley from beside the tree too. Keep the cool sky, warm windows, shaded faces and layered peaks. Hold Jetty back. Protect the gate, sign, Provisions and the Vault. Check Road and Square, the shop turn and both directions on the stairs. Keep every segment p95 ≤16.67 ms in three serial profiles.

Try a short reach of existing sky fill between the houses. Keep the road lights, exposure, atmosphere, collisions and prompts fixed. Current design defines the palette. No concept generation or new rights needed.

## Packaged control and reproduction

Base 8d17886 with the optional [Market close pass](../../../Source/HollowVault/MarketTest.cpp). Development, D3D12, Epic, 2560 × 1440 at 100%, 90° FOV and one second to settle. Compare the HUD frames scaled to 1440 × 810. Shutters at (−3456.595, 557.405, 455.15) cm matches #166. Moving another 8.98 m between the manor and log cart keeps eye height fixed. At 1.47 m horizontal distance [root contact](BeforeFirBase.jpg) is visible. The [wall under the canopy](BeforeEaves.jpg) still disappears. At the [cart](BeforeShutters.jpg) both vanish together. Compare shaded bark and fine branch separation against the coordinator's [Medieval Dynasty notes](../references.md).

Rebuild with PowerShell 7 and the [Unreal 5.9 Windows prerequisites](../../../README.md) from the repository root. The single command also launches a manual test.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.SunArch -Launch
```

Walk towards the well. Turn right before the log cart, pass between the cart and blue shutters, look down beside the trunk then up to the rafters. Look back towards the shop. Expect bark against a dim wall, roots meeting grass and no glare as the sky comes back into view. Talk to Bryn, open Provisions, trade with Halvar, return through the gate and climb back. Look for lost prompts, blown highlights or a hitch on each turn.

For the optional automated check after packaging, close the game and run from the same root. Find the three stills in Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows and the four second sequence under Cast in the same folder.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$lock = Enter-GpuReview
try {
    $take = [guid]::NewGuid()
    Invoke-Walk Alley Market @('-JourneyViews','-UseFixedTimeStep','-FPS=60','-FirBase',"-CastAlley=$take")
} finally { $lock.Dispose() }
```

## Trial and review

1. Introduce one movable non-shadowing [sky fill](../../../Source/HollowVault/VaultVillageArt.cpp) at (−3410, 1240, 541) cm with 740 cm radius and intensity 20. Reach starts 5 m from the road centre at the nearest point. The fill cannot reach Provisions on the opposite side of the road or the sun arch. No change to haze, exposure or existing light settings. No generated assets, mesh, collision, surface placement or imports. Rebuild from C++ only. This placement uses the existing soft falloff, low specular response and zero fog contribution. The radius fits this gap alone.

| View | Control | Candidate | Self-review |
| --- | --- | --- | --- |
| Approach | [Cart](BeforeShutters.jpg) | [Cart](Shutters.jpg) | The roof braces and side shutters separate from the wall. The trunk now reaches dim ground. Beyond it a patch against the rock remains black. |
| Low | [Base](BeforeFirBase.jpg) | [Base](FirBase.jpg) | Shaded bark gains ridges and the stone course behind it appears. The ground shadow becomes weaker and exposes broad flat moss. Root toes are angular. |
| High | [Wall](BeforeEaves.jpg) | [Wall](Eaves.jpg) | The vertical beam and plaster are legible through shade. A thin branch from the left looks like a flat blade. |

All three logged poses match to the recorded precision. The candidate uses forward movement facing the tree on the second leg to capture the walk, the control used a strafe. Both start from the same packaged lane. The baseline build used 8d17886, the trial e07783b with documentation only between them, before the #179 Vault changes.

[Alley walk](Alley.mp4) follows the tree for four seconds of play at 30 fps from a fixed 60 Hz run. The camera advances 8.98 m, reaching 2.8 m/s. In twelve samples the tree clears the cart and remains distinct against the rock until it passes out of frame. The empty ground between houses and black wedges at the bank become conspicuous. Sampling cannot establish continuous shimmer or performance.

The coordinator judged Shutters Q3 against the [gameplay reference](../references.md). Plaster, shutters and the trunk read separately. Near the tree the ground is bright without a clear contact shadow. The strongly patterned angular roots lack the smaller plants and broken light of the reference. Retain provisionally. The coordinator had seen #166. Independent grading by a fresh reviewer, randomised preference, human play, lower quality levels and serial integrated performance are open. No Q4 claim.

## Other placements

Packaged SunArch passed before and after. Journey (HollowVault.Camp with -Journey and -JourneyViews) passed including shop and sun arch prompts, smithy and return. [Road](Road.jpg) retains the teal sign and bronze gate beneath two layers of peaks. [Square](Square.jpg) crops the sign but leaves a clear lane between stalls. The [return](Home.jpg) shows distinct crowns and a pale ridge behind the forge. [Bryn's eyes](BrynGreeting.jpg) remain visible under the cap and the [door prompt](Doorway.jpg) reads against the interior. The seal is clear on [descent](Descent.jpg). The [climb](Climb.jpg) retains the lantern and anvil sign through a very bright opening. [Arrival](Arrival.jpg) shows warm arches in the previous Vault lighting. Recheck in the combined build after [#179](../179/README.md).

Market passed including shop door, conversation and trade focus. The reserved [Jetty](Jetty.jpg) reads as a supported upper floor against layered firs with the left trunk grounded. [RowBack](RowBack.jpg) still has near foliage obscuring the stall. [Scale](Scale.jpg) keeps the trade prompt distinct. [Goods](Goods.jpg) shows a fir spray through the left shelving even before the [sack change](../176/Goods.jpg). Flagged for the coordinator to correct at integration. Retain the alley light for this placement only. VIL-17, VIL-02, VIL-05 and SCN-01 hold provisional Q3 P2. Check contact shadow, the bank and shelf clearance on the combined walk.

Approximate agent effort in minutes from local timestamps. Brief and source review 1.5, close walk 1, light 0.5, forward recording adjustment 0.5, capture setup 1, visual review and documentation 3. No second placement, reimport or human intervention. Machine time overlaps active effort. Initial build and SunArch ~4 min, trial ~3.7 min, GPU queue ~5.3 min total, two close passes ~0.6 min, film ~1.2 min, Journey ~1.7 min, Market ~1.3 min. No purchases or recurring commitments, service charges unknown. Combined timing and review counted separately.
