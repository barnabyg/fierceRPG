# Clean rebuild for [#300](https://github.com/barnabyg/fierceRPG/issues/300)

17 December 2026 · [Launch command and play checks](../287/README.md)

All five meshes and four decal textures reproduced exactly on the checks below. The runner and bedroll share TravellersKit. Keep the reviewed packages. Rebuilding changed all nine file hashes.

## Rebuild the selected packages

Use a **disposable clean checkout** of `2e066e06dfad000cc793db300a3ade0ccb1296f3` on Windows, with Blender 5.2.2 LTS (d13f752e3b9c) on PATH and Unreal 5.9.0 (61469031) registered or located by UE_ROOT. Run this block in PowerShell 7.2+ from that checkout's root. It writes nine files under Content and saves comparison copies in the same checkout. Start without Saved/Reviewed or Saved/Rebuilt.

```powershell
$ErrorActionPreference = 'Stop'
if (git status --porcelain) { throw 'Use a clean checkout' }
$root = $PWD.Path
. ./Scripts/Scenery.ps1
function Copy-ComparisonProject($side) {
    $project = "$root/Saved/$side"
    New-Item -ItemType Directory -Path $project | Out-Null
    New-Item -ItemType Directory -Path "$project/Content" | Out-Null
    '{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$project/Art.uproject"
    foreach ($folder in 'Lodgings','Armoury','Deep','Vault','Supplies') {
        Copy-Item "Content/$folder" "$project/Content" -Recurse
    }
}
Copy-ComparisonProject Reviewed
Invoke-SceneryBuild -Name TracesAllLodgings -Dependencies 'Vault/M_Bronze.uasset','Vault/M_Iron.uasset' `
    -ExportScript "$root/Scripts/WeaveCamp.py" -ImportScript "$root/Scripts/ImportLodgings.py" `
    -Packages 'Lodgings/TravellersKit.uasset','Lodgings/Soot.uasset','Lodgings/Seep.uasset'
Invoke-SceneryBuild -Name TracesAllArmoury -Dependencies Vault,Supplies `
    -ExportScript "$root/Scripts/CarveArmoury.py" -ImportScript "$root/Scripts/ImportArmoury.py" `
    -Packages 'Armoury/Forge.uasset'
Invoke-SceneryBuild -Name TracesAllDeep -Dependencies Vault `
    -ExportScript "$root/Scripts/CarveDeep.py" -ImportScript "$root/Scripts/ImportDeep.py" `
    -Packages 'Deep/RootFall.uasset','Deep/BrokenTablets.uasset','Deep/LedgerStone.uasset','Deep/Wear.uasset','Deep/Scale.uasset'
Copy-ComparisonProject Rebuilt
git diff --name-only
```

These calls reproduce the selection used in the test. [Scenery.ps1](../../../Scripts/Scenery.ps1) creates three empty Art projects under `Saved/TracesAll<folder>-<GUID>/`, stages dependencies and runs factory-startup Blender in background mode. Each project's Saved directory holds the generated inputs and Export.txt and Import.txt. UnrealEditor-Cmd uses null RHI, PythonScriptPlugin and EditorScriptingUtilities, with Interchange FBX off. Only the listed outputs return to Content. The comparison uses **Saved/Reviewed** and **Saved/Rebuilt**, so both sides use the same tracked materials. After comparison I restored the nine files from the verified Reviewed copy and checked Git reported no changes.

The pinned checkout supplies all editable inputs, including VaultCuts, Humans/textures, VaultFbx and VaultFinishes in Scripts. These are original procedural designs with existing project finishes. No external input downloads, additional licences or new attribution required. SHA-256 prefixes for the scripts as tested follow.

| Folder | Generator | Importer |
| --- | --- | --- |
| Lodgings | WeaveCamp · 53fb144c63154ffc | ImportLodgings · 681073fbb1207123 |
| Armoury | CarveArmoury · 8e9136644af50ab3 | ImportArmoury · 3969dcb930d2e657 |
| Deep | CarveDeep · 84609ce6e3f421f5 | ImportDeep · 56b7306982e35117 |

## Comparison

I rebuilt all three folders at a9b6400. Only CarveDeep.py and the Wear and Scale packages changed under Scripts and Content by 2e066e0. I repeated the Deep build from clean inputs at that revision. Both new textures differed from the earlier versions and matched the final reviewed pixels exactly. The three Deep mesh surface hashes stayed unchanged. The table gives SHA-256 prefixes for each common surface or pixel stream and the complete packages from the latest check of each folder.

| Asset | Triangles or size | Shared | Reviewed | Rebuilt |
| --- | ---: | --- | --- | --- |
| TravellersKit | 28,988 | 5b37acc9fa8537dd | cf3a142f127aad5a | f9f3d20c8db0079f |
| Forge | 3,620 | ce8889827a54d253 | 087950f7a3d378ae | 41c2df5ca8e6eb6e |
| RootFall | 22,864 | 16c2c4e3818d2329 | 3cd6b0701c3becc3 | fa73fb2b27fa1078 |
| BrokenTablets | 47,217 | 0c0f79492ba88cdf | 0d1d552feb2254cb | 23eca78767cb2de4 |
| LedgerStone | 13,141 | b2a4f1c54367eb90 | 35ea5ec29a4be64c | 2d7312a7b5ccee39 |
| Soot | 512 × 512 | e756a2347180ab27 | 0d74c66e4c9540d3 | 932ccf8824117207 |
| Seep | 512 × 512 | c7381b055a8fb535 | 46c11db499d42510 | a50191d657818a6f |
| Wear | 512 × 512 | 9df46dafbab11e70 | 94c210a9c522a5ed | ac56e6811a6bdbeb |
| Scale | 512 × 512 | 6b8383397eceb0b4 | fe127b670735bfed | 26edbb86cbd2f199 |

**Meshes.** Import as combined static meshes with material and texture import, automatic collision and lightmap UV generation disabled. Lodgings and Deep explicitly replace vertex colours. Armoury uses the importer default. Ordered slots and material paths matched in Unreal. Wool uses /Game/Lodgings/M_Wool and all other selected slots use /Game/Vault/M_ followed by the slot name. All five use default collision trace flags with zero boxes, spheres, capsules or convex elements.

Export each with Unreal StaticMeshExporterFBX, vertex colours enabled, additional LODs and collision disabled. None contained a colour layer. In the first build, Forge, BrokenTablets and LedgerStone differed in raw array order. To compare directly with Blender's FBX parser, resolve each triangle corner and pack position XYZ, UV, normal XYZ, tangent XYZ and binormal XYZ as 14 little-endian doubles. Take the bytewise least cyclic rotation of the three corners to preserve winding. Prefix the result with the polygon material index as a signed 32-bit little-endian integer. Sort records as bytes and concatenate. All five streams matched without rounding.

**Textures.** Import the generated PNGs with default settings. Unreal reported sRGB on, default compression with alpha allowed, World group with group mip generation, zero LOD bias, wrap on both axes, default filter and Never Stream off on both sides. Compare TextureExporterTGA output after the 18-byte header, uncompressed 32-bit BGRA in file order. All four streams matched. Existing translucent decal materials use RGB for colour and alpha for opacity. Roughness stays at 0.98 for soot, 0.28 for seepage, 0.48 for wear and 0.34 for mineral scale.

Each package retained its relative import path with a different source timestamp. Recorded source MD5 values changed for FBX and matched for PNG. Other binary differences remain unclassified. Git showed no changes to sibling packages. This comparison covers selected editor exports and settings only. It does not establish cooked buffer or shader equality, runtime collision behaviour or a visual grade.

Shared verification effort estimated at six active minutes including documentation, two of them for the final Deep check. The first three builds took 55 seconds combined. The repeat took 95 seconds including a startup delay during concurrent Windows verification. No human play in this check. £0 direct spend, service cost unknown.
