# Ferry Grave mooring line · VLT-09A

17 December 2026, Codex, started 11:02. [#257](https://github.com/barnabyg/fierceRPG/issues/257) under [#251](https://github.com/barnabyg/fierceRPG/issues/251). Improve VLT-09 in SCN-05, single placement. [Register](../../asset-register.md) importance 2, ? → Q3.

## Before editing

In packaged Deep at f79e213, Batch251/Before/Details/Line and Coil and frames 0, 29 and 59 of both Film clips, the hull catches the eye first. The winding is clear below it. Its regular gaps and square change of direction suggest a metal heating element up close. The end disappears in shadow. Provisional Q2, score 2. Reserve live Ferry for integrated review.

Follow [James Lever’s three-strand construction](https://jameslever.co.uk/pages/manila-rope) for the lay, leaving the factory finish and bright tan out. Keep the irregular dark waterline from [The Witcher 3 wreck comparison](../../art165/references.md) and the [existing hull](../../art165/168/README.md) in focus. The reference distance and light differ. Look for slack turns touching stone at −80 cm, visible twisting when looking down and a ragged break away from the hull shadow. No sparkle, prompt, route obstruction or change to strakes and flood boards. Keep the #251 frame budget. Use original geometry with the existing Oak finish for the dim wet colour, avoiding an additional material or purchase. No external assets or licence changes, £0.

## Trial and decision

[CarveDeep.py](../../../Scripts/CarveDeep.py) winds three seven-sided strands on a 31 cm lay around 3½ uneven turns and an S bend. Offset each centre 1.35 cm with 1.36 cm strand radius, then taper over separate 12–23 cm tails. World origin in cm, Y mirrored in Blender, seed 131 and VaultCuts seed 347. Keep Oak with 87 cm projection and restore the UV stream after the first strand’s draw. No interaction, lighting, collision or material changes.

From the repository root with Blender 5.2.2 and Unreal 5.9, run `pwsh -File ./Scripts/RebuildLandmarks.ps1 -Name Mooring`. [Recipe](../262/Rebuild.md). ImportDeep uses Vault finishes. Keep only Content/Deep/Mooring.uasset. Scratch reimport in Blender against the 51c4327 control showed 2,084 → 16,326 rope triangles reaching −80.51 to −75.09 cm. Floor overlap at the lowest point is 5 mm. The other 16,788 triangles and nine sibling meshes matched by sorted triangle positions, corner UVs and material names. Both decal PNGs matched bytewise. First comparison used metre bounds on centimetre data, corrected before recording results. Renamed endpoint variables after import for type checking. No binary identity claim.

Keep for combined review only. Packaged appearance, comparison to Q3, moving highlights, blind votes, performance and clean independent rebuild remain open. Retain provisional Q2 until checked.

## Play

From the repository root with [Windows prerequisites](../../../README.md) installed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Enter Ferry Grave. Check high water, drain and approach from the wreck. Follow the coil alongside the hull, looking down and turning back. Expect uneven turns with three torn ends on stone and no pickup cue. Check the flood boards and hull, collect the roll and fitting separately and confirm each still responds. Compare matched Line and Coil stills and motion with the same water state. No human play recorded.

Estimates in minutes, 4 direct agent including 0.5 rework on types and comparison scale, 1.3 machine including exports and import, partly concurrent. Shared staging, captures and review counted centrally. No purchases or new commitments. Agent service price unknown.
