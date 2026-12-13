# Hollowmere and the vault after rollout

[Watch the 25-second walk](Journey.mp4) · [Bryn and Runa](../speaker-motion/Exchanges.mp4) · [Market](../market/README.md) · [Deep vault](../deep-vault/README.md)

The Windows package combined all 20 tickets and the review fixes at `adf06fe`. A fresh checkout reproduced all 24 [pilot camera positions](../journey-pilot/PosesA.txt) in both passes. The first 16 views include one deliberate change from the original walkthrough. Bryn’s greeting now keeps her hands in view.

| View | [Original](../journey-review/README.md) | After rollout |
| --- | --- | --- |
| Road | ![Initial approach](../journey-review/Clean-Road.jpg) | ![Broken verges and varied rooflines](Clean-Road.jpg) |
| Square | [Initial square](../journey-review/Clean-Square.jpg) | [Well, stalls and forge](Clean-Square.jpg) |
| Halvar | [Shop front](../journey-review/Clean-Shop.jpg) | [Recessed panes and canopy](Clean-Shop.jpg) |
| Bryn | [Greeting](../journey-review/BrynGreeting.jpg) | [Wider seated framing](BrynGreeting.jpg) |
| Camp | ![Initial gate and fire](../journey-review/Clean-Arrival.jpg) | ![Dressed camp and weathered arches](Clean-Arrival.jpg) |
| Runa | [Greeting](../journey-review/Runa.jpg) | [Face and hands in firelight](Runa.jpg) |
| Climb | [Glare above the stair](../journey-review/Clean-Climb.jpg) | [Anvil sign through the opening](Clean-Climb.jpg) |
| Return | [Introductory help](../journey-review/Home.jpg) | [Compact controls](Home.jpg) |

## Frame times

The [build settings](Build.txt) and [full results](FrameTimes.csv) cover three serial warmed walks on a Ryzen 5 7600 and RTX 3090 at 2560 × 1440, Epic. These are wall-clock intervals in the offscreen game. Screenshot capture and video encoding finished before timing began.

| Segment | Run 1 p95 ms | Run 2 p95 ms | Run 3 p95 ms | Worst ms | Frames over 16.67 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| Square | 9.14 | 9.39 | 10.12 | 21.77 | 6 |
| Descent | 10.00 | 10.54 | 11.17 | 13.12 | 0 |
| Camp | 11.15 | 11.70 | 12.34 | 26.91 | 6 |
| Puzzle | 10.59 | 11.13 | 11.77 | 13.63 | 0 |
| Climb | 10.45 | 11.00 | 11.58 | 15.13 | 0 |

All 15 p95 checks passed. The highest p95 rose from 12.03 ms at baseline to 12.34 ms. The peak sampled graphics memory was 1,446 MiB. Twelve intervals exceeded the frame budget, up from nine at baseline and level with the pilot. All three walks now cross the threshold near 16.7 s in the square by 0.21–1.44 ms. The other spikes repeat near 22.3 s in the square and 11.9 s at camp. These measurements cannot isolate the rendering or game-thread cost behind them.

## Motion and remaining checks

Frame differences across the 750-frame film show cuts at 8, 12 and 16 seconds and a scripted reversal at 18.77 s. The anvil sign and firs are visible immediately after the turn and through the pause. The descent remains dark. Eight sampled poses in the fresh 960-frame speaker recording match the [earlier records](../speaker-motion/Poses.txt). Both hands stay on the knees or wrap in the inspected reply frames.

The market film’s largest change at 23.63 s is the return from Halvar’s close-up. The largest changes in the deep survey fall on two-second shot boundaries. That survey measures moving cameras with resting actors. Active encounters and water-level changes have separate gameplay coverage and no comparable performance guarantee. Haze remains visible beyond the cistern.

Frame inspection cannot establish how fine foliage shimmer looks in real time. Review the films at normal speed and use the [first-visit observation sheet](../smithy.md#first-visit-with-the-controls) for uncoached player feedback. The pre-existing objective can still direct the player to Runa on an early return before solving the mural.

## Play from the road

With the [Windows prerequisites](../../README.md#play-on-windows), use PowerShell 7 at the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Circle the well, enter Halvar’s shop and complete Bryn’s lesson. The first interaction should collapse the help panels. Press Esc to recover the controls. Descend to Runa, turn back halfway up and pause. Check for readable stairs, a steady view of the sign and a clear path home. The [two routes](../routes.md) also cover the crossing and return with the Namesake.
