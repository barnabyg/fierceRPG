# Hollowmere approach · #171

[Assessment history](../../asset-register.md#assessment-history)

Codex · 15 December 2026 · [Issue](https://github.com/barnabyg/fierceRPG/issues/171) · [Register](../../asset-register.md)

## Before editing

The e7c97ec packaged Journey Road at 2560 × 1440 Epic shows two similar strips of exposed ochre between wheel tracks and grass. The straight line of spaced kerbs reads like edging on a garden path. Paving shows bare dirt in front of the left verge. Keep the gate and teal shop sign as landmarks at 10–25 m. Aim for a broken shoulder of sod and gravel at 1–4 m, leaving the sheltered well apron, shop steps and soot marks intact. Reuse existing texture layers, palette and design. No concept or purchase needed.

VIL-03 and SCN-01 both I5 Q3 → Q4 P2. Check Road, Square, Paving and hold Home for return. Keep eye Z 455 cm, road collision 301 cm, placement and planting roots fixed. No extra material, draw or triangle budget. Each timed segment p95 ≤ 16.67 ms. VIL-11 I2 unknown → Q3. Market Bench from 4.9 m favours the cottage and hides contact in grass. Need the feet, seat and lantern from the road side at roughly 1 m.

## Build and reproduction

[Road](../../../Scripts/Village/road.py) paints the existing Meadow mesh at world origin. Positive game Y becomes negative Blender Y. A 10 cm grid stores tint and paving coverage. Fade between 63 cm inside and 138 cm outside the irregular edge. Break up growth over 74 × 47 cm clumps and 21 × 18 cm tufts. Reduce coverage in the same places to bring out the finer gravel normal. No changes to surface heights, stone scatter seed 117, planting or collision. Existing textures and rights unchanged.

From the repository root with PowerShell 7, Blender 5.2.2 and Unreal 5.9, keep the usual full export sequence so random UV offsets stay aligned. Copy only the road back.

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Verge -Dependencies Vault,Camp -Packages Village/Meadow.uasset -ExportScript (Resolve-Path Scripts/Village/village.py) -ImportScript (Resolve-Path Scripts/Village/import_village.py)
```

Two staged Unreal imports succeeded. Retained the first packaged trial. In Blender FBX readback, raw corner order varied. Sorting per vertex before SHA256 comparison gave these prefixes for 193,305 Meadow vertices. The position column uses float32 triples in vertex order. The UV and tint columns include vertex IDs. Road, Slate, Timber and Paint slots held. Bench, Fir and Turf positions, UVs and colours all held across exports. No adjacent packages copied. No claim of byte-identical Unreal packages or independent reuse.

| Export | Positions | UV | Colour |
| --- | --- | --- | --- |
| Original | 75164bc739491f | 17ba4459d72369 | d01d9b96de3a39 |
| Trial and repeat | 75164bc739491f | 17ba4459d72369 | efa1054f9ba7f1 |

## Play and capture

From the repository root on [Windows](../../../README.md#play-on-windows) with PowerShell 7 and UE 5.9 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Face the gate, walk to the lantern bench on the left, look down and cross towards the cart. Walk along both shoulders to the square, then look back from the gate. Expect uninterrupted movement at the original eye height, grounded feet, broken green margins, readable sign and clear centre. Check for crawling gravel, clipped leaves and kerb repetition. Manual play unverified.

After packaging, reproduce the short close pass separately from timed Market. The [optional steps](../../../Source/HollowVault/MarketTest.cpp) capture Verge and Seat under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$lock = Enter-GpuReview
try {
    Invoke-Walk Shoulder Market @('-JourneyViews','-UseFixedTimeStep','-FPS=60','-Roadside')
} finally { $lock.Dispose() }
```

## Trial decision

Packaged Development Market and Journey passed. Self-review of 1440 px JPEGs from HUD captures at Epic 2560 × 1440, FOV 90 and one second settled. Journey controls at e7c97ec precede the interior lighting change in 14b73dc. The close control and trial both use 14b73dc with the optional walk. Each paired pose matches to recorded precision.

| View | Self-review |
| --- | --- |
| [Road](Road.jpg) · [control](BeforeRoad.jpg) | Prefer the narrower bare track. Grass now reaches past the kerb in places. The dark gate still frames the objective and the shop sign keeps its silhouette. |
| [Verge](Verge.jpg) · [control](BeforeVerge.jpg) | Green tongues break the straight strip below the daisies. Three thin slabs at right look too even. |
| [Square](Square.jpg) · [control](BeforeSquare.jpg) | Tie. The open centre stays legible. [Paving](Paving.jpg) against [control](BeforePaving.jpg) now carries grass colour across the gaps under isolated tufts. |
| [Home](Home.jpg) · [control](BeforeHome.jpg) | Held-back return. No hard seam visible beside the fire. The foreground kerbs still line up. |
| [Seat](Seat.jpg) | At 1.08 m horizontal offset, both supports reach the ground. The right foot partly disappears behind stone and foliage. The 181 × 47 cm seat is 53.5 cm high, generous beside the lantern. Repeated knots and leaves overlapping the right edge hold it to provisional Q3. Keep the existing bench. |

Keep the single Meadow trial for integration. VIL-03 and SCN-01 hold Q3 P2, score 5 each. Appearance partially met. Automated traversal and eye checks passed, including the return to the lane. Cart clearance protected by unchanged collision. No dedicated collision probe at the cart. Motion, human play, independent reference grading, blind pairs, separate clean checkout reproduction and integrated frame cost remain unverified here. Recheck at full speed with the combined firs before promoting.

Estimated effort since 18:17 UTC. Shared capture setup ~1.5 agent minutes, road diagnosis and paint ~1.5, bench assessment ~0.5, reproduction audit ~1 including correcting corner-order comparison, review and documentation ~2. Machine waits overlapped. Initial package ~2.7 minutes, original export ~0.4, trial export/import ~1.5, repeat ~1.2, repack ~0.6, close walks ~0.5 combined, Journey ~1.9. No second placement or human rework. £0 purchases, service costs unknown.

## Track revision · 15 December 2026

The [blind comparison](../references.md) favoured the older soil. In [Verge](Verge.jpg) three sharp slabs above uninterrupted green on the right still read as garden edging. At this same Roadside pose expect a worn dirt transition with irregular buried stones and occasional grass tongues. Keep the ground, chip placement, clearances, material slots and original geometry budget.

The revised [road source](../../../Scripts/Village/road.py) shifts the growth threshold outward and concentrates sod in clumps. Each kerb settles at its own angle, partly below the ground, with a tapered outline and larger bevel. Position seeds isolate wear from the six original stone draws per block. Rebuild using the same Verge command above. Only Meadow was copied.

Replayed the Blender export after the staged import. Both Meadow FBXs gave the same hashes with the method above (positions `f63995226c5bfc`, UV `7075d392bf0569`, colour `336a1c9ffd0316`). Both trials and the earlier control have 263,476 triangles and 193,305 vertices. Exactly 2,080 positions changed from the first trial, all in the Slate kerb range immediately after the 115,881 road vertices. The subsequent Steps export kept its position, UV and colour hashes across all three runs.

Packaged Market and Roadside passed at d9efdce plus this change. In [Worn Verge](WornVerge.jpg) the slate edges now sink into patches of dirt under the daisies. Two exposed corners at the right still look sharp. At [Seat](WornSeat.jpg) leaves still overlap the right edge. Hold VIL-03 and SCN-01 at Q3 P2 pending independent review, combined Square and return checks, motion and timing. The launch command above remains current.

Revision estimate from 19:08 UTC. About three active minutes including rework and checks. Roughly one minute for export and import, 1.5 for packaging and Market, 1.5 waiting for GPU and running Roadside. The repeat export overlapped packaging. No purchases.
