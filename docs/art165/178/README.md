# Water at the east steps

[#178](https://github.com/barnabyg/fierceRPG/issues/178) · Codex · 15 December 2026. [Register](../../asset-register.md#assessment-history).

## Target and control

Started 18:40 UTC. VLT-02 I5 Q3 P2 and FX-02 I3 Q2 P2, both targeting Q4. At [Basin](BeforeBasin.jpg) from the north spoke, about 5.5 m away, the lowest step ends in a straight dark edge. The same masonry pattern runs across the pool. Three points of light sit over the blocks. Keep the dark translucent green and visible footing. Look for broken mineral lines near the surface, uneven damp extending onto the flagstones and scattered light as the player moves. Nothing should compete with the stair or conceal the hound.

Use the playable [dry crossing](BeforeBridge.jpg) as the contrast reference. Preserve the upper ashlar protected by the vault, the stone scale on both routes, the bright exit, bell and rail. Reserve [Cistern](BeforeCistern.jpg) for the arrival check. Require stable movement at wading height, unchanged pickups and retry, and p95 ≤16.67 ms for each segment on all three integrated runs.

## Recipe

- [Runtime placement](../../../Source/HollowVault/VaultDeep.cpp) uses the existing M_Seep across the submerged moss at z −78 cm and beside the stair at z 0. Two short M_Scale projections strike the riser at y −183.5 around the waterline z −68. No new source textures, mesh or UV edits. The placements fit this stair only.
- [Basin shader](../../../Scripts/Basin.py) derives M_Basin from the tracked [still water](../../../Scripts/ImportCistern.py). Two sets of small waves cross a curved wake. The normal is in world space, calculated from position in cm and elapsed seconds. Roughness 0.19 → 0.26. Keep opacity, tint and lights. [Only the horizontal pool](../../../Source/HollowVault/VaultRoutes.cpp) takes this override. The [lock](../../../Source/HollowVault/VaultFloodedLock.cpp) keeps M_StillWater. World-up normals would be wrong on its vertical sides.
- From the repository root on Windows with UE 5.9 and PowerShell 7 run `pwsh -File ./Scripts/BuildBasin.ps1` before packaging to regenerate Content/Cistern/M_Basin.uasset. Temporary projects under Saved/Basin-* are disposable. Leave the tracked copy installed for normal play. Cook compiles the shader. Two fresh imports produced 9,027-byte materials each. Equal size alone cannot establish visual equivalence. No mesh export or changes to collision, saves, actors or route geometry.

## Reproduction · 15 December 2026

Two fresh BuildBasin imports, one before and one after sharing the scenery builder, changed only M_Basin. Load each pair alongside the tracked assets in separate content folders with Unreal Python. Read the connected property nodes with `MaterialEditingLibrary.get_material_property_input_node` and compare the normal’s code, output type, pin names and source classes. All three M_Basin graphs gave the same SHA-256 of the UTF-8 custom code, `52e107a00e2b148089b6eba8ccb7fad0dc638360dd56bbec5ec7e1b7eb0b040b`. PointCM and Seconds take world position and time. The float3 drives the world-space normal. Roughness was 0.26 throughout.

The lock’s M_StillWater matched the tracked file byte for byte in both projects. It retained tangent space, no connected normal and roughness 0.19. All six materials were two-sided translucent with surface per-pixel lighting, linear RGB (0.014, 0.072, 0.064), opacity 0.49 and specular 0.60.

The coordinator independently rebuilt only M_Basin from clean 9b2e5b1. Packaged HollowVault.Route and the fixed 60 Hz ReviewDeep Views walk passed. The 27-pose file matched the tracked package exactly. The PNGs differed. FFmpeg planar RGB PSNR was 75.16 dB at [Basin](WaterPairBasin.jpg), 70.41 at [Lock](WaterPairLock.jpg), 101.09 at Cistern and 73.83 at Bridge. In the reduced pairs, tracked left and rebuilt right, the reviewer saw the same reflections, stair contact and lock side water. These samples leave motion unverified.

## Play

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Cistern -HoundRoom -Launch
```

Take the dagger at the left stand with E. [Clear the crossing](../../cistern.md#the-fight-and-the-checkpoint). Cross towards the bridge, step down to the left, look along the foot of the steps and climb back. Watch the bright points while strafing, then turn to the bell. Expect a visible submerged floor, a clear first step and no jumping glints. Walk to the dry bridge and check the exit and parapet.

## Evidence

Packaged Windows Development control at e7c97ec, trial based on b4473b5. [DeepReview](../../../Source/HollowVault/DeepReviewTest.cpp), D3D12 Epic 2560 × 1440, 100%, TAA, fixed 60 Hz, 90° horizontal FOV. The HUD is hidden and the camera moves independently of play. The new optional `-DeepWade` appends a 1.3 m move 80 cm above datum, equivalent to a standing eye 158 cm above the submerged paving. It leaves the timed walk intact. To repeat both clips after packaging run from the root

```powershell
$root = "$pwd"
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$review = Enter-GpuReview
try {
    $mode = @('-UseFixedTimeStep', '-FPS=60', '-nosound', '-DeepWade')
    Invoke-Walk DeepCheck DeepReview ($mode + '-DeepStills')
    Invoke-Walk BasinMotion DeepReview ($mode + @("-CastBasin=$([guid]::NewGuid())", "-CastWade=$([guid]::NewGuid())"))
} finally { $review.Dispose() }
```

### Readings

| Trial | Evidence and decision |
| --- | --- |
| VLT-02 | [Control](BeforeBasin.jpg) → [stone only](StoneBasin.jpg). The diagonal patch breaks the even rows of bright submerged blocks. Darker flagstones catch the light just above. The thin crust is difficult to pick out across the pool. Keep the local placement, Q3 P2. Check whether stronger accumulation at the grate helps before trying another stair. |
| FX-02 | [Stone only](StoneBasin.jpg) → [both](Basin.jpg). The paired lights near the front break into soft bands. The nearest light at [Wade before](StoneWade.jpg) becomes [several lobes](Wade.jpg). All three stair edges remain distinct. A regular pair of stripes still shows at right. Retain for review, Q2 P2 held pending motion review. |
| Scene | [Bridge](Bridge.jpg) retains its dry parapet, broken floor joints and amber destination. From the reserved [Cistern](Cistern.jpg) the dagger, hound, bell and bridge opening stay clear. The near pool is almost black here. VLT-07 and SCN-05 remain Q3 P3. |

In a 480 × 240 crop at (910,1160) across the lower pool of the original Basin PNGs, FFmpeg 8-bit gray median / 99.9th percentile / maximum went from 30 / 108 / 125 to 29 / 108 / 125 with stone alone, then 29 / 77 / 86 with water. This checks reduction in concentrated highlights at one pose. It cannot establish preference or stability.

- Cross the spoke in [still water](StoneBasin.mp4) and [ripples](Basin.mp4). Look at the reflection following the near edge.
- Look down at the riser while [wading before](StoneWade.mp4) and [after](Wade.mp4). Check that a glint never resembles a break in the step.

Both Development packages passed HollowVault.Cistern, including pickup, combat and checkpoint restoration. The first stone cook saw M_Basin arrive during asset discovery and reported a missing package. Discarded that run, completed generation before cook and repeated cleanly. The first importer tried to compile without a renderer. Removed that request so compilation occurs at cook. No new warning exceptions.

Manual play, independent absolute comparison with professional gameplay, blind preferences, another maker’s rebuild and the three integrated frame-time runs remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). No Q4 claim. Local adaptation uses the project’s existing assets. No purchases or subscriptions, £0 spend, service charges unknown.

The two motion surveys and both still routes passed DeepReview. All 120 logged camera poses match across packages. The 2 s clips retain 30 fps playback, reduced to 1536 pixels wide. Reviewing eight samples from each, the old hard oval persists through Wade. With the new finish it splits then gathers into a conspicuously square reflection near 1 s. The crossing lights spread and dim with the angle. No obvious break in stair visibility. Frame samples cannot rule out shimmer at speed. Check the square glint in real time before accepting the wave shape.

## Effort

Estimated agent minutes from 18:40 UTC. Shared setup 1, stone 1, water 2, importer and cook rework 1, near capture 1, review and records 3. No manual intervention, purchase, additional placement or independent reproduction. Overlapping machine time roughly 3 min discarded package, 3.5 min two successful packages including tests, 1 min imports, 5 min four GPU walks and encoding. About 1 min between package completion and GPU availability. See [history](../../asset-register.md#assessment-history).
