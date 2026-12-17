# VLT-15A · Mourning Belfry paving · #258

17 December 2026 · Codex · [register](../../asset-register.md) importance 3, grade unknown, Q3 goal. Improvement to [VLT-15](../../art238/248/README.md). Keep the four pier collars and [FX-04](../../art165/185/README.md) fixed. Reserve the live Warden and pulse for integration.

## Control and intent

Packaged f79e213, Batch251/Before, [Deep cameras](../../../Source/HollowVault/DeepReviewTest.cpp). Inspected Flags and Bed stills and four half-second samples per clip using the [shared settings](../262/Rebuild.md). At 4.6 m a straight join cuts across an unrelated floor crack. The small five by five grid stops short of the piers. At 2.2 m and moving closer the same broken pattern continues across adjacent stones. Both views show the pull and aisle. Neither covers all four feet. Provisional Q2, P3.

Adapt the principle of [Westminster’s cut stone inlays](https://www.westminster-abbey.org/history/explore-our-history/cosmati-pavement) to a pair of simple diamond rows. Omit rings and bright colours that might imitate an attack. Use the [Kingdom Come Deliverance II smithy](../../art165/references.md) as a check on highlight restraint beside a lit metal subject. Different camera and scene, no matching professional motion comparison. Reuse project cuts and licensed Vault stone, no new material, external art, purchase or licence change.

## Trial and rebuild

1. Carry a 276 cm aisle through both pairs of piers. Let the central run wear down to 0.7 cm above the floor at the pull. Widen its bevels and vary stone mapping so the joints survive the moving camera. Set twenty 32 cm granite diamonds into the clipped corners. Mitre eight stones around each 108 cm foot. Keep the entire surface within 1.4 cm of the original collision plane. Require a readable floor change at Flags and Bed, no exposed gaps at the feet and no distraction from the Warden. Keep p95 within 16.67 ms in three Epic 1440p passes.

From the repository root with [these prerequisites](../262/Rebuild.md) run

```powershell
pwsh -File Scripts/RebuildLandmarks.ps1 -Name TollingFloor
```

[CarveDeep.belfry](../../../Scripts/CarveDeep.py) uses world cm, Z up, Y reflected into Blender, seed 258 for the wear and 180–265 cm projection scale. Restore the old ten granite UV draws (two coordinates each) before the cladding. Keep only Content/Deep/TollingFloor.uasset from the fresh project. [Placement and collision](../../../Source/HollowVault/VaultBelfry.cpp) unchanged.

The Blender FBX check failed on 07368e4 at the first pier and passed on the revision. All sixteen foot faces have an above-floor paving vertex within 4 cm of their midpoint. This cannot rule out light leaks. TollingFloor grew from 7,288 to 17,476 triangles. Above 3 cm the triangles matched by material, corner positions and UVs rounded to five decimals. All nine sibling FBXs matched throughout by that measure and both decals matched byte for byte. Normals and binary package identity unchecked. UE import reported zero warnings and errors.

## Play and decision

From the repository root with [Windows build prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Follow the [Belfry route](../../belfry.md) after the hound, taking the roll and learning the rite. Circle all four piers under attack. Watch the entire amber wave from cover and strike during recovery. After combat inspect every return at contact distance for gaps or flicker. Toll the bell and check the stair opens as before.

Hold for packaged comparison, independent grading, play and timings under #251. No recommendation for reuse yet. Estimated four agent minutes including comparison, no post-import visual rework. About one minute overlapping machine time. Shared capture, setup and review counted centrally. No human authoring or direct spend, agent service cost unknown.
