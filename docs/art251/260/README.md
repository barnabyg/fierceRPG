# Treasury processional aisle · VLT-16A

17 December 2026, Codex, started 11:07. [#260](https://github.com/barnabyg/fierceRPG/issues/260) under [#251](https://github.com/barnabyg/fierceRPG/issues/251). Improve VLT-16 in SCN-05, shared by [Deep and the focused Treasury room](../../../Source/HollowVault/VaultGameMode.cpp) at entrance X 8,800 and 4,400 cm respectively. [Register](../../asset-register.md) importance 3, ? → Q3.

## Before editing

Packaged Deep f79e213, Epic 2560 × 1440. Inspected reduced Batch251/Before/Details/Aisle and Border and Film samples 0, 29 and 59 from each clip. The gate and standards lead in Aisle. In Border an uninterrupted 6.5 cm dark channel between the flags and outer course widens at large diagonal breaks. It reads as separate stepping stones. Provisional Q2. Reserve the live return from the gate.

Follow [Westminster Abbey’s Cosmati pavement](https://www.westminster-abbey.org/history/explore-our-history/cosmati-pavement) for metal set into worn stone and the [Skyrim Riverwood comparison](../../art165/references.md) for legibility in shade. Reuse [the memorial reference study](../../art225/230/README.md). Neither matches floor motion here. Fit dark iron against the original bronze course, carry the standards’ diamonds along it in bronze and limit edge loss to shallow chips by the traffic line. Expect parallel guides without an apparent step or glitter. Keep the gate dominant, clearance, lights, traversal and #251 frame budget unchanged. Original work, existing Vault finishes, no third-party assets or licence changes. £0.

## Trial

[CarveDeep.py](../../../Scripts/CarveDeep.py) pairs 75 cm flags in 1.5 m courses along each side of three 3.5 m bays. Six nested clasps echo the standards. Walking-side chips run 3–12 cm and cut 1.5–6 cm deep. Stone rises 0.85–1.15 cm, iron bedding 0.5 cm and the highest bronze 1.48 cm above the unchanged floor. Local origin at Treasury entrance, Y mirrored in Blender. Wear seed 260. Keep Granite, add existing Iron and Bronze slots at 215 cm projection and restore the shared seed 131 and 347 streams after the original draw count. No light, decal, collision or gameplay edits.

From the root with Blender 5.2.2 and Unreal 5.9 run `pwsh -File ./Scripts/RebuildLandmarks.ps1 -Name ProcessionalWay` per [recipe](../262/Rebuild.md). Only Content/Deep/ProcessionalWay.uasset returned. Scratch FBX reimport against 1f978b4 found the original failed to reach 135 cm (129 cm). Now both sides reach 135.35 cm against 135.5 cm bay stones. Triangles 2,288 → 5,800. Nine siblings matched on sorted triangle positions, corner UVs and materials. Both decal PNGs matched bytewise. After import, spelled two integer Y coordinates as equivalent floats for type checking.

## Joint check · 17 December 2026

The first import combined construction and wear. To isolate the joints afterwards, a scratch copy of the carver replaced the two chipped corner points with one square corner at (74.55, 87) cm. It kept both wear draws so the heights stayed fixed. Blender 5.2.2 reimported 5,016 clean triangles against 5,800 retained. The clean flags span 87–125 cm from the centreline on both sides. Iron still reaches 135.35 cm, leaving 1.5 mm to the bay stone. All iron and bronze triangles matched the retained version on positions, corner UVs and material. The chips leave the outer joint and clasp geometry intact. This check covers geometry only. The clean version has no packaged motion or lighting comparison.

## Review

Run from the repository root with [Windows prerequisites](../../../README.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -TreasuryRoom
```

Walk between the standards, looking along the bronze near floor level and then down at a joint. Check the locked gate, look back, retrace both sides and take the Namesake. Expect continuous fitted trim, no flashes or apparent steps and unchanged prompts and travel. Inspect the empty seat and exit to Hollowmere. Compare matched packaged Deep Aisle and Border stills and motion before promotion. Retain provisional Q2 pending packaged shape, wear, traversal, human play, blind views, timing and clean integrated rebuild.

Estimated minutes, 3.5 direct agent including 0.4 comparison and type rework, 1 machine partly concurrent. Shared staging, capture and review counted centrally. Agent service cost unknown. No spend.
