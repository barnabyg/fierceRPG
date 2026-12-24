# Beyond the mural · #131

From the repository root on Windows 11 x64, use PowerShell 7.2+, DX12, Unreal Engine 5.9 with Windows support and the [Visual Studio C++ toolchain](../../README.md#play-on-windows).

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

This cooks the game, tests the routes and starts a fresh visit. Follow Bryn's lesson, enter the sun arch, talk to Runa and set the stones to **pine, sun, waves**. Cross under the rising seal and circle the bell. Look for the grates just below the rim. Look over the collapsed stair opposite the seal for the bridge guard, then take the [ferry rooms](../story-route/README.md) to the bridge. After clearing the crossing, drop through the broken parapet near the far end. The south stair should bring you back to the Belfry side without jumping. On a second visit, take the lantern path through the forge and chapel and check that the door is barred from inside. The [route guide](../routes.md) covers the well, both quest orders and endings.

## Matched room survey

[Watch the 54 s survey](Deep.mp4) or open a pair below at full size. Each named link shows the original and the adjacent link shows the revision. The [27 camera poses](Poses.txt) give XYZ in cm, pitch, yaw, roll and horizontal field of view in degrees. The film spends two seconds moving from each pose, in table order.

![Original sightline from the bridge](Before-Bridge.jpg)
![Revised sightline from the bridge](Bridge.jpg)

| Film and area | Original → revised | What changed in the package |
| --- | --- | --- |
| 00:00 · Mural exit and Bell Cistern | [Cistern](Before-Cistern.jpg) → [after](Cistern.jpg)<br>[Seal](Before-Seal.jpg) → [after](Seal.jpg)<br>[Basin](Before-Basin.jpg) → [after](Basin.jpg) | Look for a ring of iron grates just below the walkway, chalk on the risers and damp patches following the spokes. The bronze bell and the small side lantern still mark the fork. Cool reflected light catches the dagger and leaves a dark background for the hound. |
| 00:06 · Collapsed Armoury | [Armoury](Before-Armoury.jpg) → [after](Armoury.jpg)<br>[Forge](Before-Forge.jpg) → [after](Forge.jpg) | The black strip around the hearth resolves into cracked courses, soot, bent iron and a bed of clinker. The mouth of the forge still burns very bright. The guard is now backed by stone instead of a white rectangle. |
| 00:10 · Root Chapel and overlook | [Chapel](Before-Chapel.jpg) → [after](Chapel.jpg)<br>[Roots](Before-Roots.jpg) → [after](Roots.jpg)<br>[Shrine](Before-Shrine.jpg) → [after](Shrine.jpg) | Roots split the rear wall and curl onto the ends of the steps. A backing stone closes a bright gap above the wisp. Its turquoise trail and the gold shrine have space against the moss. The landing still has a blind side behind the column. |
| 00:16 · Bridge of Names and ravine | [Bridge](Before-Bridge.jpg) → [after](Bridge.jpg)<br>[Names](Before-Names.jpg) → [after](Names.jpg)<br>[Ravine](Before-Ravine.jpg) → [after](Ravine.jpg)<br>[Overlook](Before-Overlook.jpg) → [after](Overlook.jpg) | The sun arch and the keeper can be distinguished across the span. Grazing light picks out the broken caps, recessed letters and stair edges. The view back through the cistern remains bright. The floor of the ravine stays dark, with light concentrated at the climb. |
| 00:24 · Burial arch, keeper and treasury | [Keeper](Before-Keeper.jpg) → [after](Keeper.jpg)<br>[Biers](Before-Biers.jpg) → [after](Biers.jpg)<br>[Treasury](Before-Treasury.jpg) → [after](Treasury.jpg)<br>[Gate](Before-Gate.jpg) → [after](Gate.jpg) | A cool edge around the keeper separates the shoulders from the warmer facing stones. The worn centre of the aisle continues between chipped courses to the double gate and branches left at the Namesake. The light change here is subtle at thumbnail size. |
| 00:32 · Tollhouse and Mara | [Fare](Before-Fare.jpg) → [after](Fare.jpg)<br>[Clerk](Before-Clerk.jpg) → [after](Clerk.jpg) | Oak panels with iron stiles ground the counter. Look for polished patches by the tally and a bound ledger to one side. Keeping the ornaments below the lip leaves the marks in view. |
| 00:36 · Registry, shaft and Edda | [Registry](Before-Registry.jpg) → [after](Registry.jpg)<br>[Niches](Before-Niches.jpg) → [after](Niches.jpg)<br>[Lift](Before-Lift.jpg) → [after](Lift.jpg) | Tablet recesses change depth along the wall. A broken surround and an empty space interrupt the sequence. New courses behind the lift give Edda a more distinct silhouette. |
| 00:42 · Flooded lock, ferry and Tor | [Lock](Before-Lock.jpg) → [after](Lock.jpg)<br>[Ferry](Before-Ferry.jpg) → [after](Ferry.jpg)<br>[Stern](Before-Stern.jpg) → [after](Stern.jpg) | Water stains run across the towpath walls and the hull. The mooring line and corroded boards sit low. The drier central planks lead to Tor. The crab is close to the edge of the establishing view, so check its attack from the player position below. |
| 00:48 · Mourning Belfry | [Belfry](Before-Belfry.jpg) → [after](Belfry.jpg)<br>[Rope](Before-Rope.jpg) → [after](Rope.jpg)<br>[Return](Before-Return.jpg) → [after](Return.jpg) | Look for the timber cradle, narrow memorial surrounds and closely fitted flags beneath the bell. The brightest edges are still on the Warden. The return aisle is deliberately darker than the bell end. |

The original atmosphere began whitening the scene at 25 m. In the underground passage its start now recedes smoothly to 120 m, in either direction, with the same blend on the freight side. The village retains its original depth setting. Separate backing stones close light leaks over the chapel entrance, above the western arch and below the landings. No renderer preset change.

The [survey](../../Source/HollowVault/DeepReviewTest.cpp) moves a camera through a fresh packaged adventure with the HUD hidden. The player remains at the start, so the encounter state can differ from the player walks below. The stills use 2560 × 1440 and 90° horizontal FOV. The camera holds six seconds after the first cut from daylight and one second at later cuts. One second initially left the first room underexposed. Stills and film use a fixed 60 Hz simulation with audio off. Film records alternate frames at 1280 × 720 for 30 fps playback.

## Checks with player controls

The packaged **RouteDirect** and **RouteChapel** walks both passed through the treasury and back to the well. **Belfry** and **RelicBelfry** also passed, covering ferry first and relic first, the incomplete leads, the rite, the restored greeting and the family ending. **Camp**, **Puzzle**, **Cistern**, **Hound**, **Sentinel**, **Chapel**, **Guardian**, **Treasury**, **Tollhouse**, **Registry**, **Ferry**, **Crab** and **GuardCues** passed separately. The room survey runs independently of these tests.

The first recovery walk fell correctly but stopped near X 5240. A side wall from the Belfry crossed the exit and the old treads ran under its landing. The upper rail now ends short of the opening and 25 steps meet the landing. **RouteDirect** drops through the gap, walks up, returns down and climbs back out before resuming the journey. The decorative meshes have collision disabled.

### HUD and changing states

These 1280 × 720 views come from the packaged player walks, including combat, dialogue and opening mechanisms. The room cameras above cannot establish whether the interactions actually work.

| Location | Visible checks |
| --- | --- |
| Mural | The [lifting stone](Play-Lifting.jpg) opens a [clear path](Play-Passage.jpg) under the seal. The far opening beyond the hound still catches bright haze. |
| Armoury | The [sentinel's guard](Play-SentinelGuard.jpg) stands out from the forge, with room to read [recovery](Play-SentinelRecovery.jpg). The opened rack supplies the [axe](Play-AxeReady.jpg). |
| Chapel | Follow the [wisp](Play-WispFlight.jpg) past the new roots. The [shrine](Play-RootApse.jpg) and [bar prompt](Play-ChapelBar.jpg) stay distinct. |
| Direct crossing, [since collapsed](../story-route/README.md) | Compare the [hound](Play-BridgeHound.jpg), [cleared deck](Play-Bridge.jpg), [barred shortcut](Play-BarOutside.jpg) and [recovery climb](Play-Recovery.jpg). The bottom of the stair has lower contrast than the landing. |
| Chapel crossing | On the [overlook](Play-Overlook.jpg), both enemies are visible above the lowered shield. The [wisp](Play-BridgeWisp.jpg) and [sentinel](Play-BridgeSentinel.jpg) separate as they close. |
| Burial | The [keeper](Play-Awake.jpg) advances from the eclipse. The [raised hands](Play-Warning.jpg) and [open treasury](Play-Released.jpg) stay visible. |
| Registry | Compare the [shadow](Play-InkShadow.jpg) and [landing](Play-InkLanding.jpg). The [tablet text prompt](Play-RegistryTablets.jpg), [lift control](Play-RegistryBrake.jpg) and [Edda](Play-RegistryEdda.jpg) remain accessible. |
| Lock and ferry | Compare [high water](Play-FerryHigh.jpg) with [low water](Play-FerryLow.jpg) from the bank. The [lower towpath](Play-FerryTowpath.jpg) opens to the [wreck](Play-FerryWreck.jpg) and [passenger roll](Play-FerryRoll.jpg). The [crab's shell](Play-CrabRaised.jpg) reads differently from the [exposed flank](Play-CrabFlank.jpg). |
| Belfry | The [Warden](Play-BelfryWarden.jpg) stands against the rear tablets. From cover the [pulse](Play-BelfryPulse.jpg) is visible either side of the pillar. Return to [Mara's counter](Play-BelfryMara.jpg) after tolling the bell. |

The first high-water attempt showed only the gate. Moving the capture back onto the bank made the falling water and opening gate visible together. The revised **Ferry** test passed after recooking, including the reset and repeat crossing. The optional Armoury recording initially ran with audio disabled, so the mixer refused recording. Its rerun with audio enabled passed.

### Seated speakers

| Speaker | Original | Revised | Motion |
| --- | --- | --- | --- |
| Mara | [Restored greeting](Before-Mara.jpg) | [Restored greeting](Play-BelfryGreeting.jpg) | [First visit](Mara.mp4) |
| Edda | [Offer](Before-Edda.jpg) | [Offer](Play-Edda.jpg) | [Rite](Edda.mp4) |
| Tor | [Greeting](Before-Tor.jpg) | [Greeting](Play-Tor.jpg) | [Crossing](Tor.mp4) |

The portraits match the exchange and scene state. Mara's target moved up 2 cm and her field of view widened from 63° to 68°, leaving room for the cap above the spectacles. Tor's target moved up 1 cm and his field widened from 69° to 72°. Reduced amber light leaves his eyes visible beneath the brim. Edda retains her framing. Cooler reflected light separates her plaits and brass band from the recess. Tor's face remains markedly warmer than Edda's.

Review used sampled frames, including the ends of all 27 tracking shots. The reverse burial shot finishes very close to the keeper's cloak. Normal-speed human review for shimmer, light changes, clipping and hand contact is still outstanding, as is an uncoached player visit.

## Frame times

On 13 December 2026 the reference PC ran Windows 11, Ryzen 5 7600, RTX 3090 (621.47) and the UE 5.9.0 Development package. Both versions used offscreen DX12, 2560 × 1440, Epic, 100% primary and secondary scales, TAA, conventional shadows and Nanite enabled. Dynamic GI, dynamic resolution, VSync and the frame cap were off. Timing kept audio on. Capture and timing were separate.

The baseline build is `bbb8571` with survey instrumentation only. The revised package adds the #131 vault work to that base, before integration with #130. The revision also checks the timing viewport and resets the recorder for each film shot. Camera paths are unchanged. Each package rendered all 27 stills before timing. The same GPU ran the original three times and then the revision three times serially, without another game, capture, cook or build scheduled.

[Original runs](Before.csv) · [Revised runs](After.csv) · [Excluded series](Contention.csv)

Each row in the CSVs reports one area's consecutive wall-clock game frames in one run, including nearest-rank p95 and p99, the slowest interval, counts over 16.67 and 50 ms and the peak sampled local graphics memory in MiB. The time window covers the two-second movement in each shot. Camera cuts, settling, startup and display presentation are outside the measurement. Only the camera moves through the route. These timings exclude active encounters, water level changes and traversal by the player.

An earlier baseline coincided with another build. Two Tollhouse spikes (63.06 and 97.66 ms) coincided with audio buffer underruns during the second and third walks. The [excluded series](Contention.csv) is retained for diagnosis. The complete baseline was repeated on a reserved host. Timing correlation alone cannot identify the cause.

**All 27 revised area measurements passed p95 ≤ 16.67 ms.** Every area cost more at p95. The largest increase in the maximum p95 was 0.88 ms in the Registry. Bridge p99 rose by 1.11 ms, with the slowest frame rising from 12.33 to 13.79 ms. Neither reserved series recorded a frame over budget. The table takes maxima across the three walks except for the over-budget column, which sums counts.

| Area | p95 before → after, ms | p99, ms | Worst, ms | Over budget | Peak MiB |
| --- | ---: | ---: | ---: | ---: | ---: |
| Cistern | 9.41 → 9.76 | 9.87 → 10.50 | 11.25 → 11.72 | 0 → 0 | 1334.6 → 1328.0 |
| Armoury | 7.18 → 7.65 | 7.46 → 8.01 | 7.96 → 9.08 | 0 → 0 | 1268.0 → 1267.7 |
| Chapel | 7.35 → 8.00 | 7.63 → 8.25 | 8.43 → 8.86 | 0 → 0 | 1267.5 → 1267.0 |
| Bridge | 9.45 → 9.99 | 10.99 → 12.10 | 12.33 → 13.79 | 0 → 0 | 1332.6 → 1333.1 |
| Burial | 10.14 → 10.91 | 10.61 → 11.39 | 14.44 → 12.62 | 0 → 0 | 1439.3 → 1433.5 |
| Tollhouse | 9.71 → 10.33 | 10.29 → 10.87 | 12.41 → 12.81 | 0 → 0 | 1481.3 → 1480.9 |
| Registry | 8.55 → 9.43 | 9.07 → 9.88 | 9.41 → 10.65 | 0 → 0 | 1368.9 → 1368.5 |
| Ferry | 7.17 → 7.82 | 7.60 → 8.23 | 9.79 → 9.08 | 0 → 0 | 1343.3 → 1342.9 |
| Belfry | 7.55 → 8.16 | 7.96 → 8.52 | 8.60 → 9.21 | 0 → 0 | 1299.0 → 1298.6 |

## Rebuild and repeat

For art generation add Blender 5.2.2 with bundled NumPy, clang-format 22.1.3 and Unreal's Python Script and Editor Scripting Utilities plugins. Close the game and editor. In a clean checkout from the repository root run these commands in order, then package with the launch command above.

```powershell
pwsh -File ./Scripts/RebuildDeep.ps1
pwsh -File ./Scripts/Humans/Rebuild.ps1 Mara -Part Presentation
pwsh -File ./Scripts/Humans/Rebuild.ps1 Tor -Part Presentation
```

[CarveDeep](../../Scripts/CarveDeep.py) uses the vault kit in centimetres, seed 131 and two original 512 × 512 decals for scuffs and mineral lines. [ImportDeep](../../Scripts/ImportDeep.py) applies the existing finishes. [VaultDeep](../../Source/HollowVault/VaultDeep.cpp) places the ten carvings, local fill and deposits. Keep the span's visual treads aligned with [the walkable steps](../../Source/HollowVault/VaultRoutes.cpp). Mara and Tor use the [existing presentation generator](../../Scripts/Humans/Rebuild.ps1).

The new cuts and procedural textures are original project art under the [existing asset terms](../adventure.md#asset-audit). No new third-party source files. Reused materials and characters retain the [vault kit](../architecture.md#source-and-rights), [camp](../camp.md#sources-and-rights) and [rig](../runa-rig.md#source-and-rights) credits, including the Poly Haven and MakeHuman CC0 sources.

After closing the packaged game, use the following from the same root. The film needs FFmpeg with libx264 on PATH or a path to the executable via `-FFmpeg`. Keep the GPU free for `Time`. Results go to `Saved/Checks/Deep`.

```powershell
pwsh -File ./Scripts/ReviewDeep.ps1 Views
pwsh -File ./Scripts/ReviewDeep.ps1 Motion
pwsh -File ./Scripts/ReviewDeep.ps1 Time
```

### Scratch verification

A fresh export of the staged source and assets started without `Content/Deep`. The rebuild produced all 14 new Unreal packages. Mara's and Tor's regenerated presentation headers and fitted definitions matched their staged files. A fresh Windows cook passed both route walks and reproduced all 27 logged camera poses. The greyscale sheets compare original, revised and scratch package from left to right. The bell rim, chapel backing, bridge stair, tablet recesses and bell floor agree visually between the last two columns.

[Seal to bridge](Rebuilt0.jpg) · [Span to counter](Rebuilt1.jpg) · [Registry to Belfry](Rebuilt2.jpg)

The final test-only change to the high and low water viewpoints came after that clean cook. Repeat both routes and the [original pilot views](../journey-pilot/README.md) after combining the village and vault changes. The measurements here isolate the vault revision.
