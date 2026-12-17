# VLT-13A · Registry crossing masonry

17 December 2026 · Codex · [#296](https://github.com/barnabyg/fierceRPG/issues/296) · [VLT-13](../../asset-register.md) · I4 · provisional Q2 → goal Q4 · review pending

In the [locked approach and frame sequence](../287/README.md) the arch catches the eye first. Four identical stacks give the last crossing no distinction. GapNear is weakest. A dark slot separates the uncut tablet from its shelf and the posts run through the shelf edge. Make the missing names the focus from about 5.5 m and keep the twelve rules clear at about 1.6 m.

## Construction trial

Use the [Parliament sill and Skyrim Word Wall leads](../287/References.md) for seated uprights and framing an inscription. The latter is an indirect gameplay comparison with distance unverified. Adapt the project’s existing procedural stonework to the exact tablet dimensions. Original geometry and existing Granite and Moss finishes only. No external assets, purchase or new attribution. Estimated active effort 3 minutes, one pass, no finish rework, £0.

The sill has a bevelled granite nose over a moss bed carried by four tapered brackets. Flat feet seat on the same surface as the tablet. Stopped chamfers and spreading caps on the taller pair frame the empty entry. Shorter uprights and thin packing stones carry the bronze entries. Leave wear unchanged until packaged review.

The Blender 5.2.2 LTS (d13f752e3b9c) FBX check failed on the original at 93.5 cm. The revised continuous shelf reaches the tablet base at 102 cm and all four feet meet that plane. Crossing triangles rose from 780 to 4,074. In world cm isolate faces entirely within 4100 < X < 4750, Y < −3500, Z < 250. Check the highest horizontal triangle spanning over 580 cm in X. Compare all remaining faces by material, position and UV with [check_grain](../../../Scripts/Village/check_grain.py). All 9,070 matched, as did nine sibling meshes and both PNGs by bytes for textures. Local construction proof in Saved/Deep296/LedgerStone.fbx and Saved/check296.log. Ruff and mypy cover the generator.

## Rebuild and review

At this ticket revision based on 14b9a66, run from the project root in PowerShell 7 with Blender on PATH.

```powershell
New-Item -ItemType Directory Saved/Deep296
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveDeep.py -- "$PWD/Saved/Deep296"
```

| Input or output | SHA-256 at trial |
|---|---|
| [CarveDeep](../../../Scripts/CarveDeep.py) | 49FC844CC16E7C2FCA83ABF839460AC4949B38059CD5F2678597CD6B78D7B79D |
| [VaultCuts](../../../Scripts/VaultCuts.py) | 59589D65A6CFFB890D90A60D9C51E1B37E867EE7A8A9924BE73769D63564E3D7 |
| Original LedgerStone | 8949D1CC2320AD0089E0363709FC4FBF414C30BB463C350D7D835BFBA30C0B03 |
| Trial LedgerStone | 907078ECD2C11D782BAB12F86D97B5A07C9D6DE62CDE36CE6C0F60E1F2ED91E8 |

Use [Deep rebuild](../../../Scripts/RebuildDeep.ps1) with [standard import](../../../Scripts/ImportDeep.py) and stage only LedgerStone for this ticket. Follow the [single package and launch command, controls and timing budget](../287/README.md). Walk past all four older niches, compare Mara’s tally with the empty lines, press E on the tablet and beside the jambs, then continue to the shaft and turn back. Expect unchanged targeting, sign, clue, passage and progression. Check Gap, GapNear and continuous motion for shadows across the rules or flicker at the joints. Packaged construction, interaction and collision checks, withheld reverse review, independent grades and timings remain open.
