# VLT-10A · Armoury flue surround · #255 under #251

Codex, 17 December 2026. Started 10:57 GMT. Improve the single Flue beside the [VLT-10 grille](../../art225/231/README.md). [Register](../../asset-register.md) importance 3, ? pending review, target Q3.

## Trial 1 · Brace the cracked hearth

The packaged control in Batch251/Before at 2560 × 1440 shows two pale cut ends hanging in darkness. At roughly 5 m in Chimney the sentinel and beam obscure the apron during the turn. At 3 m in Straps the timber masks the right support. Both film samples show bare ends. Provisional Q2, P3. Carry broad flats down to the lit lintel. Look for a fastening spanning a fracture even with one end occluded. Keep the bright coals and shield readable and reserve the return through the raised grille for play. Verify nearest accessible angle and timing with the batch.

Adapt [masonry cramps](https://www.buildingconservation.com/books/bcd2023/85/) bridging a joint. Follow the [Kingdom Come Deliverance II smithing comparison](../../art165/references.md) for restrained highlights against dark iron. Different station and camera, no motion match. Original kit construction preserves scale and finish at £0 without new licences or purchases.

## Fit and verification

[Armoury/Forge](../../../Scripts/CarveArmoury.py) sits at (4790, 1935, 0) cm in [VaultRoutes](../../../Source/HollowVault/VaultRoutes.cpp). Its hood begins at 187.5 cm. The old Flue FBX has no iron at the front lintel near either x 4741 or 4839 cm. The new flats reach z 182 cm, with two headed pins per cramp, chipped inner edges and dark iron exposed under the throat. No new light or collision. Neither Forge nor its village placement changes.

The first import passed but the top shoe sat short of the stack. Deepening the anchors and exposing the split caused a tangent warning. Separate shafts alone did not fix it. Leaving 6 cm of stone at the narrow bevel restored a clean import. No suppressions. Final scratch Blender reimport passed the lintel check in world space. Against 46c6c6f the opposite wall and all nine sibling FBXs matched by sorted triangles with material, corner position and UV. Both decal PNGs matched byte for byte. Flue grew from 10,930 to 15,118 triangles. Same Granite, Ashlar and Iron finishes, new projected mapping at 65–135 cm on changed parts. Preserve seed 131 and the six original UV draws from VaultCuts seed 347.

## Reproduction and review

Use the [Windows prerequisites](../../../README.md), PowerShell 7.2+, Blender 5.2.2 on PATH and UE 5.9. From the repository root rebuild with

```powershell
pwsh -File ./Scripts/RebuildLandmarks.ps1 -Name Flue
```

The [carver](../../../Scripts/CarveDeep.py) uses world origin, cm converted to metres, Y forward and Z up. Keep the feet 49 cm either side of centre and neck offset 26 cm to fit the existing hood. [ImportDeep](../../../Scripts/ImportDeep.py) uses staged Vault materials. Only Content/Deep/Flue.uasset returns from staging. FBX, logs and other outputs stay in Saved. Tested via equivalent Invoke-SceneryBuild with stage name Flue.

For manual review launch from the repository root with

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ArmouryRoom
```

Take Sunbrand with E and draw with R. Approach the forge, check both pins across the split from the entrance and look up beside the timber. Turn quickly to the unchanged opposite wall. Watch the sentinel strike against the apron, parry with right mouse and counter with left. After victory wait for the grille to rise, reach the rack and look back.

Keep for packaged comparison at provisional Q2. Check the fracture against the soot decal, firelight on the heads, combat visibility, closest angle, motion, independent grades and frame times against the shared [batch](../262/Rebuild.md) before deciding Q3. Ruff formatting, lint and mypy passed on the carver. Packaging, clean combined rebuild and play remain with the coordinator.

Approximate agent effort 6 minutes including 2 minutes of rework. Machine time about 2 minutes overlapping that work. Shared captures, independent review and timing counted centrally. Agent service cost unknown.
