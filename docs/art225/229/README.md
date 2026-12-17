# VLT-07 · Cistern bell · #229 under #225

Codex, 17 December 2026. Improvement to FoundersBell. I4, family Q3, goal Q4, P3. Keep the crossing fixed. Inspect the suspended weight from a spoke and the lip from below. Withhold the reverse approach.

Effort log started 06:11:46 before reference search. No purchases.

## Trial 1 · Read the weight of the casting

On the packaged Deep control at d424d5c (Batch225/Before/Deep/Cistern.png, 2560 × 1440) the arrival silhouette is distinct above the crossing. Three thin hoops interrupt the waist. The lower bands merge into the rolled edge, the crown looks like a black stem and every other link appears end-on. Q3 provisional for this view. It cannot establish underside detail. Compare the same approach, the nearest upward turn and the other two spokes. Reserve the reverse approach for review. Preserve the hound and far doorway in the arrival frame.

Use the crown, moulding wires and rounded sound bow in [Bells and Bellframes, p. 6](https://southwellchurches.nottingham.ac.uk/_nottsopenchurches/home_files/CHP_Bells_and_Bellframes.pdf#page=6) as construction cues. Compare restraint of highlights against dark timber in the [Kingdom Come Deliverance II smithy comparison](../../art165/references.md). Different camera and light limit the comparison. Adapt the original design and finishes to preserve the existing lozenges and sightlines. References only, no third-party pixels, generated studies, purchases or new licences.

Turn the bands and stepped lip into one continuous profile to split the bright stripe along the bow. Twin bronze canons reach into the strapped yoke. Straight-sided iron links alternate through a quarter turn with their inner tips meeting at 34 cm pitch. Expect a broader attachment and clearer gaps during approach. Keep the original oak supports, clapper, water, crossing, lighting and routes. Sole [placement](../../../Source/HollowVault/VaultRoutes.cpp) at (3990, −195, 0) cm. Mouth diameter 252 cm, lower edge 263 cm above the floor, lowest clapper point 224 cm.

## Rebuild

Run from the repository root with Blender 5.2.2 on PATH, UE 5.9 and PowerShell 7.2+.

```powershell
pwsh -File ./Scripts/RebuildFoundersBell.ps1
```

[CarveFoundersBell](../../../Scripts/CarveFoundersBell.py) uses seed 229 for UV offsets. Adjust the radius and height pairs in cm within the existing 126 cm radius. Keep the crossing-centred pivot, Y forward and Z up. [CarveCistern](../../../Scripts/CarveCistern.py) calls the same design and advances the old UV sequence for subsequent exports. [ImportFoundersBell](../../../Scripts/ImportFoundersBell.py) loads the existing finishes in an isolated project with complex collision as before. Keep only Content/Cistern/FoundersBell.uasset. FBX and logs remain in Saved/FoundersBell-*/Saved.

## Play

With the [Windows prerequisites](../../../README.md#play-on-windows), run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Enter the cistern, deal with the hound and cross each spoke in both directions. Pause just short of the mouth to inspect the yoke against the dome, then turn beneath the clapper. Look for a hollow, thick rim and joined links with steady reflections. Check clear movement beneath the bell and unchanged pool edges. Require segment p95 ≤ 16.67 ms on all three final uncapped Epic 2560 × 1440 runs.

Retain for #225 comparison only. Matched settings and captures, manual play, automated routes, motion, timing, independent grades and blind votes await integrated evidence. No family upgrade. [Register and history](../../asset-register.md).

## Repetition and effort

Codex ran two fresh Blender exports and null-RHI imports. Both reopened FBXs had 9,290 vertices and 18,008 triangles. SHA-256 prefixes of Python list representations matched for ordered position tuples (92f69fa170b1) and sorted oriented faces with UVs (c891f7de0b47). For each face pair its material index with the least cyclic rotation of its three (vertex index, UV tuple) corners. Raw face and UV order varied. Both imports assigned CastBronze, Iron and Oak in order, with bounds (−126, −126, 224) to (126, 126, 806) cm. Fresh Unreal package hashes differed (0e561386 and 18845d47). Generated metadata and ordering can vary. Other binary differences and in-play equivalence remain unverified. Kept the second import. No sibling asset changed or was rebuilt.

Estimated 5 active agent minutes including 1 minute of reproduction checks and formatter repair. About 3 minutes of overlapping machine time, mostly waiting for the shared Unreal build tool. No placement changes, artistic rework, human play or independent reproduction. Shared overhead and review accounted separately. £0 spend, no new subscriptions, unknown service cost.
