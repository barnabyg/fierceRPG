# Equipment control run

[Final combined evidence, costs and manual checklist](combined/README.md) · This page records the pre-edit state.

Codex · 15 December 2026 · [#155](https://github.com/barnabyg/fierceRPG/issues/155) under [#154](https://github.com/barnabyg/fierceRPG/issues/154) · [Study, prompts, inputs and references](target.md) · [Register](../asset-register.md)

**Primary question** — At normal framing do the two swords look longer and slimmer than the cistern dagger? Compare [daylight](Day.jpg), [barrow](Below.jpg), [dagger](Dagger.jpg) and [both displays](Counter.jpg). Compare at the recorded aspect ratio with the player’s hand or the sun shield as the scale cue. Check the one-handed fit separately in both the still and the draw, with the glove filling most of the grip. Keep the actual framing, exposure, gloves, animation, lighting, dimensions of the bays, placements, interactions and encounter timing fixed.

## Asset records before editing

Carry forward importance, priorities and goals from the register. No new design has passed review. Use the [existing pieces](../../Config/DefaultGame.ini) first, with original work or adaptation of tracked project art. No third-party production assets. Keep the reserve column closed to iteration. The person making a revision should see the primary and near frames first. Give a fresh reviewer shuffled pairs, including the reserve and uncut movement, before revealing the goals. Record first focus, preference or tie and reasons. Require a primary win with no material regression. See [acceptance](../weapon-art.md#5-acceptance-and-handoff).

| Family and baseline | Primary and nearest player views | Reserve for acceptance | Visible goals |
| --- | --- | --- | --- |
| KIT-02 · shared Q3, P2 | [Lesson](Day.mp4) and [below](Below.mp4) in identical ready framing. Closest during draw. | Day at yaw 24°, [Sunbrand in practice](Sentinel.mp4) | Longer silhouette than KIT-03 with a compact one-hand grip, broad stable highlights, ordinary iron distinguishable from the silver and gold sun design. |
| SHOP-19 · both ungraded | [Approach](Approach.mp4), [counter](Counter.jpg), [conversation](Merchant.jpg) | [Turn](Turn.jpg) and [movement](Turn.mp4) | Long, one-handed silhouettes beside both suns, preserve dark green left and red right, Halvar stays first focus. |
| KIT-03 · ungraded | [Pool pickup](Pool.jpg) and [held](Dagger.jpg) in [Pool](Pool.mp4), closest during draw | End of Pool at yaw 30°, fare counter | Compact silhouette, muted copper against cool water, glove clear. |
| KIT-04 · Q3, P3 and KIT-05 · ungraded | [Approach](Rack.jpg), [individual pickups and pack](Rack.mp4), [held together](Pair.mp4) | Late Pair pan, daylight return and practice guard | Separate dark iron from warm wood, bronze visible against the glove, finished reverse and front. |
| FOE-03 · whole figure Q3, P3 | [Watch approach](Watch.jpg) and [near moving figure](Watch.mp4) | [Opposite direction in armoury practice](Sentinel.mp4) | Rim separates from armour, mace silhouette survives movement. |
| FOE-07 · whole figure Q3, P3 | [Open view](Warden.jpg) and recovery in [the belfry](Warden.mp4) | First peal from behind the pier and final moving approach | Clapper stays legible against casing, floor pulse stays readable. |
| UI-03 · ungraded | Actual pack rows in Day, Pool and Rack | Practice Sunbrand pack and sales | Match world colours and distinguish silhouettes at native size. |

Enemy equipment has no separate grade. The first-person field of view is fixed, so a close check uses a nearer moment of motion. An enlarged crop would lose the scale comparison. Avoid reviewing the reserved spans when extracting iteration frames.

### Placement audit

- [Smithy](../../Source/HollowVault/VaultSmithy.cpp) and [inventory](../../Config/DefaultGame.ini) — Bryn's lesson and subsequent anvil crafts give IronSword. Sword is Sunbrand. Both resolve to Sunbrand, HeldSun and PortraitSunbrand. No dedicated iron world pickup or adventure Sunbrand supply found. Check both definitions if changing shared art.
- [Practice fixtures](../../Source/HollowVault/VaultGameMode.cpp) — Sunbrand at the CombatRoom table, ArmouryRoom entrance, HoundRoom floor and camp with SampleBook, ResourceRoom or FrostKeeper. [ChapelRoom](../../Source/HollowVault/VaultCharacter.cpp) grants it directly. CombatRoom also has a dagger and round shield, ArmouryRoom has an extra dagger and sparring sentinel plus the normal rack. The extra practice lamp changes the comparison.
- [Cistern](../../Source/HollowVault/VaultGameMode.cpp) — dagger at (3260, −95, 78) cm near the fitting. The [fare counter](../../Source/HollowVault/VaultFareCounter.cpp) with dagger stock is [Halvar's](../../Source/HollowVault/VaultShop.cpp) bronze pan. Bryn sells materials. The [shop generator](../../Scripts/Village/shop.py) builds both decorative bays independently at local x −310, y ±165 cm. Positive y is green. The sun shields are separate from KIT-05. Left reads much darker than right at the counter. Track that limitation under SHOP-01.
- [Armoury](../../Source/HollowVault/VaultRoutes.cpp) — axe at (5090, 1940, 82) cm. The adventure shield rests at the cistern watch post at (3370, −95, 99.5) cm. ArmouryRoom keeps one on the rack at (5190, 1940, 99.5). The axe uses HeldAxe in hand. The shield shares a single world and held mesh. The sentinel at (4770, 1620, 96) has its own [equipment](../../Source/HollowVault/VaultSentinel.cpp), also seen on the Bridge of Names at (6730, −108, 218). The [bell warden](../../Source/HollowVault/VaultBelfry.cpp) is at (5920, −1875, 109). Check its moving part separately from the suspended room bell.

## Reproduce

From the repository root in PowerShell 7 with UE 5.9, the [Windows tools](../../README.md) and FFmpeg on PATH, **one command to prepare and launch for manual review** is

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

Visit Halvar before spending marks. Check both bays from the entrance, approach the pan, talk, trade and turn right. Follow Bryn's lesson, draw with R after crafting and compare with the same ready position below the arch. Inspect the pickup by the cistern fitting, use Tab to compare portraits, then take the armoury branch and check the two pickups together. Watch the forge figure and the peal on the belfry route. Expect stable reflections, readable silhouettes, usable prompts, unchanged selections and clear sightlines. [Combat practice](../equipment.md) is a separate check for Sunbrand. Manual results remain unverified.

Close the game before using the same package for automated captures. Run one line for the relevant placement. Do not run GPU passes together. Archive the corresponding Saved/Checks subfolder and the new Cast directories before rebuilding.

```powershell
pwsh -File ./Scripts/ReviewEquipment.ps1 Lesson
pwsh -File ./Scripts/ReviewEquipment.ps1 Shop
pwsh -File ./Scripts/ReviewEquipment.ps1 Dungeon
pwsh -File ./Scripts/ReviewEquipment.ps1 Practice
pwsh -File ./Scripts/ReviewEquipment.ps1 Warden
pwsh -File ./Scripts/ReviewMarket.ps1 -Visit
pwsh -File ./Scripts/ReviewMarket.ps1 -Preview
pwsh -File ./Scripts/ReviewDeep.ps1 Views
pwsh -File ./Scripts/ReviewDeep.ps1 Motion
```

The new [player walk](../../Source/HollowVault/EquipmentReviewTest.cpp) records the real lesson and closes gaps in the dungeon survey. [ReviewEquipment](../../Scripts/ReviewEquipment.ps1) checks the scenario result, poses and frames for clips, and freshness for shop stills. Compare the archived pose tracks in world cm, degrees and horizontal FOV with the new tracks before judging. Shop is a quick interaction check using [ShopTest](../../Source/HollowVault/ShopTest.cpp). Use Market for the matched customer comparison.

## Capture conditions

Clean code and content at 1c15f3e for Market and Deep. Later study documentation and the test-only recorder in this change leave packaged art and runtime sources unchanged. Windows 11, Ryzen 5 7600, RTX 3090 driver 621.47, Unreal 5.9 Development, D3D12 Epic, 100% resolution, TAA, dynamic resolution and VSync off. Preserve live adaptation, −1.7 exposure bias and route history. Fixed simulation 60 Hz and 30 fps film, with no colour correction. The room survey keeps actors at rest. It cannot demonstrate moving encounter quality.

- Market and Shop at 2560 × 1440. [Market poses](Market.poses) after one second settling. [Visit track](Visit.poses), frames 150–299 and 405–524, with full-frame stills at 200 and 465. HUD intact. [Goods](Goods.jpg) is the wider check.
- Deep at 2560 × 1440 for [cistern](Cistern.jpg), [forge](Forge.jpg) and [belfry](Belfry.jpg), 1280 × 720 for [motion samples](Deep.mp4). [Camera starts](Deep.poses), two seconds per view in that order.
- Other player recordings at 1280 × 720 with HUD and menus at native size. Zero-based film frames. [Day](Day.poses), [Below](Below.poses), [Pool](Pool.poses), [Watch](Watch.poses), [Rack](Rack.poses), [Pair](Pair.poses), [Sentinel](Sentinel.poses) and [Warden](Warden.poses).

## Control observations

The two lesson stills use frame 30 with the same 90° field of view. A large red jewel and gold colour dominate even the ordinary lesson item. The glove leaves a conspicuous stretch of grip below it. In Pool, the iron sword at pickup (20) and dagger when ready (145) both lose detail to near-white light. The compact dagger outline remains clear. Prioritise that lighting check for any shared material.

The two displays flank Halvar in the [quick comparison](Halvar.jpg) and Visit. Only part of the green bay remains visible in conversation. The red bay leaves the frame. Halvar's [actual buy list](Offers.jpg) shows the dagger as text only. Check this for layout and interaction. Judge portraits in the pack at recorded size, using [iron](IronPack.jpg) at Day 52, [dagger](DaggerPack.jpg) at Pool 80, [axe](AxePack.jpg) at Rack 172 and [shield](ShieldPack.jpg) at Rack 179.

Rack 18 shows both pickups. Inspect 90 and 116 for the individual prompts. [Pair 49](Pair.jpg) shows a nearly black axe head and only the edge of the shield. Inspect the reverse separately at guard before grading. Watch 45 shows the sentinel in front of the forge, with the shield motif clearer than the mace. The warden’s clapper separates from the body at 358 but blends into the casing at the pulse near 375. Check motion at the alternate angles before grading.

## Effort and decision

This is the control, with no export, reimport, placement edits, paid material, new commitment or proposed purchase. Human production time here was zero. Service charges are unknown. [Concept work](target.md) is separate. Active agent minutes are estimates. Local machine intervals include overlapping work and must not be added to active time.

| London time | Activity | Active agent min | Machine time |
| --- | --- | --- | --- |
| 12:38–12:41 | Start all six records and UI-03, placement audit and shared setup | 2 | Clean package and both routes about 2 min |
| 12:41–12:46 | Camera automation and fixed-step rehearsals, including about half a minute of lint rework | 3 | About 1 min in incremental builds and staging, concurrent with Market |
| 12:41–12:52 | Shared room captures and archive | 2 | Market about 6 min and Deep about 4 min, then 30 s repackage |
| 12:52–12:55 | Lesson, both displays, UI, pool, rack and sentinel | 2 | Lesson 46 s, Shop 42 s, Dungeon 105 s, Practice 41 s |
| 12:55–12:59 | Belfry and shared checks, documentation and review | 2 | 3 min 16 s for RelicBelfry |

[Controls](../asset-register.md) only. The two packaged route checks, Market Preview and Visit, Deep Views and Motion, and all five ReviewEquipment passes succeeded. No independent preference, visual acceptance, manual play, full portrait audit, reproducibility or timing claim. Keep current grades and priorities until the corresponding trials. In particular, the exercise does not cover every fixture, a daylight return with the axe and shield or a near view of the shield reverse.
