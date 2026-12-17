# Container verification in The Hollow Vault · 17 December 2026

[Game #317](https://github.com/barnabyg/fierceRPG/issues/317) · [Pilot](https://github.com/barnabyg/fierceRPG/issues/302) · [Control](../303/README.md) · [Upgrade and rollback](../316-fix/README.md) · [Independent review](../316/README.md)

## Repeat the player check

Use the [Windows build prerequisites](../../../README.md#play-on-windows)
including DX12, Unreal 5.9 with Windows support, Visual Studio 2026
with MSVC 14.50 and PowerShell 7.2 or later. From the game checkout root
run this one command to build, cook, exercise both routes and launch.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Click the window. Use WASD and mouse to pass the first wagon and look
down across the rail. Turn quickly and walk back. Expect a shorter warm
cask and a taller oak one, seated bands, no new blocker and no use prompt.
Pass the well and descend through the barrow arch. At the fire approach
the low crate from each end. Look for lamp contact, a separate floor
edge and a clear aisle. Aim at Runa, press E to talk, then take the
Field journal with E. In Tab select it with the arrows and press E to
read. Back out with Esc, take the Rowan tonic and return to the door.
Expect the items in the pack and the door prompt at the far end.

## What ran

A clean game worktree at `3ce1422` carried the [v0.2.2 pin](../../../Plugins/FierceAssets/pin.json)
and required no external art checkout. Installed Unreal 5.9.0 CL 61469031,
Win64 Development, shared host toolchain and engine cache. Project outputs
were new. The [portable checks](../../../Scripts/Portable.ps1) and
`pwsh -File ./Scripts/Game.ps1 Verify` passed, including static analysis,
52 editor scenarios with no warnings, cook and 52 packaged scenarios.
No diagnostic exceptions added. Hosted CI is a separate gate.

[Wagon](../../../Source/HollowVault/WagonTest.cpp) exercised the rail,
gap, deck, board heights, both collision query modes, pawn blocking and
movement. [Stores](../../../Source/HollowVault/CampTest.cpp) checked one
Coffer with collision disabled over the separate guard, one lantern at
30 cm, both approaches, targeting, conversation, journal, tonic and exit.
These were automated. Human reach, fast turns and free play remain open.
This check does not revise any visual grade.

## Installation and cook

[Package fingerprints](Package.csv) cover the five containers and inner
executable. The [control hashes](../../art286/300/FinalPackage.csv)
matched again. Size rose from 719,773,105 to 740,510,380 bytes
(+20,737,275, 2.88%). This excludes engine prerequisites and other loose files.

UnrealPak `-List` on the archived HollowVault-Windows.utoc matched
[all 24 v0.2.2 entries](../316-fix/Cooked.csv) by name, size and hash.
Three meshes, three materials, nine textures and nine bulk entries
total 23,681,786 bytes before shared shaders and alignment. Across
paths under HollowVault, eight old local crate entries disappeared,
24 plugin entries appeared and 1,010 of the 1,012 common entries matched
in size and hash. The two changes were the game shader archive and Wagon,
which shrank from 1,045,412 to 675,439 bytes after [removing the load](../313/README.md).
LogCart, neighbouring assets and the shared game finishes stayed stable.

Package path strings link Chestnut and Oak to the plugin Timber and Iron
materials. Coffer adds Cord. Each material links its own three maps, covering
the pinned dependencies. This corroborates the library checks. String
inspection alone cannot prove runtime material slot order.

All nine embedded source JPEGs matched the control byte for byte, including
their import MD5s. Compare SOI through EOI in each texture package with the
same basename under Vault or Camp at `6b678ad`. The six cooked diffuse and
ARM bulk hashes matched. **Normal bulk hashes differ from the old local
maps.** UnrealPak extraction of `*_nor_dx.ubulk` found 31 changed bytes
in wood and 19 in rock (5,586,944 bytes each), seven in crate (1,392,640).
The difference appears after source capture. The cause within import or
compression remains uncertain. There is no drift from the pinned plugin
cook and no evidence here for a pixel-exact match of all rendered normals.

## Performance

Repeated the [control protocol](../303/README.md#performance-protocol)
in fresh processes with a separate user directory and exclusive GPU
reservation. Verified all 18 timing logs against the settings including
Ryzen 5 7600, RTX 3090 driver 621.47, D3D12, 2560 × 1440, Epic, uncapped,
no VSync and no fixed timestep. Stills and motion capture ran separately.

All **42 of 42** [final segment results](Results.csv) met p95 ≤ 16.67 ms.
Recounting the frame logs reproduced both tables including the
[control](../303/Results.csv). Percentiles, worst and graphics memory are
maxima across segments and rounds. Misses and frame counts are totals.

| Walk | p95 ms | p99 ms | Worst ms | >16.67 ms | Peak MiB | Frames |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Market control | 10.40 | 11.18 | 30.09 | 35 | 1378.96 | 37646 |
| Market final | 10.19 | 10.85 | 30.43 | 30 | 1444.28 | 37902 |
| Journey control | 11.86 | 12.54 | 27.46 | 15 | 1537.74 | 29337 |
| Journey final | 11.79 | 12.43 | 45.68 | 14 | 1537.99 | 29553 |
| Vault control | 11.33 | 12.00 | 33.67 | 12 | unavailable | 15356 |
| Vault final | 11.29 | 12.12 | 26.45 | 11 | unavailable | 15457 |

### Investigating the tails

All seven recurring ≥20 ms intervals appeared in all rounds on both builds.
By summed sampled time within the segment, Market Road at 8.6 s, Ridge at
14.8 s and Shop at 6.4 and 14.2 s. Journey Square at 22.3 s, Camp at
11.9 s and Vault Camp at 8.5 s. Vault Camp p99 rose 0.13 ms but the
worst fell 7.22 ms and there was one fewer miss. The largest increase
in any paired p95 was 0.20 ms on Vault Descent in round two.

To test whether the new outliers follow the route, we kept all three
rounds and ran [additional checks](Followup.csv) in the same session
with fresh user folders, control Market then final Market then final
Journey. Journey Descent spiked at 4.70 s in the first final round.
The next two Descent maxima were 12.72 and 12.47 ms, then 12.19 ms on
the extra walk. The 45.68 ms stall was isolated. The cause is unknown.
Market Fair crossed 20 ms once in the final rounds. The additional
control reached 21.26 ms there, the additional final 19.10 ms.

**Shop graphics memory rose consistently.** Its three final peaks were
1428–1444 MiB against 1377–1379 MiB. The extra pair reproduced a rise
from 1379.46 to 1427.85 MiB (+48.38), with every other Market segment
within 1 MiB. The [sampler](../../../Source/HollowVault/PuzzleTest.cpp)
reports peak local graphics usage for the process. It cannot assign
the increase to the containers. The archive contains both the original
Vault wood and rock maps used by local finishes and the six plugin copies.
This explains about 19.9 MB on disk. Simultaneous residency and allocator
effects need a GPU trace before attributing the larger Shop rise. Keep
the self-contained pin intact. If this cost matters for a target GPU,
profile Shop first and trial a versioned shared surface dependency with
both consumers and rollback checks before changing either material set.

## Camera checks

[SHA-256 manifest](Fingerprints.csv) covers the same 38 Market, 48 Journey
and 10 Vault images, six 60-frame takes and twelve endpoints as the control.
All 360 logged poses matched exactly. Only six stills and the pose record
matched by hash. Fire, grass and lighting can vary between captures.
In paired previews Road and Cart retained their framing. Hearth and Return
show the low crate under the lamp. WagonRun shows a warmer short barrel.
WagonWheel still loses sight of both loads and WagonBack conceals one.
Stores and CrateLight show more distinct boards. The near end in StoresBack
remains dark. See the [review footage](../316/README.md) for the same
release. No new independent playback assessment here.

Raw logs and captures were retained locally under
`Saved/Checks/Pilot302`. Use the [control instructions](../303/README.md#repeat-the-control)
to reproduce the camera walks and timing setup.

## Effort

Shared game verification took about one elapsed agent hour including
waiting for the library GPU reservation and machine runs. Verify took
21 min 28 s including 20.34 s BuildCookRun. Timing took 18 min 10 s,
stills 5 min 8 s, focused takes and sheets 1 min 34 s and follow-up
walks about 5 min 50 s. These overlap the agent time. No human play
time recorded, £0 purchases, no new subscriptions, service costs unknown.
