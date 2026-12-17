# Clean reproduction · [#284](https://github.com/barnabyg/fierceRPG/issues/284)

17 December 2026 · Windows · Blender 5.2.2 LTS · Unreal 5.9 · [Control plan](../265/README.md)

All 13 selected meshes reproduced exactly on the exported surface checks. The six material graphs matched on the properties and connections inspected. None of the 19 packages was byte-identical.

## Repeat the build

I started with a clean worktree at 25167ab, copied the tracked Camp, Vault and Village folders into an empty Unreal project for comparison, then ran these commands in order from the disposable repository root.

```powershell
pwsh -File ./Scripts/RebuildCampProps.ps1
pwsh -File ./Scripts/Village/Build.ps1
```

The [camp builder](../../../Scripts/RebuildCampProps.ps1) fetched five Poly Haven scans online. All ten glTF and BIN files passed their pinned SHA-256 checks. The 15 texture packages came from the checkout. The [village builder](../../../Scripts/Village/Build.ps1) used the rebuilt Camp materials, including the lantern glass for both stalls. Both builds passed in new staging projects using background Blender and Unreal with null RHI.

**Keep only the 19 selected packages.** The two builders together changed 53 package files locally. After comparison I restored the tracked Content tree and retained the generated projects locally.

## Meshes

I exported both sets of static meshes from Unreal as FBX with vertex colours, without collision or additional LODs. Unreal reported identical ordered material slot names, bound paths and collision trace flags on all 28 meshes. The six selected village meshes use complex as simple and the seven camp meshes use default. None of these 13 had boxes, spheres, capsules or convex elements.

SHA-256 prefixes below cover the common surface and the two complete uasset files. Read the Unreal FBX geometry directly with Blender's FBX parser. For each triangle, resolve indices and pack each corner in order as 12 little-endian doubles consisting of XYZ, UV, RGBA and normal XYZ. Keep the bytewise least cyclic rotation, preserving winding. Prefix with the polygon's little-endian signed 32-bit material index, using zero for an absent material array. Sort the records as bytes and hash their concatenation. No rounding or tolerance.

| Mesh | Triangles | Shared surface | Tracked | Rebuilt |
| --- | ---: | --- | --- | --- |
| Bench | 2,516 | 20a27d540f35 | bd8972331e43 | 6e07c92bbb78 |
| Greengrocer | 30,988 | 7595500e02bf | 9e96dc89306a | 197bc3b389fd |
| LogCart | 35,592 | b3291aca77bd | fe93343245a5 | ee42a254d915 |
| Stall | 29,724 | 4bfac1d6e744 | a139022d7950 | ad46473a1a5c |
| Wagon | 31,626 | 88f13c15da3a | 1230513bde5f | 0d17cf07d73a |
| Well | 23,366 | d26c037eae0b | e005f487b9bd | 2d701baac793 |
| Bucket | 6,332 | 4ffc3a7e9031 | d2c05cebf9b8 | e817836a69c2 |
| Crate | 9,436 | a222a94c7b94 | 3269a01f28ac | 950914131689 |
| Hearth | 3,887 | 646ddcb3de7a | 9a11c8bccd35 | 3f4d9ce8a516 |
| Lantern | 12,529 | 0212326a60ab | 76c01d4aef43 | 6f996a2ad7e4 |
| Rubble0 | 11,000 | 839519158b38 | 5b895a312212 | 7a9c163ccd5f |
| Rubble1 | 10,996 | aa8beafea5c8 | 4a0db5d56b9f | f33e4aa258d7 |
| Rubble2 | 5,000 | c5e72a6bb602 | 49ae7828eadb | ac09c9459b91 |

A separate Blender re-import comparison matched positions, materials, UVs and colours on all 13. It found differences in five of 92,964 Greengrocer corner normals, maximum vector distance 0.0106. Those differences appeared only after re-import. The direct check above includes the normals before that conversion.

## Materials

I traversed the connected nodes for base colour, normal, ambient occlusion, roughness, metallic and emissive in Unreal. Both projects returned the same expression counts, classes, ordered inputs, output channels, texture paths, sampler types, multiply constants, glow colour, shading model, blend mode and sidedness.

| Camp material | Check | Tracked | Rebuilt |
| --- | --- | --- | --- |
| M_LanternGlass | Unlit glow (4, 1.1, 0.13) × vertex colour | 61e4225d0674 | cddc58ef9c5a |
| M_rock_moss_set_01 | Tinted diffuse × 1.55 | 91e0698cac97 | 3320a0f14e6e |
| M_stone_fire_pit | Tinted diffuse | b7ecde855226 | ff20a6b9eb6d |
| M_wooden_bucket_01 | Tinted diffuse | 7cf2ee52a7a2 | 50b87cada419 |
| M_wooden_crate_01 | Tinted diffuse × 1.65 | 53bd1d9746fb | 5f373f5ea7b5 |
| M_wooden_lantern_01 | Tinted diffuse | e29ccfb820ee | 4d712de69879 |

Each mesh recorded the same relative FBX path with a different source timestamp and MD5. Other binary differences remain unclassified. These checks do not establish identical cooked buffers, tangents, compiled shaders, collision behaviour or pixels.

## Unselected village outputs

Nine of the 15 other meshes matched the tracked Unreal packages after Blender re-import, including WellBucket. Cottage, HighCroft, PottersHall, RidgeHall, ShutterHouse and SmokeHouse differed in UVs. Hills differed in vertex colours.

To isolate the effect of this work, I also exported the original village from the scripts at 9d4637c. All 15 original and candidate source FBXs matched by material, position and UV using [check_grain](../../../Scripts/Village/check_grain.py). The vertex arrays, colour tables and per-vertex multisets of colour indices matched too. Needles.png and Breeze.wav matched byte for byte. The old package differences therefore do not indicate a new change in those source attributes. Keep the original sibling packages.

Estimated effort 9 minutes including checks and reporting. No human play, purchases or new commitments. £0 direct spend. Service cost unknown.
