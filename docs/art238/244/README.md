# VLT-18 · Camp trestle

17 December 2026 · Codex · [#244](https://github.com/barnabyg/fierceRPG/issues/244) · [register](../../asset-register.md) · improvement within SCN-04. Start 09:00 GMT, including study and diagnosis. One existing design at three placements.

## Brief

The #238 Before package, Epic 2560 × 1440, shows a broad stable top at **Trestle**. Fire then Runa draw attention. The book almost vanishes against dark, studded boards. At **Binding** the repeating nail texture runs through seams and stripes the legs. The square rails give little indication of how they stay together. Component Q2 provisional, I4 × one step to Q3 = 4 P3. SCN-04 remains a separate Q3 provisional scene.

Adopt four planks, end cleats and keyed stretcher from the [Halls oak table description](https://fineart.hallsgb.com/auction/lot/lot-346---a-good-late-18th-century-oak-trestlerefectory-table/?au=288&lot=136947). Keep four existing leg positions to clear the roll beneath. Compare the [Skyrim smithy and Riverwood Trader studies](../../art165/references.md) for readable plank divisions and small goods over a darker counter. These are indirect comparisons with different lighting. Adapt the original recipe and [project timber](../../shop02/grain/README.md) to correct grain, warm the top and keep metal confined to fastenings. No need to buy, generate a concept or bring in external art.

Keep the 160 × 71.9 cm envelope, four floor contacts, level 78 cm pickup surface, clearance, Runa, route and firelight. Inspect camp approach, near contacts, pickup and exit in motion. Reserve **Boards** for integration. Check both CombatRoom tables, the sample book and blade. Require all three Epic 1440p runs at p95 ≤ 16.67 ms per measured segment. Shared captures, revision identities, review and timings belong to [#238](https://github.com/barnabyg/fierceRPG/issues/238).

## Trial and reproduction

1. The original FBX failed a downward ray at the practice shield centre. Offset the seams of four unequal boards, cleat the ends, expose the stretcher keys and seat four collared feet. Expect warmer grain under the journal and a clearer joint silhouette from the end. No changes to lighting or pickup positions.
2. Repeated the export and import in a second empty staging project, limiting import to the selected mesh. Keep the second result for packaged review. Both Unreal imports report local bounds ±80, ±35.95, 0–78.04 cm. Only end pins rise 0.04 cm above the working surface. BlockAll still uses the visible triangles, so the new shoes and keys need an in-game snag check.

From the repository root with PowerShell 7, Blender 5.2.2 on PATH and Unreal 5.9 as in the [Windows setup](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/RebuildSupplies.ps1 -Name Trestle
```

[CarveSupplies](../../../Scripts/CarveSupplies.py) uses deterministic centimetre dimensions with the pivot at floor centre, X along the rails and Y mirrored in Blender. Adjust board boundaries in pairs, keeping the 0.1 cm gaps off pickup centres. Grain runs 160 cm per tile, 37 cm on end cuts. Stain is sRGB, with a 12% lift on handled edges. [ImportSupplies](../../../Scripts/ImportSupplies.py) retains vertex paint on Heartwood and binds the existing Vault iron. Keep only [Trestle.uasset](../../../Content/Supplies/Trestle.uasset). The FBXs and import logs remain under Saved/Trestle-*/Saved. Placement in [VaultGameMode](../../../Source/HollowVault/VaultGameMode.cpp) is unchanged at (610, −235, 0) and (70, ±120, 0).

Blender reimport checks in the 8ac7959 worktree found the same 2,340 triangles, corner UVs and material assignments in both trials. Rays hit z = 0 under all four feet and z = 78 at the journal, tonic, ledger, sample blade, practice sword, dagger and shield centres. The other five exports matched the original by sorted triangles including UVs and materials. Raw order differed for the ferry fitting. No sibling packages were replaced. These checks cover geometry and support points only. Clean integrated rebuild, independent repetition and packaged motion remain separate checks.

## Manual play

Use the same prerequisites from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Complete the lesson and descend to Runa. Approach the fire, circle as far as the wall and seat permit using WASD and mouse look, and inspect each foot and the blanket. Check that the book and tonic sit flat, take both with E, read the clue with Tab, arrows and Enter, and turn back into the aisle. Expect no snag, hidden face, changed reach or practice items.

For the two practice placements run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -CombatRoom -Launch
```

Check the shield on one table and the sword and dagger on the other. Move between the ends, take all three with E and return through the gap without catching a foot.

## Decision pending integration

Hold Q2 P3 until independent judgement. Compare the approach, close view and reserved angle with and without supplies. Record blind results, focus, timings, human play and any misses in the batch review. No human play recorded here. Estimated six agent minutes including study, isolated checks and handoff, under one minute of concurrent machine rebuilds. One design trial, one repeat by the maker, no redesign or external licences. £0 purchases or commitments. Service charges unknown.
