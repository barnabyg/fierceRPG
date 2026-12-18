# VIL-10C · independent cargo barrels · 17 December 2026

[Extraction #305](https://github.com/barnabyg/fierceRPG/issues/305) · [Original art #268](../../art264/268/README.md) · [Control and rights #303](../303/README.md) · [Register](../../asset-register.md)

Historical record. Use commit 64c6b5a for all commands below. See [adoption](../313/README.md) for current ownership.

**Game Keep, Q3 provisional. Library candidate.** The game owns the source pending transfer. This extraction preserves one dedicated art pass. It introduces no new design, map, placement or grade. A dry cargo barrel is a candidate for stores and market dressing. The capped hoops fill the interior. Opening the head alone cannot make a usable open barrel.

## Export one

From the repository root with PowerShell 7 and Blender 5.2.2 LTS on PATH, run either command in a fresh process. [Barrel.py](https://github.com/barnabyg/fierceRPG/blob/64c6b5a/Scripts/Barrel.py) needs only Blender and its embedded Python. It resets the scene. Keep this destination separate from the Village import directory.

```powershell
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Barrel.py -- Chestnut Saved/Casks
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Barrel.py -- Oak Saved/Casks
```

Each named FBX has one mesh, base axis at zero, +Z up, +Y forward, one UVMap, sRGB Tint and two slots, FrontageTimber and FrontageIron. Import at unit scale. The FBX carries no Unreal material graphs or collision. See the [game bindings](https://github.com/barnabyg/fierceRPG/blob/64c6b5a/Scripts/Village/import_village.py) and [input credits](../303/README.md#input-rights-and-transfer). Only the two named closed profiles are supported.

| Profile | Staves | Nominal wood radius × height, cm | Top of plug, cm | Game base, cm | Triangles |
| --- | ---: | --- | ---: | --- | ---: |
| Chestnut | 18 | 31 × 86 | 87.3 | (−39, 0, 64) | 5,204 |
| Oak | 20 | 34 × 99 | 100.3 | (32, 0, 64) | 5,442 |

Both have a 2 cm base disk, four bands and seven seated boards. Rims reach 0.5 cm above nominal height. Hardware protrudes beyond the wood. [Joinery](https://github.com/barnabyg/fierceRPG/blob/64c6b5a/Scripts/Village/joinery.py) owns placement, including 71 cm axis spacing and the existing 5 mm deck embed. No new contact exception. The game still imports one Wagon.

## Rebuild and recovery

Run both exports above. In a full clone from the same directory, build the pre-extraction control and current village independently. Use a fresh scratch directory. To recover the original assembly, use the archived 6b678ad scripts together. No asset migration is required.

```powershell
git archive --format=zip -o Saved/Original.zip 6b678ad Scripts
Expand-Archive Saved/Original.zip Saved/Original
New-Item -ItemType Directory Saved/Rollback, Saved/Final
Blender -b --factory-startup --python-exit-code 1 -P Saved/Original/Scripts/Village/village.py -- "$PWD/Saved/Rollback"
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Village/village.py -- "$PWD/Saved/Final"
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Village/check_barrels.py -- Saved/Rollback/Wagon.fbx Saved/Final/Wagon.fbx Saved/Casks
```

Before editing at 807452e, captured each load separately after frontage finishing in the actual Cottage → Manor → Wagon sequence. Seed 347 had consumed 2,094 and 2,110 draws. Each profile replays its own offset with the historical projection origin before translation. The game still reserves eight UV pairs per barrel and 108 per Wagon, 128 per LogCart. State comparisons for both seeds 347 and 846 matched at all 27 export boundaries in the village → shop.build() → smithy run.

- [FBX comparison](https://github.com/barnabyg/fierceRPG/blob/64c6b5a/Scripts/Village/check_barrels.py) matched all **32,266** assembled triangles including all 21,620 outside the load, with exact positions, winding, UVs, tint, normals and materials. This is the current control, superseding the earlier #268 triangle count.
- Each standalone matched its own captured load with no wagon parts. The same profiles built in reverse order in separate processes and together in one process matched exactly. Recentring initially changed tiny bevel normals by up to 0.002541 in unit-vector distance. Carrying the original normals through translation reduced the maximum to 0.000771. Maximum positional roundoff was 0.0000171 cm. Test limits of 0.001 and 0.00002 cm apply only to loose parts.
- [Sibling comparison](https://github.com/barnabyg/fierceRPG/blob/64c6b5a/Scripts/Village/check_grain.py) matched all 27 ordinary FBXs and both captured slices by position, material and UV, including LogCart, Bench, Well, WellBucket, Provisions and Anvil. All ten PNGs and Breeze.wav matched byte for byte.

## Player checks and effort

No Content, Source or Config delta from #301. Verified SHA-256 of the [five packaged containers and inner executable](../../art286/300/FinalPackage.csv) and [both maker tracks and four endpoints](../303/Fingerprints.csv). Reuse the [approach](../303/WagonRun.mp4) and [wheel](../303/WagonWheel.mp4) evidence for that identical package. The wheel take loses the load. No new cook, return-view review, collision trace, passage or targeting run here. Leave the withheld return to independent reviewers and repeat player checks at game adoption.

From the repository root on Windows with [game prerequisites](../../../README.md) and Unreal 5.9, prepare and launch with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk up the road to the cask wagon, pass beside both wheels and turn back. Expect two distinct loads above the rails, stable bands, blocked solid surfaces and a clear aisle. Aim at the load and through the open space beside it. Check for spurious prompts and blocked targets.

About eight agent minutes for extraction, verification and notes, including rework. Two full instrumented export runs took 68 and 56 seconds, sibling comparison 26 seconds, overlapping agent work. £0 purchases. No human review recorded. Service charges unknown. Transfer, release and adoption costs remain separate.
