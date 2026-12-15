# Cottage weathering · #172

[Assessment history](../../asset-register.md#assessment-history)

Codex, 15 December 2026, start 18:54 UTC. At [Jetty](../170/Jetty.jpg) the 2 m approach to Manor shows pale uninterrupted plaster against worn shutter boards. VIL-05 I5 Q3 to Q4, 5 P2. Hold Loft for review. Compare Shutters and Stack. VIL-14 I2 target Q3 has distinguishable blooms, leaves, timber and straps here, provisional Q3. Check VIL-16 I2 target Q3 in motion first.

Test local vertex colour fed by sill runoff and trapped moisture. Keep joints, painted grain and box readable at arm’s length. Use existing project materials and scale with no extra textures or rights. No new concept needed. Preserve doors, gate and Market route, every segment p95 at most 16.67 ms on all three combined runs.

## Packaged control and coverage

Development on Windows, Unreal 5.9, D3D12 Epic, uncapped display with fixed 60 Hz simulation, 2560 × 1440 at 100%, FOV 90°, HUD on. One second settle for stills. Publish at 1440 × 810, 30 fps. From 87474a0 plus an optional [Market branch](../../../Source/HollowVault/MarketTest.cpp), preserving the measured route.

- [Jetty](BeforeJetty.jpg), eye (−3456.595, 557.405, 455.150) cm. Check the left shutter, lower plaster and small strips below the projecting upper sills. Timber braces make sense at this angle. The blank return looks recently repainted.
- [Approach](BeforeWalk.mp4), from (−3832, 557.405, 455.150) to (−3832, 685.477, 455.150) cm. Three seconds including the stop. The [closest angle](BeforeSill.jpg) shows flat petals and folded leaves, yet blossoms, plank joints and straps separate at walking distance. The left shutter drains across a completely dry wall here.
- Looking towards SmokeHouse from beside the cart puts the roof behind a fir and the HUD. Check drift from the square instead. Keep the [professional village comparison](../references.md) for silhouettes and foliage. No matched professional close view of plaster or smoke available.

## Build one

Use Blender 5.2.2 and Unreal 5.9 with PowerShell 7 at the repository root. This narrows the normal village build to one retained package. The Blender entry point still exports the village so the same seeded stream reaches Manor. The temporary Unreal project uses the tracked Vault and Camp materials. Inspect the diff and keep only Content/Village/Manor.uasset.

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Village -Dependencies Vault, Camp -Packages 'Village/Manor.uasset' -ExportScript "$PWD/Scripts/Village/village.py" -ImportScript "$PWD/Scripts/Village/import_village.py"
pwsh -File ./Scripts/TestGrain.ps1
```

For a faster import use the optional Prepare callback to move the other FBX files to a subfolder of the temporary export directory. That was the route used for the retained panel. Preserve Breeze.wav and Needles.png.

[Joinery](../../../Scripts/Village/joinery.py) uses local +X towards the street. The site stays at (−3850, 1160, 300) cm with yaw −90°. The lower sill at 104 cm gets 75% exposure under the overhang. The upper sill at 276 cm receives full exposure. Each height seeds its own runs beneath the projecting ends. Keep the existing 270 cm UV projection, light, material and pivot. No other cottage opts in.

| Trial | Result |
| --- | --- |
| Subdivide the existing panels through the bevels | Three export corrections for Blender face selection and edge dissolution. Reject the first imported result. Unreal reported near-zero tangents and binormals. It replaced 12 faces with 16,896. |
| Replace only the flat front triangles, sample every 3 cm near each drip line | Clean import. Four FrontageLime triangles become 3,456. Other Manor faces and all 20 neighbouring meshes match by material, positions and corner UVs against the original Blender export. The package grows by 32,025 bytes. No new shader or texture. |
| Repeat unchanged exports | The initial grain run crossed the panel edit and correctly failed on Manor. The stable repeat matched all 32,620 Manor triangles and every neighbouring model and PNG. No claim about independent reproduction or adapting other houses. |

## Reproduce the visit

From the repository root with [Windows prerequisites](../../../README.md), prepare and launch with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.SunArch -Launch
```

Walk to the cart, turn right to the projecting upper floor and approach the flowers. Check the plaster under the shutters and the flower box against the sill. Walk back to the square, look towards those roofs, then open Provisions and trade. Expect unobstructed window outlines, a clear prompt and no snag at the wall.

For the optional close and roof recordings after closing the game, run from the same directory. Inspect Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows and its Cast folders. Each invocation starts a separate recording because the frame counter runs across a take.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$lock = Enter-GpuReview
try {
    $mode = @('-JourneyViews','-UseFixedTimeStep','-FPS=60')
    Invoke-Walk Sills Market ($mode + @('-Sills',"-CastSill=$([guid]::NewGuid())"))
    Invoke-Walk Chimneys Market ($mode + @('-Chimneys',"-CastSmoke=$([guid]::NewGuid())"))
    Invoke-Walk Market Market $mode
} finally { $lock.Dispose() }
```

## What changed after the first walk

The first playable trial added a dark line below the entire upper wall. The [reserved Loft angle](Band.jpg) exposed it across the blank panel at the right of the screen. Reject that continuous wash. Fade just the local runoff above the outlets and keep the rest of the lime dry. This revision matches all 32,620 mapped Manor triangles in the preceding version, including material, positions and UVs. The retained package is 32,036 bytes larger than the original.

There is an important distinction between reproducing the source and reproducing the old game asset. The checked-in Manor dated from aa0416f, before [stable grain](../../shop02/grain/README.md) in 8e09bae. Against the packaged control, the knots on the box and sill move on reimport. The grain still follows the planks. Comparing the old and new generators at 87474a0 shows no such movement. Preserve the deterministic mapping from here. The previous package cannot be reconstructed exactly from that baseline recipe.

The first smoke test ended with its wait, which cut the recording to seven frames. A final still now keeps the full wait active. The forge shelter also blocked the sightline from the well, so the observer moved back towards the cart. Rerun both optional branches separately.

## Decision at player height

[Jetty](Jetty.jpg) and [Sill](Sill.jpg) match the control poses to the logged precision. The new [approach](Walk.mp4) matches every one of 90 camera samples. All three use the same #172 art on d9efdce. At the street corner, two dark runs are visible directly below the ends of the teal boards. At the nearest angle, look just above the horizontal timber to the left of the cold pane. The window sills themselves conceal most of the marks.

![Original Jetty at left and local runoff at right, same crop](Runoff.png)

[Loft](Loft.jpg) shows dry plaster beyond the projecting window, without the failed band. The [cart](Shutters.jpg) and [stall](Stack.jpg) show a different roof pitch and shutters against unmarked plaster next door. Similar diagonal braces and evenly pale plaster still repeat. [Looking back](RowBack.jpg), the near fir masks half the stall. Follow up in the combined market review. The approach samples show no obvious loss of window contrast. The closer view makes faceted petals stand out against the panes.

Keep local runoff provisionally for Manor alone. VIL-05 and SCN-01 remain Q3 P2. The coordinator graded VIL-05 Q3 for timber, brackets and shutter colour, citing uniform glazing and upstairs plaster. Their VIL-14 Q2 is lower than the maker’s initial Q3. Keep Q2 P4 for the square petals at the nearest distance. Consider softening silhouettes on a later flower pass. The narrow exposed plaster limits the gain. Check other houses individually before trying the same method.

Packaged SunArch, Sills and Market passed, including the door prompt and trade. Market was captured before the later integrated road, stair and shop changes on d37626e. The integrated grain check passed. No new verification exceptions. The combined timings, blind preferences, independent rebuild and manual walk are separate open checks. No human play or Q4 claim.

## Owner decision · 15 December 2026

The owner accepted the one-time change to knot positions on the Manor flower box and sill. Keep the reproducible mapping. Use the [verified export](../190/README.md#current-source-repeatability) as the baseline for future changes. This decision applies only to those two surfaces.

## Chimneys and effort

The market stall still obscured the second sightline. From the cart at x = −34.57 m on d37626e, [four seconds of smoke](Drift.mp4) and the [settled view](DriftStill.jpg) show a narrow, changing wisp just left of the Manor ridge. The crosshair overlaps it. The second plume above the trees on the right is barely perceptible. The plume reads better against sky than foliage, with little sideways drift. Self-review VIL-16 Q2 provisional, Q3 target, score 2 P4. Revisit volume and wind on a future effects pass. No change to the smoke material.

Approximate active agent minutes from 18:54 to 19:36 UTC. Shared setup and close walk 2, VIL-05 first panel 1.5, correcting face selection and tangent failures 2, comparing neighbours and grain 1, revising the band 0.5, VIL-14 review 0.5, VIL-16 reframing and review 2, evidence and documentation 3. No repeat placement or human intervention. Machine waits overlapped active work. Four packages including build queues roughly 3, 2.5, 1.5 and 7.5 min, three imports roughly 1.5, 0.5 and 0.5 min, three grain runs about 6 min together. GPU waiting roughly 17 min across takes, captures about 8 min. Coordinated review and timings counted separately. Spend £0, no purchases or commitments. Service charges unknown.
