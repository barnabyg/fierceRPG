# Provisions · weight and contact

[Assessment history](../../asset-register.md#assessment-history)

[Issue 176](https://github.com/barnabyg/fierceRPG/issues/176) · Codex · 15 December 2026 · [Register](../../asset-register.md#provisions)

[Scale](../167/Scale.jpg) on 14b73dc fails the weight check. The counter sack has a narrow polygonal footprint and stiff radial pleats all the way to the table. The tie looks like a flat band. At roughly a metre, look for a spread foot, a soft body and short pleats converging at a cinch. Check the cabinet trio across the room and through Turn. Reserve Merchant to check face priority. Check both displays, left shelf depth and the dark corner behind the right crate. Use the existing [room study](../../halvar-second-pass.md), original linen and cords. No new concept or purchase needed.

SHOP-08 I3 Q2 → Q4 P2. Assess SHOP-17 I3 and SHOP-18 I2 along the visit. Hold SCN-03 Q3. Preserve the original pivots and scales, counter at 88 cm and cabinet tops at 97.5 cm, the centreline trade target, all lights and the grain sequence. Apply the [Market budget](../167/README.md) at integration.

Start 18:26 UTC.

## First piece and reproduction

One [generator](../../../Scripts/Village/drapery.py) builds the counter sack and the three on the left. Test the common profile on all four in one import since they share a single mesh. The base radius grows from 10 to 13.6 cm before scaling. A shallow crease circles the foot. Six irregular folds deepen at the shoulder and converge under three bands. Welding corners before smoothing keeps the UV seam from splitting the normals. Y in cm sets the fold phase and lean. Keep these placements, scale 0.65–1.37, local +X towards the square and the original five cord solids per sack. Adding a cord would advance the UV generator for later solids.

From the repository root with Blender 5.2.2 LTS, UE 5.9 and the [Windows prerequisites](../../../README.md#play-on-windows), run `pwsh -File Scripts/RebuildShop.ps1`. It runs [CarveCottage](../../../Scripts/CarveCottage.py) then [ImportShop](../../../Scripts/ImportShop.py). Keep only `Content/Puzzle/Provisions.uasset` from the regenerated set. The other packages are regenerated as a side effect. No manual positioning, new material or collision setting. Complex collision follows the altered cloth behind the existing counter and cabinet fronts.

- Two separate exports and imports, the second under Saved with copied inputs. Run [check_grain.py](../../../Scripts/Village/check_grain.py) in Blender with both Shop run Saved directories after `--`. All ten PNGs byte-identical. Positions, UVs and material slots matched across 238,775 Provisions faces, 3,264 frame, 5,928 door and 2,276 trade pan faces. UE bounds identical between imports. No claim of binary identity or independent reproduction.
- Comparing an export with the original drapery source via the same face counters found only Linen (1,440 → 3,264) and Paint (880 → 880) differences inside the sacks’ region. No Heartwood, display or pottery mapping drift. Package grew by 91,326 bytes. Restrict reuse to the four existing placements pending motion and frame-cost review.

## Play

From the repository root in PowerShell 7

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Open Provisions by the well and approach Halvar. Check the sack beside the pot, dismiss the greeting, aim at the pan and buy a Rowan tonic. Expect one dose and 2 marks remaining. Turn past the shelves, inspect the cabinet feet and leave for the well. Look for a broad contact shadow, no floating ties, both display rims and unobstructed prompts. Manual play and purchase unverified.

## Packaged assessment

Windows Development, f525443 plus this change. The control predates the fir pass. Goods, Merchant, Scale and ExitShop pose logs match exactly. The [previous room](../167/README.md) has the same lighting and camera. After packaging without launching, use `pwsh -File Scripts/ReviewMarket.ps1 -Visit` and `pwsh -File Scripts/ReviewMarket.ps1 -Preview`. Both capture at 2560 × 1440 Epic, 100% scale and fixed 60 Hz simulation. [Full-speed visit](Visit.mp4) is the 663-frame recording reduced to 720p, 30 fps. Stills are 1520 px wide. I inspected samples across the recording, so fine shimmer between frames is unverified.

- **SHOP-08 Q3 provisional.** [Scale](Scale.jpg) and the [trade hold at frame 395](Pan.jpg) show a weighted foot and a smoother shoulder under a folded lip. Against the [post-light control](../167/Scale.jpg) the full-height black pleat is gone. The tail still looks stiff. [Goods](Goods.jpg) and [Reserved](Reserved.jpg) cover the trio. A green bough crosses the middle neck and book row in both frames. It is absent in the [pre-fir control](../167/Goods.jpg). The [#166 correction](../166/README.md#provisions-clearance) clears Goods. Recheck Reserved in the combined visit. The cabinet lip remains legible. The far bag loses detail and the three necks still look much alike. Retain for these placements. Check the left cabinet at arm’s length before wider use.
- **SHOP-17 Q3 provisional.** The [leaf opening at frame 85](Door.jpg) shows separate boards and a clear strap profile. The latch is nearly black on the [way in](Pass.jpg). Sunlight picks out the thumb plate and hinge studs on the [way out](Latch.jpg). [ExitShop](ExitShop.jpg) retains the clear route to the well.
- **SHOP-18 Q2 provisional.** Both [counter displays](Counter.jpg) remain readable, with a dimmer left rim. [Frame 435](Shelf.jpg) shows repeating book stamps and blocky display stands. At [Turn, frame 465](Turn.jpg), the pots separate against dark shelving but the right bottle shoulders barely resolve. This view faces away from the sacks. The route does not provide an arm’s-length inspection of every shelf. Neither assessment raises a new P1/P2.
- **SCN-03 Q3 held.** Halvar retains [conversation focus](Merchant.jpg). The cabinet fronts and open shelves still show depth. Compared with the [room reference board](../../halvar-refinement/README.md#reference-check), the stock has less varied spacing and more evenly paired silhouettes. Those references include modded gameplay. No claim of parity. The black patch behind the right crate is a lighting gap. The [side wall](../../../Scripts/Village/shop.py#L175) spans the corner. A point behind the crate at (−2270, −1310, 490) is about 310 cm from the [side light](../../../Source/HollowVault/VaultShop.cpp#L92), outside its 235 cm radius. Follow up under [#167](https://github.com/barnabyg/fierceRPG/issues/167).

Packaged Market, Visit and Preview check entry, conversation, return to play, trade prompt and exit. [Register](../../asset-register.md#provisions) reflects the maker’s assessment. Independent absolute grades, blind preference, motion review and three serial 1440p timed walks remain integration checks. Revisit contact and the outer shelf before considering Q4.

## Effort and costs

Approximate agent minutes from 18:26 UTC. Shared setup and control review 1.5, sack shaping and ties 1.2, reproduction and grain checks 1, visual review and documentation 3 across the family (including ~0.5 each for entrance and stock). No separate repeat placement edits or rejected imports. Machine elapsed times overlap those activities. First export/import ~0.6 min, repeat ~1.3, source checks and comparison ~0.4, package and Market ~4.8, GPU queue ~3, Visit ~6 and Preview ~1.5. No human intervention or new spend. Service costs unknown.
