# Container controls · 17 December 2026

Codex · [#303](https://github.com/barnabyg/fierceRPG/issues/303) under [#302](https://github.com/barnabyg/fierceRPG/issues/302) · [Game register](../../asset-register.md) · [Library strategy](../../asset-library.md)

## What the game owns

The control is [main at 6b678ad](https://github.com/barnabyg/fierceRPG/commit/6b678ad59962e8d926e14f39ba4d7dcdcdf31a39), including #301. The local strategy and guidance changed documentation only. SHA-256 matched [all five cooked containers and the inner executable](../../art286/300/FinalPackage.csv) from #301, totalling 719,773,105 bytes. Keep this revision for recovery. No game asset, light, camera, collision or interaction change here.

Both are **local candidates** with one documented dedicated game pass each and no installed family release. Each library design must independently reach Q4 at its declared range in normal, near and moving views. Test backs, bases, interiors where applicable and repeated use outside these scenes. [Construction references and gameplay comparisons](../../art264/265/References.md) guide the work. Caption leads cannot establish a professional motion match. No new concept art or purchased inputs.

A coopered barrel for cargo, an open store in a cellar and a lidded crate in a market can share board construction and finishes. Try this before larger kits or vegetation because two bounded placements expose both procedural and scan dependencies. Surfaces alone would miss assembly, support and collision. Cost the first extraction and reduction in crate work separately before assuming a saving.

### VIL-10C · wagon load · [#268](https://github.com/barnabyg/fierceRPG/issues/268) → [#305](https://github.com/barnabyg/fierceRPG/issues/305)

Importance 3, **Q3 provisional**, game goal Q3, Keep. [Original pass](../../art264/268/README.md) and [review](../../art264/271/README.md). From the road the pair should read as distinct loads above the slats. At the rail look for bent staves under continuous iron and fitted heads per Colonial Williamsburg. Keep the plug off seams, the seven head boards down 1.5 cm and all four bands in contact. Test wear separately.

- [Village assembly](../../../Scripts/Village/village.py) calls [wagon(True)](../../../Scripts/Village/joinery.py) after Cottage and Manor. The two wagon_cask calls join one Wagon FBX. In local cm, the chestnut cask has axis (−39, 0), radius 31, nominal height 86 and 18 staves. The oak cask has axis (32, 0), radius 34, height 99 and 20 staves. Both start at z 64, 5 mm into the nominal deck top at 64.5. Rims add 0.5 cm and plugs reach 1.3 cm above nominal height. Preserve centring, rail clearance, axle and hardware.
- Preserve the separate joinery RNG seed 846 and [VaultCuts](../../../Scripts/VaultCuts.py) seed 347. Restore eight UV pairs at **each** load boundary even if skipping the geometry. Preserve 108 pairs overall for Wagon and 128 for LogCart. Check the rest of Wagon and downstream Bench, stalls, Well, WellBucket, LogCart and planting against control. Keep the other cask function for shop and water vessels. [Rebuild and sibling controls](../../art264/265/README.md#rebuild-controls) cover the shared village export.
- finish_frontage changes Timber and Iron to **FrontageTimber and FrontageIron** before export. [Village import](../../../Scripts/Village/import_village.py) binds /Game/Village/M_FrontageTimber and M_FrontageIron to Vault maps below. Preserve grain projection, vertex tints, packed masks and the iron repeat of 4.5. Keep these shared materials unchanged in the game. A standalone family needs its own finish definitions. Exclude wagon bronze, village meshes and the broader build’s Camp and Vault dependencies.
- [VaultVillageArt](../../../Source/HollowVault/VaultVillageArt.cpp) sets /Game/Village/Wagon at (−3930, 443, 300), yaw 8°, unit scale, BlockAll. The importer uses complex as simple. Removing barrel triangles removes collision too. Check the replacement against walking and visibility traces, including between rails. Keep the game’s assembly and instance transforms here.

### VLT-04C · Runa’s supplies · [#280](https://github.com/barnabyg/fierceRPG/issues/280) → [#310](https://github.com/barnabyg/fierceRPG/issues/310)

Importance 3, **Q2 provisional**, game goal Q3, P3. [Original pass](../../art264/280/README.md) and [review](../../art264/283/README.md). Use the Museums Victoria example for slats ending under upright cleats. Keep the low silhouette, grips and latch. Players approaching either side must see storage, a grounded wall and a lamp resting level. Preserve the adjacent bucket and moving firelight.

- [RebuildCampProps](../../../Scripts/RebuildCampProps.ps1) pins scan files. [ShapeCamp](../../../Scripts/ShapeCamp.py) strips image references, centres the 72 cm mesh on the floor and applies [Crate](https://github.com/barnabyg/fierceRPG/blob/e752792/Scripts/Camp/Crate.py). Recorded bounds 72 × 35.68 × 30.50 cm. The lid and battens bear at **30 cm**. Preserve UVs on the backing and the board grain direction. [ImportCampProps](../../../Scripts/ImportCampProps.py) binds /Game/Camp/Crate to M_wooden_crate_01 using vertex tint and 1.65 colour gain. Compare Bucket, Hearth, Lantern, lantern glass and all three rubble meshes if rerunning the shared stage. Exclude them from the family.
- [VaultCamp](../../../Source/HollowVault/VaultCamp.cpp) places the visual mesh with collision disabled at (1030, −320, 0), yaw −13°, unit scale. Keep the separate BlockAll box centred at (1030, −320, 15) with half extents (35, 17, 15), same yaw. Leave the bucket at (974, −287, 0) and lantern base at (1045, −323, 30), including both guards, random lamp yaw and light 29 cm above its foot. Keep the game’s prompt logic and routes here.

## Input rights and transfer

[Input fingerprints](Inputs.csv) separate the two raw geometry files from nine imported map packages. Both cached scan files matched the game’s SHA-256 pins. Map hashes identify the exact game packages only. Independently pin original map bytes before claiming an editable library rebuild.

| Input | Author and source | Transfer decision |
| --- | --- | --- |
| Barrel timber | Rob Tuytel, [Medieval Wood](https://polyhaven.com/a/medieval_wood) | Use the CC0 texture set. |
| Barrel iron variation | Dario Barresi and Rico Cilliers, [Rock Face 03](https://polyhaven.com/a/rock_face_03) | Use the CC0 texture set. Recreate the tint and roughness recipe separately. |
| Crate geometry | James Ray Cock, [Wooden Crate 01](https://polyhaven.com/a/wooden_crate_01) | CC0 1k glTF and BIN. Exclude these if building a fresh procedural crate. |
| Crate maps | James Ray Cock, [Wooden Crate 01](https://polyhaven.com/a/wooden_crate_01), separate [map fetch](../../../Scripts/FetchCamp.ps1) | CC0 1k JPGs. A new unwrap may require replacement with the barrel wood. |

Each set uses Diffuse, nor_dx and arm. The [Poly Haven asset licence](https://polyhaven.com/license) permits modifying and sharing the assets in editable and commercial work without mandatory credit. Keep the credits above. Exclude website previews, reference imagery and third-party branding. See the [Vault](../../architecture.md#source-and-rights) and [Camp](../../camp.md#sources-and-rights) source records.

[Project terms](../../adventure.md#asset-audit) give no separate licence for original generators, edits, material graphs or derived game art. Limit reuse to owner-authorised work and recipients. Obtain authorisation before transferring project source or commercial distribution outside that scope. Otherwise replace those portions with independently authored construction and cleared maps. Keep Unreal binaries, engine assets and game screenshots out of standalone source. Rebuild derived content under applicable [Unreal terms](https://www.unrealengine.com/eula/unreal). Blender and Unreal are external tools. No rights to redistribute them are assumed.

## Repeat the control

Use a clean checkout of the control commit on Windows with [build prerequisites](../../../README.md), PowerShell 7, Unreal 5.9 and FFmpeg on PATH. From the repository root, prepare and launch for manual play with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Click into the window. Use WASD and mouse to pass the wagon, look down over the rail, turn quickly and walk back. Check both profiles, hoop contact, wheel clearance and uninterrupted movement. Continue through the arch. Approach the crate from both sides, check lamp contact and floor separation, talk to Runa with E, take and read the journal, collect the tonic and return down the aisle. Expect clear prompts and unchanged passage. Manual free play is separate from automation.

For matched takes after packaging, close the interactive game and run `pwsh -File ./Scripts/ReviewWayside.ps1 -Group All`. Use the [same ordered views](../../../Source/HollowVault/DeepReviewTest.cpp), with unchanged game daylight, fire and lamp, automatic exposure bias −1.7 and motion blur off. Fixed 60 Hz simulation, 1280 × 720, 60 consecutive samples per take at 30 fps. Maker set consists of WagonRun, WagonWheel, Stores and CrateLight. Keep WagonBack and StoresBack with reviewers. Use the entire track and both endpoints. These camera moves do not prove player reach or rapid turns.

### Performance protocol

Windows 11 26H2 build 26300.10251, Ryzen 5 7600, RTX 3090 driver 621.47, UE 5.9.0-61469031 Development, PowerShell 7.6.9, FFmpeg 9.1 and Blender 5.2.2 LTS available. The package ran offscreen at 2560 × 1440, D3D12 Epic 3, TAA 2, both scales 100%, dynamic resolution, VSync and cap off, dynamic GI and virtual shadows off, Nanite enabled. No recording or fixed timestep during profiling.

Use [ReviewVault](../../../Scripts/ReviewVault.ps1) functions with the [GPU reservation](../../../Scripts/Checks.ps1) for three rounds in this order. Each walk uses a fresh process with -ProfileVault. Market runs HollowVault.Market, Journey runs HollowVault.Camp with -Journey, Vault runs HollowVault.Camp without -Journey. Apply Get-ReviewTiming to Market and Journey. For Vault split HollowmereFrame 0/1/2 into Village, Descent and Climb and pool VaultFrame as Camp using Get-Timing with budget 16.67 ms. PeakMiB is reported local graphics memory, unavailable on Vault. Compare each segment in [all rounds](Results.csv) to p95 ≤ 16.67 ms. Retain p99, worst and individual budget misses even when p95 passes.


All **42 of 42** segment measurements passed. Percentiles, worst and peak below are the maxima across segments and rounds. Misses and frames are totals.

| Walk | p95 ms | p99 ms | Worst ms | >16.67 ms | Peak MiB | Frames |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Market | 10.40 | 11.18 | 30.09 | 35 | 1378.96 | 37646 |
| Journey | 11.86 | 12.54 | 27.46 | 15 | 1537.74 | 29337 |
| Vault | 11.33 | 12.00 | 33.67 | 12 | unavailable | 15356 |

Frames ≥20 ms recurred in all rounds. By cumulative sampled segment time, check Market Road at 8.6 s, Ridge at 14.8 s and Shop at 6.4 and 14.2 s. Journey showed spikes in Square at 22.3 s and Camp at 11.9 s. Vault Camp spiked at 8.5 s. These are pre-existing intervals. Timing alone cannot attribute them to an asset.

## What was visible

[Original SHA-256 manifest](Fingerprints.csv) covers the 38 Market, 48 Journey and 10 Vault stills, six encoded tracks, their two endpoints each and the 360-line camera record. The linked copies below are reduced previews. The full local pack is under Saved/Checks/Pilot302/Before in the control worktree. For ordinary stills use the timing scenarios without -ProfileVault. For Market and Journey add -UseFixedTimeStep -FPS=60 -JourneyViews, retaining -Journey only for Journey. Use -ReviewViews alone on Vault. For the six focused takes we used the Wayside order with only those six capture IDs active. The recorded FOV was 90° and the eyes were at z 455 cm outside and 155 cm in camp.

| View | Finding from endpoints and all-frame sheets |
| --- | --- |
| [Road](Road.jpg), [Cart](Cart.jpg) | The prominent cart is the log load. The cask wagon sits at the edge of the frame. Use these for context and sibling drift. |
| [WagonRun](WagonRun.mp4) | The wheel and grass draw attention first. Both casks emerge clearly above the rail. The pair remains visible throughout. The weakest useful view is the end of this approach. The iron facets and similar wood marks compete with the stave seams, and the taller rim crops out. |
| [WagonWheel](WagonWheel.mp4) | The camera pans down to the hardware. The load leaves the frame before the end. Exclude that interval from cask grading. |
| WagonBack · reserved | The nearer cask masks its partner. Use this return for the single silhouette, hoop contact and end rail. The deck joint and complete heads remain unproven in play. |
| [Hearth](Hearth.jpg), [Return](Return.jpg) | Fire and lantern dominate. The crate looks like a low stand under the lamp. |
| [Stores](Stores.mp4), [CrateLight](CrateLight.mp4) | The crate stays in frame. The bucket covers one corner. The light reveals lid boards on approach while the dark face merges with the shadow. |
| StoresBack · reserved | Weakest crate view. The lid stays legible but the end beneath the lantern nearly disappears into its cast shadow at closest range. Inspect side-to-floor contrast with the lamp in place. |

This is a visibility check on the control. Independent grading, normal-speed viewing, manual reach and fast turns remain for adoption. Withhold reverse media from makers through that review.

## Effort opened

| Account | Work on 17 December 2026 | Agent minutes, estimated | Machine elapsed | Purchases |
| --- | --- | ---: | ---: | ---: |
| Shared | Preserve strategy, verify control, run and document walks and captures | 5 | 18 min 7 s profiling, 5 min 4 s ordinary views, about 1 min 20 s focused survey | £0 |
| VIL-10C | Trace procedural finish, assembly, collision and visibility | 1 | Included above | £0 |
| VLT-04C | Verify scan pins, check map provenance, guards and visibility | 1 | Included above | £0 |

Agent work overlapped the machine runs. No human review time recorded. No new subscription. Service charges unknown. Keep later extraction, first build, variation, adoption, rework and maintenance separate for each design. No savings claimed.
