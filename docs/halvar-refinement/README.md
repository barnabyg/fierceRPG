# Halvar’s shop · Second pass · 15 December 2026

[Plan and manual visit](../halvar-second-pass.md) · [First pass](../halvar-pilot/review.md#shelf-light-correction--14-december-2026)

**Keep the room and refine it further.** The blind reviewer preferred the second pass in six views including the entrance and trade. The approach tied. The comparison against the daylight study is stricter. The real shop still has a flat front to the counter and a very dark corner. Defer the smithy.

| Corrected game · fresh control | Daylight study | Second pass · packaged |
| --- | --- | --- |
| [![Control](Control.jpg)](Control.jpg) | [![Concept](../halvar-pilot/Daylight.png)](../halvar-pilot/Daylight.png) | [![Revision](Goods.jpg)](Goods.jpg) |

[Uncut 22.1 s visit](Visit.mp4) · [Trade](Scale.jpg) · [Turn at 15.5 s](Turn.jpg) · [Timing runs](FrameTimes.csv) · [Effort log](effort.csv)

## Blind review

One fresh agent saw seven pairs with randomly assigned A and B positions, both captured from the same route and encoded at 1520 px wide with the same settings. No concept, costs or chronology were supplied. The links below show the earlier corrected stills for reference. The actual blind control was the repeat walk from a998300. The second pass footage was built from the changes through 00a0b47.

| View | Earlier | Second pass | Pick and first focus |
| --- | --- | --- | --- |
| Goods | [A](Control.jpg) | [B](Goods.jpg) | B. Halvar between the lamps, then sacks and jars. Less distraction from the runner. The banner lost contrast. |
| Scale | [A](../halvar-pilot/correction/Clean-Scale.jpg) | [B](Scale.jpg) | B. Pan then merchant. Smoother metal and finer writing. The small sack looks stiff. |
| Merchant | [B](../halvar-pilot/correction/Clean-Merchant.jpg) | [A](Merchant.jpg) | Slight A. Face and clasp. Quieter shelf edges. Gaze still seems off. |
| Approach | [B](../halvar-pilot/correction/Clean-Approach.jpg) | [A](Approach.jpg) | Tie. Sign then door. Both doors dark. |
| ExitShop | [B](../halvar-pilot/correction/Clean-ExitShop.jpg) | [A](ExitShop.jpg) | Slight A. Sunlit well. White jamb seams gone. Square still pale. |
| Turn | [B](../halvar-pilot/correction/Turn.jpg) | [A](Turn.jpg) | A. Lamp then shelves. Drying herbs clearer. The far corner still loses detail. |
| Reserved | [B](../halvar-pilot/correction/Clean-Reserved.jpg) | [A](Reserved.jpg) | A. Lit counter and merchant. Runner leads in. Banner harder to decipher. |

The reviewer inferred bagged staples, dried herbs, jars and adventuring goods, with weighing, wrapping and bookkeeping. They read the central pan as a payment dish. A still cannot establish what responds to input. No human preference was measured.

## Reference check

All three Skyrim frames opened as images on 15 December. Use them for visual judgement only. No pixels or assets were imported.

* [Across Belethor’s shop](https://skyrim.annathepiper.org/files/2024/10/15079387_20241031132853_1-1140x713.png) shows a broad, scuffed crossbeam carrying smaller joists. The counter has a dark, quiet middle, produce at one end and sacks at the other. The chandelier and merchant sit well off centre.
* [At the counter](https://skyrim.annathepiper.org/files/2024/10/15079387_20241031120512_1-1140x713.png) shows a lit page edge beside a candle. Empty shelf space frames grouped books, jars and a small chest. The wall has cracks on several scales. Both shots come from [Anna Plays Skyrim’s Tuxborn post](https://skyrim.annathepiper.org/2024/10/31/next-playthrough-plan-tuxborn-modpack/). Treat them as modded.
* [Merchant at speaking distance](https://res.cloudinary.com/ddbybfkod/image/upload/v1737992924/blogs/Roman/where-to-sell-stuff-in-skyrim/img1_b2itmg.jpg) shows the hands against a broad, bare worktop. A fire and lattice window describe the space beyond. The image has no visible name prompt. Do not rely on the pilot’s identification of the merchant.

Edition, exact distances and the third image’s modifications are unverified. The old Lucan link returned a missing page. These are useful comparisons, insufficient for a claim of parity with an unmodified release.

## Material trials

All comparisons use the Windows Development Market walk at 2560 × 1440, Epic, 100% scale, TAA, fixed 60 Hz simulation for capture and unchanged game exposure. The existing local package matched the corrected pilot’s content archive and table of contents. Its pak hash differed, so we captured the control again. All 19 still and two visit poses matched the pilot. The raw captures are local in Saved/Checks/Refinement, with a directory per stage and capture mode. Use only the files created by that mode. Preview writes 19 stills and Visit writes two additional stills and the film.

| Trial | Observation and decision |
| --- | --- |
| [Beam and bay](test.jpg) | Both rear beams and the intervening ceiling patch lost the stud rows. The closer ceiling retained them. Exporting the old village maps from a disposable Unreal project showed fasteners in diffuse, tangent normal and packed masks. Keep the grain projection. Replace the maps inside the room. |
| [Room and plain runner](plain.jpg) | The floor and carpet lost their dots. The exit lost bright vertical cracks. The new oak looked grey in the highlights. A flat rug lowered the eye at Scale by 0.956 cm and changed pitch by about 0.4°. Reject the flat walk surface. |
| [Woven pattern](cloth.jpg) | A narrow woven border, subdued centre and sagging banner moved detail to the edges. The pale beam and hard ceiling lines remained. |
| [Restored pile](pile.jpg) | Lower specular response, tighter joints and a continuous pattern over the raised pile. All 19 eye positions recovered. Scale pitch differed by 0.000001°. Keep. The room still needs light across the side stock. |
| [Casement](day.jpg) | The broad contribution grazes the right counter and catches metal highlights. The change is subtle at entrance distance. |

The [lamp trial](warm.jpg) improved the cages and ceiling contact but weakened the balance and exit. Compare the [daylight turn](day-turn.jpg) with the [lamp turn](warm-turn.jpg). Keep the original shelf light, restore part of the left fill and increase daylight for the combined trial. The films were reviewed by sampling one frame each second plus the matched turn. Fine temporal shimmer remains unverified.

### Catalogue

Both finishes are original project work generated in Blender by [finishes.py](../../Scripts/Village/finishes.py), imported by [ImportShop.py](../../Scripts/ImportShop.py). The editor sources and output stay under the project’s existing terms. No new external licence, source redistribution or attribution requirement. Rerunning Blender after dressing produced identical hashes for all nine PNG maps, including pottery. Unreal packages include import metadata and can differ on regeneration.

* **Heartwood** uses three 1024² maps in Content/Puzzle, with M_Heartwood and [shop.py](../../Scripts/Village/shop.py) controlling application. Use centimetres and the existing 185 cm grain projection on solid timber. Tint per piece. Vertex alpha scales roughness on handled edges. The counter uses a finer cross-grain scale. Board joints and fixings belong on the mesh. Check the entrance and the lip at trade distance. A single knot field will repeat across long uninterrupted runs. Keep it off the exterior.
* **Linen** uses three 1024² maps in Content/Puzzle with M_Linen and [drapery.py](../../Scripts/Village/drapery.py). The runner fills the left half, the banner the upper right and the undyed fibre swatch the lower right in Blender UV space. Leave gutters and sample inside the chosen region. This is a room atlas for gameplay distance. It does not tile as one fabric. Use the plain patch with vertex tints for sacks and crate cloth. The same patch approximates paper fibres at the counter.

## Comparison with Daylight

The same reviewer saw the target only after submitting the blind assessment. Keep the original window positions, camera, character scale and trade space. **[Turn](Turn.jpg) is the weakest view**. The recovered shelf silhouettes survive, but the black recess beside them and regular stock spacing undermine the sense of a working room.

| Dimension | Verdict | Weakest view and visible gap |
| --- | --- | --- |
| Construction | Partial | Goods. The braces and inset panels read clearly. The broad side cabinets still lack visible joinery and edge wear. |
| Textiles | Partial | Scale. The rug and drape work. The sacks crease in stiff planes. The hanging needs more contrast and hem detail. |
| Lighting | Partial | Turn. The lamps frame Halvar but cast little warmth onto nearby surfaces. The recess loses detail. |
| Occupation | Met | Turn. The equipment and stock explain the sale. The shelves are still very orderly. |
| Close-up finish | Partial | Scale. Glaze, brass and writing hold up. Rectangular tabs, sharp paper edges and the limited wear still show through. |

The closest useful next test is a small amount of reflected light behind the end of the counter, judged at Turn alongside Goods and ExitShop. Move two or three items into less uniform groups. Hold new prop families until that test. The modded wide reference also shows more construction depth and more varied spacing than this room.

## Reproduce and play

From the repository root in PowerShell 7 with the [Windows prerequisites](../../README.md#play-on-windows) and FFmpeg. The checked-in assets are sufficient. To regenerate them, run `pwsh -File ./Scripts/RebuildShop.ps1` with the [shop tools](../shop.md). Keep Provisions, TradePan and both shop finish families. The rebuild also emits unrelated cottage and pottery packages.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
if ($LASTEXITCODE) { throw 'Packaging or Market failed' }
foreach ($mode in 'Preview', 'Visit', 'Benchmark') {
    $options = @{ $mode = $true }
    & ./Scripts/ReviewMarket.ps1 @options
    Copy-Item Saved/Checks/Market "Saved/Checks/$mode-$([guid]::NewGuid())" -Recurse
}
```

[Build hashes](build.csv) · [19 poses](Poses.txt) · [Two visit poses](VisitPoses.txt). The final game has the same FOVs and horizontal positions. Nineteen poses matched exactly. Trade pitch changed by 0.000001°. The reserved diagonal eye was 0.4 mm higher and pitched down an extra 0.004636°, even with the bound tufts restored. This is below a pixel at room distance. Frame 465 matched exactly. No scripted camera or exposure changes.

The [manual two-visit test](../halvar-second-pass.md#manual-visit) remains open. The desktop controller could not sustain movement with relative look in the pilot. An independent player’s first impression and physical input are unverified. The walkthrough covers the scripted route only.

## Effort and buying decision

**£0 additional asset spend.** No downloads for use as assets, licence changes, new seats or subscriptions. Metered service and machine charges are unknown. Keep the procedural wood and cloth controls within this room. There is no evidence here for buying individual props or a paid texture set. A future timber sample should prove better at both Scale and Goods before we consider a purchase.

[Ledger](effort.csv) times are UTC on 15 December 2026. Active estimates reconstructed from work intervals are approximate. They sum to **13.09 agent minutes** including 1.33 for the independent review. No human testing time was logged. Reporting, coordination and final engineering verification are excluded. Job rows overlap, include queue time and must not be summed for elapsed duration. The first shared build includes waiting for the control walk. The working interval from control launch to combined film was about 34 minutes.

| Reuse | Setup | Application and limits |
| --- | ---: | --- |
| Heartwood | 0.85 min | Beam 0.54, floor 0.15, shelves 0.08, reveals 0.13, cabinets 0.34 and lip 0.38. The same colour, normal and roughness maps transferred. The lip still needed a separate wear mask. |
| Linen | 0.60 min | Runner 1.28 including collision rework, hanging 0.35, crate cloth 0.45. The weave, roughness and normal transferred. Each needed its own silhouette or pattern. |

The [first pass](../halvar-pilot/economics.md) logged 46.11 known active agent minutes, plus 5.72 separately for the shelf correction. Its 4.51-minute counter trial included a new profile and a failed export. This pass reused the profile. The smaller estimates do not establish a productivity multiplier. The two passes have different scopes and both depend on machine waits.

## Performance and gameplay

[Three warmed runs](FrameTimes.csv) on the pilot RTX 3090 at 2560 × 1440 Epic ran serially after film capture. All 15 segments met the 16.67 ms p95 limit. Rate this **met on the test machine**. There were more isolated over-budget Shop frames than the two per walk in the [corrected pilot](../halvar-pilot/correction/FrameTimes.csv). The worst frame across all segments was 23.37 ms on Ridge.

| Shop | Frames | Earlier p95 ms | New p95 ms | p99 ms | Worst ms | Over budget |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 1 | 2598 | 9.16 | 9.46 | 10.11 | 20.37 | 3 |
| 2 | 2362 | 9.63 | 10.34 | 11.05 | 22.39 | 4 |
| 3 | 2467 | 9.98 | 9.95 | 10.49 | 21.82 | 4 |

The packaged Market walk passed with the new mesh, lighting and pan. For engineering verification run `pwsh -File ./Scripts/Game.ps1 Verify` at the repository root. It includes Shop, TradeBuy, TradeSale, TradeIron, TradeRetry, TradeReserve, RouteDirect and RouteChapel in both editor and packaged game. Keep the player visit separate from this automation.
