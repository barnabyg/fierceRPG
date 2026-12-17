# Clean landmark reproduction · [#262](https://github.com/barnabyg/fierceRPG/issues/262)

17 December 2026 · Windows · Blender 5.2.2 LTS · Unreal 5.9 · [Rebuild and visual checks](Rebuild.md)

A fresh worktree started at f6d39d5. I ran the [builder](../../../Scripts/RebuildLandmarks.ps1) in two selections. BladeRest, Crossing and SunSeat ran first. I fast-forwarded to eef7172 for the revised Flue before building the seven Deep meshes. Only the Flue package, Deep recipe and Flue notes changed between revisions. Each family exported and imported in its own new staging project. Only the ten listed packages changed in Content.

## Comparison with the tracked eef7172 packages

I exported each Unreal static mesh to FBX without collision or extra LODs in separate tracked and rebuilt projects. I reopened both sets in Blender. All ten matched at each step of comparison, first by triangle positions and material, then with all UV layers and finally with corner normals and available vertex colours. The check distinguished the earlier Flue at 15,113 triangles and left the other nine unchanged. Unreal also reported identical ordered material slot names, bound asset paths and collision trace flags. The Cistern pair and SunSeat use complex as simple. Deep uses the default flag.

The table gives SHA-256 prefixes. Surface uses Blender loop triangles. Pack each corner as little-endian float32 world XYZ, UV pairs in layer order, local normal XYZ and RGBA per colour attribute in order. Choose the lexicographically least cyclic rotation of the three packed corners to preserve winding. Prefix with UTF-8 material name and a vertical bar. Sort triangle records as bytes and hash their concatenation. Package columns hash the entire uasset.

| Mesh | Triangles | Shared surface | Tracked | Rebuilt |
| --- | ---: | --- | --- | --- |
| BladeRest | 3,874 | 4343639344b1 | ca573e0385b4 | ef8aef3ff23c |
| CountingDesk | 8,640 | ee4e38f3e2fb | 06066f8b9338 | 3c87c3238988 |
| Crossing | 9,308 | ad4ab9f3fe8d | 721c50b9fb7e | 7dd285c719ec |
| EclipseFacing | 8,652 | 2f242be90fdb | 25c0eca0a3ff | c3f918eb0883 |
| Flue | 15,453 | d939a9613409 | a4c24b8cd53e | ce9a21d04be1 |
| Mooring | 33,106 | 28e3dda6dcfd | b536d308854f | e75dea2ff41b |
| ProcessionalWay | 5,800 | 24ac3b3b3f2c | 8c363a951d65 | efc2ae721a1f |
| SluiceRing | 38,139 | e86072c4db3b | eae1d1f016f3 | 56b565c042f1 |
| SunSeat | 13,188 | 8a27012e4d4d | 45f9a0b27a2d | 907217789a4b |
| TollingFloor | 17,476 | c721b16d80a0 | ce956f63845e | 1c2509de0237 |

Every package retained the same relative FBX path and recorded a different import source timestamp and file MD5. This explains some binary drift. Remaining differences are unclassified. Re-export can omit data or normalise it. These checks cannot establish identical cooked buffers, tangents, collision behaviour or pixels.

## Other exports

I reran the three Blender recipes from f79e213. The ten untouched FBXs matched the new exports by the same surface test including UVs. These were BasinWater, BlindWall, Causeway, DrumBay, FoundersBell, Namesake, Standard, BrokenTablets, LedgerStone and RootFall. Wear and Scale PNGs matched byte for byte (48fe90486781 and f5b908f6930b). Their tracked packages stayed untouched.

## Packaged smoke check

The [package command](Rebuild.md) passed HollowVault.RouteDirect with all ten rebuilt meshes in place. I restored the tracked packages afterward and verified a clean Content diff. This was a headless route check. Visual comparison, timing and human play are separate.

Estimated agent time 7 min including preparation, comparison and reporting. Machine time overlapped, including about 1 min for the three family builds and 3 min for packaging and the route. No human play time, purchases or new commitments. £0 direct spend. Service cost unknown.

## Rendered checks

The coordinator compared the 23 landmark and 27 ordinary Deep stills from the tracked and clean packages at eef7172. Both used Epic at 2560 × 1440, a fixed timestep and the same logged camera positions, rotations and fields of view. These comparisons precede the local flue lighting change and the shorter Eclipse camera move. Neither subsequent change modifies a mesh. The later UV refactor separately reproduced all 20 source meshes by material, position and UV, and both decal PNGs.

All 50 rebuilt images differed in file bytes. The [frame comparisons](Parity.csv) use FFmpeg peak signal-to-noise ratio in dB. Higher is closer. The lowest value was 41.48 dB at Coil. Reviewing Coil, Ravine and Biers side by side revealed no visible displacement of the art. To test whether capture itself contributed variation, a [repeat of the tracked package](Repeat.csv) with identical poses changed 49 of 50 files and reached 38.68 dB at Eclipse. The observed differences are consistent with run-to-run rendering variation. These results support repeatable appearance without identifying the source of every pixel difference.
