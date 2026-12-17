# VLT-08A · Broken memorial wall · #295

17 December 2026 · I3 · provisional Q2 · goal Q3 · [Register](../../asset-register.md)

The lit arch draws the eye beyond the shadowed memorials. FractureNear is weakest. Five even cuts look like separate blocks. Carry an irregular break through the depth of a continuous slab and step surviving coping back from the break. Preserve letters, route, underlying masonry and light.

## Construction

The [Turville reference](../287/References.md) suggests one cornice across several tablets. The damage is inferred. The Word Wall approach is a lead for framing inscriptions only, with camera distance and motion unverified. Adapt the original ad568c4 procedural work to fit the [bridge profile](../../../Scripts/CarveBridge.py) exactly. Reuse existing Granite and Moss finishes. All cuts are original project work, with no external assets, new attribution or purchases.

Each damaged bay has a continuous closed stone. Its lower edge follows the host slab through the 31 cm drop. Eight sections vary the slope from front lip to back. The remaining coping echoes the adjacent two courses, disappearing first at the top. Keep six draws from seed 131 per break and resume [VaultCuts](../../../Scripts/VaultCuts.py) seed 347 after five projected pieces. No lettering was present on broken slabs. Preserve all bronze strokes on surviving ones. No finish pass yet.

## Local construction check

The original had 0 cm² of upward stone sloping across the wall in each test region. After bounding the back lip above the host crest, the final areas by world X (cm) were as follows.

| X | 5300 | 5700 | 6100 | 6900 |
|---|---|---|---|---|
| Area (cm²) | 3769 | 2788 | 3728 | 4285 |

Reimport BrokenTablets in Blender 5.2.2. For each centre, take triangles entirely within 99 cm along X, 249–308 cm from the centreline on the broken side and above 144 cm. Blender Y is positive except at X 5700. Sum areas with world normal Z above 0.35 and absolute Y between 0.25 and 0.94. This includes bevels and measures geometry, not screen coverage. No non-manifold edges or collapsed UV triangles in the selected regions. Local Saved/Proof.py and Saved/FinalProof.txt compare against the #287 original. The [surface comparison](../../../Scripts/Village/check_grain.py) matched 43,822 triangles outside those regions and nine sibling meshes by position, UV and material. Both PNGs matched by bytes.

## Reproduce

From the project root in PowerShell 7 with Blender 5.2.2 on PATH, export centimetres via Y forward and Z up.

~~~powershell
$out = (New-Item -ItemType Directory Saved/Fracture).FullName
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveDeep.py -- $out
~~~

| Standalone file | SHA-256 |
|---|---|
| [CarveDeep.py](../../../Scripts/CarveDeep.py) | 2213B1893FAB2036B6A95321FF05AB758376F84D6DB0ECA8A95555C9247DF458 |
| VaultCuts.py | 59589D65A6CFFB890D90A60D9C51E1B37E867EE7A8A9924BE73769D63564E3D7 |
| Saved/Final/BrokenTablets.fbx | A85B8DF6C2F9CA8BC162E648F96F5941DDFAD4FB05996FEBC27311D6F89BB8F3 |

FBX metadata and other functions may change in integration. Restore only span() from 14b9a66 to reverse. Integration owner stages [RebuildDeep](../../../Scripts/RebuildDeep.ps1) with [existing import settings](../../../Scripts/ImportDeep.py) and selects /Game/Deep/BrokenTablets for this ticket.

Follow [launch command, controls, scenario and performance budget](../287/README.md). Check Fracture, FractureNear and the moving approach. Cross and return, descend and climb the ravine. Look for a continuous wall in shadow, chipped sloping tops, closed backs and stable joints, with the existing bronze marks clear. Check stair and landing clearance, collisions, interaction attempts and lower seepage. Reserve the reverse take for independent reviewers. Packaged construction, manual play, timings and verdict pending.

Estimated 4 active agent minutes including 0.5 minute of back lip refinement and checks. Shared integration excluded. £0 spent.
