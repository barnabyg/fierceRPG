# The stocked room · S01 · #143

[Control](control.md) · [Family](variants.md) · [Activity log](scene.csv) · [Shop generator](../../Scripts/Village/shop.py) · [Local lighting](../../Source/HollowVault/VaultShop.cpp)

## What to look for

On the [previous counter](variants/Clean-Scale.jpg), compare the turquoise bottle crowding the open order and the two matching rows behind Halvar. At [Goods](variants/Clean-Goods.jpg) the ceiling fixtures read as solid yellow rectangles and the point of the banner nearly touches his head. The targets for the packaged preview were distinct groups of related supplies with space between, the strongest focus on the merchant and a clear line from his hands to the trade pan. Check the [control exit](baseline/Clean-ExitShop.jpg) for changes in glare and the path through the door.

## Placement catalogue

Reuse the [three profiles and kiln atlas](jar.md) without a new material or texture. The new optional controls on each form are facing in radians, a six-digit sRGB tint, uniform scale and ring vertex count. Surface wobble follows the original profile height before scaling. Use 56 around the near pieces and 24 on the shelves. Allow for the foot, the maximum radius plus 1% and the board above. The 44 cm minimum shelf opening accommodates the tallest 40.04 cm jar. The largest cask display crock is 38.22 cm high. Use positive scales and keep the origin on the supporting plane.

| Group | Lots | P01 | P02 | P03 |
| --- | ---: | ---: | ---: | ---: |
| Preserves in covered pairs beside open crocks | 5 | 10 | 0 | 10 |
| Oils in small bottles with a storage jar | 4 | 4 | 16 | 0 |
| Graduated measures | 4 | 0 | 0 | 16 |
| Bulk stores on low shelves | 2 | 6 | 0 | 0 |
| Refill bottles and sundries | 3 | 3 | 6 | 3 |
| Window casks | 2 | 2 | 2 | 2 |
| Counter including ink | 1 | 2 | 1 | 2 |
| **Total placements** | | **27** | **25** | **33** |

The 85 placements include the three original counter pieces. Count 82 additional copies and no extra designs. The shelf multiplier ranges from 0.61 to 1.43. Use honey, russet, ash or toast tints and a seeded rotation between −3 and +3 radians. Reduce the jar beside the order to 0.67 and use a 0.58 dark crock for ink. Keep the jar mark facing the player and turn the other two display marks away from the centre. The storage groups repeat on different walls with mirrored spacing. Scaled pieces share identical surface detail, so limit repeated sizes in direct comparison.

Charge the two hanging cage conversions, restrained banner, darker leathers, muted display colours and crate stains to S01. The candle, tray and hood fit within the existing suspension height. Only the candle flames use the existing glow. The outdoor lanterns keep their original construction. Retain the raised seat, counter, runner, door, sign and casements. The former solids’ random UV draws are accounted for to avoid restaining unrelated boards.

## Reproduction

With the [shop prerequisites](../shop.md) and FFmpeg on Windows, start at the S01 revision. Run from the repository root. To regenerate the mesh, use `pwsh -File ./Scripts/RebuildShop.ps1` and keep only Provisions.uasset from the generated packages. The other outputs, including M_Pottery, are already present. The earlier binary was 5,216,140 bytes and this one is 6,735,693 bytes. All modifications use project inputs under the [existing terms](jar.md). No new purchases, renewals or seats. Additional asset spend £0. Metered charges unknown. Agent active times are estimates. Machine waits may overlap active work.

Use the [control settings](control.md) with a fresh Saved/Checks/Market directory for each package. For the dressing comparison take only VaultShop.cpp from 316f72c. Keep the scene commit intact for the lighting comparison.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
if ($LASTEXITCODE) { throw 'Package failed' }
pwsh -File ./Scripts/ReviewMarket.ps1 -Preview
```

For a hand-steered check, launch from the same directory with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Follow the [shop walk](../shop.md) from the well. Check whether Halvar draws the eye from the threshold, approach along the runner, talk, dismiss with Esc and lower aim to the pan. Expect separate talk and trade prompts, both hands clear and the folded order visible beside the ledger. Leave and return without spending. Watch for glitter, blocked movement and exposure recovery in both directions. The continuous visit and reserved angle are for #144.

## Packaged self-review · 14 December 2026

- **First dressing.** [Goods](scene/Dress/Clean-Goods.jpg) and [Scale](scene/Dress/Clean-Scale.jpg) show gaps of wood and plaster behind the exchange. The reduced flame area lets the silhouette of each lantern show. The central banner and the white quill still distract. The pen had been built for a closed pot and its tip stopped at the height of the open rim.
- **Corrections.** [Goods](scene/Corrected/Clean-Goods.jpg) shows darker heraldry and book fittings, and the shorter, darker feather now rests on a shaft extending to the floor of the inkwell. The [lip](scene/Corrected/Clean-Scale.jpg) looked particularly smooth compared with the planks around it. The coordinator suggested testing finer grain.
- **Dressed room before lighting.** Keep the T01 profile, wear and FrontagePaint. Sample the existing curve every 2 cm along the edge and at roughly 2.5 mm intervals across the exposed roll. Modulate vertex colour with drifting bands and darker pores. This is a subtle improvement at [Scale](scene/Grain/Clean-Scale.jpg). The edge still looks smoother than the boards. The accepted mesh adds 356,124 bytes over the corrected dressing. Knots vary between Blender rebuilds despite preserving the UV draw sequence, so avoid attributing differences in board grain to the lip. Keep this exact asset for the light test.
- **Light test.** The dressed room still has a bright ceiling patch and paper at the right competing with a small dark figure. Move only the counter point light, from (−2660, −1204, 505) to (−2640, −1240, 483) cm, closer to Halvar on the right casement side. Reduce power from 8400 to 7350 and radius from 430 to 265 cm. Tint shifts from (1, 0.83, 0.68) to (1, 0.91, 0.80). Keep the window, door light, side light, camera and exposure unchanged.

| View | Dressed at control lighting | Local light trial |
| --- | --- | --- |
| Goods | [Dressed](scene/Grain/Clean-Goods.jpg) | [Clean](scene/Light/Clean-Goods.jpg) · [HUD](scene/Light/Goods.jpg) |
| Scale | [Dressed](scene/Grain/Clean-Scale.jpg) | [Clean](scene/Light/Clean-Scale.jpg) · [HUD](scene/Light/Scale.jpg) |
| Merchant | [Dressed](scene/Grain/Clean-Merchant.jpg) | [Clean](scene/Light/Clean-Merchant.jpg) · [HUD](scene/Light/Merchant.jpg) |
| ExitShop | [Dressed](scene/Grain/Clean-ExitShop.jpg) | [Clean](scene/Light/Clean-ExitShop.jpg) · [HUD](scene/Light/ExitShop.jpg) |

All four packaged HollowVault.Market runs used the Windows Development control settings. Compare [Dress](scene/Dress/Poses.txt), [Corrected](scene/Corrected/Poses.txt), [Grain](scene/Grain/Poses.txt) and [Light](scene/Light/Poses.txt) against the [baseline](baseline/Poses.txt). JPEG copies retain full resolution. PNGs, package logs and preview logs stay in the trial worktree under Saved/Trial in the corresponding folders. No human steering or independent verdict in this step.

## Decision

Keep the local light. The face and cloak read more clearly against the plaster and the ceiling recedes. The banner, runner and wrapping paper remain strong competitors in Goods. First focus still needs independent judgement. At Merchant the eyes and both hands remain clear. At Scale the illuminated crock rim is bright but distinct from the centred bronze pan. The greeting and trade prompt remain separate. ExitShop shows the open path, with the same strong transition into the square. These stills cannot establish freedom from flicker.

For a reproducible check, average 0.2126 R + 0.7152 G + 0.0722 B on the clean Goods PNGs in 8-bit display values. Rectangles use top-left origin with exclusive right and bottom bounds. These samples track local brightness, not eye movements.

| Area | Rectangle | Dressed | Light |
| --- | --- | ---: | ---: |
| Face | 1274,726–1310,764 | 87.1 | 101.1 |
| Cloak | 1230,792–1356,848 | 33.4 | 42.7 |
| Ceiling | 1340,203–1600,330 | 92.1 | 73.1 |
| Pan | 1248,876–1350,895 | 82.9 | 90.3 |
| Wrapping | 1555,900–1600,921 | 187.9 | 194.0 |

The scene log records 7.86 estimated active agent minutes (7.01 S01 and 0.85 T01) and 10.04 raw machine minutes (4.25 S01, 1.60 T01 and 4.19 shared). Charge the grain correction, import and dedicated preview to T01. Keep the joint evidence and lighting preparation under S01 and packaging under Setup. The grain import and portable checks overlap longer jobs. Removing 0.66 minutes of concurrent machine work leaves 9.38 minutes of machine time within 12.78 minutes elapsed. No human intervention during the trial.
