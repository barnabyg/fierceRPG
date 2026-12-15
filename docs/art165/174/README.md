# Bryn in forge light

[Assessment history](../../asset-register.md#assessment-history)

[NPC-01 and SCN-02](../../asset-register.md) · [#174](https://github.com/barnabyg/fierceRPG/issues/174) · 15 December 2026

The [first conversation](BeforeBrynFirst.jpg) on 1f7ecb9 shows both eyes below a braided coronet and brass fillet. The [near approach](BeforeBrynNear.jpg) is weakest. The whites look almost luminous against the sockets and the flush joins both cheeks across the nose. The fingers rest on separate knees in the [reminder](BeforeBrynGreeting.jpg), with a deep crease at the thumb on screen right. The first greeting used to be overwritten by the reminder during the Smithy walk.

Aim for Q4. Keep the asymmetric brows, freckles and amber irises legible in a shaded face, from the talk prompt at roughly 1.7 m and a close approach at about 0.9 m horizontally. Reserve the counter side until after the trial. Preserve gaze, framing, hand contact, speech and station cues. Keep the existing art direction, texture dimensions and material count. [Programme budget](https://github.com/barnabyg/fierceRPG/issues/165) is p95 ≤16.67 ms per segment across three dedicated Epic runs at 1440p, checking tails and memory separately.

## Reproduce

Use [the rig prerequisites and source terms](../../runa-rig.md#authoring) and Blender 5.2.2. From the repository root run `pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn -Part Head`. Keep only Complexion, SkinNormal and Iris in Content/Bryn/Head plus the [fitted record](../../../Scripts/Humans/Fitted/Bryn.json). Two fresh exports and Unreal imports produced matching SHA-256 hashes on each exported PNG. Other packages rewritten by import were discarded. No geometry, UV, runtime, other character assets or shared outfit finishes changed.

[Bryn’s settings](../../../Scripts/Humans/Bryn.json) ease the flush, freckles and under-eye folds, deepen the irises and shade the whites. The optional eye control assumes the existing paired 1024 px atlas. A weaker painted glint still moves with the pupil. Check another face in its own lighting before reuse. Omission leaves all earlier settings intact.

## Play

From the repository root in PowerShell 7 with the [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
```

At the well approach Bryn between the forge and counter. Press E and watch the eyes and hands beside the text. Leave, step closer and turn from the counter side. Return and choose **Teach me**. Buy one ingot, talk again and use the anvil. Expect the instruction to change from the counter to the anvil and the sword to equip. Walk back towards the well and check the sign and fire.

For matched packaged views, follow [the station review](../169/README.md#packaged-comparison) and include `-BrynViews` alongside `-CaptureRoutes`. The additional [Smithy steps](../../../Source/HollowVault/SmithyTest.cpp) preserve the first greeting and check the close prompt after leaving. The normal visit and wide station frames are later visits. The camera approaches on foot. Absolute collision limits remain unmeasured.

## Packaged assessment

| Match | Observation |
| --- | --- |
| [First](BeforeBrynFirst.jpg) · [revised](NewBrynFirst.jpg) | Both pupils remain clear below the raised brows. The change from red cheeks to the nose is softer. The brow edges still look hard against the forehead. |
| [Close](BeforeBrynNear.jpg) · [revised](NewBrynNear.jpg) | The whites sit back into the sockets. The darker iris remains distinct, especially on the well side. There is still a narrow bright crescent below each pupil when Bryn looks up. |
| [Prompt](BeforeBryn.jpg) · [revised](NewBryn.jpg) and [reminder](BeforeBrynGreeting.jpg) · [revised](NewBrynGreeting.jpg) | Hands and text remain separate in the conversation. The visual difference is small at the prompt. The thumb crease remains. |
| [Station](BeforeSmithy.jpg) · [revised](NewSmithy.jpg) | The sign and fire frame the anvil. The face is mostly hidden at this angle and the anvil top still blends into the dark hearth edge. See [station work](../169/README.md). |

Prefer the revised close and first views. Hold NPC-01 and SCN-02 at Q3 each (5 P2). This is the maker’s assessment. See [shared references](../references.md) for comparison work. Independent motion grades, blind preference, human play, clean independent reproduction and combined timings remain separate [#165](https://github.com/barnabyg/fierceRPG/issues/165) gates.

Packaged Smithy and AnvilLesson passed, including declining, accepting, returning and following the ingot instruction. Only Smithy ran with graphics. No human play claimed. No separate working animation appeared. The [village](../../../Source/HollowVault/VaultVillageArt.cpp) stops its hammer rhythm on approach and Bryn remains seated. Silent captures cannot check the audible transition.


The first side captures showed the turn towards the gate. Repeat Smithy with `-JourneyViews -BrynViews` in place of `-CaptureRoutes` and use Clean-BrynSide.png. This [reserved angle](ReservedBrynSide.jpg) is HUD-free after one second at yaw 127.45°. Both hands meet the knees. The face turns towards the visitor and holds against the fire, though the far cheek falls into deep shade.

[Approach and first greeting](Motion.mp4) uses a separate Smithy pass with `-CastBryn=<fresh GUID>` in place of the capture flags, 60 simulation steps per second and 30 recorded frames per second. Across samples every ten frames, the prompt appears by 1 s and the conversation at 2 s. Both hands stay clear of the text. The 2.7 s excerpt ends before the reply. Samples cannot establish full-speed smoothness.

A second reviewer graded the revised stills Q3 before seeing the controls. Compared with the [Skyrim smithy conversation](https://cdn.mos.cms.futurecdn.net/cBDKoHMm4Muojpu7EuUFJ9.jpg), Bryn has a direct gaze and clear hands, but the straight fingers appear stiff beside the weight borne on the reference bench. The eye whites still stand out and the hair tips look faceted. Recheck those details in motion.

Approximate effort from 19:36 UTC · 2 agent minutes on setup and route coverage, 2 on the face, 2 on view checks, 1 on the failed side view and recovery, 2 on records. Machine time overlapped work, about 7 minutes for builds, imports and lint, 5 for captures and 2 waiting for the GPU. No repeat placement, human intervention, purchase or new licence. £0 new spend, service cost unknown.

## Fir behind the smithy · 15 December 2026

The blind comparison favoured the earlier greeting at e7c97ec. The brighter branches in [96d61dc](fir/BeforeBrynGreeting.jpg) covered the window beside Bryn. In the [revised greeting](fir/BrynGreeting.jpg) the panes and flower box are visible again. The face and hands keep their positions. At the [prompt](fir/Bryn.jpg) the lower crown sits behind the boards and the [anvil sign](fir/Smithy.jpg) remains clear.

Keep this [local placement](../../../Source/HollowVault/VaultVillageArt.cpp) for VIL-02 and SCN-02. At (−1950, 840, 290) cm, X and Y scale 0.40 limit the [widest fir](../166/README.md#provisions-clearance) to a 145 cm radius. Height, yaw, random draws and collision stay unchanged. The narrower trunk may leave a few centimetres of extra clearance inside its collision box. Check by walking up to it.

The [alley before](fir/BeforeStack.jpg) and [after](fir/Stack.jpg) show the trunk rooted in the grass beside the striped canopy. The tree is slender and some tips still look flat. On the [reverse before](fir/BeforeRowBack.jpg) the branches overlap most of the display. The [reverse after](fir/RowBack.jpg) shows the fruit and the path beyond. [Halvar](fir/Merchant.jpg) and the [trade prompt](fir/Scale.jpg) remain clear.

Packaged Smithy, Journey preview and Market preview passed. The 24 Journey and 19 Market camera records matched the controls. Images reduced to 1600 px wide. Use the launch command above, walk behind the smithy past the fruit stand, turn back and look for the trunk touching the ground. Speak to Bryn and check the window, then check the trade prompt at the bronze pan. Manual play, repeat blind review and combined timings remain open. No grade change.

Estimated effort for this follow-up was four agent minutes for review, placement and records. About five minutes packaging, eleven waiting for the GPU and three capturing both routes. No new spend or reimport.
