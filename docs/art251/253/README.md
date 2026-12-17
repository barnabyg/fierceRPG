# VLT-07B · Bell Cistern crossing seal

17 December 2026 · [#253](https://github.com/barnabyg/fierceRPG/issues/253) under [#251](https://github.com/barnabyg/fierceRPG/issues/251) · [Register](../../asset-register.md) · importance 4 · ? → Q4. Effort log opened 10:56. One placement in VLT-07 / SCN-05 beneath the [bell](../../art225/229/README.md).

## Before cutting

Packaged Deep, original Inlay and Spokes stills and frames 0, 30 and 59 of each film. The hound’s eyes hold first focus. Beyond the paws the rails end abruptly before two bright circular rims. In the downward turn the sun breaks into scraps where dark paving joints run across its rays. The rings suggest a separate moving plate. This fails the Q4 target. Leave the approach back from the Tollhouse unseen for combined review.

Cut individual granite rays with fitted paving between them. Turn the existing bronze edge strips around the corners, leaving the routes open. Although the brief names three spokes, [VaultRoutes.cpp](../../../Source/HollowVault/VaultRoutes.cpp) places Causeway at every third bay of twelve. Match all four ends. Preserve the dry perimeter, walk level, hound, prompts, lighting and overhead support. Use the #251 frame budget.

Adopt the contrast between central work and simpler surrounding geometry from the Met’s [Roman floor study, item 43](https://resources.metmuseum.org/resources/metpublications/pdf/Roman_Art_A_Resource_for_Educators.pdf#page=192). Omit the figure and fine tesserae. Use the downward [Kingdom Come Deliverance II workplace](../../art165/references.md) for restrained metal highlights over rough surfaces. This still lacks matching movement and floor scale. Recut the existing sun using the project’s three finishes and procedural tools. Buying would still require custom joints. Original geometry, no imported art, new licences or spend (£0).

## Trial and decision

The original at f79e213 (Batch251/Before/Details and Film) reads as a sun at ordinary distance. Close joints and moving highlights undermine its construction. Baseline Q3 provisional, score 4, P3. Keep this grade pending packaged comparisons and independent review. No claim of Q4.

[CarveCistern.py](../../../Scripts/CarveCistern.py) centres the seal under the suspension at local zero. VaultCuts mirrors Y and uses seed 347. Set the circular bed 1 cm below the walk plane. Sixteen granite rays alternate 120 and 89 cm outer radii. Cut the adjacent flags to the same outline. Mitre the 4 cm bronze strips around the pool edges at the existing 80 cm offsets. Continue the causeway’s 270 cm paving UV period through the centre. Keep granite and bronze at 215 cm. Restore the original random stream before carving the ceiling support.

The control and trial FBXs contain 3,960 and 9,348 triangles respectively. A scratch Blender reimport and downward rays at 5 mm intervals showed continuous sun geometry with the four routes open. The inner paving and joints sampled between −1 and 0 cm. The old hoops rose 4 mm above the deck and rays rose 5.5 mm. Collision still follows the triangles, so check for foot or camera movement in play. Unreal retained the original 384 × 384 × 910 cm bounds and Granite, Flagstone and Bronze slots. No placement, lighting, material asset or import code changed.

Rebuild with Blender 5.2 and Unreal 5.9 from the root using `pwsh -File ./Scripts/RebuildLandmarks.ps1 -Name Crossing`. Two scratch Invoke-SceneryBuild runs used [ImportCistern.py](../../../Scripts/ImportCistern.py) with -LandmarkAssets, Vault dependencies and only Cistern/Crossing.uasset copied back. Comparing sorted oriented triangles with material names, positions and corner UVs after Blender reimport matched the overhead support and all six sibling exports against 43b9186. All seven FBXs matched between trials by the same check after simplifying the symmetry loop. Scratch import paths and Unreal binary hashes differed. Byte reproducibility remains unverified.

## Play

From the root with the [Windows build prerequisites](../../../README.md) installed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Approach beneath the bell with the hound in view. Cross and leave by each arm. Look down while turning, then return at eye level. Expect a level sun, open bronze borders and distinct dry edges with no glint suggesting a switch. Check the hound on approach, support above, route signs and reserved return. Compare Inlay and Spokes at matched water and encounter states. Check narrow joints for shimmer. Human play, real-time viewing, blind votes, clean combined rebuild and performance remain open.

Estimated direct agent effort 4 minutes including study, modelling, checks and documentation, plus 0.5 minute rework on the symmetry loop and correcting the diagnostic ray scale. Machine time about 1 minute including imports, partly concurrent. Count shared capture, packaging, wrapper and review centrally. Agent service price unknown.
