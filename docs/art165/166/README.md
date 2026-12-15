# VIL-02 · Fir trees · 15 December 2026

Codex · [#166](https://github.com/barnabyg/fierceRPG/issues/166) · [register](../../asset-register.md) · Hollowmere approach, square and ridge.

## Brief

17:46 local start. Base e7c97ec. VIL-02 importance 5, Q2 to Q4, P1 (10). SCN-01 Q3 to Q4, P2 (5). In the [packaged approach](../../journey-final/Clean-Road.jpg), even the sky between neighbouring spires repeats. In [Shutters](../../market/Shutters.jpg), the nearest branches merge into the eaves. Refresh both controls in the combined review. Hold Home back. Retain the gate, sign, stalls, route, lights and the seven collision proxies. Check the closest trunk by the road and pass the wagon in motion. No new recurring hitch. Every segment p95 ≤16.67 ms in each of three uncapped 1440p Epic profiles under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

Adapt the existing original 10.3 m fir. Keep the cutout and Camp pine bark. Break the dense outline with uneven whorls, exposed trunk between sprays, heavy lower growth, thin leaders and a few pruned stubs. Existing design settles species and palette. A stock collection would add a new dependency without testing spacing. No generated reference, purchase or new rights required. Compare with professional play before promotion.
## Build and repeat

From the repository root in PowerShell 7 with Blender 5.2.2 on PATH and Unreal 5.9 installed, export the village and copy back only the changed meshes. The disposable project also regenerates shared materials and neighbours. Leave those in Saved.

```powershell
. ./Scripts/Scenery.ps1
$dir=(Resolve-Path ./Scripts/Village).Path
Invoke-SceneryBuild -Name Firs -Dependencies Vault,Camp -Packages 'Village/Fir*.uasset' -ExportScript "$dir/village.py" -ImportScript "$dir/import_village.py"
```

[Source](../../../Scripts/Village/valley.py) in cm, +Z up, ground pivot. The shared village exporter mirrors Y for FBX. The seed controls number, azimuth and reach of branches. Heights set the negative space. Keep the final whorl below 1043 cm to allow ±17 cm of jitter. Slots use M_Bark and M_Needles in /Game/Village. [Placement](../../../Source/HollowVault/VaultVillageArt.cpp) keeps the existing yaw and scale draws and separate collision. The branch material never blocks the player.

### Trials

| Attempt | Prediction | Result and decision |
| --- | --- | --- |
| 1 · fir seed 731 | Local random stream preserves the valley while the canopy opens. | The [surface check](../../../Scripts/Village/check_grain.py) caught 6,316 changed Greengrocer faces. More woody limbs used more shared UV offsets. Revise before import. |
| 2 · UV sequence | Restore the state after the former 46 bark solids. | Compared e7c97ec and corrected Blender exports with Fir excluded. All 594,228 mapped faces of 18 neighbours matched including material, corner position and UV. Needles.png matched byte for byte. |
| 3 · [Road](TrialRoad.jpg) and [Shutters](TrialShutters.jpg) | One crown at all existing placements should open gaps without weakening the approach. | The integration reviewer saw clear gaps and rated Road Q3 at this distance. The sign and gate read. The top stem stood bare. Straight limbs looked like paddles on the left. Near Shutters the right needles held up but mid-height sprays made spikes edge-on. Revise. |
| 4 · Lower skirts | Add two profiles, fold spray tips and grow a short upright leader. | Unreal bounds showed the broad tree reached 89 cm below its pivot, 42 cm deeper than the root. Lift the lowest fans. |
| 5 · Clearance | Limit slope by height and maximum reach. | All three imports now span −46.97 to 1048 cm. Actual terrain contact remains a play check. |

## Play

From the root with [Windows build prerequisites](../../../README.md) installed, use PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk towards the sun gate with the HUD on. Read the Provisions sign, turn right at the wagon and approach the trunk behind the shuttered house. Branches should separate against the sky and remain attached as you pass. Return towards the opposite ridge. Watch for flashing edges, repeated outlines, snagging on foliage and limbs hiding the stalls.

## Controls

The refreshed packaged Road control at e7c97ec uses (−4000, 0, 455.15) cm looking down +X. Shutters uses (−3456.595, 557.405, 455.15) cm with pitch 5.566° and yaw 54.504°. Both use FOV 90°, 1 s settle, D3D12 Epic 2560 × 1440 at 100% on RTX 3090, Ryzen 5 7600. Compare the ridge tens of metres away at Road and the fir about 9.8 m away to the right of the wagon at Shutters. Neither establishes bark quality at arm’s length.

## Packaged evidence

| View | Control | Candidate |
| --- | --- | --- |
| Road | [Earlier](OldRoad.jpg) | [Varied crowns](Road.jpg) |
| Shutters | [Earlier](OldShutters.jpg) | [Varied crowns](Shutters.jpg) |
| Home, withheld until review | [Earlier](OldHome.jpg) | [Varied crowns](Home.jpg) |

Candidate built on 14b73dc including the Provisions light. Review JPEGs scaled to 1440 × 810. Road and Shutters match the control settings. Home matches the original return pose at (−1504.823, −7.385, 454.976) cm looking down −X. Both the chapel and direct route tests passed on both builds. The single-crown packaged RidgePan swept over the shop sign. In samples 0, 35, 70 and 119 of 120, the lettering stayed legible with light visible between the treetops. This sampled turn cannot establish continuous stability. Final population motion and clean timings belong to the combined review.

The first-crown [single Market walk](Trial.csv) returned p95 8.61–9.50 ms. Row hit 45.72 ms and 1838 MiB peak compared with 15.12 ms and 1318 MiB on the [first historical walk](../../equipment/refinement/Market.csv). The extra memory was transient, falling to 1402 MiB the next segment. The log recorded audio starvation during Row under concurrent CPU verification. This confounds the comparison. Repeat without concurrent tests before attributing the spike or accepting performance.

## Reproduction

The original open crown uses seed 731, the low broad mantle 418 and the narrow high skirt 927. A separate runtime stream chooses among them at 107 existing sites. Keep only Fir, FirMantle and FirSpire in Content/Village. The three meshes use two slots each and share the same textures. A second export in a fresh folder matched 2,311, 2,887 and 2,863 mapped faces respectively and all 18 neighbouring meshes via check_grain.py. The needle PNG matched byte for byte. A second import into an empty staging project reported the same bounds for all three. Repeated by the maker in the same worktree. Independent reproduction and a packaged comparison after reimport remain open.

## Decision

Retain the candidate for combined review. VIL-02 provisionally Q3, 5 P2. SCN-01 holds Q3, 5 P2. The integration reviewer saw convincing variation at Road and Shutters and clear signs and windows. On the right at Shutters the upper edges still look like straight spikes. Deep shade hides the trunk base and makes the tree appear suspended. Check base visibility in [#170](https://github.com/barnabyg/fierceRPG/issues/170). At Home the more open crowns separate the ridge from the dark barrier across the road. The forge and shop signs still draw the eye first in my review.

Playability passed on automated routes. Manual movement, bark at touching distance, full-speed shimmer, independent reference grading and randomised comparison remain unverified. The integration reviewer had seen the trial. Rebuild passed for these sources and placements only. Performance remains unverified pending serial profiles. See [register history](../../asset-register.md#keeping-it-current).

Approximate active agent effort in minutes, estimated from local task timestamps. Brief and control review 1.5, first generator 1.5, UV correction 0.5, two variants and folded tips 1.5, clearance correction 0.5, runtime placement 0.5, reproduction 0.5, review and documentation 3.5. About 30 minutes elapsed including shared GPU queues, build and capture waits. No human intervention or new spending. Shared setup and combined testing counted by the integration review.

## Provisions clearance

Before correction, the [Goods](../176/Goods.jpg) and [Reserved](../176/Reserved.jpg) controls show green needles crossing the sack ties and books. Repeat both packaged poses. Require an uninterrupted shelf and check BackRoof for a visible crown outside. Preserve the tree site, height, bank and random sequence.

The shop centre is at X = −2700 cm. The outer plaster face lies 450 cm towards the tree at X = −3330 cm, leaving 180 cm from the trunk axis. In Blender, reimport each FBX from the repeat build and take the largest horizontal distance of any world-space vertex from the origin. Fir, FirMantle and FirSpire reached 308.71, 360.27 and 231.78 cm. Multiplying X and Y by 0.46 limits any of them to 166 cm at any yaw. The tree at positive Y between the houses retains its ordinary scale. The unchanged collision bank may extend beyond the slimmer trunk.

On 049b4aa plus this correction, both packaged Route tests passed. Run `pwsh -File Scripts/ReviewMarket.ps1 -Preview` after packaging. All 19 poses passed at 2560 × 1440. [Goods](Goods.jpg) shows clear sack ties and uninterrupted books. [BackRoof](BackRoof.jpg) shows a slender crown separate from both buildings. The base remains lost in shade. Stills reduced to 1520 px wide. Recheck Reserved in the combined Provisions visit with `-Visit`. No grade change. Allow about 3 minutes active for measurement, placement, review and notes, with 1.5 minutes packaging and about 5 minutes waiting for and capturing Market.
