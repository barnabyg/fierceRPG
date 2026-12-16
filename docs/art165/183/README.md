# The intake gantry and rail

Codex · 15 December 2026 · [#183](https://github.com/barnabyg/fierceRPG/issues/183) · [Register](../../asset-register.md#assessment-history)

VLT-14, importance 3, Q2 → Q4, score 6 P2. SCN-05 Q3 P3. Began 20:00 UTC. [Art165Base Lock](Before.jpg) at about 3.5 m shows a pale post interrupting three featureless rails. The intake frame overhead meets it at square ends. The control fails the visual test of finding a fixing at the nearest joint. Preserve the dark openings, lit crab and gate silhouette. Keep the contrasting stripes exclusive to the water gauge.

Test a riveted iron saddle and a rubbed narrow lip at the top rail on the nearest post. Use the existing mixed metals of the drum as the design reference. Extend only if depth and attachment show at player height. Check the drum from the outfall, both prompts at operating distance, high, middle and low water and the walk through the gate. Reserve the towpath below the rail. No changes to collision, water, lighting or saves. Require three integrated Deep walks with every segment p95 ≤ 16.67 ms, no new recurring hitch at 1440p Epic under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

## Build record

1. [One joint](Proof.jpg) on the a40c0fc Windows Development build with local changes. The folded iron shoe at world (3410, −2643.5, 161) cm wraps 36 cm along the top rail. The lip catches cool light and the through-pin is legible at 3.5 m. The lower rails still end abruptly. Retain the upper shoe for the bank. Keep the lower fastenings dark against the gauge.
2. Repeat on five more posts with smaller iron pins at 57 and 108 cm. Carry the bronze axle through the two existing bearing blocks. Fit a 115 cm oak brace at 45° and a pinned iron band to each of four shoulders. The first layout passed Ferry but a dimension check found an overlap with the moving gate at the ends. Reject the uniform spacing before rendering.
3. Stop the terminal shoes at −3676 and −3384 cm, 1 cm clear of each side of the gate. Shift the southern pin onto the edge of the upright. The original blocking volumes remain in place. Recheck the locked and raised gate and inspect the reverse view after descent.
4. The [repeated frame](Transverse.jpg) showed distracting stripes across the 45° braces. In [the contact view](Plain.jpg) neither the iron shoe nor the flat gold pin showed age. Preserve the fitted dimensions, turn the long edge onto local Z for longitudinal oak and try the cistern’s [world-space cast finish](../../../Scripts/ImportCistern.py) on the shoe, shoulder fasteners and axle. Retain only the rubbed lip in bright bronze and pin the shoe with iron. This combined test separates the visible defects by location but cannot measure their individual contributions to preference.

[Runtime placement](../../../Source/HollowVault/VaultFerry.cpp) uses only existing project meshes and [materials](../../../Source/HollowVault/VaultStonework.h). Recompile and cook from tracked code. The 44 new static components use centred world coordinates in cm and have collision disabled. No external art, generated concept, new texture, random layout, changed UVs or manual import. Use this fit only on this bank with the current gate and drum. The existing [drum mesh](../168/README.md#reproduction), ferry and other material users need no reimport. The existing cast finish mixes green oxidation with bronze by world position. It loads from /Game/Cistern/M_CastBronze. No changes to the bell. Independent reproduction remains untested.

## Play

From the repository root in PowerShell 7 with [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Ferry -Launch
```

Reach the Tollhouse and enter the flooded lock. Read the lock marks and clear the crab. Walk up to the first railing, look up under the drum, then follow the dry bank. Try the far wheel first. Expect the intake instruction and a closed gate. Shut the intake and check the middle mark message. Open the outfall and watch the towpath gate rise. Descend beside the posts, turn back to check the opening and continue to the wreck. Expect both prompts to clear after moving away and no snag on the new fittings.

## Evidence

[Deep](../../../Source/HollowVault/DeepReviewTest.cpp) gives the clean approach at (3690, −2430, 158) cm, yaw −129.29°, pitch −7.61°, 90° FOV after 1 s. [Ferry](../../../Source/HollowVault/FerryTest.cpp) adds player input, a return after retry and HUD views. Same default lighting and revised water in both builds. D3D12 Epic at 100%, fixed 60 Hz, 2560 × 1440 reduced to 1280 × 720 for stills. Record the first nine seconds from the intake at 1280 × 720 every second frame. The automation snaps to its targets.

To reproduce the captures after packaging, close the launched game. Run the following from the same root with PowerShell 7. Images land under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows. The two Ferry passes separate stills and the 30 fps take so screenshot requests cannot overlap.

```powershell
pwsh -File ./Scripts/ReviewDeep.ps1 Views
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try {
    $fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
    Invoke-Walk FerryViews Ferry ($fixed + '-CaptureCrab')
    $display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
    Invoke-Walk Drain Ferry ($fixed + "-CastDrain=$([guid]::NewGuid())")
} finally { $gpu.Dispose() }
```

## Matched comparison

The control uses a40c0fc plus the additional views. The final build uses dad9d62 and the local lock changes. The intervening chapel and mural edits are outside this room. Both were rebuilt from tracked game content.

| Control | Revision | Observation |
| --- | --- | --- |
| [Lock](BeforeLock.jpg) | [Lock](Lock.jpg) | The through-pins break up the bright vertical post. The knees run with the grain now. The front left joint is conspicuously bright. |
| [Approach](BeforeFerryLock.jpg) | [Approach](FerryLock.jpg) | The gantry frames the crab. Only part of the axle shows. |
| [From the outfall](BeforeFerryHeadgear.jpg) | [From the outfall](FerryHeadgear.jpg) | The pin now emerges through the bearing. The left brace almost disappears against the ceiling. |
| [Wheel](BeforeFerryIntake.jpg) | [Wheel](FerryIntake.jpg) | The band and pin sit near the frame edge. The prompt stays over the wheel. |
| [High](BeforeFerryHigh.jpg) | [High](FerryHigh.jpg) | The near shoe sits clear of the closed gate. |
| [Middle](BeforeFerryMiddle.jpg) | [Middle](FerryMiddle.jpg) | The reflection recedes. The lower bar still cuts across the gauge. Rely on the wheel message for confirmation here. |
| [Low](BeforeFerryLow.jpg) | [Low](FerryLow.jpg) | The raised gate reveals the warm light on the steps. |
| [Reserve](BeforeFerryTowpath.jpg) | [Reserve](FerryTowpath.jpg) | The diagonal stays above the wheel. The fittings are mostly in silhouette, the lower stripes still visible over two bright reflections. |
| [Drain](BeforeDrain.mp4) | [Drain](Drain.mp4) | Both wheel prompts, the brief turn to the middle level and opening gate at normal speed. All 270 camera poses match. The shot ends before reaching the threshold. |

[Closest joint](FerryJoint.jpg) and [underside](FerryAxle.jpg) are candidate-only checks on the final return. Walking into the barrier stops the player within the original range, roughly 35 cm from the post. The cast surface has visible mottling, though its sharp corners and the repeating grain on the existing horizontal timbers are conspicuous here. The drum has a clear axle and four braced corners. It remains static during operation.

## Decision

Keep locally for review. VLT-14 stays Q2 P2, SCN-05 Q3 P3 held. The construction goal is partly met. Review the bright shoe at the entrance and the view of the gauge before wider use. The [shared reference set](../references.md) covers damp wood and low-gloss metal at other distances. No matched first-person professional lock reference here. Independent assessment via the coordinator gave Q2. The headgear attachment reads, but grain stripes cross the beam and repeat tightly on the posts at Middle. The rails look untextured. The nearest plate remains flat and sharp. Randomised preferences and the motion verdict remain pending. Manual play and integrated frame cost are unverified.

Packaged Ferry passed the wrong-order prompt, both sluices, closed gate, descent, roll, freight shortcut, retry and return. DeepReview passed on the packaged build. Source checks passed with no new exceptions. The clean survey cannot establish recognition during combat. Turning away from a wheel before it stops also leaves part of its rotation off camera.

Estimated effort in agent minutes, 2 for control setup and extra views, 1 for the first shoe, 1 for repeats and the axle, 2 reworking clearance and finishes, 3 for review and records. About 34 minutes elapsed with overlapping machine time, including about 14 minutes building, packaging and testing, 15 minutes rendering and encoding and 3 waiting for the GPU. No human testing, new purchases or recurrent spend. Service charges unknown.
