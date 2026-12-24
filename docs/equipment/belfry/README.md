# FOE-07 · clapper · #161 · 15 December 2026

[Combined decision and timing](../combined/README.md) · 15 December 2026. The trial record below preserves the evidence available before integration.

[Control and camera conditions](../README.md) · [Moving control](../Warden.mp4)

At 13:48, on 481f096, the archived packaged test fails during the stroke. At 358 the turquoise band repeats the casing and at 375 the dark stem and shoulder merge with the floor and leg. Require a distinct moving band and readable outline through recovery without taking focus from the eyes or floor pulse. Keep the first obscured peal and late approach for acceptance. Only the hand prop is in scope. The hanging bell is scenery. The figure is Q3, P3 and the equipment starts ungraded.

## Trial and reproduction

Codex · importance 4 · target Q4. Reuse the [study’s](../target.md) broad light and dark blocks at figure scale. The rejected trial of the [original source](../../../Scripts/Plate/Warden.py) used pale dye on Coal, a dark reveal and a muted amber stripe on Vigil, the eye material. Preserve the stud rhythm, brass lips, hand pivot and stroke depth. Only Clapper.uasset changed for the test. Both source and package were restored after review. [VaultBelfry](../../../Source/HollowVault/VaultBelfry.cpp) spawns the [figure](../../../Source/HollowVault/VaultBellWarden.cpp) beside the burial bell. No separate equipment pickup, portrait or practice placement.

To reproduce the rejected trial in an isolated checkout, change the final Coal stem dye from `a7532c` to `eed59c` in Warden.py. Replace the last Oxide band with `band(-67, 20, 20, 16, "Coal", "322735")` followed by `band(-67, 20.5, 20.5, 9, "Vigil", "97744a")` before the studs. Run `pwsh -File ./Scripts/Plate/Rebuild.ps1 Warden` twice at the root on Windows with Blender 5.2.2 and UE 5.9. This rebuilds the entire figure. After each invocation move the generated Content/Belfry/Warden back under the corresponding Saved/Warden-*/Content/Belfry directory and return Previous to Content/Belfry/Warden. Install only Clapper.uasset from the second project. The tracked materials remain in place.

For each empty project compare the Blender exports, then reload the imported assets, assert each slot’s path is /Game/Belfry/Warden/M_ followed by its slot name, and re-export with vertex colours. Compare like stages across runs using [unordered face counts](../../shop02/grain/README.md) keyed by material and sorted world position, UV and vertex colour corners. All eight meshes matched in both comparisons. Face counts were 5,456 for Clapper, 2,184 Bracer, 3,076 Canopy, 12,492 Carillon, 1,860 Hinge, 2,064 Knuckles, 6,080 Mourner and 10,968 Pedestal at each stage. The material manifest and nine source PNGs agreed byte for byte, covering dye, roughness and normal for Brass, Bronze and Oxide.

## Gameplay

Packaged HollowVault.RelicBelfry passed, including shelter behind the pier, the guarded prompt and encounter completion. No change to posing, collision, timing, sounds, HUD, effects, exposure or room lighting. Manual play, independent real-time playback and comparison with external encounter footage remain open. Combined timing belongs to the integration pass.

From the root in PowerShell 7 with the [Windows prerequisites](../../../README.md), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.RelicBelfry -Launch
```

[Make a character](../../routes.md#make-a-character) first.

Follow the route to the burial bell. Watch the first peal from behind the pier, move into the open and approach during recovery. Expect the eyes and widening floor ring to stay clear, the original teal band to remain visible in the lift and lose contrast near the floor and the bell prompt to stay guarded while the warden stands.

## Matched belfry pass

[Control motion](../Warden.mp4) · [trial motion](Warden.mp4) · [common camera track](../Warden.poses)

ReviewEquipment.ps1 Warden passed in the packaged trial on 481f096 with the clapper revision. All 480 camera samples agreed with the control under the [same settings](../README.md#capture-conditions). The trial includes the new first-person iron from #156 at screen right. It stays clear of the figure throughout. Judge the figure separately. The control does not isolate first impressions of the entire screen.

| Moment | Control | Trial | Player view |
| --- | --- | --- | --- |
| Open 358 | [Lift](Base358.jpg) | [Lift](View358.jpg) | The band reads cream under exposure, with most studs visible. The underside stays dark. |
| Pulse 375 | [Contact](Base375.jpg) | [Contact](View375.jpg) | A separate band sits low beside the leg. The wave passes behind the grip and spreads across the screen. |
| Recovery 432 | [Rest](Base432.jpg) | [Rest](View432.jpg) | The stem is easier to follow down from the hand. The stripe stays bright after the effect fades. |
| Moving approach 459 | [Near](Base459.jpg) | [Near](View459.jpg) | The left glove obscures part of the band. Watch the studs at this angle for shimmer. |
| Passing 479 | [Bell](Base479.jpg) | [Bell](View479.jpg) | The prop has left the frame. The hanging bell and near shoulder are clear. |

The pier fully obscures the figure during the first peal. Only the advancing edge of the effect is visible at right around 105. This is a check on occlusion and the floor effect. The close moving approach gives a second view of the prop.

## Cost

15 December, London time. Estimated active agent minutes were 1 for setup and the control, 1 for the design and placement, 1 for adapting the import audit, 0.5 for correcting a staging path between rebuilds and 2 for capture setup, evidence and review. One placement and no variant. Machine intervals overlap. Two exports and imports 13:48–13:50, audit about 90 seconds, package and first encounter 13:49–13:52, GPU capture and encoding 13:52–13:56. Shared concept costs are in the study. No recorded human production time, purchase or commitment. Service charges unknown.

## Blind decision

**Keep the original teal.** Carry forward Q3, P3 for the whole character. Assess the clapper provisionally at Q3, P3. It loses contrast near the feet, but the trial improved tracking at the cost of the figure and floor cue. This is a limit on using the eye material for moving trim. If revisited, try a lighter matte patina without the glow.

A fresh reviewer saw independently shuffled full frames and sampled both clips at 1 fps, increasing to 6 fps between 10.5 and 12.5 seconds. The original clip won. Eyes and chest led to the arm. The pale band in the trial made the swing easier to follow against the wall but looked like a second effect beside the floor ring. The reviewer chose the trial at 358, where the ring led to the clearer arc. The original won at 365 and 375 for the ring then eyes and cohesive teal, at 432 for the eyes and chest without the low distraction, and at 455 and 459 for the face and shoulders without a bright sliver behind the hand. Ties at 55 and 105 behind the pier and 466 and 479 near the shoulder. Allow another estimated minute for independent sampling and decision. The study’s broad contrast transferred to the lift alone. No higher grade claimed.
