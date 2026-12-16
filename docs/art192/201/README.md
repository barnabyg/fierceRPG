# Flooded lock · #201

Codex · 16 December 2026 · 09:55 UTC · [issue](https://github.com/barnabyg/fierceRPG/issues/201) · [history](../../asset-register.md#assessment-history)

VLT-14 I3 Q2 → Q4 P2, SCN-05 Q3 P3. Improve the intake frame facing the entrance first, then its outfall-facing twin. At 3–5 m look for distinct fibres along the span, vertical fibres on the posts and dark joints without hard glare. At arm’s length check the wood meets the straps. Use [#183](../../art165/183/README.md) as the design and the [wreck](../../art165/168/README.md) as a surface study. Inspect the gauge, gate and steps at each level, reserve the towpath return. Keep collision, wheel access, light and water fixed. Use [#192](https://github.com/barnabyg/fierceRPG/issues/192) Deep budget of 16.67 ms p95 per segment on all three separate walks.

Start 09:55 with matched control and camera work on 1b2bde7. Reuse project Heartwood and iron. No third-party assets, new concepts or purchases.

## Control and first test

The [earlier approach](../../art165/183/Lock.jpg) has grey cross stripes in the long beam. The [close joint](../../art165/183/FerryJoint.jpg) is a flat gold rectangle and the [middle mark](../../art165/183/FerryMiddle.jpg) is behind a rail. The frame, materials, water and wreck are unchanged from aa0287a to 1b2bde7. We packaged the latter from a clean worktree plus the [Ferry inspection](../../../Source/HollowVault/FerryTest.cpp). Archive before changing the art. Both builds ran during the same GPU reservation. The [shared comparisons](../../art165/references.md) suggest quiet metal highlights and a dark wet foot, but the exterior wreck is a different camera and setting.

- 09:55–10:01. Add an optional inspection after clearing the crab and after lowering the water. Hold W against the original barrier from the front and rear. Aim at each knee and the nearest rail joint. Keep the existing drain recording separate. The packaged Ferry scenario passed before editing.
- 10:01–10:04. At (3660, −2710, 0) cm replace the visible posts, braces and beam only. Keep hidden blockers for the two 22 × 16 × 292 cm posts and 509 × 18 × 20 cm beam. Cut the corners deeper at the collars, darken the wood entering the iron, rivet the upper and lower ends, and reuse Ferry’s projection along each run. Expect parallel fibres on the first frame, a visible heel under the diagonals and less repetition. Keep the far frame and rail as witnesses. Two Blender exports matched all 2,572 mapped faces including materials and UV. Unreal bounds were (−239, −13.1, 0) to (276, 13.1, 297) cm.

- 10:15–10:24. Compare [control](Before/Lock.jpg) and [one bay](Proof.jpg). The upright now shows fibres instead of bright parallel grooves. The brace enters a rounded collar, two copper heads sit below the beam and the iron boot meets the floor. The old rear beam still has dark stripes across it. Keep the near frame and test the opposite one with a lighter stain for shade. The rectangular brass saddle on the rail is the brightest small shape in both views.
- On this first run the optional low-water walk interrupted the recording after frame 205 of 270. Reject the short take and the stale view of the outfall wheel. Keep the unaffected Deep frames. Move the low inspection to the return after retry. Repackage the same control with that change and rerun both Ferry passes.
- 10:24–10:27. Fit the rear frame 180 cm farther along the bank. Give the rail a dark iron saddle, a folded profile and small bronze heads. Replace the flat upper bar with rubbed Heartwood. Keep the lower bars in iron. Thin the lowest visible one from 10 to 5 cm and raise its centre 3 cm to open the sightline to the middle stripe. The top of the bar is now 0.5 cm above its old extent. Leave the original collision and all water logic intact. Stop the rails 1 cm short of the gate on each side. Pull the two wooden ends back under their shoes, 18.5 cm and 5.5 cm from the previous centres. Watch for a mismatch with the invisible blockers near the opening.

## Rebuild and placement

Use Windows with the game prerequisites and Blender 5.2.2 LTS on PATH. In a clean checkout, from the repository root, run the following in PowerShell 7 for a repeated export and import. Each run builds in a fresh UE 5.9 stage under Saved/Lock-* and installs only the three named packages in Content/Crab. Keep the three .uasset files. FBX intermediates stay under Saved.

```powershell
pwsh -File ./Scripts/BuildLock.ps1
pwsh -File ./Scripts/BuildLock.ps1
```

[CarveLock](../../../Scripts/CarveLock.py) uses [VaultCuts](../../../Scripts/VaultCuts.py) in cm, mirrored Y in Blender, with [Ferry.weather](../../../Scripts/Ferry.py) at 185 cm per Heartwood tile. Keep the run in the XZ plane or along Y. Each section’s distance runs from zero to the span in cm. Wear ranges from 0 for dry wood to 1 at the wet foot. The same value increases corner loss, darkens the tint and reduces roughness. The frame bolts face along Y, the railing bolts along X. [ImportLock](../../../Scripts/ImportLock.py) binds /Game/Puzzle/M_Heartwood and /Game/Vault/M_Iron and M_Bronze. [Placement](../../../Source/HollowVault/VaultFerry.cpp) leaves the windlass, bearings and vertical axle supports on their original blockers. No texture, shared projection, wreck, control, lighting or collision edits.

| Mesh under /Game/Crab | Seed | Pivot in cm | Mapped faces | Bytes |
| --- | --- | --- | --- | --- |
| LockIntake | 201 | 3660, −2710, 0 | 2,572 | 84,995 |
| LockReturn | 1201 | 3660, −2890, 0 | 2,572 | 84,726 |
| LockRail | 2201 | 3410, −3100, 0 | 9,580 | 260,287 |

Both final builds returned the same bounds for each frame as in the trial. Rail bounds were (−13.6, −790, −145) to (13.6, 810, 170.7) cm. Reopening both sets of FBXs with [the grain comparison](../../../Scripts/Village/check_grain.py) matched positions, corner UVs and materials on all 14,724 faces. The 2,572 original frame faces also matched the adaptation. The check excludes normals and vertex tint. Neither FBX checks nor package sizes establish byte identity in Unreal. The verified render is from the second import. The [wreck control](../../art165/168/README.md) still applies to the untouched WreckDeck, WreckStrakes, LockWindlass and Heartwood packages. Independent reconstruction by another maker is unverified. Both packages for this comparison used 1b2bde7 as their base. The later fast-forward to fde0706 changes the shop and corrects valley type checking outside this route.

## Play and inspect

In PowerShell 7 at the repo root on Windows with [prerequisites](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Ferry -Launch
```

Descend through the Tollhouse and read the lock marks. Clear the crab. Inspect both sides at the railing, look up under the drum and try the outfall first. Expect the intake instruction and a closed gate. Shut the intake, look back across the railing for the middle mark and open the outfall. Follow the falling water, raised gate and exposed steps. Return to both uprights and look back along the beam. Descend, turn towards the gauge and cross to the ferry. Check the repair planks and bronze nail under the roll. The new edges should never block the path or intercept a prompt.

## Capture settings

Windows Development, DX12 Epic at 100%, fixed 60 Hz, 90° FOV at the lock, existing cool lamps and exposure, 2560 × 1440 stills, 1280 × 720 motion sampled every second frame at 30 fps. [Deep](../../../Source/HollowVault/DeepReviewTest.cpp) settles for 1 s at each view after the initial warm-up. Use the normal gameplay HUD in Ferry, clean survey in Deep. The free camera travels for 2 s along the entrance. Drain follows player input for 9 s from the intake with abrupt turns between aims. Do not use either for performance.

Close the launched game and run from the same root. Preserve Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows before each rebuild. The inspection detours run only for stills. Ferry repeats after retry, with the last still and the first continuous take retained.

```powershell
pwsh -File ./Scripts/ReviewDeep.ps1 Views
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try {
    $fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
    Invoke-Walk LockViews Ferry ($fixed + @('-CaptureCrab', '-InspectLock'))
    $display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
    Invoke-Walk Approach DeepReview ($fixed + "-CastLock=$([guid]::NewGuid())")
    Invoke-Walk Drain Ferry ($fixed + "-CastDrain=$([guid]::NewGuid())")
} finally { $gpu.Dispose() }
```

## Matched views

Stills reduced to 1360 × 765. Front and Back look up the bank from about 3 and 4 m respectively. Near and Far press the capsule against the handrail on either side. The marked water level is the state for the whole group. It is below the field of view in the overhead shots.

| View | Control | Candidate |
| --- | --- | --- |
| Lock | [Before](Before/Lock.jpg) | [After](After/Lock.jpg) |
| FrontHigh | [Before](Before/FrontHigh.jpg) | [After](After/FrontHigh.jpg) |
| FrontLow | [Before](Before/FrontLow.jpg) | [After](After/FrontLow.jpg) |
| BackHigh | [Before](Before/BackHigh.jpg) | [After](After/BackHigh.jpg) |
| BackLow | [Before](Before/BackLow.jpg) | [After](After/BackLow.jpg) |
| NearHigh | [Before](Before/NearHigh.jpg) | [After](After/NearHigh.jpg) |
| NearLow | [Before](Before/NearLow.jpg) | [After](After/NearLow.jpg) |
| FarHigh | [Before](Before/FarHigh.jpg) | [After](After/FarHigh.jpg) |
| FarLow | [Before](Before/FarLow.jpg) | [After](After/FarLow.jpg) |
| LipHigh | [Before](Before/LipHigh.jpg) | [After](After/LipHigh.jpg) |
| LipLow | [Before](Before/LipLow.jpg) | [After](After/LipLow.jpg) |
| Intake | [Before](Before/Intake.jpg) | [After](After/Intake.jpg) |
| High | [Before](Before/High.jpg) | [After](After/High.jpg) |
| Middle | [Before](Before/Middle.jpg) | [After](After/Middle.jpg) |
| Low | [Before](Before/Low.jpg) | [After](After/Low.jpg) |
| Towpath (reserve) | [Before](Before/Towpath.jpg) | [After](After/Towpath.jpg) |
| Joint | [Before](Before/Joint.jpg) | [After](After/Joint.jpg) |
| Axle | [Before](Before/Axle.jpg) | [After](After/Axle.jpg) |
| Ferry | [Before](Before/Ferry.jpg) | [After](After/Ferry.jpg) |
| Stern | [Before](Before/Stern.jpg) | [After](After/Stern.jpg) |
| Roll | [Before](Before/Roll.jpg) | [After](After/Roll.jpg) |
| Approach in motion | [Before](Before/Lock.mp4) | [After](After/Lock.mp4) |
| Drain in motion | [Before](Before/Drain.mp4) | [After](After/Drain.mp4) |

## Findings and scope

The front beam has lost the broad cross stripes in both states. The knee shows a worn edge and there is a visible fastening at the upper joint. The front face is pale enough to lose its finer pores under the intake lamp. Back and Far retain the length of the fibres even from the darker side. The shoulder bands go nearly black. Compare each against its own control. The two sides have different light and camera angles.

At the nearest post a broad blue-grey reflection replaces the yellow rectangle. Three small bolt heads hold the outline at Lip. The steel looks too clean and each washer still shows its facets. The handrail has a conspicuous repeating knot. Keep the smaller highlight here. Try a broken surface on the metal and a different UV origin at each joint before extending this rail elsewhere.

A close crop at Middle shows more of the second brass band below the lowest bar. The gauge remains hard to read against the dark wall and the crosshair covers the top band. Use the sluice message to confirm the level. The view from High retains the crab, shut gate and vertical water edge. Low exposes the steps. From the reserved Towpath, the mechanism reads in silhouette and the front foot clears the lower marks. Two bright water spots remain visible. The drum is static as before.

Ferry and Stern retain the repair, staggered board ends and brighter route to the bow. The roll prompt still clears the seat. Uncompressed Deep RGBA frame PSNR using FFmpeg was 52.33 dB at Ferry, 51.33 at Stern and 50.81 at Basin. This is a check on neighbouring views only. The images are not pixel-identical.

All 60 approach poses and 270 drain poses matched between builds. The samples show both wheels and a short look at the opening around 6.5 s. Most of the actual lift happens off camera. Use the High and Low stills for the endpoints. The packaged Windows Ferry walk passed the out-of-order wheel, both prompts, closed gate, lowering, descent, passenger roll, shortcut, retry and return. The still inspection checked contact from each side at both levels. The focused packaged DeepReview and source checks passed without new exceptions. Source checks first caught mixed line endings and an integer inference for section distances. Corrected both. The inherited valley annotation failures were resolved by 92537fc on the integration branch.

Keep this placement for review. The coordinator’s initial still assessment was Q3 for the longer grain, clear supports and dark collars. The white near beam at FrontHigh and dark marks at Middle limit it. The coordinator knew the revision. Record the independent assessment and blind comparison separately. VLT-14 remains Q2 P2 pending those checks, SCN-05 Q3 P3, VLT-09 Q3 P3 and SHOP-04 Q3 P2 held. The [combined review](https://github.com/barnabyg/fierceRPG/issues/203) still needs to judge the [pool treatment](../202/README.md) with the lock. Manual play, a second maker’s rebuild and integrated frame cost remain unverified here. The evidence uses the isolated lock package before #202.

### Effort

Estimated active agent minutes. Shared Deep control setup and water handoff 1.5, included here once. Lock camera controls and route 2, first bay and placement 2, opposite bay and railing 2, capture repair and check fixes 1.5, visual review and records 4. No custom texture, outside artwork, purchase, quote or recurring commitment. Service cost unknown. No human test time recorded. Independent review and combined runs excluded.

About 51 minutes elapsed including overlaps. The shared starting package took 4.3 minutes, the proof 1.7 minutes, the corrected control 1.6 minutes and the final double import and package 2.3 minutes. GPU occupancy about 19.5 minutes including the shared Deep control and motion, one-bay still, discarded Ferry take, corrected control and final pair. About 19 minutes queued behind other captures, concurrent with documentation and preparation.
