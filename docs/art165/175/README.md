# NPC-07 · The reply at the Tollhouse

[Assessment history](../../asset-register.md#assessment-history)

[Conversation review #175](https://github.com/barnabyg/fierceRPG/issues/175) · [Art programme #165](https://github.com/barnabyg/fierceRPG/issues/165) · [Earlier exchanges](../../speaker-motion/README.md)

## Test in play

From the repository root on [Windows with UE 5.9, DX12 and C++ tools](../../../README.md#play-on-windows), run in PowerShell 7

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Dialogue -Launch
```

Approach Bryn by the well, press **E**, wait three seconds and ask for the lesson. Watch the palms on the knees. Leave with **Esc**. Talk to Halvar twice in Provisions and check that the bronze pan still offers trade. Complete the lesson, follow the sun arch and ask Runa how to open the passage. Watch the supporting fingers under the wrap. Solve the mural and visit Mara on the left in the Bell Cistern. Read the tally, approach from the side, ask where the names went, dismiss during the nod and talk again. Try once crouched and once standing against the counter.

Look for eye contact as the portrait settles, a reaction to the question, then a return to the original view and idle motion. Check both hands and the text at each transition. Halvar only offers Leave. A return visit can change his greeting.

## Scope and target · 15 December 2026

All six [production presets](../../../Scripts/Humans) use a seated rig. Standing describes the approaching player. The [conversation](../../dialogue.md) displays a complete line at once. There is no recorded speech or articulated lip track to time against. Check reactions at text changes. A standing NPC and voiced lip sync would need new content beyond this trial.

Use the packaged Development build at 1f7ecb9. The [earlier Tollhouse](../../deep-vault/Mara.mp4) suggests the most demanding turn from a side approach to a high portrait, with glasses over both eyes. Check Mara first. Keep Bryn and Runa as examples of reactions timed to each line. Reserve Halvar behind the counter. Check Edda and Tor before generalising to other presets. Aim for clear acknowledgment without a jump in the gaze, sliding hands or a change to the camera. This is a timing question on existing designs, so no new concept or surface purchase.

## Matched takes

Windows, DX12, 1280 × 720, Epic at 100%, HUD on. Each clip plays at 30 fps from 60 fixed simulation ticks per second. Check at normal speed before pausing. These are automated captures with screenshot stalls. Observations below use frame samples.

| Clip | Check |
| --- | --- |
| [Mara before](Before.mp4) | Side approach until the greeting at frame 67, then a 110° turn. The eyes settle behind the lenses. Watch frames 220–250 as the panel changes to the passenger roll. The chin dips while the eyes remain locked on the player. The fixed mouth makes the answer easy to miss. |
| [Bryn](Bryn.mp4) | From the well at frame 60 into the portrait at 180. The lesson changes between 277 and 290. The hands stay on the knees through the nod. The cap casts heavy shade. The original view is back by 445. |
| [Runa](Runa.mp4) | The mural answer appears between frames 264 and 272. The fingers remain curled around the wrap. Firelight leaves the eye on the viewer’s left hard to judge. Frames 60 and 445 have the same view. |
| [Halvar approach](Shop.mp4) and [held visit from #167](../167/rear/Visit.mp4) | The Shop clip stops at the talk prompt, frame 225. In the longer Market visit the hands rest on the knees at 7.5 and 8.5 seconds. The beard hides the lower lip. The player sees the whole counter again by 9.5 seconds and the trade prompt at 12.5 seconds. |

The [Riverwood Trader comparison](../references.md) gives a reference for the eyes against dark stock. Halvar’s pale backdrop separates his head clearly. A still cannot establish believable reaction timing.

## Trial

NPC-07 starts at provisional Q3, importance 5, goal Q4, score 5, P2. Prompt recognition, the change of attention and hand contact work. The fixed stare on Mara’s answer weakens the exchange. Try [Mara’s preset](../../../Scripts/Humans/Mara.json) with `ReplyYaw` at −6°. In [the existing pose code](../../../Source/HollowVault/VaultRuna.cpp), this lets the eyes move down and sideways just ahead of the nod. It also starts the periodic glance from the current line, so entering at a different world time no longer triggers a glance during her greeting. Keep the seated supports, tempo, blink, text, camera, lighting and route. Check the effect again when returning after the rite.

## Reproduction

Use the [speaker setup](../../speaker-presentation.md) and Blender 5.2. From the repository root run `pwsh -File ./Scripts/Humans/Rebuild.ps1 Mara -Part Presentation`. Two successive exports produced byte-identical [headers](../../../Source/HollowVault/Presentation/Mara.h). No mesh, material or import changed. No runtime code changed. The same control already serves Bryn, Runa and Halvar. Edda and Tor retain their own timing.

To repeat the Mara clip, use the [packaged cast settings](../../../Scripts/Game.ps1) for Mara with `-SpeakerExchanges` added to the game arguments. The [Tollhouse walk](../../../Source/HollowVault/PuzzleTest.cpp) then holds the reply and records 480 frames instead of the shorter standard take. The other captures use `-CaptureCast Speakers` and `-CaptureCast Shop`. FFmpeg encoded the takes at 30 fps, H.264 CRF 21. The footage measures neither frame cost nor input latency.

## Decision and outstanding checks

Keep [Mara’s revised reaction](Mara.mp4) at provisional Q3. Compare [original](Before.png) and [revised](Mara.png) at native size. Read left to right, frames 110, 220, 225, 228, 231 then 234, 237, 240, 245, 250. The first two match closely. At 225–231 the eyes dip ahead of the chin. By 237 she is looking back while the head is still low. The difference is subtle at play size. At 110, 230 and 250 both hands still sit on the knees. All 480 camera records match across takes, including the restored view. The fixed mouth and stiff fingers remain. Hold NPC-06 and SCN-05 at Q3 P3. Keep the existing scene grades for the smithy, shop and camp.

Packaged Dialogue and Tollhouse passed on both builds. Tollhouse includes leaving and talking again, with the repeated visit outside the clip. Camp and two Shop visits passed on the control. Source checks passed. No human play, independent grade, blind preference or continuous playback assessment here. Check the closest crouched approach, the late return and a fast interruption manually. Leave Q4 open for those checks, professional motion comparison and integrated timing. Require p95 ≤ 16.67 ms on every segment of three 1440p Epic runs, then inspect tails, spikes and graphics memory separately. The camera route alone cannot establish interaction cost.

Estimated active effort for NPC-07 was 10 minutes including 3 minutes shared setup, 2 minutes on the preset and rebuild, 3 minutes review and 2 minutes recording results. One control launch retried after the result log closed. The short Shop approach needed the existing Market clip for the actual conversation. Machine time overlapped active work, about 7 minutes for the cold package including compiler contention, 7 for controls and GPU waits and 3 for the incremental build and trial. Repeat export took seconds. No manual authoring, purchase or licence cost. £0 spent.
