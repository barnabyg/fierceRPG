# SHOP-02 · Side cabinets in Halvar’s Provisions

Codex · 15 December 2026 · [Brief #148](https://github.com/barnabyg/fierceRPG/issues/148) · [Register](../asset-register.md#provisions) · [Production guide](../environment-art.md) · [Asset record](../asset-record.md)

**[Final independent review](review/README.md)** · Observed Q3 at play distance. Defer acceptance and reuse pending gameplay reference checks and manual play.

## Original brief

**Improve the right front under the linen crate first.** In [Goods](Goods.jpg) the two outer faces read as uninterrupted slabs flanking five painted panels. Even the brighter right one loses its board joints. The left front under the sacks remains the in-room control. Importance 4, Q2 → Q4 goal, score 8, P1. Both placements share SHOP-02. SCN-03 stays Q3.

## Before editing

[First maker #149](https://github.com/barnabyg/fierceRPG/issues/149) starts clean from this handoff. See the [right cabinet trial and reproduction notes](right/README.md). [Second maker #150](https://github.com/barnabyg/fierceRPG/issues/150) starts clean from the first maker’s recorded revision, rebuilds the right side and compares it before adapting the left. Each starts a separate linked record and ledger before research. Use tracked material alone. Record HEAD, clean status, maker, date and any help. Keep the first placement intact through the second trial.

### Target

[Cabinet study](Study.png) · [Daylight](../halvar-pilot/Daylight.png) · [Room reference check](../halvar-refinement/README.md#reference-check)

Use the study’s single upright, two recessed fields, three horizontal boards per field and eased edges. Run grain along each member. The division and shadows should survive room distance without adding another bright focal point. The first built-in imagegen result shows all joints clearly enough to build from. Ignore the repeated knots, altered crate, proportions, sun patch and window. It is a design reference only. Inputs in order were Daylight and the [previous packaged Goods](../halvar-refinement/Goods.jpg). Exact prompt follows.

> Use case: stylized-concept. Original Hollow Vault Provisions furniture construction study. Image 1 Daylight supplies the joinery language and warmth. Image 2 Goods shows the exact location, palette and crate. Show only the low wide wooden cabinet beneath the white linen-draped crate on the player’s RIGHT in Goods, with the full cabinet front visible in a slightly oblique close view from standing eye height. Keep the crate and cloth on top. Front is twice as wide as tall. Build a stout frame with two equal rectangular recessed fields divided by one full-height central upright. Each field has three closely fitted horizontal oak planks. Show a narrow shadow inside each opening and modestly softened, burnished edges, grain along each member. Muted medium brown oak, simple hand work. Restrained raking daylight from the right. No hardware, carving, paint, diamonds, signage, labels, text or people.

Adapt [stock()](../../Scripts/Village/shop.py) in place. The shallow outer frame already exists. In local cm the right is side −1, Y −332, the left +1, Y +332. The 65 × 192 × 91 body centres on (−161, ±332, 47). The frame reaches X −124 toward the player, boards reach −126 and the body reaches −128.5. Keep relief within this envelope. Preserve the 70 × 194 × 7 top centred at Z 94, supporting stock at 97.5. Keep pivot, supports, door and walk clearance, collision, trader, pan, central counter, stock, camera, exposure, lighting and palette fixed.

Reuse [Heartwood](../../Scripts/Village/finishes.py) through the existing timber mapping. Keep shared maps and materials unchanged to protect the floor, beams, reveals, shelves and counter. A bought cabinet would still need fitting and finish matching. **£0 additional asset spend** per trial. No purchases, subscriptions or outside art. [Shop provenance](../shop.md) applies. Project use only, no additional redistribution rights assumed. Metered generation and machine charges unknown.

### Decide before rollout

- At normal Goods framing, an independent viewer should see Halvar first, then recognise joined timber with two inset fields on the changed side. Compare against the same side before editing. Unequal lighting makes the opposite side a regression check only.
- At [Scale](Scale.jpg) preserve pan, aim, stock, edge finish and eye height. Neither side front is in Scale. Use this view for trade regressions only. Inspect the front at close range during play. Check grain, contacts, seams, clipping and shimmer in the [visit](Visit.mp4) and [Turn](Turn.jpg). Preserve the balance, shelf visibility, entrance, trade, conversation and exit.
- Keep both Reserved images out of iteration, including contact sheets. Only after both trials freeze, compare the diagonal, matched stills and motion with sides randomised and chronology hidden. Record first focus, picks, ties, weakest view and reasons before revealing the study. Assess target attainment separately. Require matched normal, near and moving evidence plus independent review for Q4. Hold the grade open where evidence is missing. Reject a gain that costs access, focus or budget.

## Reproduce the control

Clean branch-backed checkout at `2b89ef77766505aa4c0fee9a328bed88eaf9a5bd`, matching codex/asset-workflow at start. Verified all three linked workflow files, Daylight, source and Provisions.uasset tracked there. No prior Saved outputs required. [Windows prerequisites](../../README.md#play-on-windows) plus FFmpeg with libx264 on PATH. Run from the repository root with editor and game closed, one GPU review at a time. Stop on any failure.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
pwsh -File ./Scripts/ReviewMarket.ps1 -Benchmark
pwsh -File ./Scripts/ReviewMarket.ps1 -Visit
$archive = "Saved/Checks/Shop02-$([guid]::NewGuid())"
Copy-Item Saved/Checks/Market $archive -Recurse
ffmpeg -nostdin -v error -i "$archive/Visit.mp4" -vf 'select=eq(n\,465)' -frames:v 1 -q:v 2 "$archive/Turn.jpg"
```

Windows Development, UE 5.9, DX12, 2560 × 1440 Epic, 100%, TAA, dynamic resolution and VSync off. Preserve game auto exposure and route history. No capture compensation or grading. Fixed 60 Hz simulation for images, one second settling for stills, 30 fps film. [Camera poses](Poses.txt) give world cm, rotation and FOV for all 19 views. [Visit poses](VisitPoses.txt) include the held-back camera. Turn is zero-based frame 465 at 15.5 s. Goods and Scale are full-resolution JPEGs from the Clean PNGs via FFmpeg with -q:v 2. Archive raw clean and HUD frames, logs and film before rerunning. For lossless motion frames also save the new take directory under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast. Use only files written by each mode.

[Market reference setup](../market/README.md) uses Ryzen 5 7600 and RTX 3090. Require nearest-rank p95 ≤16.67 ms for every segment of each of three warmed, serial, uncapped walks without recording. [Control results](FrameTimes.csv). Report outliers, frame counts, memory and any camera or settings drift.

## Rebuild and play

For edits use Blender 5.2 and Python 3.12 with [shop prerequisites](../shop.md). From root run `pwsh -File ./Scripts/RebuildShop.ps1` before packaging. This exports and imports into a fresh temporary project then copies Puzzle packages back. Inspect the full diff and isolate the intended /Game/Puzzle/Provisions change. Repeat from source and inspect appearance, assignments, bounds and collision. Record controls, import repairs and other affected users. Repeat the control commands. Run `pwsh -File ./Scripts/Game.ps1 Verify` for editor and packaged Shop, Trade and route coverage.

For a player visit run this one command from root after installing the Windows prerequisites.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk from the well into Provisions. Say what catches your eye before approaching. Move along each cabinet without snagging, turn to inspect the joints and return to Halvar. Talk, dismiss and aim down at the pan. Expect three Buy items and 10 marks. Inspect Sell, leave without buying, close the door and return for another greeting. Record obstructions and missed prompts separately from automation.

## Effort and decision

Follow [pilot accounting](../halvar-art-pilot.md#record-effort-as-work-happens). Use one row per attempt, splitting machine waits from active time. Distinguish reproduction from adaptation. Log missing instructions before repair, who intervened and how the retry went. Include failed attempts in direct minutes, identify the rework subset once, separate setup, placement and review. Report person and agent totals separately. Never sum overlapping waits as elapsed time.

| UTC start/end | Maker, side and phase | Active min | Machine min | Question, change and prediction | Result, evidence and decision | Missing step, help, retry and spend |
| --- | --- | ---: | ---: | --- | --- | --- |
| 09:41–09:42 | Codex · shared setup | ~0.7 | — | Are the drafts and input art tracked together? | Yes, clean 2b89ef7. | None, £0 |
| 09:42–09:43 | Codex · concept | ~0.4 | 0.47 | Would one stile separate the wide board run? | [Study](Study.png) shows two legible fields. Keep for trial. | One generation, £0 asset purchases |
| 09:41:53–09:44:25 | Shared · package | — | 2.53 | Can the tracked game run Market? | Passed, Windows Development. | None, £0 |
| 09:44:25–09:50:57 | Shared · stills and performance | — | 6.53 | Compare camera and budget. | 19 matching poses, 15 segments passed. | None, £0 |
| 09:50:58–09:55:51 | Shared · visit | — | 4.88 | Capture moving control and hold back diagonal. | 663 frames, both visit poses matched. | None, £0 |
| 09:43–09:56 | Codex · brief and evidence review | ~2.7 | — | Which views show the face? | Goods for front, Turn for grazing angle, Scale for trade only. | No rework or outside help, £0 |

**Control verdict.** The packaged Market test passed door access, conversation, aim restoration, trade prompt and exit. All 21 poses match [the last room review](../halvar-refinement/README.md). At Turn the right face is almost edge-on. Camera XYZ in cm was (−2705.261, −1147.477, 460.137), pitch 0°, yaw 0.890881°, roll 0°, FOV 90°. The lamp and shelf contents remain visible despite the dark recess. The diagonal was captured and left unseen.

Performance met on the reference machine. Shop p95 was 9.33, 9.42 and 10.51 ms. Each walk had four Shop frames over budget, worst 22.02 ms. No manual play, purchase or maker intervention. Active minutes are estimates, excluding engineering checks. No placement work. Visual improvement, Q4, manual playability and independent reuse remain unverified. Keep the [baseline grade](../asset-register.md#assessment-history) pending the first build. This record makes no game change.

[Second maker trial](left/README.md)
