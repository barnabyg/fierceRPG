# VIL-02 · Hollowmere firs · 16 December 2026

[#196](https://github.com/barnabyg/fierceRPG/issues/196) · Codex · 50fdf08 · I5 Q2 P1 to Q4. See [family recipe](../../art165/166/README.md).

Start with an exposed crown by the market in fixed daylight. Break the regular fan edges by varying growth direction and folding the branchlets. Preserve trunk support, bark, root contact, 10.48 m height, bank, seven proxies and 107 placements. Check Road, Square, Shutters, RowBack, Bryn, Goods and sideways motion. Reserve Home. Retain signs and clear routes. Three serial Epic 1440p walks per affected route must stay within 16.67 ms p95 per segment. Count combined profiles separately in #192.

## Control and test

Started 08:20 local. [Register](../../asset-register.md) and [previous clearance checks](../../art165/166/README.md#provisions-clearance). Only the helmet proposal changed since aa0287a. Reuse the original species and spring palette. Adapt our generator to give each shoot a hanging edge and an upturned end. Buying foliage would replace the settled species and add redistribution work. No new sources, licence terms, generation, quotes or spend.

Before editing, packaged 50fdf08 with both Route tests and JourneyPreview. Epic, D3D12, 2560 × 1440, 100%, 60 Hz fixed step, one second settle. [Road](OldRoad.jpg) and [Square](OldSquare.jpg) show stacked fans on the nearest trees. Market with -FirBase approaches the only near FirSpire, between the houses at (−3330, 1530, 290) cm. The other six named sites use Fir and FirMantle. Its profile repeats on the surrounding slopes. Test the silhouette at [Shutters](OldShutters.jpg) from 9.8 m, the [pass](OldAlley.mp4) and [Eaves](OldEaves.jpg) from 1.47 m horizontally. Watch for a blade below the right fan, sudden loss of depth and dense skirts over the window. At [the base](OldFirBase.jpg) six short angular feet stop together in the grass. Keep the collision bank and the trunk texture in place.

## Rebuild and play

From the repository root in PowerShell 7 with [Windows build prerequisites](../../../README.md), Blender 5.2.2 on PATH and Unreal 5.9, use the [fir rebuild](../../art165/166/README.md#build-and-repeat). Keep just the three Fir packages under Content/Village. See [editable growth](../../../Scripts/Village/valley.py) and [placements](../../../Source/HollowVault/VaultVillageArt.cpp). Units, axes, pivot, tier heights, seeds, lean and material slots follow the family recipe. No placement edits.

For a manual visit use the same prerequisites apart from Blender.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Read Provisions from the road. Pass the cart on the right and walk between the houses to the trunk. Strafe along the bank while looking up at the outer twigs. Look down at the roots. Return past the stalls, greet Bryn and turn back along the road from the gate. Visit the shop and look behind the sacks. Expect uneven openings in the crown, continuous support, clear signs, no flashing sheets or snags, and no greenery through the wall or behind Bryn’s face.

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

Replayed the 107 draws of Unreal 5.9 FRandomStream(731) in placement order. Compare maximum horizontal vertex distance from the pivot after FBX import, before runtime scaling. Each envelope shrank for every yaw. Z spans −46.97 to 1048 cm as before. The seven road sites in order use Fir, Mantle, Mantle on negative Y, then Fir, Spire, Mantle, Mantle on positive Y. Behind Provisions, width 0.46 leaves at least 17 cm of the 180 cm gap. Behind Bryn, width 0.40 keeps all branches within 142 cm. This checks extent and repetition counts at every site. It cannot assess individual twigs, overlap, or shimmer behind occluders.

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

## Mixed crowns · 16 December 2026

Started 10:38 local from facc747, after [the bark work](../197/README.md). In the first anonymous pairs against aa0287a, the fork won Eaves and Alley. It lost Shutters for taper. The broad trial won Home but lost Square for abrupt gaps and RowBack for dark lines. Road, Goods and BrynGreeting tied. Only the three alley views showed the fork. Preserve disagreements with the earlier maker observations above.

Prediction for this correction — restoring the previous overlapping fans on Mantle should hide the dark ribs beside the stall and return the outline beside the gate. Restoring the same fans above the two forked Spire levels should recover the intermediate branches against the sky without losing the close fringe. Keep the regular Fir as in #197 to protect the return. Hold the budget and review criteria above. No changes to bark, collision, sites, lights, textures or the seven proxies.

Use [the same rebuild](#rebuild-and-play) with only Village/FirMantle.uasset and Village/FirSpire.uasset copied back. Set folded_levels to 0 for Mantle, 2 with fork_low for Spire, and 14 for Fir. Keep the number and order of draws from the seed stream unchanged. The extra curl draws use seed + 1.

Two Blender exports matched across 21 meshes and texture bytes with check_grain.py. Compare fresh exports from aa0287a and facc747 with its surfaces function. Subtract both earlier counters from each candidate. No mapped face falls outside the two sources. All 19 other meshes match facc747. All three trees still span −46 to 1048 cm. At 0.46 and 0.40 scale the restored Mantle reaches at most 166 and 145 cm, leaving at least 14 cm behind Provisions.

| Tree | Mapped faces | Shared with aa0287a | Shared with facc747 | Maximum radius |
| --- | ---: | ---: | ---: | ---: |
| Mantle | 3,959 | 2,715 | 1,343 | 360.27 cm |
| Spire | 4,133 | 2,427 | 1,805 | 228.61 cm |

Counts overlap on unchanged faces. Across 35 Mantles and 45 Spires the reduction from facc747 is 98,160 triangles at full detail before culling. Recheck foliage overdraw in the combined timings.

Both packaged Route tests passed on the correction from facc747, before integrating #201. Repeated [the #197 walks](../197/README.md#play-and-capture) with 19 Market, 3 FirBase and 24 Journey poses, using the same settings and a fresh Alley GUID. Compare with [the previous family](../197/README.md#packaged-results).

* [RowBack](Mixed/RowBack.jpg) loses the heavy parallel lines over the left skirt. A narrow twig still cuts across the lower fans. [Square](Mixed/Square.jpg) shows fewer sharp holes over the left stall, with a fuller skyline above the gate. The tiers remain obvious.
* [Shutters](Mixed/Shutters.jpg) regains the irregular taper above the lower fork. The short branches against the sky are clearer. The base is still lost in shade. [Eaves](Mixed/Eaves.jpg) keeps the fringe over the shutter. At eight half-second samples through the 120-frame [Alley](Mixed/Alley.mp4) the skirt remains attached and gives way to the trunk. [FirBase](Mixed/FirBase.jpg) still has a regular star of roots. Review reach separately in #197.
* [Road](Mixed/Road.jpg) and the reserved [Home](Mixed/Home.jpg) keep signs legible and low outlines separate between buildings. [BrynGreeting](Mixed/BrynGreeting.jpg), [BackRoof](Mixed/BackRoof.jpg) and [Goods](Mixed/Goods.jpg) show no new foliage across the smith or into the shop.

Keep for combined review. VIL-02 and SCN-01 hold Q2 P1 pending independent grading, another blind comparison, strafe in play, shimmer checks and integrated timing. VIL-09, SCN-02 and SCN-03 hold Q3 at P3, P2 and P3. The trial corrects specific losses without establishing a higher grade.

About 13 minutes elapsed from 10:38. Estimate 1 minute comparing controls, 1 adapting the generator, 2 checking surfaces and preparing captures, 1 reviewing and recording. About 8 minutes machine and queue time after overlap, including about 1 minute waiting for the GPU. No spend, new sources or manual intervention.

## Retained imports · 16 December 2026

The mixed trial recorded two exports and one Unreal import. Repeated both stages twice from a fresh 4be567a checkout after the [root restoration](../197/README.md#rejection--16-december-2026). Use the [fir rebuild](../../art165/166/README.md#build-and-repeat) twice with `-Packages @()` to keep each full village import in a separate empty project under Saved. Compare Fir*.fbx with [check_grain.compare](../../../Scripts/Village/check_grain.py) in Blender 5.2.2. Each pair matched by corner position, UV and material. Needles.png matched byte for byte.

Reloaded both sets of saved meshes and a third project with the retained Village, Vault and Camp packages under Unreal 5.9. For each mesh, `get_num_triangles(0)`, `get_bounding_box()` and the ordered slots and material paths from `static_materials` agreed exactly across all three projects. All used Bark → /Game/Village/M_Bark then Needles → /Game/Village/M_Needles. Bounds below rounded to 0.01 cm.

| Tree | Mapped faces | LOD 0 triangles | Minimum XYZ (cm) | Maximum XYZ (cm) | Sites |
| --- | ---: | ---: | --- | --- | ---: |
| Fir | 4,403 | 6,446 | −259.70, −269.32, −46 | 282.62, 252.27, 1048 | 27 |
| FirMantle | 3,959 | 5,270 | −345.59, −329.95, −46 | 257.82, 327.18, 1048 | 35 |
| FirSpire | 4,133 | 5,630 | −181.75, −210.42, −46 | 197.28, 217.09, 1048 | 45 |

The [placement source](../../../Source/HollowVault/VaultVillageArt.cpp) matches 01369e6. Replaying all 107 crown draws from seed 731 reproduced the seven road profiles above, including Mantle behind Provisions and Bryn with widths 0.46 and 0.40. Kept all shipped packages unchanged. These checks cover import repeatability and placement inputs. They do not establish package byte identity or resolve the [RowBack comparison](../204/README.md). No new play session or grade change.
