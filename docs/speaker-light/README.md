# Bryn and Runa at conversation distance

[Watch both exchanges at 720p](Exchanges.mp4) · [Check the cameras](Poses.txt)

## Play the two conversations

Use the [Windows prerequisites](../../README.md#play-on-windows) with PowerShell 7.2+, Unreal Engine 5.9, the C++ toolchain and a DX12 GPU. Run this command from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk past the well towards the forge. Wait for **Talk to Bryn the blacksmith**, press **E** and choose **Teach me**. Look for both hands on the knees throughout the lesson. The headband should remain clear of the top edge and the coat clear of the text. Press **Esc**, buy one ingot at the counter and forge the sword. Open the sun arch and descend to the fire. Talk to Runa and ask how to open the passage. Her fingers should stay around the wrap, with a visible gap between the braid and the reply panel. Close the conversation and check that the original view returns.

## Packaged comparisons

Both 720p takes used the same walk, input sequence and frame numbers on Windows Development, DX12, Epic, 100% screen percentage. The first used the art at `efa262a`. The other two columns show the changes for #125. Open the 1440p frames at full size to inspect the braid and wrist seams.

| Stop | Original 720p | Revised 720p | Revised 1440p |
| --- | --- | --- | --- |
| Bryn approach | [Approach](Before-Bryn-Approach.jpg) | [Approach](720-Bryn-Approach.jpg) | [Approach](1440-Bryn-Approach.jpg) |
| Bryn greeting | [Greeting](Before-Bryn-Greeting.jpg) | [Greeting](720-Bryn-Greeting.jpg) | [Greeting](1440-Bryn-Greeting.jpg) |
| Bryn reply | [Reply](Before-Bryn-Reply.jpg) | [Reply](720-Bryn-Reply.jpg) | [Reply](1440-Bryn-Reply.jpg) |
| Runa approach | [Approach](Before-Runa-Approach.jpg) | [Approach](720-Runa-Approach.jpg) | [Approach](1440-Runa-Approach.jpg) |
| Runa greeting | [Greeting](Before-Runa-Greeting.jpg) | [Greeting](720-Runa-Greeting.jpg) | [Greeting](1440-Runa-Greeting.jpg) |
| Runa reply | [Reply](Before-Runa-Reply.jpg) | [Reply](720-Runa-Reply.jpg) | [Reply](1440-Runa-Reply.jpg) |

Bryn’s original view cut off the hand nearest the forge at the cuff. The lens moves 23 cm away, aims 10 cm lower and opens from 61° to 67°. The closer-fitting shoulders reduce the spread of the padded sleeves. The rougher skin and muted wool soften the highlights across the nose and knuckles. The warmer hair tint keeps the coils readable above the metal band.

Runa keeps the original camera and supporting grip. A rougher braid, softer weave and less reflective clasp reduce the glare from the fire. The darker hand tint separates the fingers from the lit linen. Both speakers keep their existing catchlights, eyelids, seated pose and animation.

## Checks and limits

Both packaged routes and both revised Camp recordings passed without warnings. All 960 camera records matched between 720p and 1440p. The fingers stay clear of the frame and text in the sampled greetings and answers. At 1440p the base of Bryn’s thumb on the right of the frame has a sharp crease. Runa’s hood still casts a deep shadow across one cheek, but both catchlights and the freckles below the eyes remain visible. The separate [journey preview](../journey-review/README.md) reached the Waves prompt and returned to the square. Compared with the [previous camp review](../camp-light/Poses.txt), only BrynGreeting changed among the 18 recorded views. This comparison predates the additional inspection stops and scenery from #121 and #124.

The original 720p capture reported a slow startup command (81.04 ms) before the walk. The Camp scenario completed and both 480-frame sequences were present. The capture harness flagged that warning. Use the combined 1440p Epic journey review for p95 frame times. Fixed-step recordings include screenshot stalls and cannot establish performance.

## Repeat the recording

For captures only, put FFmpeg with libx264 on PATH or pass `-FFmpeg` with its executable path. Use `Speakers` for 720p or `Speakers1440` for 1440p. Save the clips before repeating at the other size.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Speakers
```

The Camp walk records two continuous 16-second takes, each with 480 frames at 30 fps, under `Saved/Checks/Bryn.mp4` and `Saved/Checks/Runa.mp4`. The capture samples alternate frames from a fixed 60 Hz simulation. It holds each response for at least four seconds. Frame 80 shows the prompt, 180 the greeting, 350 the answer and 479 the restored view. The combined clip cuts from Bryn to Runa at 16 seconds, omitting the trip between them.
