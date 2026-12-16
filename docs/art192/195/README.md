# SHOP-20 · Opposite shelf

[#195](https://github.com/barnabyg/fierceRPG/issues/195) · [Register](../../asset-register.md#provisions) · Codex, 16 December 2026

09:54 UTC, 1b2bde7. I4 Q2 P1 toward Q4. Adapt the [original target](../193/README.md#target) and [left trio recipe](../194/README.md) to X −70, −22, 26 cm, Y −395. Retain 30 cm feet at 130.5 and 174.5 underside. Compare the red, pine and gold silhouettes in RightCounter, openings in RightAisle, rim thickness, stand contact and crest clearance in RightFront and RightAngle. Hold RightExit back. Protect shelf bounce, stock, pan, prompts, Halvar and route. Require p95 ≤16.67 ms in all segments under #192. Project original work. No purchases, quotes or subscriptions.

[Control](../194/After/RightFront.jpg) has solid faces, repeated straight eye bars and sharply faceted iron in strong sidelight. Try a swept red fan, a stepped pine crest and a gold trailing knot. Test distinct profiles and finish under unchanged lighting.

## Baseline and recipe

Use the [#194 packaged control](../194/README.md#decision-and-effort). The later trunk and greeting integrations through 5798f1b leave the packaged room inputs, shelf cameras and shop lighting unchanged. They may change the view out the window. Compare the room independently of the exterior. Cold package and separate Blender control export from 1b2bde7. SHOP-20 remains Q2 on the right. At about 64 cm the straight blocks hide both the post and supposed recess. The brow still reads at the counter.

Follow the [two-pass command](../193/README.md#reproduce-one-piece), paths, pivot, materials and Windows dependencies unchanged. Retain only `Content/Puzzle/Provisions.uasset` from Puzzle. Follow the [#194 restore, package and camera commands](../194/README.md#independent-reproduction) unchanged in that disposable checkout. Epic 2560 × 1440 at 100%, 90° FOV and 65° in dialogue. Fixed 60 Hz, 30 fps film and 1520 px wide review stills. This is a room variant of the independently reproduced recipe. Reuse the original project surfaces without external assets or new studies.

Use [shop.py](../../../Scripts/Village/shop.py) for placement and [sallet.py](../../../Scripts/Village/sallet.py) for profiles. At negative Y the red piece is on the player's left. The rotation now reflects with the line of sight. Keep the rolled rim, turned foot, lined opening and lozenge in common. Preserve the UV draws of the sixteen old solids at each position. Retain the original positive Y Guard, Pine and Comb.

## Packaged comparison

| View | 1b2bde7 room | #195 |
| --- | --- | --- |
| RightCounter | [Control](../194/After/RightCounter.jpg) | [Trial](After/RightCounter.jpg) |
| RightAisle | [Control](../194/After/RightAisle.jpg) | [Trial](After/RightAisle.jpg) |
| RightFront | [Control](../194/After/RightFront.jpg) | [Trial](After/RightFront.jpg) |
| RightAngle | [Control](../194/After/RightAngle.jpg) | [Trial](After/RightAngle.jpg) |
| RightExit | [Control](../194/After/RightExit.jpg) | [Trial](After/RightExit.jpg) |
| LeftCounter | [Control](../194/After/LeftCounter.jpg) | [Trial](After/LeftCounter.jpg) |
| LeftAisle | [Control](../194/After/LeftAisle.jpg) | [Trial](After/LeftAisle.jpg) |
| LeftFront | [Control](../194/After/LeftFront.jpg) | [Trial](After/LeftFront.jpg) |
| LeftAngle | [Control](../194/After/LeftAngle.jpg) | [Trial](After/LeftAngle.jpg) |
| LeftExit | [Control](../194/After/LeftExit.jpg) | [Trial](After/LeftExit.jpg) |
| Goods | [Control](../194/After/Goods.jpg) | [Trial](After/Goods.jpg) |
| Scale | [Control](../194/After/Scale.jpg) | [Trial](After/Scale.jpg) |
| Merchant | [Control](../194/After/Merchant.jpg) | [Trial](After/Merchant.jpg) |
| ExitShop | [Control](../194/After/ExitShop.jpg) | [Trial](After/ExitShop.jpg) |
| Shelves | [Control](../194/After/Shelves.mp4) | [Trial](After/Shelves.mp4) |

## Manual scenario

From the repository root on [Windows](../../../README.md#play-on-windows) with PowerShell 7, Unreal 5.9 and the project build tools, run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions by the well, talk to Halvar, break off, return and buy Rowan tonic at the pan. Turn across both trios at play speed. Move as close as possible and sidestep along each cabinet. Expect six different profiles, metal trim without flashes, visible recesses, grounded feet and room above every crest. Confirm the pan still draws the eye, displays and cupboards stay clear, prompts and purchase work, and the return to the square is unobstructed. Look back at both sides on leaving.

## Trial and reproducibility

One grouped adaptation changes the three right profiles and their mounts. No lighting trial. The FBX uses metres and reflects Y relative to the room. These limits convert back to local centimetres. Use yaw in radians from the aisle normal.

| Stock | Form | Yaw | X span | Z span |
| --- | --- | ---: | ---: | ---: |
| Fan | Bronze dome, short swept cheeks and three splayed red tips | +0.53 | −87.20 to −52.80 | 130.50 to 173.60 |
| Crown | Alternating pine scales, long cheeks and flared nose | −0.09 | −39.10 to −4.90 | 130.50 to 173.40 |
| Knot | Tied gold folds, low trailing tips and short nose | −0.34 | 8.40 to 48.96 | 130.50 to 173.20 |

The outer gold tip uses 22.96 cm of the 24 cm half bay. Allow that extra centimetre beyond the original recipe only at this outer end. All feet reach the shelf. Minimum lateral gap 13.3 cm. The old crests reached 176.83 and passed into the board. The new ones clear it by at least 9 mm.

Two Blender 5.2.2 LTS builds and Unreal 5.9 imports from this worktree. All 275,227 mapped room faces match for position, UV and material across builds. The separate frame, door leaf, pan and ten texture files match too. Same imported bounds as [#194](../194/README.md#independent-reproduction), unchanged complex collision policy and no manual repair. Package grew by 713,872 bytes. Compare counters from [check_grain.py](../../../Scripts/Village/check_grain.py) for the 1b2bde7 control and second export in both directions. All 2,808 removals and 21,418 additions lie in the right bay, Y −414.80 to −376.50. No drift in other mapped faces, including Guard, Pine, Comb, shelves and cabinets. This check omits normals and vertex colour.

Packaged HollowVault.Market passed on both builds. The candidate also passed packaged HollowVault.TradeBuy and HollowVault.Cabinets. Free play and continuous motion review remain open.

## Decision and effort

The integration reviewer graded this trial provisional Q3 before comparison. At aisle distance the open bronze profile stands out against the fuller dark shells. Rim construction and contact agree across the trio. In RightFront the crests still read as faceted solids. The bright wood grain and saturated bronze stand out more than in the [shared study](../193/README.md#target). Its reference limits still apply.

Self-review against the control. RightCounter shows the red and gold sweeps framing a stepped teal centre. The three simple eye bars are gone. RightAngle shows thickness and separation, although Fan and Crown almost overlap in projection. RightFront has a bright patch on Knot and a very dark cheek. At the held-back RightExit the pale feet are clearer than the openings. The grid, drawers and shield stay visible. LeftFront still loses detail in the shade under Comb. Goods, Merchant, Scale and ExitShop retain Halvar, the brass pan and prompts. No lighting changes.

All 15 shelf and 19 Market poses match the #194 control. All 684 film camera records match. Sampling the film once per second shows both sides during the turn and the front and oblique approaches. The broad highlights move across Knot without an obvious jump at these intervals. Short flashes and popping remain unverified at play speed.

Keep for this placement pending [#192](https://github.com/barnabyg/fierceRPG/issues/192). Reproduction met within the room, visual target and playability partial, performance unverified here. Blind pairs, continuous motion assessment, integrated Visit, manual trade and the three timed walks remain with the combined review. Next test finer tapered folds in RightFront, then check the same tips during the turn. No claim of Q4 or independent reproduction of this adaptation.

| Work | Estimated active agent minutes | Machine time and waits, overlapping |
| --- | ---: | --- |
| Control export, package and record | 1.5 | 25 s export and 4.5 min cold package |
| Fan, Crown and Knot, one trial | 2 | Shared rebuild below |
| Placement, type correction and repeat check | 1 | 1 min import queue, 2 min builds and surface comparisons, 1 min package and tests |
| Captures, self-review and evidence | 3 | 4.5 min GPU queue, 8 min capture and 20 s conversion |

The type correction moved one knot fold inward 5 mm before export. No discarded imports or extra concepts. Count shared design and reproduction under #193 and #194. Combined checks and independent review time excluded. No human time measured. Service cost unknown.
