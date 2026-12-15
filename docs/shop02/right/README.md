# SHOP-02 · First maker

Codex maker 149 · 15 December 2026 · [#149](https://github.com/barnabyg/fierceRPG/issues/149) · clean codex/shop02-149 at 9f515fe, matching codex/asset-workflow. Coordinator provided checkout and ticket. Tracked inputs only.

Improve the right cabinet beneath the linen in Halvar’s Provisions, leaving the left under sacks as control. [Register](../../asset-register.md#provisions) I4 Q2 → Q4 score 8 P1. Adopt the [brief](../README.md) including target, Heartwood provenance and rights, adaptation rationale, cm envelope, fixed lighting, player goals, reference controls, test conditions, play recipe and held-back diagonal. No spend.

| UTC | Phase and question | Change and prediction | Result and decision | Agent min | Machine min | Gap, assistance and spend |
| --- | --- | --- | --- | ---: | ---: | --- |
| 09:57–09:58 | Setup, is base clean? | Check revision and handoff | Matches, proceed | ~0.5 | — | Checkout supplied, sandbox denied initial record write, retry with worktree access, £0 |
| 09:58–09:59 | Goods, can I count two inset fields and three boards each? | Existing [packaged frame](../Goods.jpg) fails. Split boards around a stile with narrow open joints to catch shadow. | Compare at the same pose. Keep Scale and Turn fixed. | ~0.7 | — | No design help, £0 |
| 09:59–09:59:46 | Right front | Split the infill only. Predict two bays in the existing frame. | First import passed. 19 refreshed packages, isolate Provisions. | ~0.3 | 0.52 | No help or spend |
| 09:59:46–10:00:41 | Right reimport | Simplify seed handling to remove a conditional local. Expect identical geometry. | Second import passed. Restore 18 generated neighbours. Keep for capture. | ~0.4 | 0.47 | Code cleanup, £0 |
| 10:00:47–10:02:02 | Compare exports | Reopen both FBXs in Blender, compare polygon data, then ignore vertex order and separate UVs. | Geometry and assignments match, texture starts can drift. See below. | ~0.7 | 0.58 | Seed alone cannot guarantee identical samples. £0 |
| 10:00:41–10:04:44 | Engineering | Focused Verify including packaged route | Passed | — | 4.05 | Full suite on integration |
| 10:04:44–10:11:17 | Goods, Scale, timings | Compare packaged views and repeat walks | Six boards read, same 19 poses, budget passed | ~0.4 | 6.55 | Some knots drift, £0 |
| 10:11:17–10:16:11 | Visit | Check moving joints and stock visibility | Approach gain, weak grazing view | ~0.3 | 4.90 | No manual walk, £0 |
| 10:02–10:17 | Record and handoff | Preserve repeat steps, controls, timings and limitations | Hold grade for next trial | ~1.6 | — | UTF-8 retry on register, £0 |

## Repeat this build

Use a fresh worktree at the revision containing this record, with the [shop prerequisites](../../shop.md) and [review setup](../README.md#reproduce-the-control). Run these commands one at a time at repository root with Unreal closed. Stop on failure. Each rebuild writes a new `Saved/Shop-<guid>/Saved` directory. Retain both exports and logs.

```powershell
pwsh -File ./Scripts/RebuildShop.ps1
git diff --stat
pwsh -File ./Scripts/RebuildShop.ps1
git diff --stat
```

Expect all 19 Puzzle packages to refresh including generated audio, maps and materials. Only after checking that these were clean at entry and every other change in Puzzle comes from this rebuild, restore the neighbours. This exact selection syntax fills a gap in the original recipe. No editor repair or manual placement.

```powershell
git restore --worktree -- Content/Puzzle ':(exclude)Content/Puzzle/Provisions.uasset'
git status --short
pwsh -File ./Scripts/Game.ps1 Verify -Tests HollowVault.Market
pwsh -File ./Scripts/ReviewMarket.ps1 -Benchmark
pwsh -File ./Scripts/ReviewMarket.ps1 -Visit
```

[CarveCottage](../../../Scripts/CarveCottage.py) exports [shop.stock and cabinet_front](../../../Scripts/Village/shop.py). [ImportShop](../../../Scripts/ImportShop.py) imports FBX normals, assigns slots and sets complex collision on `/Game/Puzzle/Provisions`. Retain the existing room origin and placement. The render triangles carry collision, so the board gaps and centre stile change the local surface within the old frame’s envelope. No new collision settings or actor.

All sizes below in cm, X toward player, Y along counter, Z up. [VaultCuts](../../../Scripts/VaultCuts.py) mirrors Y in Blender. Right uses −1. Left uses +1. Body, outside posts, rails and lid remain as [specified](../README.md#target). The 173 × 69 opening takes an 11 × 69 centre stile at X −127, Y −332, Z 47, depth 6. Two 81-wide bays at Y ±46 relative to centre each take three 79 × 22 boards, depth 4 at X −128 and Z 24, 47 and 70. One cm side and row gaps, 0.5 above and below, 0.65 edge bevel. No untested scaling intended. Keep these dimensions for the opposite placement. After reproducing the right, enable the joined path for +1 too. The outer frame supplies all supports. Do not move stock.

[Joinery](../../../Scripts/Village/joinery.py) maps grain along each long axis at a 185 cm repeat. [Heartwood](../../../Scripts/Village/finishes.py) replaces FrontageTimber inside. No new maps, slots, wear or tint palette. Keep the original row order bottom to top. Reset the VaultCuts RNG (initial seed 347) to its state before the boards and advance by three original solids so the remainder of stock receives its previous sequence. No change to shop seed 95.

**Reimport limit.** Blender 5.2.2 LTS, Python 3.12, UE 5.9. Both imports reported bounds (−408, −477.968353, −7) to (525.5, 477.968353, 644). Both FBXs reopened at zero pivot. Compared vertex positions and polygon point sets by assigned material in Blender. All 238,051 vertices and 213,199 polygons matched across builds, including 42,471 Heartwood faces and 12 slots overall. Adding UVs to that comparison left 26,736 faces unmatched across Heartwood, FrontageTimber and FrontagePaint, including both cabinet surrounds. The current projection takes its offset from the first loop. The seed controls random draws but does not guarantee identical final UVs. Keep the shared projection unchanged for this experiment. Compare visual placement and seams after every rebuild, not binary hashes. The packaged evidence below uses the second import.

## Packaged evidence

[Goods before](../Goods.jpg) and [after](Goods.jpg) · [Scale before](../Scale.jpg) and [after](Scale.jpg) · [Turn before](../Turn.jpg) and [after](Turn.jpg) · [Visit before](../Visit.mp4) and [after](Visit.mp4) · [timings](FrameTimes.csv)

Self-review at the [control settings](../README.md#reproduce-the-control). In Goods I see Halvar and the bright lamps first. The cabinet under the cloth now divides into two recessed fields. Three horizontal boards in each are countable even at 900 px image width. The shadow on the left edge of the centre stile is heavier than in the [study](../Study.png). Grain runs vertically on the stile and across the boards. The body reads lighter and less burnished than the concept. The dark left cabinet still looks flat. At Scale the pan, wrapping, pottery, eye height and hand positions match. The counter’s central diamond has a new dark knot and the left grain shifts. These differences confound direct pixel comparison even where construction stayed fixed. No change to light, camera or shared maps.

All 15 [segments](FrameTimes.csv) pass the 16.67 ms p95 budget. Shop recorded 2,618 / 2,542 / 2,464 frames, p95 9.33 / 9.74 / 9.91 ms, peak 1,327.59 / 1,330.41 / 1,328.93 MiB. Four over-budget frames in each Shop walk as in the [control](../FrameTimes.csv), worst 22.72 ms versus 22.02. No claim of a speed gain.

### Manual check pending

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) installed and Unreal closed, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk from the well into Provisions, note first focus and compare both fronts. Walk along the cabinets both ways. Look for snags, bright seams, contact gaps and shimmer near the centre post. Talk to Halvar and dismiss. Aim down at the bronze pan and expect the trade prompt. Open Buy for three items and 10 marks. Check Sell and leave without buying. Close the door and return for another greeting.

## Decision

- **Visible improvement met in Goods, target partial.** At frame 150 the centre post reads through the darker doorway where the old face was featureless. Sampled frames 145–155 show stable board gaps. Turn is weakest. At frame 465 the upright becomes a thin dark stripe, while books, pots, lamp and ledger remain readable. No obvious clipping in samples. Continuous shimmer and close lateral viewing remain unverified. All 19 still poses, both visit poses and Turn camera matched the [control](../README.md#reproduce-the-control). Visit has 663 frames. Archive as in that recipe before rerunning. Both reserved stills remain unseen.
- **Playability partial, performance met.** Focused editor and packaged [Market](../../../Source/HollowVault/MarketTest.cpp) passed door, talk, view restoration, trade aim and exit. Manual route and transaction checks remain open. Full Verify belongs to integration.
- **Reproduction partial.** Keep the right front for the next comparison. Rebuild it first in [#150](https://github.com/barnabyg/fierceRPG/issues/150), compare new Goods and Turn, report any UV drift and only then adapt the left. No acceptance for reuse. Hold [SHOP-02 Q2 and SCN-03 Q3](../../asset-register.md#assessment-history) pending independent review including the held-back angle. No blind picks here. Use the [reference check](../../halvar-refinement/README.md#reference-check) for room context only.
- **Estimated agent minutes** — setup 0.5, direct design 1.4 including 0.4 cleanup, placement 0, inspection and review 1.4, record 1.6. Total 4.9. No human production time observed. Machine waits overlap active time. No purchases, subscriptions or proposals. Compute charges unknown. No new image generation.
