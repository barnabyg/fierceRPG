# Combined verification · #284

17 December 2026 · [Decisions and films](README.md) · [Independent rebuild](Rebuild.md)

## Play it

From the repository root on Windows 11 with the project prerequisites, Unreal Engine 5.9, PowerShell 7 and the Windows build tools, run this command. It packages the project, checks both routes and opens the game.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Use WASD and mouse look. Press E at a prompt.

1. Pass the carts on the way to the square. Look through both wheels and back along each shaft. Turn sharply at the bench, walk around its ends and look away and back. Check for snagging, floating supports or a displaced lamp.
2. Circle the well. Watch the pail through a whole swing and try the prompt on the pail and rim. Expect the same Namesake instruction before completion. Check the bucket on the ground separately. Pass both counters, turn beneath each canopy and check the greengrocer's hanging produce, handle and serving edge. The sign, shop door and smithy should remain reachable without stray prompts.
3. Return past the square fire, descend and circle the camp fire. Approach the crate, bucket and rubble. Speak to Runa when available, check the journal and tonic and continue through the passage. Turn back quickly to inspect floor contact and edge clearance. Try interacting beside each prop. Check that route cues remain legible in the Tollhouse and Armoury.

## Automated results

The full Windows gate `pwsh -File ./Scripts/Game.ps1 Verify` passed at 827531a, including static analysis, editor runs, packaging and [50 game scenarios in each environment](Scenarios.csv). Market, Smithy, Shop, Interaction, Camp, Retry, RouteChapel and RouteDirect cover traversal, prompts and progression. Camp targets both the well and pail, uses the well and checks the rear stall passage. The packaged DeepReview route also drives the 41 observation shots.

The owner allowed local changes to the triangle contact surfaces on the carts, bench, stalls and well conditional on gameplay passing. The checks exercise the player controller and interaction traces. Free observation cameras cannot establish collision. The tests leave unscripted approaches and exhaustive triangle contact unverified. The separate camp guards are unchanged. No human free play was performed.

## Checking the combined picture

The [first comparison](DriftCheck.csv) covers the combined build used for the road and market judgements against 25167ab, where the hearth, crate and rubble changed. The largest differences were in the camp supplies and ring views. The bank also uses the changed rock. GreensLamp and GreensBack show the outcrop behind the stall and were reviewed again in the final pass.

The [second comparison](PlacementCheck.csv) checks 25167ab against the verified 827531a package. All pose records matched. FFmpeg compared every decoded video frame with its counterpart. The four Greens shots were the only ones below 43 dB mean peak signal-to-noise ratio (PSNR), at 30.4–35.0 dB. These are the views of the moved lantern. Six takes matched exactly after decoding. Small differences elsewhere include moving scenery, fire and the effects of lossy encoding. PSNR localises drift and cannot establish artistic quality. [Independent repeat review](../277/README.md#greengrocer-after-the-move--827531a).

The [source rebuild](Rebuild.md) preceded the final placement adjustment. The changed world coordinates do not change generated assets. Inlining the named texture offsets added during code review yielded the same Python syntax tree as the tested recipe. The capture script now checks its ordered list against the C++ cameras. The combined walk validated that list.

## Ordinary walks

The [Market](Market-views.jpg), [Journey](Journey-views.jpg), [Vault](Vault-views.jpg), [seat](Roadside-views.jpg) and [well visit](WellVisit-views.jpg) sheets show original then revision, two pairs per row. [View order and image differences](Views.csv) include clean duplicates omitted from the sheets. All 19 Market and 24 Journey camera entries matched, as did the two seat and six well-visit entries. The [original](Before/Pail.mp4) and [final pail swing](After/Pail.mp4) also matched all 90 camera records at 30 fps. The prompt remains visible on approach. The player walk includes both stalls.

The ten Vault stills provide context. The ordinary Hearth position differed by 3.05 cm in plan at the same height and rotation. The free walking controller can stop at slightly different coordinates. Treat Near, Climb and Exit as illustrative too. Use the locked Ring and RingBack for direct comparison. The ordinary sheets retain recognisable rooflines, entrances, shop displays, Bryn, Runa, camp access and onward cues. Moving vegetation, exposed rock, smoke, fire and capture position complicate pixel comparisons. No unrelated sibling package was replaced.

## Frame timing

Three uncapped Windows Development runs per build, Epic at 2560 × 1440, D3D12, 100% scale, TAA, dynamic resolution and VSync off. Ryzen 5 7600, GeForce RTX 3090, driver 32.0.16.2147. The GPU reservation excluded concurrent captures. [Original samples by segment](../265/Results.csv) · [Verified placement](Results.csv). Each build has 69 measurements. Values are the highest segment percentiles and peaks across the three runs, with counts summed. Vault supplies no separate peak reading.

| Build | Walk | p95 ms | p99 ms | Worst ms | Over 16.67 ms | Peak MiB | Frames |
|---|---|---:|---:|---:|---:|---:|---:|
| Original | Market | 10.87 | 11.53 | 42.57 | 36 | 1348.15 | 37511 |
| Final | Market | 10.85 | 11.97 | 29.69 | 33 | 1380.09 | 36818 |
| Original | Journey | 12.05 | 13.00 | 85.88 | 13 | 1505.74 | 29318 |
| Final | Journey | 11.92 | 12.53 | 29.89 | 12 | 1538.18 | 29200 |
| Original | Vault | 11.37 | 12.04 | 27.53 | 14 | — | 15290 |
| Final | Vault | 11.27 | 11.97 | 26.71 | 12 | — | 15317 |
| Original | Deep | 10.56 | 12.59 | 16.14 | 0 | 1517.53 | 21977 |
| Final | Deep | 10.51 | 11.86 | 16.67 | 1 | 1550.16 | 21944 |

All p95 values met the 16.67 ms requirement. The worst final p95 was 11.921398 ms at Journey camp in round three. The largest reported memory peak rose by 32.63 MiB. Market p99 rose 0.44 ms. Burial in Deep round three had one frame at 16.671501 ms before rounding. Deep preparation is outside the measured segments.

Summing frame durations within each segment locates repeated spikes above 20 ms in both builds. Road around 8.6 s, Ridge 14.8 s, Shop 6.4 and 14.2 s, Square 22.3 s, Journey camp 11.9 s and Vault camp 8.5 s recur in all three rounds. The camp pair reached 29.9 ms against 29.4 ms originally. The original 85.9 ms Descent spike at 4.7 s did not recur. The 28.2 ms Row frame in the first final walk did not recur either. This distinguishes persistent route events from isolated stalls. It does not identify the underlying rendering cost.
