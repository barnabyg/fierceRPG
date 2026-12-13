# Hollowmere to Runa and back

This is the stage 0 baseline for #111. The older Hollowmere, camp, cast and adventure reviews used other builds or cameras. Keep them as historical references only.

## Reproduce on Windows

Use the [Windows development prerequisites](../../README.md#play-on-windows) with UE 5.9, PowerShell 7 and an idle DX12 GPU. For motion, put FFmpeg with libx264 on PATH or supply its executable with `-FFmpeg`. Run commands from the repository root.

For a quick visual iteration, cook the current worktree, run both adventure scenarios and take one set of 1440p PNGs in `Saved/Checks/JourneyPreview/A`. This needs no encoder.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -JourneyPreview
```

For acceptance, close other game instances and GPU workloads. Save any previous `Saved/Checks/Journey` results elsewhere first. This command rebuilds, runs both routes, then launches the packaged game offscreen for two captures and three serial timing runs.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -ReviewJourney
```

Under `Saved/Checks/Journey`, inspect `Build.txt`, `A` and `B` (HUD and `Clean-` PNGs and camera poses), `Journey.mp4`, `FrameTimes.csv` and the raw logs. Run `pwsh -File ./Scripts/TestJourney.ps1` to check saved evidence again. A changed pose between takes or a missing image fails the review. Compare views across builds using the pose files first. Judge animated elements in motion.

For hands-on play, use the following command and click the game window.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Circle the well, open Halvar’s door, enter and leave, then choose **Teach me** with Bryn. Buy the ingot, forge the sword, open the sun arch and walk down. Talk to Runa, inspect the [mural](../puzzle.md), then return up the steps. Expect clear paths, readable prompts and recognisable landmarks in both directions. Look for flicker during turns, glare on the climb and clipped fingers in conversation. The automated walk checks interaction and passage. It cannot assess a new player’s understanding.

## Reference package

Windows Development, UE 5.9.0, 13 December 2026. The scene is revision `a3a89703f40ef0bfc068f517b916f222434a3d38` with the #112 automation in this commit. No scene or renderer edits. Ryzen 5 7600, GeForce RTX 3090, NVIDIA driver 621.47. Offscreen DX12 at 2560 × 1440, Epic (level 3), both screen percentages 100, dynamic resolution and VSync off, uncapped, temporal AA (2), dynamic GI and virtual shadows off, Nanite enabled globally.

[Pass A](PosesA.txt) and [pass B](PosesB.txt) reproduced the same 16 camera records. Coordinates are centimetres and angles are degrees. Horizontal FOV is 90°, changing to 61° for Bryn and 57° for Runa. The fixed 60 Hz capture waits one extra simulation second at each stop before taking the HUD view, then hides the HUD for the following frame. Fire and animation can move. The JPEG pairs retain the original dimensions.

[Slow turns](Journey.mp4) cover the square in both directions and the view from the camp entrance. Each pan spans 72° in four seconds. The clip plays every other simulation frame at 30 fps and is reduced to 1280 × 720. Use full-size stills for fine texture detail.

| HUD | Clear view | Stage 0 observations |
| --- | --- | --- |
| [Road](Road.jpg) | [Clear](Clean-Road.jpg) | Flanking cottages and pale rock frame the arch. The well reads as a dark mass. |
| [Square](Square.jpg) | [Clear](Clean-Square.jpg) | The anvil sign is easier to find than the smith. The well roof hides part of the approach. |
| [Paving](Paving.jpg) | [Clear](Clean-Paving.jpg) | The paved surface has a visible straight edge against the grass. |
| [Shop](Shop.jpg) | [Clear](Clean-Shop.jpg) | The provisions sign is legible. Repeated bright panes have little sense of depth. |
| [Doorway](Doorway.jpg) | [Clear](Clean-Doorway.jpg) | The swing clears the route. The threshold and carpet are visible through the opening. |
| [Smithy](Smithy.jpg) | [Clear](Clean-Smithy.jpg) | The forge reads against deep shadows. The near timber post merges with the dark eaves. |
| [Bryn](Bryn.jpg) | [Clear](Clean-Bryn.jpg) | The talk prompt clears Bryn. Light from the forge dominates the right side of the frame. |
| [BrynGreeting](BrynGreeting.jpg) | [Clear](Clean-BrynGreeting.jpg) | The reply area occupies much of the shaded view. Fingers rest close to the chair. |
| [FirstSword](FirstSword.jpg) | [Clear](Clean-FirstSword.jpg) | The confirmation names Runa. The clean frame shows the station behind the panel. |
| [Descent](Descent.jpg) | [Clear](Clean-Descent.jpg) | The lantern and steps lead down to the warm fire. |
| [Arrival](Arrival.jpg) | [Clear](Clean-Arrival.jpg) | The gate and fire separate. The left wall partially obscures the camp. |
| [Runa](Runa.jpg) | [Clear](Clean-Runa.jpg) | Strong warm highlights in the hair and on crossed hands compete with the face. |
| [Arches](Arches.jpg) | [Clear](Clean-Arches.jpg) | The near pier frames the gate. Successive arches have similar profiles. |
| [Chamber](Chamber.jpg) | [Clear](Clean-Chamber.jpg) | The bright mural symbols remain distinct from stone and ornament. |
| [Climb](Climb.jpg) | [Clear](Clean-Climb.jpg) | The opening washes out the village even after the hold. The treads remain readable. |
| [Home](Home.jpg) | [Clear](Clean-Home.jpg) | The well and anvil sign are visible again beyond the top step. |

## Gameplay and timing

Both packaged routes passed (`RouteDirect` and `RouteChapel`). The separate graphics walk entered the shop, completed Bryn’s lesson, opened the sun arch, spoke to Runa, reached the Waves prompt and returned to the square. The detour stops before solving the mural. The full routes exercise the puzzle separately.

The capture passes warm the disk and shader caches. Each subsequent timing walk starts a fresh game process, holds on the road for four seconds and runs without fixed simulation, screenshot readbacks or encoding. Timing uses consecutive game-frame wall-clock intervals, including waits and turns within each segment. The square includes the shop. The smithing lesson between square and descent is unmeasured. Descent starts on the approach to the arch, camp includes Runa and the side view, puzzle ends at the first stone, and climb includes the return from that stone. Startup, warm-up and logging between segments are excluded.

[FrameTimes.csv](FrameTimes.csv) records nearest-rank percentiles, worst frame, count strictly over 16.67 ms and peak local graphics memory sampled from D3D12 RHI each game frame. Cached driver statistics can miss brief spikes. A segment fails if its p95 exceeds 16.67 ms on any walk.

All 15 segment checks passed. Each walk still had one frame over budget at 22.24–22.26 s into the square segment and two consecutive frames over budget at 11.86–11.93 s in camp. These spikes recur during the shop and Runa portions. The samples do not isolate their cause. Track these points in later builds even if p95 remains below the gate.

| Run | Segment | p95 ms | p99 ms | Worst ms | Over 16.67 ms | Peak MiB |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| 1 | Square | 8.63 | 8.97 | 18.31 | 1 | 1252.80 |
| 1 | Descent | 9.48 | 9.96 | 11.23 | 0 | 1310.17 |
| 1 | Camp | 10.85 | 11.34 | 21.93 | 2 | 1461.59 |
| 1 | Puzzle | 10.59 | 11.03 | 11.65 | 0 | 1433.51 |
| 1 | Climb | 9.82 | 10.22 | 13.32 | 0 | 1421.14 |
| 2 | Square | 9.57 | 9.95 | 20.86 | 1 | 1218.99 |
| 2 | Descent | 10.65 | 11.04 | 12.23 | 0 | 1302.51 |
| 2 | Camp | 12.03 | 12.64 | 26.51 | 2 | 1454.34 |
| 2 | Puzzle | 11.66 | 12.12 | 13.18 | 0 | 1426.08 |
| 2 | Climb | 10.72 | 11.17 | 14.55 | 0 | 1414.14 |
| 3 | Square | 8.87 | 9.35 | 18.96 | 1 | 1239.30 |
| 3 | Descent | 9.89 | 10.34 | 12.24 | 0 | 1309.80 |
| 3 | Camp | 11.24 | 11.63 | 28.03 | 2 | 1459.59 |
| 3 | Puzzle | 11.04 | 11.41 | 12.53 | 0 | 1431.17 |
| 3 | Climb | 10.45 | 10.95 | 13.72 | 0 | 1419.14 |
