# Reading the gloves in shadow

Use the [Windows prerequisites](../../README.md#play-on-windows) with Unreal Engine 5.9 and PowerShell 7. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

Follow [Bryn’s lesson](../camp.md#hollowmere-and-the-barrow) and descend through the sun arch. Press **R** by Runa’s fire. Walk towards the oak gate and tap **R** twice quickly. The hands should retrace the draw, with the right fingers still curled around the grip. Open the gate with **E**. Check the dark stone behind the left glove, then look up at the mural. Read all three marks and match **pine, sun, waves**. Beyond the seal, [guard against the hound](../guard-cues.md). Look for **Blocked** between the hands.

## Packaged comparison

The Windows Development builds used `e111d68` before and after changing only the gloves. Both runs used the same controls at a fixed 60 Hz and 90° field of view. The fire and dust can move. The [equipment](../equipment.md) practice fixture and the Progression walk both supply Sunbrand. The normal village route supplies the iron sword and uses the same gloves.

| 2560 × 1440 | Original | Revised | Greyscale detail, original above |
| --- | --- | --- | --- |
| Beside Runa | [Camp](CampBefore.jpg) | [Camp](Camp.jpg) | [Both hands](CampDetail.jpg) |
| Through the oak gate | [Chamber](ChamberBefore.jpg) | [Chamber](Chamber.jpg) | [Both hands](ChamberDetail.jpg) |

The camp comparison uses the packaged Inventory scenario with `-CaptureInventory`. The right fingertips previously disappeared into shadow below the thumb. Their rounded ends now catch the fire at the edges and retain grain across the pads. The left fingers spread a little farther towards the tips. The [stride](Stride.jpg) and [interrupted stow](Reversal.jpg) show the hands clearing the centre as they move. The reversal shows every other sample, roughly 0.17 s apart.

The chamber comparison uses packaged Progression with `-ResourceRoom -CaptureGuardian` and the [journey graphics settings](../journey-review/README.md). The little finger remains visible against the left stone. The three amber marks stay clear above the gloves. Check the interaction prompt at [720p](TurningStone720.jpg) and [1440p](TurningStone1440.jpg), then compare the keeper’s blocked hit at [720p](Guard720.jpg) and [1440p](Guard1440.jpg).

[Watch the seal lift](Seal.mp4) in a separate 1280 × 720 Progression take with `-CastSeal=<guid>` in place of `-CaptureGuardian`. The clip contains 242 frames at 30 fps, sampling every other simulation frame. At 7 s a warm light catches the right cuff and fingers as the player passes the jamb. The finger gaps remain visible, but some fold detail washes out. The sampled frames showed no clipping through the stone or interference with the prompts. Inventory passed at 1440p and Progression passed at both resolutions. These captures include screenshot readback. Use the combined pilot review for frame times.

## Art recipe

[Rebuild the equipment](../equipment.md#content-and-rights) to reproduce the gloves. The folds use a single surface with a shallow crease between two worn ridges. Vertex dye darkens the sides where fingers meet. A glove-only copy of the traveller’s dye keeps 6% of its textured base colour as emissive fill in deep shade. This keeps the existing roughness and grain without changing the room, traveller or equipment motion. The fingers remain fixed in their poses. The [glove colours](colours/README.md) dye the leather of the same meshes.
