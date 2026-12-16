# VIL-02 Â· Hollowmere firs Â· 16 December 2026

[#196](https://github.com/barnabyg/fierceRPG/issues/196) Â· Codex Â· 50fdf08 Â· I5 Q2 P1 to Q4. See [family recipe](../../art165/166/README.md).

Start with an exposed crown by the market in fixed daylight. Break the regular fan edges by varying growth direction and folding the branchlets. Preserve trunk support, bark, root contact, 10.48 m height, bank, seven proxies and 107 placements. Check Road, Square, Shutters, RowBack, Bryn, Goods and sideways motion. Reserve Home. Retain signs and clear routes. Three serial Epic 1440p walks per affected route must stay within 16.67 ms p95 per segment. Count combined profiles separately in #192.

## Control and test

Started 08:20 local. [Register](../../asset-register.md) and [previous clearance checks](../../art165/166/README.md#provisions-clearance). Only the helmet proposal changed since aa0287a. Reuse the original species and spring palette. Adapt our generator to give each shoot a hanging edge and an upturned end. Buying foliage would replace the settled species and add redistribution work. No new sources, licence terms, generation, quotes or spend.

Before editing, packaged 50fdf08 with both Route tests and JourneyPreview. Epic, D3D12, 2560 Ã— 1440, 100%, 60 Hz fixed step, one second settle. [Road](OldRoad.jpg) and [Square](OldSquare.jpg) show stacked fans on the nearest trees. Market with -FirBase approaches the only near FirSpire, between the houses at (âˆ’3330, 1530, 290) cm. The other six named sites use Fir and FirMantle. Its profile repeats on the surrounding slopes. Test the silhouette at [Shutters](OldShutters.jpg) from 9.8 m, the [pass](OldAlley.mp4) and [Eaves](OldEaves.jpg) from 1.47 m horizontally. Watch for a blade below the right fan, sudden loss of depth and dense skirts over the window. At [the base](OldFirBase.jpg) six short angular feet stop together in the grass. Keep the collision bank and the trunk texture in place.

## Rebuild and play

From the repository root in PowerShell 7 with [Windows build prerequisites](../../../README.md), Blender 5.2.2 on PATH and Unreal 5.9, use the [fir rebuild](../../art165/166/README.md#build-and-repeat). Keep just the three Fir packages under Content/Village. See [editable growth](../../../Scripts/Village/valley.py) and [placements](../../../Source/HollowVault/VaultVillageArt.cpp). Units, axes, pivot, tier heights, seeds, lean and material slots follow the family recipe. No placement edits.

For a manual visit use the same prerequisites apart from Blender.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Read Provisions from the road. Pass the cart on the right and walk between the houses to the trunk. Strafe along the bank while looking up at the outer twigs. Look down at the roots. Return past the stalls, greet Bryn and turn back along the road from the gate. Visit the shop and look behind the sacks. Expect uneven openings in the crown, continuous support, clear signs, no flashing sheets or snags, and no greenery through the wall or behind Brynâ€™s face.

## Trials and reproduction

1. Only FirSpire copied from the first export. Split the cutout along its central twig, letting each half hang independently, and vary pitch, tier height and terminal curl. [Shutters](TrialShutters.jpg) opens the waist and gives the upper trunk more space. The [close pass](TrialAlley.mp4) keeps the lower right shoot in view, but it tapers into a blade by [Eaves](TrialEaves.jpg). The [trial square](TrialSquare.jpg) retains the skyline around the gate. Revise width.
2. Use 0.98 of the wing vector at the tip, up from 0.53. Increase minimum spread and keep the visible trunk gaps. Transfer to Fir and FirMantle. The shape uses a dedicated generator at crown seed + 1. Preserve the existing shared painted cutout. With both widths the six shoots stay attached at their centres.
3. In the same build use a separate stream at seed + 2 to sweep the six buttresses into the bank. Vary their reach between 64 and 89 cm and drift sideways up to 15 cm. The [base view](FirBase.jpg) isolates the feet from the canopy. Each remains a single bark solid so the UV stream advances as before.
4. At [Eaves](Eaves.jpg) a bright blue-green edge still crosses the shutter despite wider tips. The integration reviewer rated the near view Q2. Add a short lateral fork and soften the tip colour on the two lowest Spire levels only. At [the same pose](ForkEaves.jpg) a thicker green fringe breaks up the edge, though a pointed tip remains. The integration reviewer provisionally rated foliage at Eaves Q3 after the fork, noting the flat underside above and a low branch close in colour to the shutter. Retain for combined review. The extra 66 faces leave maximum radius unchanged.

Rebuilt twice from the same source in independent empty Unreal staging projects. Reimported the FBXs in Blender via [check_grain.py](../../../Scripts/Village/check_grain.py). Both exports matched by material, corner position and UV across the village, with identical Needles.png. Against the pre-edit Blender export the 18 other meshes retained all 618,020 mapped faces. No new texture, material, light or draw slot. The four panels per shoot increase geometry and may raise masked overdraw. Captured Journey and Market after the repeat. The final near pass uses the first fork import, then an unchanged repeat supplied the retained Spire.

| Profile | Sites | Matched mapped faces, repeat | Old radius in cm | New radius in cm |
| --- | ---: | ---: | ---: | ---: |
| Fir | 27 | 3,667 | 308.71 | 299.51 |
| FirMantle | 35 | 4,531 | 360.27 | 354.10 |
| FirSpire | 45 | 4,561 | 231.78 | 224.30 |

Replayed the 107 draws of Unreal 5.9 FRandomStream(731) in placement order. Compare maximum horizontal vertex distance from the pivot after FBX import, before runtime scaling. Each envelope shrank for every yaw. Z spans âˆ’46.97 to 1048 cm as before. The seven road sites in order use Fir, Mantle, Mantle on negative Y, then Fir, Spire, Mantle, Mantle on positive Y. Behind Provisions, width 0.46 leaves at least 17 cm of the 180 cm gap. Behind Bryn, width 0.40 keeps all branches within 142 cm. This checks extent and repetition counts at every site. It cannot assess individual twigs, overlap, or shimmer behind occluders.

## Packaged comparisons

The fixed camera records match for 24 Journey poses, 19 Market poses and all three close poses. JPEGs scaled to 1600 × 900. The Alley walks capture 120 frames at 30 fps, scaled to 1280 × 720. The alley follows a line beside the trunk, without a free lateral orbit.

| View | Control | Candidate | Observation |
| --- | --- | --- | --- |
| Shutters | [Before](OldShutters.jpg) | [Broad](Shutters.jpg) · [Fork](ForkShutters.jpg) | More air through the trunk above the lower mass, fewer flat edges. Base still disappears into shade. |
| Alley | [Before](OldAlley.mp4) | [Broad](Alley.mp4) · [Fork](ForkAlley.mp4) | At 0, 1, 2 and 3 s the near spray stays attached and the window remains readable. A bright lower branch still draws the eye. |
| Eaves | [Before](OldEaves.jpg) | [Fork](ForkEaves.jpg) | Fuller underside, angular clipped stubs. |
| Feet | [Before](OldFirBase.jpg) | [Fork](ForkFirBase.jpg) | The roots follow the bank further, with blunt ends and abrupt bark joins. |
| SCN-01 | [Road](OldRoad.jpg) · [Square](OldSquare.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | The sun emblem and sign remain open. The low tree over the striped stall has deeper skirts but still reads in layers. |
| Held-back return | [Home](OldHome.jpg) | [Home](Home.jpg) | Separate spires between the roofs. The smithy and Provisions signs stay clear. |
| Reverse stall | [Before](OldRowBack.jpg) | [After](RowBack.jpg) | Fuller foliage on the left hides more trunk. The stall and passage remain clear. |
| SCN-02 | [Before](OldBrynGreeting.jpg) | [After](BrynGreeting.jpg) | No needles across the window or prompt. |
| SCN-03 | [Goods](OldGoods.jpg) · [BackRoof](OldBackRoof.jpg) | [Goods](Goods.jpg) · [BackRoof](BackRoof.jpg) | The narrow crown remains outside, clear of the shelves. |

The broad family passed packaged Camp with Journey and JourneyViews, Market and Market with FirBase and CastAlley. For the fork repeat the last walk with a fresh GUID on the same settings. See the [walk helper](../../../Scripts/ReviewVault.ps1) and [Alley path](../../../Source/HollowVault/MarketTest.cpp). Journey and Market in the table precede the final Spire fork. The near frames and film labelled Fork show that revision. Recheck the entire route with the final fork under combined daylight.

## Decision and effort

Keep provisionally at Q2 P1. Review all sites visible in normal play again for repetitive skirts, dark contact and fine-edge shimmer. SCN-01 holds Q2 P1. SCN-02 holds Q3 P2 and SCN-03 Q3 P3. Neither the sampled alley nor camera matches establish full-speed stability. Independent professional comparison, blind preference, manual strafe and trade, final combined rerun and three serial timing profiles remain open under [#192](https://github.com/barnabyg/fierceRPG/issues/192). A separate maker has not rebuilt these sources.

Approximately 42 minutes elapsed starting 08:20. Estimated active minutes by activity are 2 for control setup, 2 for the first crown, 1.5 adapting and modelling roots, 1.5 reworking tips and forks, 3 reviewing and documenting. About 32 minutes remaining for machine builds, captures and shared GPU queues after overlap. No manual play, outside work or spending. Count the combined reviews, shared hardware setup and profiling once at the parent.
