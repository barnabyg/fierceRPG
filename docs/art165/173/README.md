# Hollowmere well and fair · #173

[Assessment history](../../asset-register.md#assessment-history)

Codex · 15 December 2026 · [Issue](https://github.com/barnabyg/fierceRPG/issues/173) · [Register](../../asset-register.md)

## Before editing

VIL-09 I3 Q2 P2, VIL-08 I4 Review and SCN-01 I5 Q3 P2 all target Q4. The [earlier Fruit](../../market/Fruit.jpg) shows four identical lines of cones on the teal stall. Individual fruit barely clears the bins. The side support cuts through a flat glowing awning. Test rounded stock, uneven string lengths and cloth sag first. Retain Hollowmere’s teal and madder dyes, original framing, lanterns and counter footprint. Existing designs settle the brief. No new concept, purchase or outside asset. Compare the [reference set](../references.md) for shadow separation and timber, with no direct market match.

From the road, keep Bryn, Provisions and the sun arch easy to find beneath the awnings and past the well. Check produce contact up close, the spindle and pail on approach and the existing Namesake prompt. Hold Fair out of iteration. Preserve routes, daylight and pivot. Require 16.67 ms p95 or better per segment in all three integrated runs.
## Build and play

PowerShell 7 at the repository root, Blender 5.2.2 on PATH and [Unreal 5.9](../../../README.md#play-on-windows). Stage the complete [village export](../../../Scripts/Village/village.py) to preserve random state. Retain only three packages from this run. Run in a clean checkout with no other Fair job active.

```powershell
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Fair -Dependencies Vault,Camp -Packages Village/Greengrocer.uasset -ExportScript (Resolve-Path Scripts/Village/village.py) -ImportScript (Resolve-Path Scripts/Village/import_village.py)
$stage=(Get-ChildItem Saved/Fair-* | Sort-Object CreationTime -Descending | Select-Object -First 1).FullName
Copy-Item "$stage/Content/Village/Stall.uasset", "$stage/Content/Village/WellBucket.uasset" Content/Village
```

The [joinery generator](../../../Scripts/Village/joinery.py) keeps the stall origins at the counter centre on the ground and local negative X facing the buyer. Dimensions in cm. Keep the 286 cm cover, original supports and 94.5 cm counter top. Each of six bins has 12 pieces on the bottom with 0–6 above. Keep 90 pieces per stand and 24 bulbs in four bunches so the same number of scatter and UV draws precede the next building. The colour ramp darkens the underside of each piece. Existing two-sided Paint adds fill, limiting the depth of shadow. Both stalls keep the existing [placements](../../../Source/HollowVault/VaultVillageArt.cpp) and complex mesh collision. No changes to the road fruit box, lanterns, smithy pail, shared materials or gameplay code.

Use this single command for manual play from the same directory.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Walk to the well. Step to the left of the crank and aim at the pail. Expect a slight swing and “Bring the Namesake” before collecting the relic. Look back to Provisions. Walk past Bryn to the red stall, cross to the teal one by the sun arch, look down at both counters and return towards the road. Expect distinct produce and unobstructed routes. Check for floating bulbs, clipping and shimmer. Human play unverified.

To repeat the optional [Market views](../../../Source/HollowVault/MarketTest.cpp) after packaging, run the following in the same directory. Keep timings separate. Each walk records one subject. For stills alone omit the first Cast argument and second walk.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$lock = Enter-GpuReview
try {
    Invoke-Walk SquareTrial Market @('-JourneyViews','-UseFixedTimeStep','-FPS=60','-WellVisit',"-CastPail=$([guid]::NewGuid())")
    Invoke-Walk SquareStock Market @('-UseFixedTimeStep','-FPS=60','-WellVisit',"-CastStock=$([guid]::NewGuid())")
} finally { $lock.Dispose() }
```


## Production notes

Windows Development d37626e plus this optional walk, then the three changed packages. Epic 2560 × 1440 at 100%, 90° FOV, 60 fixed ticks per second and a one-second settle. Stills reduced to 1440 px wide. The first approach behind the crank hid the pail. A side step exposed [the original pail](BeforePail.jpg) 1.55 m away. The dark post bands merge in shade but the crank, roof braces and rope wraps read. The water stood proud of the lip like a blue lid. VIL-08 provisional Q3 at this distance. Added 16 stave ends, two pivot pins and three turns of rope under the spindle. Keep the original swing, visibility query, 89 cm drop and local pivot. Preserve the seeded UV stream after this one-off detail.

The first review walk strafed after turning towards the well. The second reached all five matched views before walking into the smithy. The revised walk retraces the clear lane to the east for the last crossing. Fair is a reserved scene check without an exact paired control here.

Both staged Unreal imports accepted the stalls. Their FBXs matched across the two runs by material, position and UV per triangle, with 17,060 faces for Greengrocer and 14,196 for Stall. The first import used the earlier pail. Relative to the control, Well, Fir, PottersHall and RidgeHall matched on all 8,204, 2,311, 28,892 and 29,988 faces respectively. Needles PNG bytes matched. The Unreal pail bounds stayed 43.15 × 44 × 89 cm. This is local reproduction by the maker. Independent reproduction and broader reuse remain open.

## Self-review and decision

Packaged Market passed, including the ordinary Provisions route. The revised WellVisit passed and showed “Bring the Namesake” when aimed at the moving pail. Eye height 455.15 cm. The first five recorded poses match the earlier frames to logged precision. After both imports, the final `pwsh -File ./Scripts/TestGrain.ps1` matched 42 outputs including 1,656 mapped pail faces between fresh exports. The three retained packages add 583,534 bytes before cooking.

| View | Observation |
| --- | --- |
| [Fruit](Fruit.jpg) · [control](BeforeFruit.jpg) | At about 6 m, variable bunch lengths give a broken silhouette against the pine. The cloth falls in the centre. Prefer this to the straight bright fringe. The teal stripes still look clean for outdoor fabric. |
| [Basket](Basket.jpg) · [control](BeforeBasket.jpg) | At 3.25 m from the centre, the counter shows different heights and ripe colours above the rim. The upper bulbs read against the branches. The lantern and post still mask stock. |
| [Apples](Apples.jpg) · [control](BeforeApples.jpg) | The second placement shows more volume and a shorter scallop. The red fruit gets lost in the deep shade behind it. Matching diamonds and lanterns repeat across stalls. VIL-09 provisional Q3 P3. |
| [Approach](WellApproach.jpg) · [control](BeforeWellApproach.jpg) | The anvil sign and forge remain easy to find at left. The roof and post hide part of the body of the smith. Tie for composition. |
| [Pail](Pail.jpg) · [control](BeforePail.jpg) | The smaller exposed area of blue now sits inside a raised wooden edge. The moving handle is hard to see against the fireplace. Both water surfaces are still flat and the bands almost black. VIL-08 provisional Q3 P3. |
| [Fair](Fair.jpg) | Held back. Spindle and stone dominate, with red stripes visible through the supports. The smithy still has the strongest warm light. Retain SCN-01 Q3 P2. Check the reverse to Provisions and arch with the integrated houses. |

[Pail swing](Pail.mp4) and [walk to the stall](Stock.mp4) each contain 90 frames at 30 fps, scaled to 1280 × 720. The recorder only wrote the first subject when both were requested on one walk, so the second take used a separate walk as above. Half-second samples show a slight lateral swing with a stable prompt. The arch remains visible past the stock until the turn to the counter. Full-speed human review, shimmer, closest collision limit, both directions to all three landmarks, independent absolute grades, randomised preference and integrated timing remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). Keep for these two stalls and this well pending those checks. No Q4 claim.

Packaged Camp and Adventure also passed on the trial, covering the locked well, return and ending. The subsequent 1f7ecb9 integration adds a separate camp light change. Combined verification belongs to the integration run.

Estimated since 19:14 UTC. Shared route setup 2 agent minutes, route and capture corrections 2, stalls 2.5 including shading and second placement, well 1, comparison and reproduction 1.5, documentation 2. Machine waits overlap. Initial packaging ~3 minutes, control rebuild ~9 including compiler and cooker queues, trial repack ~1.5, two exports and imports ~2, three complete rendered walks ~3 and GPU waits ~7. Two grain checks ~4 combined in parallel with other work. No human rework, external art or purchases. £0 spent, service costs unknown.
