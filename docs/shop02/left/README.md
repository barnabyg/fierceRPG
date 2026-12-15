# SHOP-02 · Second maker

Codex maker 150, 15 December 2026. [#150](https://github.com/barnabyg/fierceRPG/issues/150), clean codex/shop02-150 at d830159a02184f538006cb3bb5aef46355de67e4 matching codex/asset-workflow. Coordinator supplied checkout and ticket. Use tracked [first build](../right/README.md) and [brief](../README.md) only. Reproduce right before adapting left. [Register](../../asset-register.md#provisions) I4 Q2 → Q4 P1, £0.

| UTC | Phase and question | Change and prediction | Result and decision | Agent min | Machine min | Gap, assistance and spend |
| --- | --- | --- | --- | ---: | ---: | --- |
| 10:18 | Setup | Verify clean base and tracked instructions | Match, proceed | ~0.5 | — | Checkout supplied, £0 |
| 10:18:25–10:18:52 | Right reproduction | Rebuild from source | 19 generated packages as expected | ~0.2 | 0.45 | No repair |
| 10:18:52–10:19:18 | Right reimport | Repeat unchanged, isolate Provisions | Same bounds and slot count | ~0.2 | 0.43 | No repair |
| 10:19–10:20 | Reproduction review | Compare FBX pairs in Blender 5.2.2 LTS | Geometry matches. UVs differ on 26,136 faces | ~0.6 | 0.12 | Document comparison below |
| 10:19:30–10:23:39 | Engineering | Focused Verify on unchanged recipe | Editor and packaged Market passed | — | 4.15 | Git reported CRLF in brief. Saved as LF. |
| 10:23:39–10:30:12 | Right Goods and Scale | Hold poses, lighting, materials and timing protocol fixed | Fields and pan match, grain shifts. All 15 segments passed | ~0.5 | 6.55 | No repair |
| 10:31 | Left acceptance check | Count two inset fields and three boards in each at Goods | Fails on [reproduction](repeat/Goods.jpg). One slab under sacks. Predict the same stile will read in shadow. | ~0.2 | — | No guidance needed |
| 10:30:12–10:35:05 | Right Turn | Compare the same film frame before editing | Same thin post, shelf visibility and camera | ~0.3 | 4.88 | Both archives retained locally |
| 10:35:15–10:35:57 | Left adaptation | Use the paired bays on both sides | 19 refreshed packages | ~0.3 | 0.43 | No design variation |
| 10:35:57–10:36:24 | Left reimport | Repeat, isolate Provisions again | Same 19 packages, same bounds | ~0.2 | 0.45 | No repair |
| 10:36–10:37 | Left review | Compare all four FBXs including original right | Geometry change restricted to left infill | ~0.3 | 0.20 | No repair |
| 10:36:29–10:39:36 | Engineering | Focused Verify on both fronts | Editor and packaged Market passed | — | 3.12 | No warnings |
| 10:39:36–10:46:06 | Left Goods and Scale | Count fields in shadow and check the pan | Visible division, all 15 segments passed | ~0.4 | 6.50 | No intervention |
| 10:46:06–10:50:58 | Both in motion | Check approach and grazing angle | Two posts visible, left rows fade on approach | ~0.3 | 4.87 | Diagonal unseen |
| 10:31–10:52 | Record | Compare trials and publish local evidence | Keep both for review | ~1.8 | — | No assistance or purchases |

## Reproduction before adaptation

| Packaged comparison | Goods | Scale | Turn | Timings |
| --- | --- | --- | --- | --- |
| First maker | [Right](../right/Goods.jpg) | [Pan](../right/Scale.jpg) | [Grazing angle](../right/Turn.jpg) | [Three walks](../right/FrameTimes.csv) |
| Fresh rebuild at d830159 | [Right](repeat/Goods.jpg) | [Pan](repeat/Scale.jpg) | [Grazing angle](repeat/Turn.jpg) | [Three walks](repeat/FrameTimes.csv) |
| This revision | [Both](Goods.jpg) | [Pan](Scale.jpg) | [Grazing angle](Turn.jpg) | [Three walks](FrameTimes.csv) |

I followed the [first maker’s commands, controls and prerequisites](../right/README.md#repeat-this-build) twice through the entire sequence, once per row after the first. Both sequences included two source builds, a single package after the second import, then the [reference capture and archive procedure](../README.md#reproduce-the-control). I compared the three views before touching the left. I found the same six boards and strong centre shadow on the right. At Turn the post compresses to a dark line. The pan, lamp, ledger and shelves kept their positions. The rightmost blue panel gained a knot near its edge. No missing step blocked reproduction. No earlier conversation, external art, ignored output or production coaching.

The [brief](../README.md#target) supplies the player goal, design study, reference selection, rights, alternatives, dimensions, pass conditions and unchanged room constraints. The sacks side was still a dark slab. I used the documented +1 placement at Y 332 cm, removing the single-field path from [cabinet_front](../../../Scripts/Village/shop.py) and preserving the three-solid random advance on both sides. No variation in proportions, bevel, stain, UV controls, materials or lighting. The judgement here was whether the existing shadows would separate boards without making a bright focal point.

For another build at this revision follow the same recipe, expecting joined fronts on **both** sides. No manual placement. Keep only /Game/Puzzle/Provisions from the 19 generated packages after checking the diff. To compare FBXs, open each Provisions.fbx in an empty Blender 5.2.2 LTS scene with the native FBX importer. Count polygons by material name and sorted local corner coordinates, preserving duplicates. Repeat including the active UV at each corner. Retain each log and lossless take before packaging again.

- All four imports matched the [first bounds](../right/README.md#repeat-this-build), origin and 12 slots. Reproduction matched 238,051 vertices and 213,199 polygons, including 42,471 Heartwood faces. The final pair had 238,179 vertices and 213,439 polygons, including 42,711 Heartwood faces.
- The only changed geometry between pairs was 180 faces removed and 420 added within X −130 to −124, Y 245.5 to 418.5 and Z 12.5 to 81.5 cm after reversing Blender Y. Complex collision follows that surface inside the frame. Supports, stock, door clearance and the original right geometry were preserved.
- Each pair matched exactly on geometry and assignment by that comparison. Including UVs left 26,136 unmatched polygons in the first pair and 5,760 in the final pair. Repeatability covers construction, with visible grain drift across the room. No projection repair attempted.

## Checks and decision

**Self-review.** Halvar and the lit pan caught my eye first. At Goods the left now has a clear vertical division, with three rows visible in each field even in shadow. The lower left knot is quite dark. The right remains legible. At Scale the pan and stock remain aligned, although knots move on the painted diamonds. The right front is still lighter than the [study](../Study.png). No claim of a blind preference or an independent quality grade.

**Performance met.** All 15 segments per build passed the reference 16.67 ms p95 budget. Shop results in walk order follow. Each walk had four Shop frames over budget.

| Build | Frames | p95 ms | Worst ms | Peak MiB |
| --- | --- | --- | --- | --- |
| Reproduction | 2618 / 2402 / 2406 | 9.37 / 10.25 / 10.12 | 23.40 / 21.79 / 21.60 | 1330.86 / 1331.86 / 1332.22 |
| Both | 2617 / 2447 / 2451 | 9.37 / 10.02 / 9.97 | 21.31 / 21.66 / 21.16 | 1332.75 / 1331.72 / 1332.55 |

**Playability partial.** Focused Verify passed both times including [Market](../../../Source/HollowVault/MarketTest.cpp) in editor and package for access, conversation, restored view, pan prompt and exit. Full verification belongs to integration. Manual play is unverified. From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) installed and Unreal closed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk from the well into Provisions. Note first focus. Move along each front both ways and inspect the posts for snags, shimmer, gaps and clipping. Talk to Halvar and dismiss. Aim down at the bronze pan. Expect the trade prompt, three items in Buy and 10 marks. Inspect Sell, leave without buying, close the door and return for another greeting.

**Visible improvement met at Goods, design target partial.** In the [packaged visit](Visit.mp4) at frames 145, 150 and 155 both posts remain distinct but the left horizontal seams fade. Turn at 465 remains the weakest cabinet view. Only a slim strip of the right front is visible, with stock and ledger intact. Neither pass showed pose drift across 19 stills, two visit poses or Turn. Both visits have 663 frames. Continuous shimmer and close lateral inspection remain unverified. The diagonal stayed unseen.

**Reproduction partial.** Keep both placements for independent review, with [grades unchanged](../../asset-register.md#assessment-history). Construction transferred without retries or coaching. Texture placement varied. No acceptance for broader reuse.

Estimated agent minutes excluding machine waits and engineering checks follow. Shared setup and record time are charged once.

| Maker | Setup | Direct including rework | Rework subset | Placement | Review | Record | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| First | 0.5 | 1.4 | 0.4 | 0 | 1.4 | 1.6 | 4.9 |
| Second, reproduction | 0.5 | 0.4 | 0 | 0 | 1.4 | 0 | 2.3 |
| Second, adaptation and shared record | 0 | 0.7 | 0 | 0 | 1.0 | 1.8 | 3.5 |

The first maker simplified seed handling on reimport. Both my reimports were unchanged. The second pass reused a finished design in the same room, so the lower direct adaptation time says little about a different location. No human production minutes observed. No extra asset spend, proposals or subscriptions. Compute charges unknown.
