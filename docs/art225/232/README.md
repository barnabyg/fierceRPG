# VLT-11 · Root Chapel · #232

17 December 2026 · Codex · [Register](../../asset-register.md) · [#225](https://github.com/barnabyg/fierceRPG/issues/225)

Effort began at brief review. Family I4 Q3 → Q4 P3. Test whether unequal fork heights and anchoring feet frame the tablet while preserving the wisp, steps and shortcut.

## Trial 1 · grip the stair

The fresh packaged Deep baseline (d424d5c, 2560 × 1440, settings and captures in the batch record) shows the **gold** fan at right of the pillar in Shrine. Several feet end in mid-air. In Chapel the upper runs are nearly parallel, with small forks repeating in a row. Retain provisional Q3 for the component pending motion. Roots looks away at [RootFall](../../../Scripts/CarveDeep.py), a regression view only. Switched the holdout from Shrine to a new Apse sidestep at (6650, 877, 475) before editing because Shrine was needed to identify the right surface.

Use [Ta Prohm, Angkor 32](https://commons.wikimedia.org/wiki/File:Ta_Prohm,_Angkor_32.jpg) for spung roots against masonry and the [Western Ghats gameplay reference](https://blog.playstation.com/?p=193212) for the readability of an approach to a shrine through dense growth. Reference targets only. No copied materials, generated studies or paid assets. Reuse the existing Ivory finish and model the gaps in depth so they survive a turn.

Two heavy runs descend from the split. One throws a high branch behind the halo. The other rolls out over a lower tread. Smaller forks turn back into the wall. Expect clear triangular openings and shorter shadows near the feet. Keep the single [non-colliding placement](../../../Source/HollowVault/VaultRoutes.cpp) at (6960, 980, 320) cm. Local X 40 is the back wall, Z 360 the ceiling. The landing ends at Y 45, then each 25 cm tread drops 20 cm. Keep the landing roots behind or beside the [116 cm shrine base](../../../Source/HollowVault/VaultChapel.cpp) at local (−130, −130, 0). No changes to shrine, later roots, reward, enemies, sound, lighting or routes.

## Rebuild

Use Blender 5.2.2 on PATH, UE 5.9 and PowerShell 7.2+ from the repository root.

```powershell
pwsh -File ./Scripts/RebuildApseRoots.ps1
```

[CarveRootChapel](../../../Scripts/CarveRootChapel.py) uses fixed centreline knots with radii of 1–22 cm and VaultCuts UV seed 347. Preserve the buried ends when moving a fork. The isolated path skips audio. [ImportApseRoots](../../../Scripts/ImportApseRoots.py) binds M_Ivory with its existing rock maps. Only Content/Supplies/ApseRoots.uasset returns from Saved/ApseRoots-*/. No sibling exports.

Two Blender and null-RHI Unreal runs in fresh staging projects matched bounds (−142.20, −248.41, −104.07) to (44.84, 207.99, 384.09) cm. Each reopened FBX had 3,417 vertices, 6,794 triangles and zero non-manifold edges. SHA-256 prefixes of ordered tuple lists matched for positions 371e11d88b52, faces 23abe9fba2d2 and UVs c44dabe731b5. Package hashes differed (196fe9ca and 3ef5bbc5). Each import uses a unique source path. Further binary drift and visual equivalence remain unverified.

## Play and decision

With the [Windows prerequisites](../../../README.md#play-on-windows), launch from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Enter the chapel, track the wisp and sidestep up the stairs. Look for depth between the forks, planted tips and a clear tablet and trail. Use the shrine for 25 XP, check the reward and return through the shortcut. Verify Epic 2560 × 1440 p95 ≤ 16.67 ms on each final run.

Keep for comparison only. Independent grades, blind votes, matched motion including Apse, manual play, packaged routes, timing and final decision await integrated review. No family upgrade. Estimated agent effort 5 min including setup, lint corrections and repeat checks. About 30 s overlapping machine work. No visual rework, independent rebuild or human play here. Shared packaging and review separate. £0 spent, no new subscription, service cost unknown.
