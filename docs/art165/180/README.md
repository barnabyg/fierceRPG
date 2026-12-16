# Runa in firelight

[Assessment history](../../asset-register.md#assessment-history)

[#180](https://github.com/barnabyg/fierceRPG/issues/180) · 15 December 2026 · Codex · [Register](../../asset-register.md#cast) NPC-02 and SCN-04 both I5 Q3 → Q4, 5 P2.

## Brief

On the [Journey greeting](../../journey-final/Runa.jpg) the screen-left eye recedes into a stripe of shadow beside the nose. The [approved design](../../runa-review.md) already defines the silhouette, guarded pose, freckles and bright green eyes. Preserve them. No new concept or external art. Test a local bounce from the shaded side of the seat. The iris and lid should separate even at low firelight, without making both cheeks equally bright or changing the greeting camera, the hearth, interaction or passage.

Check the prompt at about 1.5 m, the close portrait at about 1.1 m, the return to the aisle and the grip. Reserve the approach across the fire. Keep the existing entrance framing and the focus on the speaker as the conversation begins. Require three uncapped Journey runs at 2560 × 1440 Epic, 100% scale with each segment p95 ≤ 16.67 ms and no recurring new hitch under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

## Play

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Explorer -Launch
```

Complete Bryn’s lesson, descend the sun arch and pass between table and fire. Step up to Runa, face her and press E. Hold the greeting and the answer about the passage for eight seconds each. Watch both eyes between blinks and the shadow beside her nose as she nods. Escape should return the original view. Back away, circle the fire and face her again. Expect her gaze to follow, with the support under her wrapped arm intact and the prompt below it.

## Reproduction

The [Camp walk](../../../Source/HollowVault/CampTest.cpp) gained one optional 21-second take. The earlier speaker capture holds each dialogue page for 4.25 s, shorter than the 2π-second period of the [moving light](../../../Source/HollowVault/VaultCamp.cpp). The new capture follows the approach, waits seven seconds each on greeting and reply, then returns to the wide view. Normal Journey and speaker timings stay unchanged.

With FFmpeg on PATH, use `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Flicker` for the clip. For the second angle use `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Explorer -CaptureDialogue`. The former writes Saved/Checks/Flicker.mp4. The latter writes CampOblique.png and CampHands.png below Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows. Preserve the control before the second run.

Control on 1f7ecb9 plus capture support. For the trial add one diffuse point at (720, −270, 136) cm in the camp with intensity 145, radius 148 cm and linear colour (1, 0.68, 0.47). No cast shadows, specular or volumetric scattering on that point. No adjustment to exposure or the animated light. All inputs are tracked. The change belongs to the seat, with no edits to the rig, skin, camera or other speakers. No generated assets, reimport, UV change or second placement.

The first capture command rejected Flicker before the script and route change. The first packaged walk passed with the longer holds but the extra startup diagnostics in ReviewVault triggered a deferred command warning (43.63 ms for 19 commands). Repeat with the shorter cast settings for the comparison. No warning filter added.

## Evidence

Packaged Development on Windows, D3D12 Epic at 1280 × 720, 100%, fixed 60 Hz. We ran the packaged Camp scenario with `-Journey -CastFlicker=<GUID>` and Explorer with `-CaptureDialogue` separately under the GPU lock after each Explorer package. Both used the same Epic settings. FFmpeg encoded PNGs at 30 fps, H.264 CRF 19. The convenience command above encodes at CRF 23.

[Control](Control.mp4) · [Seat bounce](Seat.mp4). Compare the prompt at 2 s, greeting at 4.5 s, clue at 13.5 s and exit at 19.5 s. In samples every half-second the screen-left cheek retains shape through the darkest nose shadow. Both irises separate more clearly from their lids when open. The braid casts a sharp edge on the other cheek and the fingers still look smooth. The small aim mark crosses her chin on return.

| View | Screen-left eye | Screen-right eye | Shaded cheek |
| --- | ---: | ---: | ---: |
| Greeting | 66.5 → 73.1 | 106.4 → 108.9 | 91.3 → 102.4 |
| Mural clue | 66.9 → 73.5 | 107.1 → 109.6 | 91.5 → 102.6 |

Average eight-bit luma from FFmpeg signalstats on the original frames converted to yuv420p. Frames 90–279 and 315–504 inclusive cover 6.33 s each. The 24 × 16 eye crops start at (854, 200) and (904, 200). The 14 × 14 cheek crop starts at (856, 226). These sample the eye area, including blinks, lids and surrounding skin. The portrait moves slightly through the boxes. Blink phases differ. Treat the numbers as a check on where the light falls.

## Decision

- [Near control](ControlCampHands.jpg) and [trial](SeatCampHands.jpg). Looking down close to the seat, the shaded eye and mouth now separate from the hood. The injured arm stays supported. The fire still dominates the bottom right. This is Explorer’s nearest sample. The exact collision limit remains unverified.
- Reserved [oblique control](ControlCampOblique.jpg) and [trial](SeatCampOblique.jpg). Little change across the fire. The face is bright and small against the hood. Runa looks towards the player. The post remains a strong competing shape.
- The coordinator independently graded the greeting and hand view Q3 before comparison. Against the [Riverwood Trader gameplay reference](../references.md), the gaze and supporting fingers read clearly. Smooth skin on the cheek and upper hand and bright eye whites, particularly from above, still stand out.

Both Camp and Explorer passed in the packaged controls and trial, including prompt, reply, clue and camera restoration. All 630 logged positions, rotations and fields of view matched across takes. Hold NPC-02 and SCN-04 at Q3 P2 for review. Keep the trial for combined testing. The entrance sightline behind the table remains open. No human play or full-speed assessment claimed from frame sampling. Blind comparison and the three timing walks belong to the combined review. Capture timing cannot establish the cost of this extra light.

Estimated effort from 19:39 UTC · 2 agent minutes diagnosis and route, 1 placement, 1 capture rework, 3 visual review and records. Overlapping machine time about 5.5 minutes packaging, 7 minutes capturing including 2.3 for the discarded run, 2.5 queued for the GPU and 0.4 on source checks. No paid assets, new subscriptions, human intervention or repeat placements. Service cost unknown.
