# VLT-07A · Bell Cistern dagger stand

Codex · 17 December 2026 · [#252](https://github.com/barnabyg/fierceRPG/issues/252) under [#251](https://github.com/barnabyg/fierceRPG/issues/251). Effort log opened at 10:47 before reference search. [Register](../../asset-register.md) · importance 4, ? → Q4 goal. Single placement under VLT-07 in SCN-05. Check KIT-03 and the ferry fitting in place.

## Before carving

At f79e213 the [earlier pool view](../../equipment/pool/Pool.jpg) draws my eye to the light split in the slab below the guard. A shadow separates the hilt from the surface. Five block courses offer no clue that the cleared top held a blade. Aim for a dark socket in a clipped stone cap with two shaped transverse rests. Keep the blade the brightest narrow edge. Leave the right shoulder flat under the cleat. Reserve the return to the cleared stand for combined review.

Take the contained geometric border from the Met’s [Roman hardstone table top](https://www.metmuseum.org/art/collection/search/202713), omitting flowers and bright stones. Compare the separation of metal from dark support in the downward [Kingdom Come Deliverance II smithy view](../../art165/references.md). This still differs in light and setting. A matched professional moving reference remains open. Adapt the project’s lozenge, granite and metals. Original geometry only, £0 spent, no new licences or subscriptions.

Keep the 88 × 59 cm foot at (3260, −95, 0), axes and pickup transforms in [VaultGameMode.cpp](../../../Source/HollowVault/VaultGameMode.cpp). Relative to this origin the [dagger](../../../Scripts/Hands/dagger.py) reaches down to 78.54 cm at x = −8 and 79.87 cm at x = 13. The former 77.5 cm slab misses both. The [fitting](../../../Scripts/CarveSupplies.py) needs a 23 × 9 cm seat at (29, 15, 78). Keep the hound, routes, light, reach and prompt unchanged. Require continuous contact on both approaches, distinct empty rests, readable blade in motion and the [shared performance budget](https://github.com/barnabyg/fierceRPG/issues/251).

## Play

From the repository root with [Windows and Unreal prerequisites](../../../README.md) installed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Follow the entrance causeway to the stand with the hound visible. Sidestep both ways and look beneath the pommel and leaf. Aim for **[E] Take Cistern dagger**. Take it, check that the fitting remains independently selectable, then walk away and turn back. The cradle should be empty and the dry route clear.

## Trial and rebuild

The packaged original at 2560 × 1440 confirmed the floating grip in Cap and the empty foreground of Plinth with the hound opposite. I inspected both stills before carving. The first revised FBX was exported at 10:52, ahead of the original films finishing encoding at 10:53. I sampled frames 0, 30 and 59 afterwards. The cleat catches the eye ahead of the blade on approach. The fracture runs under the guard across the close turn. This misses the requested pre-edit motion review.

| Trial | Prediction | Result |
| --- | --- | --- |
| Original control | Scratch import reproduces the gap. | Blender vertical rays against the exported top miss the pommel, leaf and fitting by 1.04, 2.37 and 0.50 cm. |
| Recess and saddles | A dark ground separates steel from granite. Shallow cheeks leave the two bearing points visible. | [CPU clay profile](Profile.png) with both FBXs at game offsets shows the two supports. All three ray gaps below 0.00001 cm. Check glare, shade over the pommel and the sun’s prominence in play. |

From the root with Blender 5.2.2 and UE 5.9 use the batch wrapper `pwsh -File ./Scripts/RebuildLandmarks.ps1 -Name BladeRest`. The trial used the underlying command directly from PowerShell 7.

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name BladeRest -Dependencies Vault -ExportScript "$PWD/Scripts/CarveCistern.py" -ImportScript "$PWD/Scripts/ImportCistern.py" -ImportArguments "-LandmarkAssets" -Packages "Cistern/BladeRest.uasset"
```

[CarveCistern.py](../../../Scripts/CarveCistern.py) uses VaultCuts seed 347, centimetres, +X along the blade, mirrored Y for Blender and the foot centre as pivot. Keep the socket within the shoulder and the two transverse seats at the measured heights. The cap uses a 145 cm texture period against 215 cm on the body. [ImportCistern.py](../../../Scripts/ImportCistern.py) imports BladeRest and Crossing in scratch using existing Vault materials and complex collision. Retain only `Content/Cistern/BladeRest.uasset`. The unchanged [placement](../../../Source/HollowVault/VaultRoutes.cpp) still blocks the same channels. The collision surface follows the new bevels and supports.

The stand changed from 420 to 3,874 FBX triangles and gained Iron alongside Granite and Bronze. UE reported the original footprint and maximum height 80.82 cm against 77.50 cm. Comparing Blender reimports by position, oriented triangle and material slot, then by corner UV, found exact agreement for all six siblings against f79e213, including Crossing and FoundersBell. Triangle order varied in the control, so comparisons sorted faces and preserved winding. The repeat after simplifying the mirrored cheek matched all seven trial exports. The two scratch UE binaries differ in hash despite equal bounds and slot paths. Their import directories differ. Binary reproducibility remains unverified.

**Decision pending packaged review.** Keep as a trial for this stand only. Grade ?, target Q4. Combined checks cover movement, clearances, performance, independent review and human play. Transfer the practice of measuring each pickup’s underside separately before cutting a common top.

Estimated agent effort in minutes was 1 for study, 2 for modelling and documentation, 1 for contact and repeat checks and 0.5 for rework. Shared import setup took about 1.5 more. Machine time for control, trial and repeat was about 1 minute, partly concurrent. No human play time logged here. Count package and review costs once in the combined record.
