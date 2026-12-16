# SHOP-20 · Folded crests

[#217](https://github.com/barnabyg/fierceRPG/issues/217) · [Register](../../asset-register.md#provisions) · Halvar’s Provisions · Codex second maker · 16 December 2026

Started 20:05 UTC. I4, provisional Q3, target Q4, score 4 P3. Repeat [Comb](../216/README.md) before adapting. Follow the sweep and spacing from the [shelf study and gameplay references](../../art192/193/README.md#target). Keep the shop’s painted colours. Adapt project-owned lofts in [sallet.py](../../../Scripts/Village/sallet.py) to avoid buying a new design or disturbing the stock. £0 spend, no external inputs, service costs unknown.

[Left front](../216/After/LeftFront.jpg) shows sharp elbows on Guard and Pine. In [the opposite trio](../../art192/195/After/RightFront.jpg) Knot’s tail nearly merges with the rolled brow. Soften the bends and thin the folds separately. Keep Crown’s scallops and Comb’s new arch. Check Fan against the wall. Reject loss of the six outlines at counter and aisle, pinched cheeks, solid tails, flashing edges or clipping from the closest side and front. Keep all six feet and lights fixed, board at Z 174.5 cm, cabinet gaps, adjacent grain, stock, counter route and trade focus. Hold reverse views for review. Require p95 ≤16.67 ms per timed walk per [#215](https://github.com/barnabyg/fierceRPG/issues/215).

## Manual check

From the repository root with PowerShell 7 and [Windows build prerequisites](../../../README.md#play-on-windows) including Unreal 5.9, run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions beside the well. Face Halvar and pan rapidly between the two sets of three. Expect a gold arch, teal and red sweeps, a red fan, teal scales and a tied gold tail. Sidestep along both cabinets at the movement limit. Check for gaps above and between, continuous bends, distinct folded ends, open faces and stable highlights. Talk, dismiss, return to the pan and buy a Rowan tonic with 10 marks. Expect 2 left. Turn back at the door and check both shelves again.

## Independent replay

Clean worktree at 575fa42. I followed [the two builds and mapped comparison](../../art192/193/README.md#reproduce-one-piece) and [the package isolation steps](../../art192/194/README.md#independent-reproduction) unchanged through Market. Blender 5.2.2 LTS, Unreal 5.9. Both imports completed without manual intervention. All 277,153 mapped Provisions faces, three other meshes and ten textures matched. The second room package was 777 bytes larger. Before changing the art I repackaged with the optional turn test below and checked the same Shelves stills against [#216](../216/README.md#packaged-comparison). LeftAngle has the two rolled gold edges, taper into the iron, clear shelf gap and the same nearby lighting and books. FFmpeg whole-frame SSIM 0.99983–1.00000 across the four left JPEGs. This demonstrates a second Codex maker could reproduce Comb.

## Adaptation

After that replay, follow the same procedure at 9680e88 to reproduce the isolated trial. Keep the [pivot, axes, supports and material assignments](../../art192/193/README.md#reproduce-one-piece). No new random draws. In [sallet.py](../../../Scripts/Village/sallet.py), use two passes of Chaikin corner cutting at ¼ and ¾ between successive sections. Retain the caps. The seated arch stays fixed. A free tail needs to lift away from the dome. Use Comb’s fourth-power falloff to stagger the lower folds back and down by 1 and 2 cm at the tips while keeping the roots together. Lift Knot’s lowest bend 3 cm and its end 4 cm to clear the brow. Thin and lift Fan’s three splayed points separately. Keep Crown’s individual stepped scales.

Comparing mapped faces from the two versions replaced 1,992 Paint triangles with 8,472 Paint triangles across the four crests. No other geometry, UV or assignment changes detected. Extremes from the regenerated FBX in local cm follow. The tightest gap above the changed pieces is 10.5 mm.

| Placement | X extent | Z extent of changed paint |
| --- | --- | --- |
| Left Guard | −90.73 to −69.11 | 159.38–173.39 |
| Left Pine | −22.00 to −1.00 | 159.38–173.39 |
| Right Fan | −86.58 to −68.88 | 161.86–173.45 |
| Right Knot | 26.32 to 48.10 | 155.38–172.53 |

## Packaged views

Windows Development, Epic, 100%, FOV 90°, HUD on, fixed 60 Hz. [Shelves](../../../Scripts/ReviewMarket.ps1) still pass rendered at 2560 × 1440 and shown at 1520 px wide. Isolated turn films at 1280 × 720 and 30 fps. Retain both reverse views for combined review.

| View | Comb replay | Fold trial |
| --- | --- | --- |
| LeftCounter | [Before](Before/LeftCounter.jpg) | [After](After/LeftCounter.jpg) |
| LeftAisle | [Before](Before/LeftAisle.jpg) | [After](After/LeftAisle.jpg) |
| LeftFront | [Before](Before/LeftFront.jpg) | [After](After/LeftFront.jpg) |
| LeftAngle | [Before](Before/LeftAngle.jpg) | [After](After/LeftAngle.jpg) |
| RightCounter | [Before](Before/RightCounter.jpg) | [After](After/RightCounter.jpg) |
| RightAisle | [Before](Before/RightAisle.jpg) | [After](After/RightAisle.jpg) |
| RightFront | [Before](Before/RightFront.jpg) | [After](After/RightFront.jpg) |
| RightAngle | [Before](Before/RightAngle.jpg) | [After](After/RightAngle.jpg) |
| Turns | [Before](Before/Turns.mp4) | [After](After/Turns.mp4) |

For the separate turn test run the following at the root after packaging. The [Market walk](../../../Source/HollowVault/MarketTest.cpp) checks the trade prompt, faces right and performs two four-second pans. Logged yaw goes from 0 to −360°, then from −360 to +360°, so the return sweeps twice as fast. Frames go to `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast/<take>`. Default and timed walks are unchanged.

```powershell
$root=$pwd.Path
$logs="$root/Saved/Turns"
New-Item -ItemType Directory $logs -Force | Out-Null
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$reservation = Enter-GpuReview
try {
    $take = [guid]::NewGuid()
    $display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
    Invoke-Walk Turns Market @('-ShelfTurns','-UseFixedTimeStep','-FPS=60',"-CastShelves=$take")
} finally { $reservation.Dispose() }
```

## Decision

**Keep these four adaptations pending combined review.** At LeftFront and LeftAngle, the hard elbows are gone and three curved points are visible on Pine. Guard remains foreshortened on the diagonal. From RightFront and RightAisle, the red points now have wall visible between them. Knot curves back up above the rim. Its folds still overlap in projection and the tip runs out of frame at RightAngle. Both counter views retain the six outlines. The bronze and iron openings, stand contact, shelf shadows, books, pots and grain look unchanged. The bright right cheek and dark left opening persist.

Market passed on both packages. All 15 still and 283 moving poses matched exactly. Consecutive downscaled frames 61–72 and 182–193 show the left group crossing the screen both ways without an obvious flash. Fine shimmer and real-time smoothness remain unverified. Both crest builds agreed on 283,633 mapped room faces, all other meshes and ten texture files. The second Provisions package grew by 148,715 bytes over tracked #216. Retain provisional Q3 P3. Check Visit, both reserved exits, uninterrupted motion, human play, independent grade, stand interaction and frame cost in the combined review.

| Work | Estimated active agent minutes | Machine or queue time, overlapping |
| --- | ---: | --- |
| Replay and record | 2 | 2 min exports and imports, 4 min cold package |
| Two-way pan and controls | 2 | 1.5 min package, 2 min capture |
| Four crest adaptations in one shape trial | 2 | 2 min builds and checks, 30 s package |
| Comparison and evidence | 2 | 2 min capture and conversion |
| Merge with stands | 0.5 | About 1 min import |

Two shell quoting failures during packaging setup and handoff. Pillow unavailable for comparison, used FFmpeg instead. No rejected art variants or manual asset repairs. No human time measured. Combined tests and review cost excluded.
