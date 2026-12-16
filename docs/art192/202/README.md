# FX-02 · Reflections at the steps

[#202](https://github.com/barnabyg/fierceRPG/issues/202) · 16 December 2026, 10:18 UTC · Codex · [Register](../../asset-register.md#assessment-history)

I3 Q2 P2 toward Q4. Adapt [#178](../../art165/178/README.md) on fde0706. Keep the dark green pool at −68 cm over paving at −78, bright exit, bell and dry crossing. Read the east risers from 5.5 m and at wading height. Break up the regular bands and the square highlight at Wade 1 s while retaining moving light, step contrast and submerged stone. Reserve Cistern arrival. Preserve the lock sides, route, supports and interaction clearances. Existing lighting. Require ≤16.67 ms p95 throughout under #192. Original project material. No purchases. Shared control with #201.

## Packaged control and test

Use the existing [Deep walk](../../../Source/HollowVault/DeepReviewTest.cpp) to test what the player sees. On the [Wade control](Before/Wade.jpg) the nearest light fills a square with a bright edge. In [Basin](Before/Basin.jpg) a stack of bright bars follows the spoke on the right. Watch those same lights through both two-second sweeps. Expect irregular, rounded fragments that move together without popping. Preserve the contrast of the dark lower riser with the green blocks, especially where the light crosses the edge. On [Bridge](Before/Bridge.jpg) check the dry parapet, steps and bright opening. Keep the lock water distinct from the gauge.

Control from #201 at 1b2bde7 with Ferry inspection enabled. Changes through fde0706 affect Provisions and its generator, with no change to packaged Deep inputs. Windows Development, D3D12 Epic, TAA, 100% scale, HUD hidden, 90° horizontal FOV. Fixed 60 Hz, initial five seconds to settle then one per pose. Compare like with like. The 2560 × 1440 stills advance immediately to the next camera after the hold. The 1280 × 720 movies use two seconds of travel at each stop and retain 30 fps. They reach the same stop at a later animation phase than the stills. Stills reduced to 1520 px wide for review.

## Trial

Reuse the green translucent [#178](../../art165/178/README.md#recipe) finish, 0.26 roughness and 0.49 opacity. Keep the existing design and placement. A still study cannot answer this motion question. The two strong, nearly perpendicular sets of ripples appear to align along the edges of the glint. Try eight unevenly weighted trains travelling at oblique angles, with shorter waves moving through the same slow swell. In [Basin.py](../../../Scripts/Basin.py), coordinates are world cm relative to (4000, 0). The swell shifts both fields by up to 3.5 cm on each axis. Wavelengths about 8–28 cm before bending, with periods of roughly 1.6–3.2 s. Deterministic position and time, no seed or texture. Only [BasinWater](../../../Source/HollowVault/VaultRoutes.cpp) takes the world-up normal. The [lock](../../../Source/HollowVault/VaultFloodedLock.cpp) still uses tangent space on its moving slab, 416 × 1570 × 8 cm.

## Play

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows), Unreal 5.9 and PowerShell 7 run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Cistern -HoundRoom -Launch
```

[Clear the crossing](../../cistern.md#the-fight-and-the-checkpoint), face the bridge and descend to the left. Strafe along the lowest stair while looking down. Turn to the bell, climb back onto the spoke, cross the dry bridge and look back. Watch for a square patch or bright ladder over the submerged blocks. The risers should stay legible throughout. Follow the checkpoint retry in the linked guide and check the route and footing again.

## Reproduce

From that root run the following once for each pass. Use a fresh FFmpeg installation on PATH for encoding. Staging under Saved/Basin-* is disposable. Retain only Content/Cistern/M_Basin.uasset. No Blender step, mesh export, UV, collision or placement changes.

```powershell
pwsh -File Scripts/BuildBasin.ps1
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Cistern
$root = $pwd.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$gpu = Enter-GpuReview
try {
    $fixed = '-UseFixedTimeStep','-FPS=60','-nosound','-DeepWade'
    Invoke-Walk DeepWater DeepReview ($fixed + '-DeepStills')
    $display = '-windowed','-ForceRes','-ResX=1280','-ResY=720','-d3d12','-NoVSync'
    $casts = foreach ($n in 'Basin','Wade','Cistern','Bridge') {
        "-Cast$n=$([guid]::NewGuid())"
    }
    Invoke-Walk DeepWaterMotion DeepReview ($fixed + $casts)
} finally { $gpu.Dispose() }
```

Archive stills, Cast folders and logs before repeating. Find images under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows. Encode the four 60-frame sequences from %04d.png with libx264, CRF 17, yuv420p at 30 fps.

## Checks and limits

Two fresh UE 5.9 imports in this worktree, each packaged separately. Both 9,716-byte materials contain the same UTF-8 HLSL block as the generator (SHA-256 `42a5d0bb689d3d45a20bfb0b9d989d01225870a04320c06935c6a8c22cfaa5bb`). The lock parent in both staging projects matches the tracked file byte for byte. Package size of the material rose 689 bytes. No other asset changed.

HollowVault.Cistern passed in both packages. Repeated package also passed HollowVault.RouteDirect, HollowVault.RouteChapel and HollowVault.Ferry in separate processes. Use separate processes as in Game.ps1. An ad hoc prefix filter ran both routes in one game. Chapel passed but Direct then started in the wrong place and failed. The first cold Deep still run completed with a frame-zero blocking shader preload warning (8.42 ms). Discarded that capture for comparison. No warning exclusions added.

## Packaged comparison

| View | Control | First import | Repeat |
| --- | --- | --- | --- |
| Basin | [Pool](Before/Basin.jpg) · [move](Before/Basin.mp4) | [Pool](First/Basin.jpg) · [move](First/Basin.mp4) | [Pool](After/Basin.jpg) · [move](After/Basin.mp4) |
| Wade | [Steps](Before/Wade.jpg) · [turn](Before/Wade.mp4) | [Steps](First/Wade.jpg) · [turn](First/Wade.mp4) | [Steps](After/Wade.jpg) · [turn](After/Wade.mp4) |
| Bridge | [Dry](Before/Bridge.jpg) · [cross](Before/Bridge.mp4) | | [Dry](After/Bridge.jpg) · [cross](After/Bridge.mp4) |
| Cistern | [Arrival](Before/Cistern.jpg) · [approach](Before/Cistern.mp4) | | [Arrival](After/Cistern.jpg) · [approach](After/Cistern.mp4) |
| Lock | [Gauge](Before/Lock.jpg) | | [Gauge](After/Lock.jpg) |

All four new DeepReview walks passed without warnings after the cold retry. Each package matched all 28 DeepPose records in each walk and 240 CastFrame records for these four films against control. Animation matched by fixed step and capture index. No direct shader clock measurement. FFmpeg planar RGB PSNR between the two imports, in dB for full still / encoded clip, was 48.50 / 41.63 Basin, 50.89 / 41.62 Wade, 51.83 / 41.14 Bridge, 52.80 / 42.15 Cistern and 49.05 Lock still. Even unchanged Bridge differs, so expect similar shapes and motion with some render and compression noise.

The integration reviewer provisionally scored the near view Q3. The rounded fragments and clear lip help, but horizontal bars persist in the centre and at the right of Basin. This was an informed review. The reviewer knew the intended change. Keep FX-02 at Q2 P2 pending [#192](https://github.com/barnabyg/fierceRPG/issues/192) blind and independent motion review.

### Wade through the turn

FFmpeg `crop=620:360:0:300,format=gray` on each 720p film. Count pixels above 122 of 255 in each decoded frame as a proxy for the area occupied by the brightest part of the light. This lower-left crop follows most of the reflection and includes some stone.

| Measure | Control | First import | Repeat |
| --- | ---: | ---: | ---: |
| Bright pixels at zero-based frame 30 | 10,233 | 4,332 | 4,392 |
| Maximum count across 60 frames | 11,225 | 6,587 | 6,555 |
| Peak value across 60 frames | 176 | 177 | 176 |
| Largest mean absolute change between consecutive frames | 8.60 | 9.96 | 9.90 |

Self-review. The flat square at one second splits into short streaks on both imports. The glint is smaller without losing its bright centre. The lower riser stays clear of it. There are still diagonal groups toward the end of the turn. Frame differences increased. Camera movement contributes, and the measure cannot distinguish shimmer from intended motion. In Basin, the three parallel bars on the right become irregular short rows. The centre catches more light while the submerged blocks remain visible. The stair edge is easier to follow than the surface itself.

VLT-02 holds Q3 P2. No loss of dry paving, green submerged joints or stair noses in the samples. SCN-05 holds Q3 P3. On the reserved Cistern approach the bell, hound and bright arch remain clear but water is hard to see in the shade. Bridge keeps the rail silhouette and amber destination. Lock retains the dark vertical edge and lit gauge. This comparison isolates the pool, before #201 gantry changes.

Keep locally for the horizontal pool. Rebuild met here, visual target and playability partial. Manual play, independent reproduction, normal-speed human review, professional motion reference, blind pairs, combined drain and three timed runs remain unverified here. Check the last third of the wading turn at speed before trying less energy in the shortest waves. No transfer to vertical water.

## Effort

Estimated active agent minutes. Control reuse and diagnosis 1, one shader trial 1, repeat and gameplay checks 1, capture preparation and measurement 2, route and cold capture rework 0.5, review and records 3. No new concept, placement or adaptation. Machine elapsed time overlaps active work. Two imports and packages about 5.5 minutes, extra gameplay runs about 1 minute, discarded cold still 40 seconds, GPU queue about 8 minutes and two capture pairs about 3.5 minutes. Count the shared control once with #201. Independent review and combined checks excluded. No human intervention measured. Project original work, £0 purchases, no quotes or recurring commitments. Service cost unknown.
