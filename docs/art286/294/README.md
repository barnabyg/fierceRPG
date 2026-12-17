# VLT-11A · Root Chapel wall and stair roots · #294

17 December 2026 · I4 · original Q2 provisional · goal Q4 · candidate awaiting packaged review

[Locked controls, launch and manual route](../287/README.md) · [References](../287/References.md)

In Deep Roots the eye follows a bundle of equal strands down the rear wall. WallRootsNear exposes repeated sharp forks. StairRootsNear is weakest. Bands circle eight upright stems and their toes extend in straight lines across the steps. Keep the gold fan as the focus above the stair. Look for a single heavy fork in each group and daylight between uneven branches.

The Ta Prohm conservation reference suggests wrapping stone and finding gaps. The stair treatment is an inference. Dawntreader is a lead for checking how much tread stays visible, with no verified gameplay match. Adapt the existing Oak finish and make original geometry for this opening. No outside geometry, generated images or purchases. [Rob Tuytel’s Medieval Wood and shared sources](../../architecture.md) retain their CC0 terms.

## Construction check

The heavy wall stem follows the opening between blocks, splits into unequal feet and sends spurs into 66 cm courses. The main stair foot folds over two 20 cm drops at Y 1275 and 1300 cm. Each fluted section carries bark along the curve. No added wear. Preserve both random streams by resuming the original 28 wall pieces and one projected limb before each moss scatter.

Blender 5.2.2 CPU reimport against the original Deep export gave these counts before packaging. For each Oak triangle count edges with over 15 cm vertical change and total absolute UV change above 0.01. Count each triangle separately. Split at X 6600 cm. A larger V than U change indicates longitudinal mapping on the steep sections.

| Check | Original | Candidate |
| --- | ---: | ---: |
| Wall edges predominately along V | 2244 / 5798 | 3056 / 3078 |
| Stair edges predominately along V | 308 / 1152 | 1924 / 1940 |
| Oak triangles | 4248 | 4596 |

All 18,282 other RootFall triangles and nine sibling FBXs matched by material, corner position and UV using [check_grain](../../../Scripts/Village/check_grain.py). Both PNGs matched byte for byte. Ruff format, lint and mypy passed. These checks leave visible seams, fork contact and performance open.

## Reproduction and decision

From the project root in PowerShell 7 with Blender 5.2.2 on PATH, use a fresh output directory.

```powershell
New-Item -ItemType Directory Saved/Roots294
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveDeep.py -- "$PWD/Saved/Roots294"
```

[CarveDeep.py](../../../Scripts/CarveDeep.py) at the maker revision uses world centimetres. Use [RebuildDeep](../../../Scripts/RebuildDeep.ps1) in a temporary checkout with Unreal 5.9. Keep only /Game/Deep/RootFall for this design. Combined static mesh, existing materials, no generated collision or lightmap UV. Maker SHA-256 values follow. FBX metadata can vary on export.

- Generator at the individual pass `0DED4EAA6AF52B334745D70D82064A14E9C6A5FD24167DE40C59B0D4F365F79A`
- RootFall.fbx `604276F9C7A3884DB88C9AE13F185C9CE40475D45C7FA20C621CF56D09E07E75`
- M_Oak.uasset `79BEF05AF2F0D793E0BCBA34B5F9EA5F6B7835AF47C38427B01ADD30C3D5C7C1`

Use the linked launch command. Pass the root wisp, turn on the stairs, backtrack and take the shortcut. Check the bare tread edges, clear landing, damp placement, fan framing and unchanged movement and interactions. Repeat WallRoots and StairRoots at approach, near and in motion. Leave the withheld reverse to reviewers. Packaged construction, gameplay, independent grades, package hash and the 16.67 ms p95 budget await integration.

Estimated maker effort 5 active minutes including checks, no art rework yet, £0.
