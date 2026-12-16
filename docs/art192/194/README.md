# SHOP-20 · The left trio

[Register](../../asset-register.md#provisions) · [#194](https://github.com/barnabyg/fierceRPG/issues/194) · 16 December 2026 · Codex, second maker

Start 09:14 UTC from clean eda562f. I4 Q2 P1, target Q4. Rebuild [pine](../193/README.md) twice unchanged before extending that study. Keep the centre, its neighbours’ original colours, foot positions (−70 and 26, 395, 130.5 cm), underside at 174.5, aisle, bounce and sightlines intact. Read distinct outlines at LeftCounter, hollow openings at LeftAisle and solid contact at LeftFront and LeftAngle. Reserve LeftExit. Compare right, cabinets, displays, Halvar, trade and return in packaged Market. Follow #192 timing limits including p95 ≤16.67 ms.

Reuse the original project geometry, palette and [target](../193/README.md#target). No additional study or purchase. The flanks need the pine helmet’s depth but a different silhouette. Adapt the shared recipe to vary orientation and profile while retaining the workshop’s rolled brow and turned stand. No paid assets, subscriptions or quotes. Service charges unknown.

## Independent reproduction

Using a clean Windows worktree at eda562f, another Codex worker followed [the first record](../193/README.md#reproduce-one-piece). No manual repair. Blender 5.2.2 LTS, Unreal 5.9. With those prerequisites, in a disposable checkout at the root, run that two-pass command unchanged. Then restore the other regenerated Puzzle packages to isolate just the room before testing.

```powershell
git restore --worktree -- Content/Puzzle ':(exclude)Content/Puzzle/Provisions.uasset'
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market
pwsh -File Scripts/ReviewMarket.ps1 -Shelves
pwsh -File Scripts/ReviewMarket.ps1 -Preview
```

Save Saved/Checks/Market before repeating. Windows Development, Epic, 2560 × 1440 at 100%, 90° FOV (65° dialogue), fixed 60 Hz, 30 fps film. Still images scaled to 1520 px. Match [the #193 camera route](../../../Source/HollowVault/MarketTest.cpp). Recheck Visit on the integrated package.

The two exports matched positions, UV coordinates and material assignments on all 245,231 Provisions faces and the frame, leaf and pan. All ten PNG files matched byte for byte. Both imports reported the same box from (−408, −477.968353, −7) to (525.5, 477.968353, 644) cm. As in #193, the FBX check excludes normals and tint. Complex collision uses the displayed geometry. Unreal package bytes vary.

The regenerated [front](Before/LeftFront.jpg) matches the [original prototype](../193/After/LeftFront.jpg) in teal folds, nose, shadow under the rolled rim and base meeting the board. No visible drift in either neighbour. Downscaled PNG vs previous compressed JPEG, FFmpeg PSNR across both sides at front, angle, aisle and counter was 42.43–47.90 dB. The original two flank shells still have repeated faceted crowns and eye bars on flat faces. Try SHOP-20 Guard and Comb, turning inwards with a broader nose and open face respectively.

## Adapting the recipe

1. Extend [sallet.py](../../../Scripts/Village/sallet.py) and [the three placements](../../../Scripts/Village/shop.py). The first comparison caught a stale placement script in one of the two exports, with 1,872 missing and 13,258 new mapped faces. Discard that pair. Widen the comb’s bronze saddle by 0.5 cm per side to separate the join from the painted crest before packaging.
2. Repeat both builds unchanged. All 256,617 room faces matched across both exports, along with the other three meshes and ten texture files. Imported bounds held. The tracked package grew by 389,895 bytes. Subtracting the [surface counters](../../../Scripts/Village/check_grain.py) of the reproduced control and candidate isolates the same 1,872 removed and 13,258 added faces, all inside the two flank positions. No unrelated geometry, UV or material drift, including Pine, opposite trio, stock and cabinet.

Use the [same inputs and placement](../193/README.md#reproduce-one-piece). Yaw in radians turns the face about the post. Keep the turned foot level and within 15 cm radius. Change the rows of the skirt together with the angular opening and the lower pins. Keep the upper cheek under the rolled rim. At +Y the positive X end appears on the player’s left.

| Variant | Shape and orientation | Measured X and Z limits in cm |
| --- | --- | --- |
| Guard, red | +0.44 toward Pine, flared cheeks, broad blade and reverse folds | −91.84 to −52.23, 130.5 to 173.59 |
| Pine, teal | Straight, unchanged | Original [centre](../193/README.md#attempts) |
| Comb, gold | −0.48 toward Pine, shorter cheeks, open face and 28 cm arched crosspiece | 9.10 to 42.90, 130.5 to 173.40 |

Both former crests reached Z 176.83. Both now clear the board by at least 9 mm. The changed faces span local Y 377.21 to 414.80 cm including removals.

## Manual play

From the repository root with the same [Windows requirements](../../../README.md#play-on-windows), run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Visit Provisions beside the well. Speak to Halvar, dismiss and trade at the pan. Buy a Rowan tonic and expect one dose with two marks left. Turn quickly between the shelves. On the left from the entrance find the red broad guard, teal swept crest and gold comb. Check for disappearing trim, crest clipping, floating feet and distracting flashes as you strafe as close as the cupboard allows. Expect the opposite trio unchanged. Check the cabinets and displays, return to the door and walk outside.

## Matched views

| View | Reproduction | Trio |
| --- | --- | --- |
| LeftCounter | [Before](Before/LeftCounter.jpg) | [After](After/LeftCounter.jpg) |
| LeftAisle | [Before](Before/LeftAisle.jpg) | [After](After/LeftAisle.jpg) |
| LeftFront | [Before](Before/LeftFront.jpg) | [After](After/LeftFront.jpg) |
| LeftAngle | [Before](Before/LeftAngle.jpg) | [After](After/LeftAngle.jpg) |
| RightCounter | [Before](Before/RightCounter.jpg) | [After](After/RightCounter.jpg) |
| RightAisle | [Before](Before/RightAisle.jpg) | [After](After/RightAisle.jpg) |
| RightFront | [Before](Before/RightFront.jpg) | [After](After/RightFront.jpg) |
| RightAngle | [Before](Before/RightAngle.jpg) | [After](After/RightAngle.jpg) |
| Goods | [Before](Before/Goods.jpg) | [After](After/Goods.jpg) |
| Scale | [Before](Before/Scale.jpg) | [After](After/Scale.jpg) |
| Merchant | [Before](Before/Merchant.jpg) | [After](After/Merchant.jpg) |
| ExitShop | [Before](Before/ExitShop.jpg) | [After](After/ExitShop.jpg) |
| LeftExit | [Before](Before/LeftExit.jpg) | [After](After/LeftExit.jpg) |
| RightExit | [Before](Before/RightExit.jpg) | [After](After/RightExit.jpg) |
| Shelves | [Before](Before/Shelves.mp4) | [After](After/Shelves.mp4) |

## Decision and effort

The clean builds ran from 09:14 to 09:16 UTC, followed by packaging through 09:20. The first GPU slot opened at 09:25:49. The packaged reproduction stills finished at 09:26:40. Compared at 09:27, before the first flank edit at 09:28. The rest of the control film and Preview continued on that same package through 09:33 while the new geometry was built in isolation. The candidate packaged only after archiving the control. Both captures predate integration of the trunk and greeting work through 5798f1b. Recheck the window on the combined build.

The independent integration review before comparison rated the left trio provisional Q3. Distinct profiles, related metals, aligned edges and feet. The gold comb is a plain band at close range and the right cheek falls into shade. Against [the shared study and references](../193/README.md#target), the dark openings and bronze edges survive better than the fine folds. At the counter the gold arch and red sweep separate the silhouettes. From the oblique position the middle and far rims nearly touch in projection. Keep the left trio for this placement. Improve the comb surface before claiming Q4. The right still holds the family at Q2 P1.

All 15 shelf and 19 preview poses matched, as did all 684 camera records in each film. Full-frame RGBA PSNR across right-side controls ranged from 74.98 to 86.92 dB. Goods, Scale, Merchant and ExitShop include changed stock. Samples at frames 45, 50, 55, 230, 290 and 340 show the gold band surviving the pan, dark cheeks and post contact visible on approach, no obvious pop. No continuous play-speed assessment here. Packaged Market, TradeBuy and Cabinets passed. Combined Visit, randomised comparisons, free play, independent motion review and three timed runs remain with [#192](https://github.com/barnabyg/fierceRPG/issues/192). No timing verdict from capture.

| Activity | Estimated active agent minutes | Machine or wait, overlapping |
| --- | ---: | --- |
| Independent reproduction and comparison | 2 | 2 min builds, 3.5 min package, 5.5 min GPU queue, 7.5 min control passes |
| Guard profile and placement | 1 | Shared trial below |
| Comb profile and placement | 1 | Shared trial below |
| Shared orientation, rework and repeat | 2 | 1 min discarded pair, 1 min corrected builds, 45 s package and tests |
| Evidence and local review | 3 | 10 min GPU queue, 7.5 min candidate passes, about 45 s conversion |

No human time measured. Count the route and first design only under #193. Combined review and timing costs excluded.
