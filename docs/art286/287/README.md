# First passes · original controls and instructions · #287

17 December 2026 · [Spec](https://github.com/barnabyg/fierceRPG/issues/286) · [Register](../../asset-register.md) · [Construction and gameplay references](References.md)

The selected artwork dates to fbd72f7, 16c0e86 and ad568c4. #178 added individual deposits and #255 repositioned one soot projection. Preserve those placements. The forecourt forge and the Armoury share a body. The gold shrine fan and the four improved tablet niches are separate assets. Keep the trestle, clue surfaces, collision, projections, light, fuel and water states fixed.

## Test instructions for every record

Use a Windows checkout with the project prerequisites, Unreal 5.9, Blender 5.2.2, PowerShell 7 and FFmpeg on PATH. From the project root, prepare and launch with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Use WASD and mouse look. Press E at prompts. Walk around Bryn’s forge and complete the lesson. Follow the stair down to Runa. Hold Left Ctrl to crouch and look below the table. Release it to stand. Look at the floor and above the fire, then along the damp wall. Speak to Runa and collect the tonic and journal. Press Tab to open the pack, use the arrow keys to select the journal and press Enter to read. Press Esc to go back. Turn quickly, look away, return and try interacting near the changed surfaces. Expect the same prompts, movement and pickup access.

Visit the Bell Cistern and fight the sentinel. Press R to draw, left-click to strike and right-click just before impact to block. Press R again to stow the weapon. Check the rack and follow the wisp route through the chapel. Turn on the stairs, return via the shortcut and inspect both bridge landings and the lower climb. Compare Mara’s ledger with the Registry, read the tablets and approach the shaft. Check the waterline at the Ferry Grave before and after each drop and the return past the wreck. Check the Belfry, burial hall and treasury floors. Expect clear cues and passage by either route home with the Namesake.

## Control

Original production tree f2dfce5 includes #263 and #285. The verified f573a22 package came from an identical Git tree. [Original container and executable SHA-256](Hashes.csv) · [three uncapped timing rounds](Results.csv). Use Epic 2560 × 1440 on the same hardware, VSync off, 100% scales and no dynamic resolution. Profile Market, Journey, Vault and Deep in isolation from capture. Require p95 ≤ 16.67 ms per measured segment per run.

After packaging use `pwsh -File ./Scripts/ReviewTraces.ps1 -Group All` for the dedicated cameras. The [route](../../../Source/HollowVault/DeepReviewTest.cpp) records 60 frames per shot at 30 fps from a 60 Hz simulation, Epic 1280 × 720. Keep the reverse shots ending in Back for independent review. The low bedroll camera is a diagnostic angle. Use ordinary Journey and Vault for player visibility. Record original, construction and finished views independently.

| Record | I | Goal | Maker views | Intended read |
|---|---:|---|---|---|
| [VLT-05A · Runa’s woven runner](https://github.com/barnabyg/fierceRPG/issues/288) | 3 | Q3 | Runner | A woven edge, fringe and folds that settle against the floor beneath the trestle, leaving the aisle inlay clear. |
| [VLT-05B · Strapped bedroll](https://github.com/barnabyg/fierceRPG/issues/289) | 3 | Q3 | Bedroll | Rolled layers, believable compression under the straps and clear support on the lower crossbar. |
| [VLT-10B · Shared forge body](https://github.com/barnabyg/fierceRPG/issues/290) | 4 | Q4 | Smithy, ForgeBody | A working hearth with masonry carrying the hood, a well-defined lip and a legible mouth in daylight and firelight. |
| [VLT-05C · Soot deposits](https://github.com/barnabyg/fierceRPG/issues/291) | 3 | Q3 | Soot, CeilingSoot, FlueSoot | Fire residue that follows the source, thins towards its edges and leaves stone joints and iron visible. |
| [VLT-05D · Damp seepage](https://github.com/barnabyg/fierceRPG/issues/292) | 4 | Q4 | Seep, Runoff | Water that appears to have travelled down joints and collected at the foot of masonry, with distinct wet and dry areas. |
| [VLT-11A · Root Chapel wall and stair roots](https://github.com/barnabyg/fierceRPG/issues/294) | 4 | Q4 | WallRoots, StairRoots | Branches taper into joints and follow the steps without blocking the landing or competing with the shrine. |
| [VLT-08A · Fractured memorial tablets](https://github.com/barnabyg/fierceRPG/issues/295) | 3 | Q3 | Fracture | Broken tablet edges and remaining cornices that belong to the same wall along the Bridge of Names. |
| [VLT-13A · Registry masonry around the final crossing](https://github.com/barnabyg/fierceRPG/issues/296) | 4 | Q4 | Gap | Fitted uprights and a continuous stone sill frame the missing entry while leaving the ruled spaces and sign clear. |
| [VLT-17C · Traffic wear](https://github.com/barnabyg/fierceRPG/issues/297) | 3 | Q3 | Wear, DeskWear, FlagsWear | Scuffed stone follows feet through the rooms. On the Tollhouse desk the shared finish looks like hand wear at a smaller scale. |
| [VLT-17D · Mineral waterlines](https://github.com/barnabyg/fierceRPG/issues/298) | 4 | Q4 | Scale, LockScale, HullScale | Irregular mineral crust and silt follow former water levels without resembling a current level mark or a reflection. |

## Integration boundaries

One integration owner stages the selected packages. Keep individual changes reversible. Use fresh temporary projects for the [lodgings](../../../Scripts/RebuildLodgings.ps1), [Armoury](../../../Scripts/RebuildWatch.ps1) and [Deep](../../../Scripts/RebuildDeep.ps1) workflows. The Watch wrapper normally selects the mace. Use its same export and import with only Armoury/Forge.uasset selected. For Lodgings select TravellersKit, Soot and Seep. For Deep select RootFall, BrokenTablets, LedgerStone, Wear and Scale. Leave unchanged materials, unrelated outputs and sounds in their original packages. Compare the independent Blender exports by material, positions and UV, and compare unchanged textures and audio by bytes. Preserve both random streams when changing cut counts. Check the two wool items separately before combining.

No new purchasing. Use original procedural work and existing project materials. Document version, rights, active effort and rework per design. Independent grades precede blinded preferences. Credit each visible feature separately and record any missing evidence.

## Original assessment · 17 December 2026

First focus at approach, then the weakness on walking in. Each row above is an open record with a predicted benefit. Treat each closing frame as the close inspection angle, subject to normal play confirmation.

| ID | Provisional | First focus and reason to change |
|---|---|---|
| VLT-05A | Q3 | The warm woven field works. The repeated rigid fringe and flat hem give away its construction at the near edge. Improve the way the cloth rests. |
| VLT-05B | Q2 | The table dominates. In shadow the roll reads as a dark cylinder with faint straps even on approach. |
| VLT-10B | Q2 | Fire draws the eye past a black lip and regular grid of blocks. The weight above the opening needs support. |
| VLT-05C | Q2 | The dark spot reads as a soft circular stamp on the rib. Break the perimeter and thin the centre over joints. |
| VLT-05D | Q2 | Hard edges of dry blocks dominate an almost invisible wash. Give the runoff a direction and a collecting edge. |
| VLT-11A | Q2 | Parallel striped tubes bend abruptly at forks, especially on the stair. Vary girth and contact. |
| VLT-08A | Q2 | Straight vertical cuts draw the eye before the fractured masonry. Carry the break across depth. |
| VLT-13A | Q2 | Repeated uprights appear detached from the shallow sill. Frame the gap with supported ends. |
| VLT-17C | Q2 | A dark patch beneath the keeper dominates while scuffs are hard to find on the desk. Break up the footprint at both scales. |
| VLT-17D | Q2 | Smooth mossy bands sit above the live water. Distinguish old residue through broken edges. |

Control preparation began at 16:17 UTC. Ryzen 5 7600, RTX 3090, driver 32.0.16.2147. All 69 timing segments passed, worst p95 11.845 ms. The [observation build](Observation.csv) adds test cameras. The first sweep exposed obstruction by a pillar, keeper and wheel. We retook SeepBack, WearBack and LockScale before production. The lock rail still frames the far wall. Review is based on stills and decoded sequences, with real-time playback outstanding. [Control fingerprints](Fingerprints.csv) cover the dedicated views.

### Projection map

Retain the transforms and material paths in [camp](../../../Source/HollowVault/VaultCamp.cpp) and [Deep](../../../Source/HollowVault/VaultDeep.cpp). Recheck the same contacts when adjoining meshes change.

- Soot covers camp floor and ceiling plus the Armoury fire surround, ceiling and floor.
- Seep covers three camp wall projections, the cistern rim, walls and runoff, two chapel walls, the lower bridge, two Ferry Grave floor patches and the [Registry wall](../../../Source/HollowVault/VaultDeep.cpp#L142). We assessed that wall only in the ordinary Deep Registry and Niches views with the other finishes in place. There are no dedicated bare or coverage views of that seep.
- Wear spans both bridge approaches, burial hall, treasury, Tollhouse desk and floor, Registry and Belfry.
- Scale covers the cistern lips and short bands, lock walls and the wreck. Compare Seep alone at the cistern first, then with Scale.

The original two exports matched on 14 meshes by geometry, slots and UVs, six PNGs and two WAVs by bytes. All five packaged content files match across the two builds. Only the test executable changed.

### First construction check

[New cloth and forge with original deposits](ShapeA.jpg) · [Bare surfaces](Bare.jpg) · [First projection](MaskA.jpg) · [Corrected projection](CorrectA.jpg). Read the frames in pairs from left to right. For the bare diagnostic set the four stamp opacities to zero in temporary exports. For coverage substitute linear RGB (1, 0.12, 0.025) with candidate opacity. Reimport just the selected textures. The hearth stones obscure the floor centre, the ceiling projection crosses the rib and the hood casts a strong shadow. The wall test exposed the axis reversal before choosing the final finish. Repeated the coverage capture after correction and restored the authored colours for review. None of the diagnostic textures ship.

### Deep construction check

[Bare underlying surfaces](BareB.jpg) · [Construction and coverage](MaskB.jpg). The packaged diagnostic retains the first group's finished damp projection. The root forks follow the stair edges, the bridge fractures descend across the wall and the Registry sill joins the uprights. Red diagnostic colour on the traffic and mineral masks shows the projected extents. The desk projection touches the book, the hull projection reaches the gunwale and the lock rail partially frames the wall. Inspect the finished colours there before retention. Compare the Bell Cistern to Runoff with only the new seepage and to Scale with both treatments. Wear and Scale have separate fields of application. Keep their transforms fixed.
