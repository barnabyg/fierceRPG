# VIL-15 · Sun arch stairs

Codex · 17 Dec 2026 · #226 under #225 · d424d5c · I4 Q3 → Q4 P3

Improve the original Steps at the Hollowmere gate. Read the last tread against the landing both ways. Preserve route, headroom, light, portal and gate. Hold back the Descent view down the flight. Budget p95 ≤ 16.67 ms on every Epic 2560 × 1440 run.

## Effort

Record opened before research. No human work or purchases by this worker.

## Target

Use the [Roche Abbey steps](https://commons.wikimedia.org/wiki/File:Well_worn_steps_into_Roche_Abbey_Grounds_-_geograph.org.uk_-_561400.jpg) as a reference for concentrated wear from repeated passage. Avoid deep hollows in a playable surface. Compare the lit stair against shaded masonry using the [Skyrim underground basin notes](../../art192/204/Comparisons.md). The high camera and pool light limit that comparison. Reference only. Adapt our existing stonework and vertex-painted Paving to keep the shared finishes and complex collision. A bought mesh would need fitting, texturing and new rights.

Inspect Climb around X −580 cm toward the top landing. Reserve Descent for review. Keep the 19 rises of 15 cm, 50 cm pitch, 280 cm width, 300 cm landing height and inner pilaster faces 118.5 cm from centre. Preserve the 630 cm ceiling and capital seats at 613 cm minus 69 cm per bay.

## Trial 1 · weathering along the climb

On 17 December the coordinator's unchanged d424d5c packaged Journey Climb frame (Saved/Checks/Batch225/Before/Journey/Climb.png, Epic 2560 × 1440) showed nearly equal values across the nearest tread and riser. The pilaster beds repeat precisely. The final edge already separates against daylight. Preserve it.

The first pass retained dirt at the sides and foot of each rise, lightened the central nose and shifted the courses. Both blind reviewers preferred the original open and closed climbs (A and B). Both chose the revised descent (C), but it still read as a ramp. Revise the tread contrast and retain the pilaster work.

## Trial 2 · separate the tread from the rise

At 3a08046 the pale centre of each riser still blended into its tread. From above, the riser disappears and the next tread masks the narrow shadow beneath it. Darken the riser immediately below the rounded lip and carry the shaded area across the rear half of each tread. Expect clearer transverse edges against the irregular paving both ways. Check for distracting stripes and lost detail at the walls.

Two new exports matched after sorting triangles and normalising cyclic corner order. Compared with trial 1, only colours and colour indices changed. All 11,222 triangles, normals, UVs and material assignments held. Sample red channel values at the top tread centre (sRGB) changed from 0.78 to 0.39 on the riser 5 cm below the edge and 0.82 to 0.51 on the tread 43 cm behind the edge. The lip stayed at 1.00. These are FBX values. Packaged appearance, collision in play, motion and final grade await the combined #225 review. Allow an additional estimated 2 min agent rework and 2 min overlapping machine time.

## Rebuild

Use Blender 5.2.2 on PATH and [the Windows prerequisites](../../../README.md#play-on-windows) including UE 5.9. From the repository root in PowerShell 7 run

~~~powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Steps -Dependencies Vault,Camp -Packages 'Village/Steps.uasset' -ExportScript "$PWD/Scripts/Village/village.py" -ImportScript "$PWD/Scripts/Village/import_village.py"
~~~

[Valley](../../../Scripts/Village/valley.py) runs within the normal village sequence to preserve shared UV offsets. The new local seed 226 affects only wear and course heights. Keep course shifts within ±9 cm and joint bevels between 1.2 and 2.8 cm. World origin, X down the flight, Y across, Z up in cm. Keep only /Game/Village/Steps at its existing identity transform. The temporary Saved/Steps-* project holds sibling imports and logs.

Codex rebuilt twice. Both imports used complex collision and bounds (−1200, −330, −20) to (−140, 330, 700) cm. The upper bevel profile repeats the 1 cm two-segment cut. Hidden bottom and lateral corners are square. Steps rose from 5,028 to 11,222 triangles. Blender FBX arrays showed matching vertex positions, UVs, colours, normals and material assignments on repeat. Triangle corner indices match after cyclic rotation and sorting. All 20 sibling FBXs retained positions and UV values against the base export. Index order also varied in unrelated siblings. Unreal package hashes differ between temporary imports, which have different source paths and FBX ordering. Binary identity and repeat appearance remain unverified. Ruff format, lint and focused mypy passed after annotating a course height.

## Play

From the root with the prerequisites above run

~~~powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
~~~

Walk from Hollowmere to the sun arch, press E to open it and descend toward Runa. Turn and climb into daylight along each wall and up the middle. Expect no snag or camera jump, no glitter on the edges and a distinct final step beneath the lantern.

## Cost

Estimated 5 min agent work including reference checks, authoring, rebuild inspection and documentation. Under 1 min of that was type correction and verification rework. About 3 min machine time across baseline export and two builds overlapped authoring. £0 spent, no recurring commitment or new licence. Shared captures, review, timing and any service costs tracked separately by #225.
