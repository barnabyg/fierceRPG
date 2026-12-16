# Crossing and retry · #222

16 December 2026 · Codex · [Task](https://github.com/barnabyg/fierceRPG/issues/222) · [Register](../../asset-register.md#assessment-history)

Check whether the [brighter bands and lower iron](../219/README.md) still read through the [changed reflections](../220/README.md). Reject a hidden exposed band, interrupted bank edge, misleading gate cue, obscured step or repeatable new hitch. Keep the towpath reverse and stern out of the combined image assessment for later review. Scope covers the crossing in SCN-05.

## Play

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows), UE 5.9 and PowerShell 7, run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Ferry -HoundRoom -Launch
```

[Clear Bell Cistern](../../cistern.md#the-fight-and-the-checkpoint). Wade beside the stone steps, turn towards the dry bridge and [follow the bell to the lock](../../tollhouse.md#flooded-lock-and-ferry-grave). Check that the passage and freight hatch are blocked. Try the outfall first. Expect refusal. Shut the intake and watch the middle mark emerge with the gate still down. Open the outfall. Watch the last mark clear and the gate lift. Step back about 16 cm at the rail. Check that all three still read. Cross to Tor, take and read the Passenger roll and lift the hatch bar. Walk through both ways. Let the armoury sentinel defeat you. Press Enter to retry at Bell Cistern. Expect a full lock, lowered gate, barred hatch, no roll in the pack and the roll back aboard. Repeat.

## Rebuild and provenance

Clean checkout 0400634. Ran `pwsh -File Scripts/BuildLock.ps1`, then `pwsh -File Scripts/BuildLockWater.ps1` using tracked inputs, separate empty import projects and the same Unreal 5.9 toolchain. Built Win64 Development and cooked all six regenerated packages, including both gantries, for this review. Restored tracked binaries afterwards. The first cook attempt started before the editor target existed. Packaging passed once both targets were built.

* [FBX comparison](../../../Scripts/Village/check_grain.py) against the retained #219 export matched every face by material, position and UV. Gauge 272, rail 9,804, intake and return 2,572 each. [Import](../../../Scripts/ImportLock.py) resolved all slots including Heartwood and local brass.
* Loaded the tracked lock water and new import side by side in an empty Unreal project. MaterialEditingLibrary traced Normal and Roughness to matching face selectors, wave source SHA-256 and WorldPosition and Time inputs. The [#220 parameters](../220/README.md#rebuild) matched including roughness, opacity, specular, colour, blend and sidedness. Both imports reported zero errors and warnings.
* Separate agent, same host. This checks regenerated surfaces and selected material properties. It does not establish binary identity, human repeatability or reuse elsewhere.

Use the same [capture recipe](../../art192/203/README.md#capture) with [GaugeBack](../219/README.md#packaged-observations). All four use the same two eyes and aim. #219 supplied the shared original from 55d4deb plus the second eye and the gauge-only take before the timing extension. #220 used that same original footage for comparison. Its water-only package includes #221 timing support and the second eye. The timing flag was off for every capture. D3D12 Epic, TAA, 100%, fixed 60 Hz, 1280 × 720 motion at 30 fps and inspection stills from 2560 × 1440 resized to 1520 wide.

## Matched observations

Read rows from top to bottom in the order below. Columns are high, middle, second fall and drained, frames 0010, 0065, 0095 and 0140 from zero. Count exposed horizontal faces. Muted submerged stripes and bright end returns alone do not count. [X 3454](Gauge.png) · [X 3470](GaugeBack.png) · [Gate](TowGate.png)

| Package | X 3454 | X 3470 | Gate | Operation |
| --- | --- | --- | --- | --- |
| Original | [1 / 2 / 3 / 3](../219/Control/Gauge.mp4) | [1 / 2 / 2 / 2](../219/Control/GaugeBack.mp4) | [Gate](../219/Control/TowGate.mp4) | [Drain](../219/Control/Drain.mp4) |
| Gauge only | [1 / 2 / 3 / 3](../219/GaugeOnly/Gauge.mp4) | [1 / 2 / 3 / 3](../219/GaugeOnly/GaugeBack.mp4) | [Gate](../219/GaugeOnly/TowGate.mp4) | [Drain](../219/GaugeOnly/Drain.mp4) |
| Water only | [1 / 2 / 3 / 3](../220/Water/Gauge.mp4) | [1 / 2 / 2 / 2](../220/Water/GaugeBack.mp4) | [Gate](../220/Water/TowGate.mp4) | [Drain](../220/Water/Drain.mp4) |
| Combined | [1 / 2 / 3 / 3](Combined/Gauge.mp4) | [1 / 2 / 3 / 3](Combined/GaugeBack.mp4) | [Gate](Combined/TowGate.mp4) | [Drain](Combined/Drain.mp4) |

All four packages matched on 1,199 ordered DeepPose and CastFrame records across Deep, survey motion, fixed banks and live Drain. These include 1,140 recorded frames. Ferry inspection stills have no camera logs. For motion I sampled the fixed bank and gate clips every 0.3 s and live Drain every 0.5 s. The live camera turns away towards the wheels. Use the fixed cameras to see the passage through each drop.

**VLT-14 · provisional Q2 P2.** Lowering the iron keeps the final face visible from X 3470 as the gate starts to rise. Water alone leaves that face behind the rail. All three combined faces look distinct at low water. The brass remains visible underwater, so counting every stripe would give a false early reading. [High](Combined/High.jpg), [middle](Combined/Middle.jpg) and [low](Combined/Low.jpg) are useful checks from the wheels. [Heartwood at the joint](Combined/Joint.jpg) follows the post and beam. The [near brace](Combined/Lock.mp4) still looks very pale. Inspect the gantries [front](Combined/FrontHigh.jpg) and [back](Combined/BackHigh.jpg), [close](Combined/NearHigh.jpg) and after draining from [both](Combined/FrontLow.jpg) [sides](Combined/BackLow.jpg).

**FX-02 · provisional Q2 P2.** Repeated the [white patch check](../220/README.md#results) on every raw combined frame. Maximum grey byte over frames 0–14, 15–48, 49–74, 75–108 and 109–149 respectively came to 165 / 163 / 56 / 65 / 40 near and 142 / 149 / 130 / 127 / 39 far. Both falls peaked lower than the original at both eyes. Near high water rose from 90 originally and 115 water-only to 165 with both changes. The lowered iron exposes more water, so this region also measures occlusion. At frame 10 a bright white ripple sits immediately above the iron, clear of the post. Amber flecks at the far wall remain broken up. No detached edge or flash obscured the marks in sampled frames. Check the early glint on a free turn.

**SCN-05 · provisional Q3 P3.** The [Cistern](Combined/Cistern.mp4) approach and [dry bridge](Combined/Bridge.mp4) retain distinct edges. VLT-02 wet courses show through [both the pool](Combined/Basin.mp4) and [wading view](Combined/Wade.mp4), even with the moving white patch alongside the riser. At the gate the gap opens onto the warm boards only on the second fall. The [wreck](Combined/Wreck.jpg) and [VLT-09 ferry](Combined/Ferry.mp4) retain the contrast between the pale repaired deck and dark ribs. No grade change proposed to the neighbours. [Towpath](Combined/Towpath.jpg) and [stern](Combined/Stern.mp4) withheld from this visual review. Perception at play speed, free turns, blind preferences and independent grading remain open.

## Play checks

Packaged DeepReview, [Cistern](../../../Source/HollowVault/PuzzleTest.cpp) with `-ResourceRoom` and [Ferry](../../../Source/HollowVault/FerryTest.cpp) from the default start passed. Ferry passed both with inspection and with Drain recording. Before and after **Enter** retry the hatch was barred from outside, passage blocked and outfall refused. Shutting intake unlocked outfall at the middle mark. Opening outfall allowed the crossing, conversation with Tor, collection and reading of the roll and return through the hatch in both directions. Retry removed the roll from inventory and restored it to the wreck. The high state after retry is supported by the repeated refusal, inspection and crossing. Only the first crossing has timed component checks.

## Timing

Use [ReviewDeep](../../../Scripts/ReviewDeep.ps1) with `-Pass Time`, then `-Pass Drain` on each package. Three serial passes each, separate from capture, Windows 11, Ryzen 5 7600, RTX 3090, D3D12 offscreen 2560 × 1440 Epic, TAA, primary and secondary 100%, uncapped, dynamic resolution and VSync off. [Survey](../../art192/204/Timing.md) and [live interval](../221/README.md) have different boundaries. Original (8ef7683 for Deep and 1c5810a for Drain) → combined crossing, worst of three per metric, total counts above 16.67 ms. [All runs](Times.csv) · [Every breach by time from segment start](Spikes.csv).

| Segment | p95 ms | p99 ms | Worst ms | Count | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Cistern | 10.28 → 10.32 | 11.12 → 10.95 | 12.27 → 11.91 | 0 → 0 | 1359.59 → 1363.27 |
| Armoury | 7.74 → 7.65 | 8.16 → 8.27 | 9.71 → 9.77 | 0 → 0 | 1298.82 → 1302.63 |
| Chapel | 7.55 → 7.51 | 8.05 → 7.88 | 8.87 → 8.67 | 0 → 0 | 1298.38 → 1302.36 |
| Bridge | 9.83 → 9.57 | 12.49 → 11.89 | 14.57 → 14.96 | 0 → 0 | 1363.18 → 1366.36 |
| Burial | 10.50 → 10.53 | 11.08 → 11.19 | 11.88 → 12.28 | 0 → 0 | 1464.96 → 1469.12 |
| Tollhouse | 10.15 → 10.18 | 10.86 → 11.09 | 11.62 → 12.61 | 0 → 0 | 1515.50 → 1519.88 |
| Registry | 9.09 → 9.01 | 9.52 → 9.67 | 13.83 → 10.43 | 0 → 0 | 1399.54 → 1403.96 |
| Ferry | 7.54 → 7.55 | 8.03 → 7.99 | 10.03 → 8.74 | 0 → 0 | 1373.75 → 1378.04 |
| Belfry | 8.00 → 7.97 | 8.64 → 8.52 | 9.05 → 9.64 | 0 → 0 | 1357.96 → 1362.25 |
| Drain | 8.13 → 8.23 | 9.03 → 9.04 | 19.41 → 18.11 | 5 → 6 | 1383.39 → 1383.58 |

All 30 combined segment p95s passed ≤ 16.67 ms. No survey frame exceeded budget on either build. Peak survey memory grew 4.38 MiB. Live Drain passed in 8.09, 8.23 and 8.08 ms p95. Each pass breached twice, ending at 0.304–0.305 s and 6.332–6.340 s after intake use. Both windows were present in the original (two and three runs respectively). The first is now present in all three. The worst drain interval fell by 1.30 ms. No new recurring window and no attribution of the existing stalls to art. These measurements precede the final shop rebuild.

## Cost

Agent estimates in minutes, overlapping machine and queue time. Setup and provenance 2, regeneration and comparison 2, capture and analysis setup 3, review and timing record 3. No new design trials. Allow about 1 min for imports, 3 for build and package including the premature cook, 15 waiting for the shared GPU, 9 for capture, under 1 for conversion, 4 min 44 s for Deep and 9 min 22 s for Drain. Control costs belong to #219, #221 and shared integration. No human time measured, new licences, purchases or commitments. Incremental spend £0, service cost unknown.
