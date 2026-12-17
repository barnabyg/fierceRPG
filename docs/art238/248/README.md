# Mourning Belfry · VLT-15 pier collars · #248

17 December 2026 · Codex · started 08:47 UTC · [register](../../asset-register.md) I3, family Q3 provisional P3, target Q4.

## Control and intent

The [packaged entry](../../art165/190/FinalBelfry.jpg) shows the bell and Warden clearly between the piers. Look at the white straight line on the near returns, the three blunt teeth on each far pier and the steps of open air between stacked plates. The bands read as tape and the feet largely disappear into the shaft. The [rope view](../../art165/190/Rope.jpg) tests target prominence but misses the collars. My component baseline is provisional Q2. The landing by the Bridge of Names has extra stone shoulders worth preserving.

Use the [camp ribs](../../../Scripts/CarveCampRibs.py) for stepped beds, softened arrises and bronze set into a darker surround. Keep the passenger tablet rhythm and the existing square shafts. Follow the [earlier metal and masonry references](../../art165/185/README.md) for small highlights in shadow. The smithy has different lighting and the Kagrumez chamber remains an unverified lead. Existing local design suffices without a new concept or purchase.

Fit the lower moulding over the 108 cm foot and around the 94 cm shaft. Seat the top under the 102 × 122 cm bronze bearing at 500 cm. Preserve four instances, original collision, the Warden’s lift, pulse, recovery, bell and lights. Inspect from the aisle, under both ends of each yoke and while circling. Hold back the reverse turn towards the bridge stair. Require clear telegraphs, no glare or surface shimmer and p95 ≤16.67 ms in each of three uncapped Epic 1440p runs.

## Fit and rebuild

The first check against dc42075 used existing packaged views. The new 1440p [Deep](../../../Source/HollowVault/DeepReviewTest.cpp) controls became available during the trial. Bands shows a plain bright corner beside the Warden and Capital puts dark tablets against a dark beam. Bases shows why the foot is missing. [TollingFloor](../../../Scripts/CarveDeep.py) wraps the collision shaft with stone out to 53.5 cm. Reserve Piers for the integration review.

1. Replace the disconnected plates with splayed beds, iron edges and corner fasteners. Use the existing CastBronze finish to break the long reflection, with brighter studs and pointed stone inserts framed in bronze on both X faces. The first inserts projected through the [stair corbel](../../../Source/HollowVault/VaultBelfry.cpp) by 2.5 cm on paper. Reduce their reach to 49.8 cm from the axis so the corbel hides the set on that pier.
2. The first foot fitted the collision shaft but ran inside the decorative facing. Widen the lower strap to clear it, then cap the upper ends of the facing at 243 cm. The three binding centres are 63, 255 and 478 cm above the floor. The upper bed ends inside the beam bearing. The maximum width remains 124 cm. The total height drops from 498 to 460 cm as the previous highest plate intersected the timber.

Use PowerShell 7 from the repository root with Blender 5.2.2 on PATH and the [Windows UE 5.9 prerequisites](../../../README.md#play-on-windows).

~~~powershell
pwsh -File ./Scripts/RebuildBelfry.ps1 -Mesh PierCollar
~~~

[CarveBelfry](../../../Scripts/CarveBelfry.py) uses [VaultCuts](../../../Scripts/VaultCuts.py) seed 347 and centimetres, Z up, origin at the shaft centre on the floor. The original nine UV offsets are consumed for continuity with the shelf export. [RebuildBelfry](../../../Scripts/RebuildBelfry.ps1) creates a fresh staging project under Saved/Belfry-* and [imports](../../../Scripts/ImportBelfry.py) the full set. Only Content/Belfry/PierCollar.uasset returns to the game. Existing nonblocking placement, shaft collision, combat code, sound, lights and materials remain unchanged.

**Local checks.** An inward ray from the negative X side at 45 cm missed the control. The revised mesh caught all four axial rays at 45, 52, 63, 255, 479, 490 and 499 cm, beyond the facing below 70 cm. The collar increased from 660 to 5,276 triangles. Two fresh source exports matched in material, geometry and UV for every triangle using [unordered face counts](../../../Scripts/Village/check_grain.py). Against dc42075 the bell (2,840), wave (960) and shelves (1,440) matched, as did both WAV files byte for byte. Two fresh UE imports and reloads passed with zero warnings. Both resolved Granite, Iron and Bronze in Vault plus CastBronze in Cistern. Unreal re-exports matched across both runs on all 5,276 mapped triangles. The staged packages differ in size (130,140 and 130,329 bytes) and carry separate import histories. The exact binary differences remain unattributed. Retained the second.

## Player check and limits

~~~powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
~~~

From the same root, use WASD and mouse, E to interact. Recover the passenger roll and learn Edda’s rite before entering the Mourning Belfry. Circle all four piers during combat. Check that the Warden’s hammer and recovery remain distinct from the stationary bands when stepping out of cover. Inspect both feet and capitals after the fight, then toll the bell and turn towards the bridge. Expect clear footing, no false prompts and no moving highlights resembling the wave.

Candidate for these four placements only. Packaged improvement, independent grade, performance, manual play and independent reproduction await the combined review. Estimated active agent time 4.5 minutes including 1 minute of fit corrections, plus 1 minute shared staging work for #247 and #248. About 2 minutes overlapping machine time for imports and checks. Original project geometry and existing finishes only. No new licences, purchases or commitments, £0 spent. Service charges unknown.
