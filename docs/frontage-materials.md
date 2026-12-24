# Shop and smithy materials

This is the #114 trial under [light overcast](daylight.md). The two buildings keep their original shapes, collision and textures. The material assignments and grain coordinates change on the shop shell and smithy shelter. The forge, embers, workstations, shop stock, glazing and other cottages keep their old finishes.

## Walk the frontage

Install the [Windows development prerequisites](../README.md#play-on-windows), including Unreal Engine 5.9 and PowerShell 7. From the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](routes.md#make-a-character) first.

Walk past the well and face **Provisions**. Look for fine mottling between the dark beams and grain running along the gable braces. Check that the sign remains readable and the door opens. Walk back across the square, turn under the anvil sign and step sideways by the first post. Look down at the iron band where it rests on the stone. Expect a cooler sheen on iron, softer reflections along the boards and a warm fire visible beyond. Complete Bryn’s lesson at the anvil.

## Packaged comparison

The pilot uses the [daylight build](journey-daylight/README.md) at 2560 × 1440, Epic, with the same cameras, renderer and exposure settling time. Both packaged adventure routes passed and the Camp walk reproduced all 16 baseline camera poses. The focused preview also recorded the four-second turn normally included in the second capture pass of `-ReviewJourney`.

| View | Daylight | Material pilot |
| --- | --- | --- |
| Shop | [Before](frontage-materials/ShopBefore.jpg) | [After](frontage-materials/Shop.jpg) |
| Smithy | [Before](journey-daylight/Clean-Smithy.jpg) | [After](frontage-materials/Smithy.jpg) |

In greyscale the pale plaster separates from the timber frame and darker roof edges. The shop gable hides most of the slate face from this angle. At full size the grain now follows the braces and the horizontal beam over the sign. The limewash looks cooler and less fractured than the adjacent cottages. The sky gap between the two gable timbers and the flat orange windows remain visible.

In the [four-second turn](frontage-materials/PostTurn.mp4) the upper band has a blue-grey highlight against the brown grain, while the band at the foot stays darker against the stone. The face and narrow side of the post remain distinct. The forge is still the strongest warm light. Repeating nail heads in the wood are visible at close range.

The turn starts from the smithy stop. It runs only when recording motion. The [separate performance procedure](journey-review/README.md#gameplay-and-timing) excludes recording. Use the combined pilot runs to assess frame cost.

## Rebuild the trial

The five `M_Frontage` materials reuse the [Vault maps](architecture.md) from Poly Haven. Each samples colour, tangent normal and packed occlusion and roughness at matching coordinates. These surfaces use scene lighting with no emissive fill. The roughness ranges below remap the full green channel range of 0–1. The textures may use a narrower part of that range.

| Surface | Scale and treatment | Roughness |
| --- | --- | --- |
| Timber | 1.85 m per repeat along the beam axis | 0.32–0.87 |
| Paint | Same wood scale with much less relief and stronger pigment | 0.20–0.61 |
| Limewash | Fine rock texture at 1.08 m per repeat under a pale wash | 0.69–0.98 |
| Slate | Rock grain at the original 1.32 m roof tile mapping | 0.16–0.71 |
| Iron | 0.60 m per repeat on the bands with shallow pitting and a cool metal tint | 0.09–0.47 |

With Blender 5.2 and Python 3.12 on PATH and the game closed, run the following from the repository root. Each command imports into a fresh scratch project. The first builds the shared materials used by the other two. These commands regenerate whole kits, so review unrelated binary changes before staging them.

```powershell
pwsh -File ./Scripts/Village/Build.ps1
pwsh -File ./Scripts/RebuildShop.ps1
pwsh -File ./Scripts/RebuildSmithy.ps1
```

## Shop windows and signs (#115)

For this follow-up, use the [same launch command and prerequisites](#walk-the-frontage). Sidestep in front of the windows to see past the ironwork. The jars and shelves should shift behind the panes as you move. Aim at the door and press **E**. Check the open view against the windows, walk in, use **E** at the bronze pan and select **Buy**. Check the offers, back out with **Esc** twice, leave and close the door. The prompts should stay clear and the door should swing freely. Walk towards the forge and check that the anvil remains easy to recognise.

| Packaged view | #114 materials | #115 glazing and wear |
| --- | --- | --- |
| Across the square | [Before](frontage-materials/Shop.jpg) | [After](frontage-materials/Glazing.jpg) |
| Open shop | [Before](frontage-materials/DoorwayBefore.jpg) | [After](frontage-materials/Doorway.jpg) |
| Projecting anvil | [Before](frontage-materials/Smithy.jpg) | [After](frontage-materials/Anvil.jpg) |

The Windows Development preview used the same [1440p Epic settings and poses](journey-review/README.md#reference-package) as #114, with #115 applied to `f44906d`. The shop lettering and anvil remain distinct in small greyscale views. At full size the chipped gold exposes the board colour. The grain is easiest to see on the red board. The first glazing trial reflected too much blue and hid the shelves. The revised tint leaves jars visible through the lower panes, with the same stocked room visible through the door. The lanterns still have flat orange faces and the gap in the gable remains.

The packaged Shop scenario passed two visits, checking the swing and prompts from both sides, Halvar’s greeting, the trade menu and exit. TradeBuy and Smithy passed too. The Camp preview reproduced all 16 poses. Use the [separate motion and timing passes](journey-review/README.md#reproduce-on-windows) on the combined build for the performance decision. Capture timings cannot establish the 16.67 ms budget.

The [shop and smithy rebuilds](#rebuild-the-trial) use the existing frontage materials. Only the shop creates an extra material, `M_Casement`. A single two-sided sheet sits 10 cm inside the outer plaster face. Each pane tilts by up to 1.1 cm over 31 cm. The vertex colour tints the glass and its green channel sets opacity. Surface lighting uses roughness 0.14. Keep the real shop behind the panes and the jars on the two cask lids beside each shutter. The hanging lanterns retain their original glow. Both boards use interrupted gold strips with chipped ends outside the lettering and anvil, over the existing wood grain.
