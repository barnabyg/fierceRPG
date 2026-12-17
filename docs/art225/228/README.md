# VLT-04 · Shared firewood · #228

17 December 2026 · Codex · [Register](../../asset-register.md) · [#225](https://github.com/barnabyg/fierceRPG/issues/225)

Effort starts at brief review. Family I4 Q3 → Q4 P3. Component grade pending packaged evidence. Keep both hearths, flame, light and greeting fixed. Aim for readable split ends at the rim and supported stacks in the square and camp. Reserve the opposite approach for review.

## Trial 1 · split billet

Baseline d424d5c. In the [earlier greeting view](../../camp-lodgings/AfterRunner.jpg) the logs have dark, nearly featureless cut ends beside much brighter strips. Use the existing contrast against the stone and preserve Runa as the focus. This design reference predates the batch. Fresh matched Market and Vault evidence, external reference review and settings belong to the integrated #225 comparison.

Replace the faceted cylinder with one tapering section. Two cleft planes meet a rough bark arc. Uneven cuts open on opposite sides, with a dark lip, bands of end grain and a scorched waist. Expect rolled pieces to expose different planes. Retain the existing [CC0 Pine Bark by Dimitrios Savva](../../camp.md) diffuse and normal maps. Multiply by corner colour in one material with fixed roughness 0.88 instead of sampling the packed mask. This adapts the existing source without buying a separate set or adding texture memory.

Keep the 54 cm nominal length, centre pivot and local Z axis. [Seven square logs](../../../Source/HollowVault/VaultVillage.cpp) cross the same centre at 2 cm height intervals. Their sections already overlap. [Eight camp logs](../../../Source/HollowVault/VaultCamp.cpp) sit on a 17 cm radius with varied lengths and roll. One mesh means the square can still reveal repetition. No changes to transforms, collision, scanned hearth, lighting, flames, embers or conversation.

## Evidence limits

The earlier camp greeting guided the trial. There is no recorded fresh pre-edit check of both packaged stacks, external construction study or matched professional footage for the billet. [Combined review](../236/Comparisons.md) supplies a later comparison at both placements. The reviewers did not record first focus and inferred purpose separately.

## Reproduction

Use Blender 5.2.2 on PATH, UE 5.9 and PowerShell 7.2+ from the repository root.

```powershell
pwsh -File ./Scripts/RebuildBillet.ps1
```

[CarveBillet](../../../Scripts/CarveBillet.py) uses seed 15 and a profile in cm converted to metres for export. Keep the section close to 9 × 11 cm and adjust the split shoulders or cut depth before changing scale. [ImportBillet](../../../Scripts/ImportBillet.py) uses the checked-in textures in an isolated project. Keep only Content/Camp/Billet.uasset and M_pine_bark.uasset. FBX and logs stay under Saved/Billet-*/Saved. The full camp recipe delegates to the same scripts and was not run.

Two separate Blender exports and null-RHI imports succeeded. Reopened FBX data matched exactly across runs. SHA-256 prefixes for ordered Python tuple lists were d0635793 for positions, 4f084989 for faces, e2b1f4dc for UVs and dd70fcd0 for corner colours. Both had 416 vertices, 828 triangles and zero non-manifold edges. Unreal bounds matched from (−3.13, −5.46, −28.49) to (5.86, 5.72, 28.19) cm. Both Unreal package hashes changed on regeneration. Each import creates new packages in a unique staging path. Binary differences beyond generated metadata remain unverified. No sibling package changed.

## Play and decision

With the [Windows prerequisites](../../../README.md#play-on-windows), run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Circle the square fire, pause by the rim and check the reverse approach. Enter the vault, watch several flame cycles beside the logs and speak to Runa. Look for distinct cut ends and shaded crossings, no new gaps or clipping, an unobstructed greeting and clear movement. Check turns for shimmer. Require each final Epic 2560 × 1440 run to meet the #225 segment p95 budget of 16.67 ms.

Retain for packaged comparison only. Component grade, independent assessment, blind votes, motion, manual play, automation and timing remain open at source handoff. No family upgrade. Estimated agent effort 5 min including setup, lint fixes and reproduction, with about 1 min of overlapping machine work. No placement edits, visual rework, human play or independent replication here. Shared review and packaging accounted separately. £0 spend, no subscriptions added, service costs unknown.
