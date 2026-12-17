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

Try one local stone pass. Leave dirt at the sides and foot of each rise, lighten the central nose unevenly and shift the courses on both sides. Expect a readable climb without a continuous bright stripe. Check the nearest step in motion and the last edge from both directions. No package verdict yet. Keep for comparison only. VIL-15 retains its family baseline. Component grade, independent review, blind votes, movement, lighting, performance and human play remain unverified pending the combined #225 review.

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
