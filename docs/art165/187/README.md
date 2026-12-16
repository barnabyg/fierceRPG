# Reading the mark under the crosshair

[Assessment history](../../asset-register.md#assessment-history)

[UI-01 · #187](https://github.com/barnabyg/fierceRPG/issues/187) · 15 December 2026 · Codex · Importance 5 × one grade remaining = 5 · Q3 P2, goal Q4

## Where the plate fails

In the [packaged control](../181/TurningStone.jpg) the key and name are easy to read. The player still has to move to see the lower rays of the Sun. At 1280 × 720 the dark backing starts at y = 410 and covers the bottom of the disc. The Sun ends near y = 473. Require the full mark and its pointer to remain visible while the label is up. Reserve the side view before the final turn and watch the transition from Sun to Waves.

The earlier Art165Base road, lesson, materials counter and Bryn and Runa greetings show light text against dark panels even across sky and flame. Keep the existing colours, scale and key shapes. [Skyrim village conversation](https://images.launchbox-app.com/2ce6ecf7-571a-40e0-b651-6add6e78a608.jpg) and [interior Talk prompt](https://images.nexusmods.com/mod-headers/1704/23446.jpg) are leads for comparing speech over daylight and candlelight. Search descriptions only. The second is from a mod page. Direct professional comparison at matched distance remains open. No design study or new resources needed for a placement correction.

## Change and reuse

[VaultHUD.cpp](../../../Source/HollowVault/VaultHUD.cpp) gives all three turning stones the existing speaker position, 80% down the screen instead of 57%. At 720p that puts the top at y = 576, with 25 px between the bottom and the controls row. This follows the focused actor through all four marks and the solved state. No new draw, trace, content import, trigger or text. Keep ordinary pickups near the reticle. The lower position takes a longer glance and needs another overlap check for longer labels or different layouts.

## Play

From the repository root with the [Windows prerequisites](../../../README.md#play-on-windows) in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Puzzle -Launch
```

Read the road objective, talk to Bryn by the forge and follow the [route to Runa](../../camp.md#hollowmere-and-the-barrow). Check each reply without moving the camera. Beyond the gate face the right Sun before touching it. All rays should show above the E prompt. Use E once on the left, three times in the middle and once on the right. Expect Pine, Sun, Waves and an open passage. Check the bars when hurt at the keeper and the pickup prompt on Namesake in the treasury.


## Packaged checks

Windows Development, D3D12 Epic at 2560 × 1440, 100% scale. The stills below are reduced to the standard 1280 × 720 launch size unless marked native. Use the existing [Invoke-Walk](../../../Scripts/ReviewVault.ps1) with fixed 60 Hz, sound off and one capture flag at a time.

- **Puzzle** with `-CapturePuzzle` on e5c7339 plus the HUD change. In the [first trial](Trial.jpg) all eight rays are clear. The plate sits on the plinth. The [reserved angle](TrialSide.jpg) loses the prompt as the aim moves to the seal, just as in the [control](../181/StoneSeal.jpg). The [level notice](Lifting.jpg) overlaps the mural after solving. Dust covers the ferry, but the way through remains visible. The coordinator independently graded the near still Q3 and found the prompt readable against the patterned plinth.
- **Smithy** with `-CaptureRoutes`. The [objective](RoadControls.jpg) and controls read over the sky and dark verge. The [metal counter](Materials.jpg) keeps its sign, [Bryn’s first greeting](BrynGreeting.jpg) fits four lines and both replies clear her hands. The [ingot instruction](LessonObjective.jpg) and E label are distinct beside the forge. [Runa](Runa.jpg) at 4.5 s in the existing [firelight capture](../180/Seat.mp4) shows three choices and an uninterrupted view of the bandage. This last image reuses #180. The speaker layout is unchanged.
- **Treasury** with `-TreasuryRoom -CaptureTreasury`. The [pickup](Namesake.jpg) sits just below the bright relic. The letters remain visible against the shelf. The original near-reticle position still works here.
- **Guardian** with `-CaptureGuardian`. The [keeper’s 45/90](Recoil.jpg) remains clear of the damage message. At [closest block](Guard.jpg) the hands cross the bottom of the screen. Blocked fits between them and the tiny red health sliver is backed by a readable 4/100. These frames predate the hand refinement. Compare [its block](../184/Guard.jpg).
- **Motion** on e5c7339 plus this change. [Control](../181/Seal.mp4) and [trial](Seal.mp4) at native 1280 × 720, 30 fps, 242 frames. Recreate with FFmpeg installed and `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Seal`. Half-second samples show the label leaving when the aim moves to the ferry and returning for the [oblique interaction](Oblique.jpg) at 2.5 seconds. All eight rays remain visible over the plate. Samples cannot establish continuous stability.

### Restored drum

Rebuilt on 98eb909 with the [restored geometry](../181/README.md#close-view-correction). Compare the [normal approach](Chamber.jpg), [interaction](TurningStone.jpg) and [side](StoneSeal.jpg) against [chamber](../181/RestoredChamber.jpg), [Sun](../181/RestoredTurningStone.jpg) and [side control](../181/RestoredStoneSeal.jpg). Check the [native 1440p capture](Native.jpg) at 100%. The label clears the bevel and the Sun. The side stays very dark.

Packaged Puzzle passed headless and rendered on both versions, including repeated use, wrong combination, lift, crossing, return and single award. Smithy, Treasury, Guardian and the moving Puzzle take passed rendered on the first build. The confirmation build used separate archive and log directories to allow overlap. No generated art changes. Rebuild from the tracked C++ and content using the launch command above.

Hold UI-01, VLT-06 and SCN-04 at Q3 P2. Keep the placement pending a check of the longer glance down during quick turns. The shortlist stays unchanged. No human play, collision-limit survey, independent full-speed review or unusual aspect ratio check here. Blind preference and integrated Journey timing remain with [#165](https://github.com/barnabyg/fierceRPG/issues/165). Require three serial uncapped 1440p Epic walks with each segment p95 ≤ 16.67 ms, checking tails, spikes and peak memory separately from captures.

Estimated active agent minutes including overlap with waits. Setup and control review 1, trial 0.3, additional placement checks 0.6, capture preparation 1.2, review and documentation 3, repeat after the drum change 0.7. No rejected design or geometry rework. Machine minutes approximately 3.6 first package and 5.6 second including build locks. GPU queue 0.8, first captures and encode 6, restored capture 1.2. No human intervention, asset purchases or new commitments. £0 spend, service costs unknown.
