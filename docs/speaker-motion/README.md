# Speaker reactions and the well

[Watch Bryn and Runa](Exchanges.mp4) · [Earlier exchanges](../speaker-light/Exchanges.mp4) · [Camera records](Poses.txt)

## Play the route

Use Windows with PowerShell 7.2+, Unreal Engine 5.9, the [C++ build tools](../../README.md#play-on-windows) and a DX12 GPU. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Circle the well. Watch the suspended pail against a post for a few seconds. Approach the well and aim at the pail, then the rim. Both should show **Bring the Namesake** within reach. The swing should stay inside the ring and the return path should remain open.

At the smithy press **E**, wait for a blink and choose **Teach me**. Watch the eyes move just ahead of the nod. Both palms should stay on the knees. Press **Esc**, buy an ingot at the counter and forge the sword. Go through the sun arch to the campfire. Ask Runa how to open the passage. Check that the fingers stay under the wrap through a full breath. Leave and reopen the conversation quickly. The gaze should settle without a sudden change in posture.

## Packaged Windows comparison

The Ryzen 5 7600 and RTX 3090 reference PC ran the Windows Development package. The 720p takes each run 16 seconds at 30 fps. They use Epic, DX12 and 100% screen percentage. All eight sampled camera records match the [previous capture](../speaker-light/Poses.txt), including both restored views. The 1440p inspection walk uses the [journey settings](../journey-review/README.md). The stills use the #126 changes over `3cb9dda`, before restoring bucket targeting and isolating glance smoothing to the two presets. The linked film was recaptured on the [combined rollout](../journey-final/README.md) at `adf06fe` with both fixes. The eight camera samples match.

| View | Earlier | Revised |
| --- | --- | --- |
| Bryn, frame 180 | [Greeting](../speaker-light/720-Bryn-Greeting.jpg) | [Greeting](Bryn0180.jpg) |
| Bryn, frame 350 | [Answer](../speaker-light/720-Bryn-Reply.jpg) | [Answer](Bryn0350.jpg) |
| Runa, frame 180 | [Greeting](../speaker-light/720-Runa-Greeting.jpg) | [Greeting](Runa0180.jpg) |
| Runa, frame 350 | [Answer](../speaker-light/720-Runa-Reply.jpg) | [Answer](Runa0350.jpg) |
| Bryn’s left thumb, 1440p | [Knee contact](../speaker-light/1440-Bryn-Greeting.jpg) | [Knee contact](BrynGreeting.jpg) |
| Well, 1440p | [Fixed bucket](../square/AfterRunoff.jpg) | [Suspended bucket](Runoff.jpg) |

At 5.2 s Bryn blinks with both eyes together. Around 9.5–10 s the eyes move down and aside and the chin follows. There is still a crease beside the left thumb on the right of the frame. The sharp triangle crossing the thumb has gone. The fingertips remain on the knees. At 16 s the recording cuts to Runa. Look for a blink near 21.3 s, the nod around 25 s and the supporting grip rising and falling with the bandage. The eyelids reopen together. The seat and hands show no sudden shift in the sampled frames. These are timed frame observations. A human playback check remains useful for judging subtle motion.

Keep the pail trial. The [view from the road](Square.jpg) leaves a clear sightline to the forge and arch. The line and pail swing from the spindle by at most 2.5°, about 3 cm either way at the pail’s centre. At that scale the movement is easier to see from beside the well. The blue water surface moves with the pail.

## Validation and rebuild

The initial Camp loop and both adventure routes passed but the added Camp check lost the prompt when targeting the bucket. Restoring visibility queries on the bucket fixed it. The pawn still collides only with the stationary well. The final Windows package passed Camp (including both targets and the circuit of the well), Dialogue, RouteDirect and RouteChapel, covering the Namesake handover. The two fixed-step captures include screenshot stalls. See the [combined pilot](../journey-pilot/README.md) for the finished route and separate frame times.

For the motion capture, use FFmpeg with libx264 on PATH and run `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Speakers -JourneyPreview`. Keep the two 480-frame takes in order. Inspect the greeting and reply at frames 180 and 350 and the restored view at 479.

With Blender 5.2 and Python 3.12 available in a scratch checkout, run `pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn -Part Hands`. The optional `pose.thumb_web` is the centre in Blender centimetres of a 3.8 cm smoothing region on the left hand. This uses the same smoothing as Runa’s supporting hand. Preserve the existing hand textures and materials. Rebuild each speaker’s [presentation](../speaker-presentation.md) after editing `motion.ReplyYaw`. Run `pwsh -File ./Scripts/Village/Build.ps1` and retain `Well.uasset` and `WellBucket.uasset` together. Both use existing village materials.
