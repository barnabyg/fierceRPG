# VIL-17 · Rock behind the shutters

[#210](https://github.com/barnabyg/fierceRPG/issues/210) · 16 December 2026 · Codex · 15:23 London · I5 Q2 provisional P1 score 10 · Q4 target

## Prediction before editing

At [9.8 m](../209/Shutters.jpg) the trunk merges with the rock. At [1.47 m](../209/FirBase.jpg) the black recess swallows the bank edge. Model a little cool diffuse light reflected from turf onto the underside of the overhang. Expect distinct faces behind the trunk at both distances without flattening the shadow on the ground. Hold [#209 geometry](../209/README.md), [#198 key and haze](../../art192/198/README.md), exposure and paths fixed. Use the [family gameplay reference](../../art165/references.md) for readable bark in shade. Check Eaves, Alley, Square, Road, RowBack and Provisions in both directions. Reserve Home and the smithy window. No new assets or purchases.

## First trial

Use the soft point fill shared by the eaves at (−3340, 1620, 301) cm with radius 480 cm and intensity 18. At the [feet](PilotFirBase.jpg) the back of the trunk separates and the rock base begins to show, but the upper notch stays black. [Eaves](PilotEaves.jpg) gains bright underside tips and the gap at [Shutters](PilotShutters.jpg) remains dark. Reject. Direct the bounce towards the back from in front of the rock, keeping the near leaves and the roots outside its brightest area. Expect the edge behind the tree to read more clearly on approach.

## Manual check

From the repository root on Windows with [the build prerequisites](../../../README.md), UE 5.9 and PowerShell 7.4+ run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk past the cart into the gap by the blue shutter, look down behind the fir and strafe. Look up at the plaster. Spin towards the road, walk back out and turn again. Expect separate stone, grass and bark, a shadow joining the roots to the bank, distinct sprays against the wall and readable signs and peaks in sunlight. Cross Provisions both ways at walking pace and with quick turns. Check that the inner shelves, both helmets, Halvar and trade prompt read in warm light, then look for street texture and landmarks through the open door. Check the window behind Bryn. Check the hands remain visible in sunlight and shade.

## Reproduce the comparison

Use 1c0f271 with only the [Market return](../../../Source/HollowVault/MarketTest.cpp) from this change for the reverse control. For the forward route and primary stills reuse [#209](../209/README.md) directly. Compare with this revision including [the light](../../../Source/HollowVault/VaultVillageArt.cpp). No material, mesh, collision, seed, camera, exposure or import changes. No generated assets to rebuild. Preserve the [#198 poses](../../art192/198/README.md#rebuild-and-camera-positions) and 90° horizontal field of view. Both films start in the playable alley. The first records four seconds walking in. The second starts after looking at the eaves. It aims at the dark bank, snaps round, walks to the road, checks eye height and turns back. Snap turns stress adaptation but miss the sweep of a mouse turn.

Run the manual command without -Launch on each checkout, then from its root in PowerShell 7 run

```powershell
$root = (Get-Location).Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$mode = @('-UseFixedTimeStep', '-FPS=60')
$reservation = Enter-GpuReview
try {
    Invoke-Walk Close Market ($mode + @('-FirBase', '-JourneyViews'))
    Invoke-Walk Views Market ($mode + '-JourneyViews')
    Invoke-Walk Journey Camp ($mode + @('-Journey', '-JourneyViews'))
    foreach ($name in 'Alley', 'AlleyReturn') {
        $take = [guid]::NewGuid()
        Invoke-Walk $name Market ($mode + @('-FirBase', '-AlleyReturn', "-Cast$name=$take"))
        $take
    }
}
finally { $reservation.Dispose() }
```

The packaged Windows Development build uses D3D12 Epic, 2560 × 1440 at 100% with the HUD. Save selected PNGs after each walk from the packaged HollowVault/Saved/Screenshots/Windows folder. Stills settle for one second. Use FFmpeg to scale to 1600 × 900 JPEG. Encode `Cast/<GUID>` from each film pass at 30 fps, 1280 × 720 H.264 CRF 20. Follow [the shared timing protocol](../../art192/204/Timing.md) separately with a 16.67 ms p95 ceiling in every segment of all three runs.

## Directed trials

1. The [first cone](DirectedFirBase.jpg) puts one movable spotlight at (−3200, 1420, 275) cm, just below turf level. Use 6.3 m reach and the same soft falloff, reduced specular and cool sky response as the eaves. No additional shadow map. At intensity 46, pitch 18°, yaw 90° and 22°–53° cones the base of the rock reads against the shadow but the upper face still merges into black. [Approach](DirectedShutters.jpg) and [canopy](DirectedEaves.jpg) change little. Redirect more light towards the dark side.
2. At intensity 78 and pitch 21°, yaw 107°, the [recess](WideFirBase.jpg) opens without detaching the shadow. [Shutters](WideShutters.jpg) gains bark below the skirt. Reject the flare of pale green on the right of [Eaves](WideEaves.jpg). It reverses the separation won by the [shorter sprays](../208/README.md). With the same fir, light position and power, aim lower and narrow the outer cone so that only the boulder gets the full bounce.
3. Pitch 8°, yaw 103°, 15° inner and 32° outer cone. Compare all three with the fixed #209 tree, especially the right-hand leaves. No other site should inherit this treatment without the same overhang and shadow problem.

The original nine-second return stopped sampling when the final input finished at 259 frames. Hold for two seconds after turning before checking eye height. The [control film](BeforeAlleyReturn.mp4) ends after frame 258. Compare only the common span.

## Packaged evidence

The coordinator first graded the near result provisionally Q3. The shadow holds against soft ochre rock, though the back edge remains hard to read at Shutters. The tips, wood and plaster separate at Eaves despite pale inner tips. This reviewer knew the earlier art. In independent random draws at 800 × 450 the candidate landed on the left in all three close pairs.

| #209 | Narrow bounce | Coordinator and maker |
| --- | --- | --- |
| [FirBase](../209/FirBase.jpg) | [Feet](FirBase.jpg) | Left wins. Shaded wall returns behind the shadow. The upper notch stays dark and the rock texture is soft. |
| [Shutters](../209/Shutters.jpg) | [Approach](Shutters.jpg) | Slight win on the left for better separation behind the trunk. The small bright seam at the base persists. |
| [Eaves](../209/Eaves.jpg) | [Sprays](Eaves.jpg) | Tie. The shutter and needles hold. The flare from the [wide cone](WideEaves.jpg) is gone. |

[Jetty](Jetty.jpg) shows the beam, window frames and trunk against the bank. The [FarRoof](FarRoof.jpg) group still crowds the central gap as in [#209](../209/FarRoof.jpg). Its isolated roadside rocks remain very dark. They lack this combination of overhang and reflected opening. No rollout.

At Provisions the nearest edge of the light volume is well behind the front door. The [counter](Goods.jpg) keeps the [previous warmth](../209/Goods.jpg). The [trade prompt](Scale.jpg) and [door prompt](ExitShop.jpg) read. The road is pale but individual slabs remain visible after settling. In one-second samples of the fresh #206 control Visit, the doorway darkens inward before the counter becomes clear around 5.5 s. Looking out at 18.5 s the far house and cart still read but paving almost washes out. Its texture returns by 19.5 s. This is an exposure risk for the combined check. No change to the shop or exposure.

The coordinator provisionally graded [Home](Home.jpg) and [Square](Square.jpg) Q3 for clear routes and depth despite dark eaves. [BrynGreeting](BrynGreeting.jpg) Q3 for face and wrist contrast, [ExitShop](ExitShop.jpg) Q3 for the pale but readable cottage. [RowBack](RowBack.jpg) Q2 for the crushed wall and stall shadow. [Road](Road.jpg) keeps the sun emblem clear against the peaks, as in [#209](../209/Road.jpg).

Four more randomised pairs against #209 tied. Home (right), Square (right), RowBack (right) and BrynGreeting (left) preserved landmarks, haze, bank contrast and the speaker. Overall two wins, five ties, no losses. These are development stills, pending combined independent motion review.

[Alley](Alley.mp4) matches all 120 control poses. Eight samples against [#209](../209/Alley.mp4) show the trunk clear against turf, dark plaster visible and more rock behind the spray near the end. [Return](AlleyReturn.mp4) passed with 270 frames. All 259 common poses match the reverse control. At 0.5 s the back plane separates behind the trunk. A low spray crosses the view at 1.5 s. The cart and blue sign are clear by 2.5 s, paving by 5.5 s and shaded plaster after turning back at 8.5 s. Samples do not establish motion stability.

## Decision

Keep the narrow cone for this one gap. [VIL-17](../../asset-register.md#assessment-history) holds Q2 provisional P1 despite a local Q3 gain. VIL-02 and SCN-01 stay Q2. VIL-05, SCN-02 and SCN-03 hold Q3. Check the dark recess on approach and washed paving on exit before raising the family grade. Leave all other banks, sky, materials and 107 fir placements alone.

Both Route tests, Market and Camp with Journey passed on the final package. All 19 Market, 24 Journey and three close poses match the fresh #206 control. Clang-format 22.1.3 and git diff --check passed. A packaging retry on the first directed build waited out a locked executable during control capture. The final package ran separately. No new exceptions.

The combined [#213](https://github.com/barnabyg/fierceRPG/issues/213) check still owns the repeat Visit, both helmet shelves, daylight hands, free play in both directions with quick turns, professional comparison, real-time independent review, serial timings, clean rebuild and full verification. No claim of Q4, sustained performance or human play.

**Estimated effort 15:23–15:42 London.** 19 elapsed minutes including 1 brief and setup, 1 first light, 2 revisions and rejection review, 1 return route and correction, 3 evidence and documentation, 11 net machine waits. No extension, integration or human test time here. Count shared controls, coordinator time and combined work once at #206. Existing project code and rights. No purchases, licensing changes, commitments or marginal asset costs. Service charges unknown.
