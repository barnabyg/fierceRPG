# VIL-02 · Distant fir · 16 December 2026

Codex · [#207](https://github.com/barnabyg/fierceRPG/issues/207) · [register](../../asset-register.md) · importance 5, Q2 provisional → Q4 goal, score 10 P1. Effort starts 13:55 London. Shared setup, human play and final profiles belong to [#206](https://github.com/barnabyg/fierceRPG/issues/206).

## Prediction and test

Use the [original RowBack](../../art192/196/OldRowBack.jpg) as a shape reference. The pale roadside Fir at (−4240, 510, 290) cm stands about 24 m from the camera, in front of the gable right of the striped awning. Its upper branches appear disconnected in [Mixed](../../art192/196/Mixed/RowBack.jpg). Restore overlapping fans on the top four whorls from 845 cm up. Expect short shoulders stepping down from the 1048 cm tip with less exposed stem. Retain the ten lower folded whorls, Spire at Shutters, Mantle beside the stalls, continuous bark, short roots, placements, collision and daylight. Adapt our [existing generator](../../../Scripts/Village/valley.py) to isolate that one variable. A new species, study or purchase would change the comparison. No external assets, new terms or spend.

Test packaged Journey and Market, approaching and returning. Look for a readable taper at RowBack, a distinct outline at Shutters, unobstructed signs and stalls and stable edges in motion against plaster and sky. Reserve Home for regression. Revert an unresolved trade-off. [Performance gate](../../art192/204/Timing.md) requires p95 ≤ 16.67 ms per segment on each of three serial runs per walk on quiet hardware.

## Manual visit

From the repository root with [Windows build prerequisites](../../../README.md), PowerShell 7 and Unreal 5.9, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk past the pale fir towards the stalls, turn to face the tree between them, then walk back. Strafe beside the shutters and turn quickly at the gate. Expect a narrowing crown against the gable, clear signs and stall openings, no flashing edges or blocked paths.

## Packaged control

Fresh 850fb3f, Windows Development D3D12 Epic 2560 × 1440 at 100%, 60 Hz fixed step with one second settle, unmodified daylight and HUD. At 13:59 in RowBack the pale leader in front of the gable is reduced to a thin stem with two isolated sprays above the first substantial cluster. The darker fir behind the roof is a separate silhouette. Fail on taper before editing.

## Reproduce

Use [the fir recipe](../../art165/166/README.md#build-and-repeat) from the root with Blender 5.2.2 on PATH. The regular Fir uses seed 731. For trial one only, set folded_levels to 10 and leave leader_spread at 1. Trial two restores folded_levels to 14 and uses leader_spread 1.45 on the five high whorls at 783, 845, 903, 952 and 994 cm. Above 945 cm the multiplier falls linearly towards 1 at 1030 cm. Both trials preserve the seed stream. Centimetres, +Z up, ground origin, FBX mirrors Y. Use the existing Bark and Needles slots. Leave the other twenty meshes and all textures in staging. The [107 sites](../../../Source/HollowVault/VaultVillageArt.cpp) include [27 regular Firs](../../art192/196/README.md#retained-imports), with both roadside sites at X = −4240. This change is shared. No new placements or collision edits.

```powershell
. ./Scripts/Scenery.ps1
$dir = (Resolve-Path ./Scripts/Village).Path
foreach ($name in 'Leader','Repeat') {
    Invoke-SceneryBuild -Name $name -Dependencies Vault,Camp -Packages 'Village/Fir.uasset' -ExportScript "$dir/village.py" -ImportScript "$dir/import_village.py"
}
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -JourneyPreview
pwsh -File ./Scripts/ReviewMarket.ps1 -Preview
```

### First trial checks

From this clean 850fb3f worktree, export the baseline before editing. Repeat the trial in two empty staging projects. [check_grain.py](../../../Scripts/Village/check_grain.py) matched all 21 trial FBXs by material, corner position and UV across repeats. Needles.png matched in all three exports. The 20 other meshes match the baseline including UVs.

On Fir the surface counter drops from 4,403 to 4,151 faces. Intersecting by material and corner positions gives 3,647 common faces, still 3,647 with UVs. The lowest changed point rises from 782.16 to 807.44 cm. The 299.51 cm maximum radius holds. Both Unreal imports report identical bounds from (−259.70, −269.32, −46) to (282.62, 252.27, 1048) cm. Import assigns materials by slot as before. Only Content/Village/Fir.uasset from the repeat enters the package. No independent reload of slots or byte comparison of Unreal packages. No new textures or draw slots. The 252 removed quads per tree save 13,608 full-detail triangles before culling over 27 sites. Masked overdraw can still change.

## Second prediction

The first trial loses RowBack in the independent comparison. The darker tree now breaks into horizontal bars and the pale tree still has too much exposed trunk. [Control at native scale](Control.png) · [fan trial](Fans.png). Restore all fourteen folded whorls. Let the upper five grow 45% longer, easing back towards the tip, with the original spacing and colours. Expect deeper foliage on the pale leader without the dark tree losing its clustered top. Recheck height.

**Independent assessment before the first comparison.** The coordinator rated VIL-02 Q2. Shutters Q3 for taper against the sky. The upper third at RowBack is still sparse against the gable and lower boughs look like paddles or sheets. The route stays clear. Randomised pairs then favoured control A at RowBack for its clustered skyline. The reviewer initially saw no difference on the pale leader. In the native crop they found minor changes but both versions too sparse. Shutters tied. Reject the overlapping fans.

**Second trial checks.** Two new exports matched all 21 FBXs and Needles.png, with all 20 neighbours and Needles.png unchanged from control. The 4,403 faces on Fir include 3,395 shared with control by geometry and material, exactly the same count including UVs. The longer tips reach down to 620.53 cm, previously 661.74 cm on the affected faces. Both imports retain the bounds above and the radius remains 299.51 cm. Same topology, materials, placement and collision. Repack from 592fca9 after integrating [Bryn’s hands](../211/README.md), the only additional runtime change.

Both trials use the existing [Market](../../../Scripts/ReviewMarket.ps1) and [Journey](../../../Scripts/ReviewJourney.ps1) capture settings. To include the four-second oblique turn at the striped stall, use [Invoke-Walk](../../../Scripts/ReviewVault.ps1) with Market and a fresh GUID for -CastRowPan alongside -UseFixedTimeStep -FPS=60 -JourneyViews. The shared motion control ran separately without still requests. Check all 120 logged camera poses before comparing. This pan covers the wall, stall and nearby foliage. It turns away from the RowBack mark. A matched turn through the distant leader and a free strafe remain unverified.

## Packaged decision

The independent coordinator first rated the [second leader](Spread.png) Q3 provisionally. The green crown steps into the tip with visible gaps. A bright spike sits over the gable. Shutters also rated Q3. Flat foreground boughs keep the family at Q2. In randomised comparisons the reviewer chose B, the revision, for the fuller crown against the gable, and tied Shutters. Each pair drew its own order. This reviewer also saw the first trial. No fresh independent professional comparison or uninterrupted playback assessment here.

| View | 850fb3f | Second trial | Maker observations |
| --- | --- | --- | --- |
| RowBack | [Control](BeforeRowBack.jpg) | [Spread](RowBack.jpg) | A wider middle connects the upper sprays against the plaster. The pale tip still lines up with the gable. |
| Shutters | [Control](BeforeShutters.jpg) | [Spread](Shutters.jpg) | Openings remain between the near Spire and the layered trees behind it. |
| Oblique turn | [Control](BeforeRowPan.mp4) | [Spread](RowPan.mp4) | At 0.5, 1.5, 2.5 and 3.5 s the stall, shutter and sky stay clear. The near skirt still reads as flat. All 120 camera records match. Sampling cannot rule out flicker. |
| SCN-01 | [Road](BeforeRoad.jpg) · [Square](BeforeSquare.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | The road and striped awning stay clear. Trees crowd the ridge above the gate. |
| Return | [Home](BeforeHome.jpg) · [FarRoof](BeforeFarRoof.jpg) | [Home](Home.jpg) · [FarRoof](FarRoof.jpg) | Both signs remain readable at the reserved Home. FarRoof shows thicker tops but broad triangular edges next to the roof. |
| SCN-02 | [Greeting](BeforeBrynGreeting.jpg) | [Greeting](BrynGreeting.jpg) | No foliage intrudes behind Bryn. Her hands differ as expected from #211. |
| SCN-03 | [Goods](BeforeGoods.jpg) | [Goods](Goods.jpg) | Shelves and sacks stay clear. |

Both packages passed both Route tests, Market with RowPan and Camp with Journey. For the second trial all 19 Market and 24 Journey camera records matched control, including the lens and settle. Ruff format, lint and mypy passed on valley.py. Keep the second trial for the next near test. Visual goal partial, automated play met, manual play and performance unverified here. Reproduction met for the maker only. No higher grade for the family, VIL-09 or SCN-01–03. Check the bright tip, lower planes and all shared sites under final lighting.

The reviewer graded Home Q3 for readable skylines with a cluster in the centre. Home, Square and Road tied on depth and landmarks. FarRoof slightly favoured A, the control, for more sky between the central crowns at preview size. In total the second trial won one, tied four and lost one narrowly. The stronger taper at the designated RowBack mark and preserved near silhouette justify the near trial. The reduced gap at FarRoof limits wider reuse. Recheck the gap before rollout.

**Effort estimate, 13:55–14:34 London.** About 39 minutes elapsed. Estimate 2 agent minutes of setup and diagnosis, 2 on the rejected fans, 1.5 on the revised shape and checks, 3.5 on review and documentation. No placement work. The remaining 30 minutes are build, capture and queue waits after overlap, including about 13 waiting for exclusive GPU use. Count the shared control, independent coordinator time and integrated timings once under #206. No human time, purchases, renewal or other new commitment here. Service costs unknown.
