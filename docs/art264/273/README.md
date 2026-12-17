# VIL-08B · Well windlass · [#273](https://github.com/barnabyg/fierceRPG/issues/273)

17 December 2026 · Hollowmere · [Register](../../asset-register.md) · importance 4 · provisional Q3 → goal Q4

## Construction

The [9d4637c control](../265/Originals.md) draws the eye to the pail and the pale wraps. WindlassNear is weakest. The shaft seems to slip through a row of separate discs. Rim loses the dark crank against the building. RimNear shows the water and pail below the assembly. Use the [Historic England roller, braced frame and market comparisons](../265/References.md) to judge the load path and how much of it survives in shade.

Keep the axle 160 cm above ground. Seat its journals in split bearing blocks on shod posts. Carry both slopes on ties and paired knees. Follow the stopped grip and tapered crank to a keyed hub, then along the spindle to the bound wooden cheeks. A continuous winding leaves the drum at the original moving line pivot (−12, 0, 158) cm. Leave the pail, roof, water and motion code intact. A 2.5° maximum swing shifts the pail base centre less than 4 cm sideways within the 60 cm bore.

## Candidate for #277

Rebuild [well()](../../../Scripts/Village/joinery.py) for /Game/Village/Well with the [family workflow](../265/README.md#rebuild-controls). Reused VaultCuts solids, project finishes and grain seed 347. Restore UV offsets at the water, roof and pail boundaries. Original construction from project inputs, no third-party assets or licence changes. Estimated 4 active agent minutes including 0.5 minute fit revision. £0 purchases.

Local Blender 5.2.2 checks in Saved/Baseline, Saved/First and Saved/Final. Increased the core radius under the rope to seat the winding and finished the last turn inside the cheek. Isolated final FBX readback matched all 1,656 WellBucket faces by position, UV and material against the pre-change export. All 4,752 slate and 92 painted surfaces survived. Well alone grew from 8,204 to 22,792 triangles before the masonry revision. Ruff format, Ruff check, mypy and diff checks passed.

Use the [single launch command and prerequisites](../265/README.md#repeat-the-controls) from the repository root. Approach from the stall, circle to the crank, follow the line through a full swing on each side and backtrack while trying E. Expect continuous contact, clear water, free passage, unchanged targeting and no new prompts. Hold wear until packaged comparison. Combined collision, visibility traces, sibling imports, human play, independent grades, performance and CI await integration.
