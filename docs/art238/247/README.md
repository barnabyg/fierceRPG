# Tollhouse · VLT-15 clerk’s shelves · #247

17 December 2026 · Codex · started 09:01 UTC · [register](../../asset-register.md) I3, family provisional Q3 P3. Improve the existing wall unit only.

At 2560 × 1440 the packaged #238 control Receipts draws me to the lantern first. The cubbies identify an office behind the counter. Slots exposes the identical five piles of three bright slabs suspended above thin boards. Timber grain runs across the dividers. Component Q2 provisional, gap to Q4 scores 6 P2. Keep three bays and several vacant slots. Give the case a projecting cap, fitted cheeks and pegged joints. Seat irregular folios with bound and loose edges well inside the rim. Check the [Met’s secretary, no. 60](https://resources.metmuseum.org/resources/metpublications/pdf/Extravagant_Inventions_The_Princely_Furniture_of_the_Roentgens.pdf#page=209) for chamfered casework and compartment depth, omit its gilding. Compare silhouettes and sparse highlights inside dark recesses with [Riverwood Trader](../../art165/references.md). No generated concept needed.

Keep width 149 cm, overall height 112 cm and back at local X +8. Preserve the desk, lantern, signs, lighting, interaction and route. Check the approach, nearest view and turn between Flooded Lock and Registry for seated paper, distracting highlights, repetition and false prompts. Reserve ClerkWall for integration. Require convincing moving views and three uncapped Epic 1440p runs at p95 ≤16.67 ms each. Adapt existing project geometry and finishes. No purchases or new licences.

## Production and checks

1. The 8ac7959 Blender export failed a seat check. Lowest paper was 3.5 cm above the bottom ledge. Divide the uprights at the ledges, turn their grain vertically and frame the top row with scalloped heads. Five staggered stacks now grow upwards from the boards. Three have bronze bindings. Add a sixth group of rolled receipts. Initial import passed, but the continuous spiral loses radius before it reaches the next roll.
2. Preserve the 5 cm outer radius through both bearing points and nest the fourth roll over two lower ones. Sink the bindings deeper to meet even the shortest layers. In the fresh FBX each pile and all three lower rolls have paper vertices at the relevant ledge top (−51.5, −17.5 or 16.5 cm, tolerance 0.01 cm). Check the roll shadows and brightness in play.

From the repository root in PowerShell 7 with Blender 5.2.2 on PATH and [UE 5.9 for Windows](../../../README.md#play-on-windows) run

~~~powershell
pwsh -File ./Scripts/RebuildBelfry.ps1 -Mesh ClerkShelves
~~~

[CarveBelfry](../../../Scripts/CarveBelfry.py) uses VaultCuts seed 347 in centimetres, Z up, front −X, pivot inside the back at world (4482, −1410, 190). Keep ledge levels and the 5 cm thickness together when changing the piles. The [import](../../../Scripts/ImportBelfry.py) stages the full set under Saved/Belfry-* and copies only Content/Belfry/ClerkShelves.uasset back. No hand edits. [Nonblocking placement](../../../Source/HollowVault/VaultRoutes.cpp) unchanged. The [collar trial](../248/README.md) kept the old shelf UV sequence. This revision replaces that shelf and drops its obsolete offset compensation.

Two fresh final staging runs by the maker passed UE import and reload with zero warnings. Both resolved Oak, Paper, Iron and CastBronze. The [surface comparison](../../../Scripts/Village/check_grain.py) matched all 12,340 triangles including material and UV between runs, both before import and after UE re-export. Previously 1,440 triangles. Package sizes differ (302,070 and 301,815 bytes) with separate staging paths. Exact binary differences unresolved. Kept the second. Bell, wave and collar geometry, materials and UV matched 8ac7959. Both sounds matched byte for byte. Ruff formatting and lint passed.

## Player check

From the same root with the same Windows prerequisites run

~~~powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
~~~

Walk with WASD to the Tollhouse counter. Look up with the mouse, sidestep beneath the shelves and turn towards Flooded Lock and Registry. Return past the counter. Expect distinct stored paperwork in shadow without a pickup prompt, readable signs and clear movement. Use E to inspect the wall inscriptions as before.

Candidate only. Matched package, held-back view, independent ratings, uninterrupted motion, manual play, timing and independent reproduction await #238 review. Estimate 4 minutes active agent time including 0.5 minutes fitting adjustments, 1.5 minutes machine time partly overlapping. Shared staging charged to #248. £0 spent, no commitments, service charges unknown.
