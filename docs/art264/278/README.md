# VLT-04A · Hearth stones · #278

17 December 2026 · Codex · Square and vault camp · [Locked originals](../265/Originals.md) · Q3 provisional → Q4 target

The flames draw attention first. SquareRingNear is weakest. The dark front stones merge with the shadow and a continuous pale bowl separates them from the fuel. RingNear washes the inner faces in bright orange. Aim for separate shoulders bearing on the floor and a transition to charcoal on the fire side. Use the [Canoe Island reference](../265/References.md) for placement only. Scorch depth is inferred. Compare legibility against the linked underground gameplay lead when equivalent views are available.

## Construction and checks

- The original outside edge stops 13–16 cm above the bowl base. Draw it down around the existing 13 clefts, widen the shoulders and taper the feet. Leave the central 39 cm radius in place. The original placement sinks the ring 5 cm at camp and places it flush in the square.
- Inspected a construction-only Blender CPU render from the reimported FBX (local Saved/Construction.png and Construction.fbx). The first pass narrowed one axis by 3.6 cm. Restored both extents and welded coincident UV splits to keep shading continuous. Retained face corner UVs. Check stretched grain on the lower faces in game.
- The final CPU preview (Saved/Hearth.png) shows the darker fire side and pale outer shoulders without texture maps. The Hearth colour layer varies with inward normal, radius and angle. #283 owns the material multiply and packaged checks. Construction in game before wear remains unverified. Inspect with the original material first.
- Blender 5.2.2 staging export and reimport gave 122 × 120.71 × 32.71 cm, 3,887 triangles, the stone_fire_pit slot and all 137 outer boundary vertices at zero height. Ruff format, Ruff check, mypy and whitespace checks passed. No fuel, animation, guard, light or placement edits.

## Rebuild and play

[Camp recipe and rights](../../camp.md) · [Controls, launch command and prerequisites](../265/README.md). Reuse Sebastian Platen’s CC0 Poly Haven Stone Fire Pit 2k scan and checked-in maps. Scripts/Camp/Hearth.py runs automatically in ShapeCamp after centring in metres. Remove that hook and restore the original finish to revert on rebuild.

Circle the square fire and camp fire, lower the view and reverse past the logs. Expect separate feet meeting the paving, dark inner lips, unchanged fuel and flicker, and the same stopping distance and passage. Compare Ring and SquareRing through approach, near and moving views. Independent review, sibling checks, performance and player checks remain with integration. No grade awarded.

Estimated active maker time 5 minutes including 2 minutes of rework. Shared import and review excluded. £0 spent.
