# Two open vessels · #140

[Workshop recipe](jar.md) · [Trial intervals](variants.csv) · [Family source](../../Scripts/Village/pottery.py) · [Counter placement](../../Scripts/Village/shop.py)

## Repeating the workshop process

The packaged [D01 Scale view](d01/Clean-Scale.jpg) showed two gaps in the sample. The short yellow form had no long neck. Both green forms beside the order had stoppers. The pre-variant control is `771221e` with the fitted jar, worn counter and order in place. Keep Halvar, lights, shelf stock and view settings fixed.

| ID | Existing counter centre in cm | Profile controls | Facing in radians |
| --- | --- | --- | --- |
| P02 | (−175, 104, 88) | `bottle` · 34 cm tall, 8.95 cm belly radius, 2.86 cm neck, 2.18 cm throat | −0.86 |
| P03 | (−173, −73, 88) | `crock` · 26 cm tall, 11.7 cm belly radius, 11 cm rolled rim, 8.58 cm throat | +0.46 |

Both use the F01 atlas, white tint, shared Pottery slot and 56 sides. No new material controls. Follow the recipe for the turn and reverse the stations inside each mouth. The exact curvature, wall and floor thickness, facing and which stock to replace needed judgement. For the crock leave the flank almost vertical and turn the lip outwards before returning it over the inside. Leave a 1.8 cm floor and a 0.45 cm centre radius. These choices keep the interior visible at Scale and the belly clear of the paper. For the bottle carry the glaze up the neck and leave a 1.4 cm floor. Both keep the original randomised centres and discard the same sixteen UV draws as P01. No recipe repairs or human intervention.

To reproduce both variant builds, use revision `316f72c` before the scene dressing changed the placement code. With the [shop prerequisites](../shop.md), run `pwsh -File ./Scripts/RebuildShop.ps1` from the root. For the intermediate trial omit only the −73 entry in `forms`. Restore it and rebuild for the final sample. With no changes to the kiln inputs, keep only Provisions from the generated packages. In this trial the standalone bottle import completed before work began on the crock. After regeneration all three PNG hashes matched across builds. Reading the two Provisions FBXs back into Blender 5.2.2, the ordered world coordinates for P01 (2,912 vertices) and P02 (2,296) had identical SHA-256 digests across exports. P03 added 2,352 pottery vertices. The feet all start at 88 cm.

## Packaged comparison

Run `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market` then `pwsh -File ./Scripts/ReviewMarket.ps1 -Preview` at the root. Compare [poses](variants/Poses.txt) with the [control](control.md). One joint package after the separate imports. The jar comparison predates T01 and D01, so judge the vessel silhouettes separately from the changes to the wood and the order.

| Pose | Jar only | Family | HUD |
| --- | --- | --- | --- |
| Goods | [P01](jar/Clean-Goods.jpg) | [Clean](variants/Clean-Goods.jpg) | [HUD](variants/Goods.jpg) |
| Scale | [P01](jar/Clean-Scale.jpg) | [Clean](variants/Clean-Scale.jpg) | [HUD](variants/Scale.jpg) |
| Merchant | [P01](jar/Clean-Merchant.jpg) | [Clean](variants/Clean-Merchant.jpg) | [HUD](variants/Merchant.jpg) |

For a manual check with the [Windows prerequisites](../../README.md#play-on-windows), run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk from the well into Provisions. Check the bottle left of the lidded jar and the open crock on the right beside the order. Talk to Halvar, dismiss dialogue and lower aim to the bronze pan. Expect distinct conversation and trade prompts. Hand steering, blind comparison, wider dressing and timing remain for room review.

## Costs

Original profiles under the same terms as [P01](jar.md), using existing tools and materials. No new licence, purchase, renewal or service requested. No copies or recolours in this sample. Agent minutes are estimates. Metered agent charges are unknown. The [family log](jar.csv) records 3.22 active minutes for F01 and the [control log](control.csv) records another 0.38 minutes of generator wait. Split these once across the three distinct designs for the allocated view. Generator active time is unknown. Keep common setup, package and preview separate.

| Accepted design | Direct active min | Direct wait min | Active with F01 | Wait with F01 |
| --- | ---: | ---: | ---: | ---: |
| P01 fitted jar | 3.26 | 7.56 | 4.33 | 7.69 |
| P02 bottle | 1.30 | 0.55 | 2.37 | 0.68 |
| P03 crock | 0.81 | 0.54 | 1.88 | 0.67 |
| Variant mean | 1.055 | 0.545 | 2.13 | 0.67 |

The P01 wait includes its own package and preview. Both variants share a package and preview charged once to Setup. The difference in waits therefore overstates the savings from reuse. Neither variant needed rework. This verifies reuse within one workshop only.

## Verdict · one placement per design

Self-review of the 14 December 2026 preview matched all 19 control poses. Original PNGs and logs are in `Saved/Checks/HalvarPilot/02-variants` in the trial worktree. Packaged HollowVault.Market passed the talk prompt, bronze pan dialogue, dismissal and trade prompt checks.

- **Goods** shows a slender bottle beside the squat lidded jar and a straight-sided crock on the other side. The bottle neck is dark against the shelving. The remaining turquoise pot competes with the order.
- **Scale** clearly shows the rolled mouths, glazed return of the crock, shared slip bands and wheel lines. No visible seam or gap at either foot. The repeated sun marks look too carefully aligned. Vary their rotation in dressing. The pan, ledger and order remain clear.
- **Merchant** keeps both hands and the greeting clear. Cropping and the dialogue panel hide most of the pottery here.

Elapsed trial time through review was 6.28 minutes. Shared Setup here adds 1.37 active minutes and 3.43 wait minutes. Total recorded variant trial effort including that setup was 3.48 agent minutes and 4.52 machine minutes, with overlap.
