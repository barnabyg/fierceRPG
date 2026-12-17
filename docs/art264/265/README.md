# Original game and review plan · #265

17 December 2026 · [Specification](https://github.com/barnabyg/fierceRPG/issues/264) · [Register](../../asset-register.md) · [Construction and professional comparisons](References.md)

## Scope

[Original grades and weaknesses](Originals.md) · [41 take fingerprints](Fingerprints.csv) · [Capture package hashes](Cameras.csv). The five cooked containers at 7d4f83c match the original package hashes. The capture command verified 2,460 consecutive frames in 41 takes, with 31 maker takes and 10 reserved. Full-size controls and pose logs were archived locally before modelling. Review copies use reduced resolution.

The control is main at 9d4637c. At capture planning, #263 was still open on GitHub. Its Deep revisions are absent. Use the original game for profiling and the same assets with the additional fixed-step observation route for comparison. The owner accepted local contact changes on village triangle collision only if clearances, routes, interaction and targeting checks pass. Keep the separate camp guards and light positions fixed.

For each component inspect the approach, closest clear frame, entire travel and reverse. Keep the reverse angles from the makers. Record whether the object actually draws attention, how the player would interpret it and the least convincing view before assigning a grade. Do not extrapolate a parent rating. If the original already meets its target, require a specific visible benefit to keep a revision. The owner controls substitutions and changes to goals.

| ID | Ticket | Goal | Maker cameras | What must read |
| --- | --- | --- | --- | --- |
| VIL-10A | [Cart frame](https://github.com/barnabyg/fierceRPG/issues/266) | Q3 | WagonRun LogsRun | Handles through bed, rail and slat contact |
| VIL-10B | [Wheels and axle](https://github.com/barnabyg/fierceRPG/issues/267) | Q3 | WagonWheel LogsWheel | Rim joints, hub seating and ground contact |
| VIL-10C | [Casks](https://github.com/barnabyg/fierceRPG/issues/268) | Q3 | WagonRun WagonWheel | Staves bearing against hoops and fitted heads |
| VIL-10D | [Log load](https://github.com/barnabyg/fierceRPG/issues/269) | Q3 | LogsRun LogsWheel | End grain, binding tension and rail contact |
| VIL-11A | [Bench](https://github.com/barnabyg/fierceRPG/issues/270) | Q3 | Seat | Seat joints, foliage silhouette and feet |
| VIL-08A | [Masonry](https://github.com/barnabyg/fierceRPG/issues/272) | Q4 | Rim Windlass | Coping wear and alternating courses |
| VIL-08B | [Windlass](https://github.com/barnabyg/fierceRPG/issues/273) | Q4 | Windlass Rim | Crank to pail continuity and clear swing |
| VIL-09A | [Stall frames](https://github.com/barnabyg/fierceRPG/issues/274) | Q3 | Wares Greens | Support under canvas and headroom |
| VIL-09B | [Counter and bins](https://github.com/barnabyg/fierceRPG/issues/275) | Q4 | Greens Wares | Stock contact and panel joinery |
| VIL-09C | [Stall lamps](https://github.com/barnabyg/fierceRPG/issues/276) | Q3 | WaresLamp GreensLamp | Credible suspension and limited glare |
| VLT-04A | [Hearth stones](https://github.com/barnabyg/fierceRPG/issues/278) | Q4 | Ring SquareRing | Fire-facing stone and grounded base at both fires |
| VLT-04B | [Wooden lantern](https://github.com/barnabyg/fierceRPG/issues/279) | Q4 | CrateLight EntryLight ExitLight LoosePail BenchLight WaresLight GreensLight GateNorth GateSouth Landing StepsLight Bank TollLight ArmouryLight | Frame and light separation across placements |
| VLT-04C | [Crate](https://github.com/barnabyg/fierceRPG/issues/280) | Q3 | Stores CrateLight | Corner joinery and floor contact |
| VLT-04D | [Loose bucket](https://github.com/barnabyg/fierceRPG/issues/281) | Q3 | LoosePail Stores | Handle, rim and taper at both scales |
| VLT-04E | [Rubble](https://github.com/barnabyg/fierceRPG/issues/282) | Q3 | Moss Edge FarEdge | Cluster variation and clear route edges |

The reserved tracks are WagonBack, LogsBack, SeatBack, WellBack, WaresBack, GreensBack, SquareBack, RingBack, StoresBack and MossBack. SeatBack and StoresBack test reuse of the lantern. The free cameras use player eye height and do not enforce collision. Confirm accessible positions, occlusion, prompts and routes during ordinary play. Distinguish the suspended pail from the loose bucket and the suspended lamps from the wooden lantern.

## Ownership and cost

- Road · #266 owns cart bed, handles and rails. #267 owns the axle, hubs and wheels. #268 owns dry casks and keeps the moving pail intact. #269 owns logs and restraints. #270 owns the seat and feet. #271 integrates both carts and bench.
- Market · #272 owns the ring masonry. #273 owns the windlass and supports. #274 owns posts and rails. #275 owns bins, stock support and front panels. #276 owns the suspended lamps. #277 integrates Well, Stall and Greengrocer and checks the unchanged WellBucket.
- Camp · #278–282 own stone ring, wooden lantern, crate, loose bucket and all three rubble variants respectively. #283 integrates the scanned set. Check every village placement and the two lanterns used in the Tollhouse and Armoury.
- One integration owner publishes each combined export. Work in centimetres in the village and metres after centring the [camp scans](../../camp.md). Keep original transforms and use the existing material library. Prefer local construction or reuse over replacement. No licence or purchase changes planned. Record spend, effort and reuse on each decision. Count shared capture and integration time once.

## Repeat the controls

On Windows with the repository prerequisites, Unreal 5.9 and FFmpeg on PATH, run from the repository root for manual play.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Click inside the window. Walk with WASD, look with the mouse and interact with E. Follow the lane past the carts, round the seat, approach both stalls and aim at the well through a swing. Reverse, turn quickly and continue through the arch to camp. Circle the fire, approach the supplies and walk the rubble edge. Check Runa, journal, tonic and onward route. Expect clear passage, stable contact, unaltered prompts and no distracting changes of light. Check the shared lanterns at both Deep destinations during progression.

For matched capture after packaging, run `pwsh -File ./Scripts/ReviewWayside.ps1 -Group All`. Windows Development, D3D12, Epic, TAA, 100% scales, dynamic resolution off. Each take contains 60 frames at 30 fps from a fixed 60 Hz simulation at 1280 × 720. Use the unique output directory, camera log and take manifest. Compare corresponding frames and camera paths. Use the ordinary Market, Journey and Vault walks for approach context. Do not use capture times as performance measurements.

## Rebuild controls

- Run `pwsh -File ./Scripts/Village/Build.ps1` in a disposable checkout. Keep only the intended meshes. The original UV allocation uses 108 pairs for Wagon, 128 for LogCart, 15 for Bench, 159 for Stall, 187 for Greengrocer and 147 before the WellBucket. A simulated extra mapping pair per wheel changed all 580 mapped faces of the following bench. Restoring each boundary gave 580 matches. The unmodified and isolated village exports agreed on all 21 meshes by position, material and UV and on the needle texture bytes. The sibling regression in TestGrain also adds a physical block to each wheel.
- Run `pwsh -File ./Scripts/RebuildCampProps.ps1` in a disposable checkout. It checks pinned SHA-256 values before making the seven meshes, with existing tracked finishes. Blender 5.2.2 and UE 5.9 accepted online and cached control inputs and rejected a bad checksum. Equal package sizes and different binary headers require surface and visual comparison.
- For timing, run Market, Camp with Journey, Camp alone and DeepReview in order with ProfileVault three times using the ReviewVault walk settings. Use separate uncapped 2560 × 1440 runs without capture. Assess Market and Journey groups, the three Hollowmere stages and camp intervals, and the nine measured Deep groups excluding preparation. Require every final segment p95 at most 16.67 ms. Keep individual spikes, p99, budget misses and graphics peaks visible.
