# VLT-16 · Treasury standards · #235

17 December 2026 · Codex · [Register](../../asset-register.md) · [#225](https://github.com/barnabyg/fierceRPG/issues/225)

Effort starts at brief review. Family I4 Q3 → Q4 P3. Keep both pairs on their marks and reserve the return view from the seat. Resolve repeated wear without distracting from the Namesake.

## Trial · folded repairs

The fresh d424d5c packaged Deep Treasury.png (Epic 2560 × 1440, batch capture) shows both far standards framing the sun gate. Their bright edges mirror one another all the way down to the points, even in the warm pool of light by the aisle. Near standards are cropped. Component Q3 provisional pending close and reverse inspection.

Adapt the existing [Standard](../../../Scripts/CarveTreasury.py). Use [Northampton Cu98–99](https://www.northants-archaeology.org.uk/images/files/archives/ndc-monog-2-st-peters-street/st-peters-07-other-finds-1.pdf#page=22) for riveted sheet repairs and the [Dark Souls III gallery](https://en.bandainamcoent.eu/dark-souls/news/new-screenshots-dark-souls-iii) as a gameplay target for readable metal against dark masonry. Reference only. Original geometry and project finishes, no copied imagery, generated studies or purchases. A decal would lose the fold in profile.

Add one reusable iron clasp with three bronze pin heads per face. Expect a break in the rim from the entrance and a readable fold at arm’s length. Keep the finials, counterweights, enamel, lower tips, lighting, seat, relic and gate unchanged. [Placements](../../../Source/HollowVault/VaultDeparture.cpp) in cm from entrance retain ±13° yaw, y ±253 and 97 cm square feet. Disable clasp collision and leave the blocking mesh intact.

| X | Y | Repair centre above floor | Edge |
| --- | --- | --- | --- |
| 310 | −253 | 209 | aisle |
| 310 | +253 | 241 | aisle |
| 650 | −253 | intact | next to seat |
| 650 | +253 | 217 | outside |

Reject first fit on dimensional inspection. A 3.4 cm cheek centred at 15 cm leaves 3 mm above the bronze and a flush top on the fold risks flicker. Recess the ends of the fold and use 4.6 cm cheeks to bed into the rim. Neither fit graded in play by the maker.

## Rebuild

PowerShell 7.2+, Blender 5.2.2 on PATH, UE 5.9 with Python. From the repository root run

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Clasp -Packages 'Supplies/StandardClasp.uasset' -Dependencies 'Vault/M_Bronze.uasset','Vault/M_Iron.uasset' -ExportScript "$PWD/Scripts/CarveStandardClasp.py" -ImportScript "$PWD/Scripts/ImportStandardClasp.py"
```

[Source](../../../Scripts/CarveStandardClasp.py) uses VaultCuts seed 347, cm, origin at the rim with +Y outwards. Turn 180° for the opposite edge. Keep the centre between 200 and 292 cm to stay on the straight taper. [Import](../../../Scripts/ImportStandardClasp.py) stages only the clasp in Saved/Clasp-* and copies back /Game/Supplies/StandardClasp. No sibling exports.

Two isolated final exports reopened in Blender gave 796 triangles each. SHA-256 prefixes for sorted faces with material and sorted corner positions matched (e8c29b59eaa7), also with UVs (c7a331122004), using Python repr. Both imports reported Iron then Bronze and bounds (−18, −20.6685, −8) to (18, 1.8215, 8) cm. Packages differ (a1b2f48c vs 6f492d0a). Staging paths differ, remaining binary drift unresolved. All original packages untouched. Maker repeated locally, clean integrated rebuild pending.

Estimated direct agent time 5 minutes including placement 1, fit revision 0.5 and reproduction 1. About 3.5 minutes overlapping machine time including Unreal build contention. Batch setup and review separate. £0 spend, no recurring commitments, service costs unknown.

## Acceptance pending

With the [Windows prerequisites](../../../README.md#play-on-windows), launch from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -TreasuryRoom
```

Walk down the aisle and sidestep around each pair. Check seated feet, folded ends, rivets on both faces and steady highlights through the turns. Look back from beside the seat for the withheld view. The Namesake should remain easy to spot. Take it with E, use E on the gate and cross both open leaves to return to the square.

Defer to #225 for matched packaged views, movement, independent grades, blind votes, route and Treasury automation, human play and the 16.67 ms p95 budget per Epic 1440p segment. No manual play by maker.
