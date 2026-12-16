# Attention at the forge · NPC-01 and SCN-02

16 December 2026 · [#212](https://github.com/barnabyg/fierceRPG/issues/212) · [Register](../../asset-register.md#assessment-history)

## Prediction · 14:18 UTC

Keep [the new hand fit](../211/README.md) and [early eye contact](../../art192/200/README.md#lesson-handoff) together on 592fca9. Compare against 850fb3f. In the fresh control, Bryn faces the visitor between Leave and E at 2.5–2.8 s. She turns towards the work after dismissal at 1.5–2.6 s. The retreating portrait makes this cue easy to miss. Expect the same response with less rigid fingers. Reject a premature glance away, a reset on re-entry, sliding contact or a cuff opening. Keep the existing rig, camera, prompts, seat, anvil and counter positions. Target Q4. Hold NPC-01 at Q2 P1 and SCN-02 at Q3 P2 pending review.

Use the ordinary Smithy camera with HUD, then the counter side for resting contact. Reserve reminder for assessment. The four films omit a held side view. Check the later anvil instruction there after buying iron, without altering the timing of the four comparisons.

## Play from the repository root

Use [Windows prerequisites](../../../README.md#play-on-windows), Unreal 5.9 and PowerShell 7.2+. Launch a fresh game.

~~~powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
~~~

Approach from the well with the HUD on. At the talk prompt expect Bryn to look up. Press E, choose **Leave** and immediately press E again. Check that the chin stays up and both hands rest on the thighs. Choose **Teach me**. Read the counter instruction and dismiss. Watch for the turn towards the forge, then ask again. Buy one ingot at MATERIALS, approach from the counter side, pause to watch both cuffs, press E and dismiss the anvil reminder. Expect the objective to persist. Craft the sword at the anvil and leather armour from two hides at the bench. Check both station prompts.

## Repeat the capture

Use [the existing matched capture](../../art192/200/README.md#matched-capture) with the HUD throughout. Run the graphics walk after packaging with the game closed. The extra take uses the same reachable side position as the earlier inspection. The conversation camera takes over normally on E.

~~~powershell
$ErrorActionPreference = 'Stop'
$root = (Get-Location).Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$reservation = Enter-GpuReview
try {
    $mode = @('-UseFixedTimeStep', '-FPS=60', '-nosound', '-BrynViews')
    foreach ($view in 'Bryn', 'Interruption', 'Lesson', 'Reminder', 'BrynSide') {
        $mode += "-Cast$view=$([guid]::NewGuid())"
    }
    Invoke-Walk Motion212 Smithy $mode
} finally {
    $reservation.Dispose()
}
~~~

Use the CastFrame entries and take IDs in Saved/Checks/Motion212.txt to identify the sequences under Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast. Captured at 2560 × 1440 Epic DX12, 100% scale, fixed 60 Hz. Films at 30 fps and 1600 × 900. Each take is continuous. The trips away between visits are omitted.

## Observations

| State | What to watch |
| --- | --- |
| [Approach](Bryn.mp4) | At 1.1–1.7 s Bryn already faces the visitor. The prompt covers part of the lap. Both hands are visible beside the portrait panel. |
| [Leave and re-entry](Interruption.mp4) | At 2.5–2.9 s the chin stays up between exchanges. The white reticle overlaps one eye. Both cuffs stay against the wrists in the settled portraits. |
| [Teach me](Lesson.mp4) | The counter instruction appears first. By 1.4 s the face has begun to turn towards the forge. The chin drops by 2.0 s. A blink and the change in scale make the cue subtle. The objective gives the specific next step. |
| [Reserved reminder](Reminder.mp4) | Front-facing at 2.5 s, head and eyes turned towards the work by 3.5 s. The objective remains readable. |
| [Side after buying iron](BrynSide.mp4) | The nose stands out against the hearth. The prompt overlaps the nearer wrist. Watch the far thumb against the knee, then both hands during the portrait. |

Keep [the current attention behaviour](../../../Source/HollowVault/VaultRuna.cpp). No premature turn or missed return demonstrated in the samples. Changing the turn speed would risk the greeting without fixing the reticle overlap. No changes to speakers, player controls, meshes or lighting. The only new executable behaviour is an opt-in [Smithy check](../../../Source/HollowVault/SmithyTest.cpp) after the ingot purchase. See [#211](../211/README.md) for contact measures, rights and repeat imports.

## Independent review and decision

The coordinating agent graded sampled views before the pairs. Pose and attention earned provisional Q3. The offset wrists and direct return read well. The rest looks static and the fire draws more attention than the head cue in the wide view. SCN-02 also earned Q3. Retain the more conservative overall NPC-01 Q2 P1 and SCN-02 Q3 P2 until combined review.

All 557 camera records matched 850fb3f in sequence. The extra side take has 187 frames from a start 1.23 m horizontally from the seat origin. It shows a clear return towards the forge after dismissal. No matched control for this extra take. The reviewer compared randomised pairs without the key. Four ties on attention, no wins or losses. Retain existing timing and the [separate hand improvement](../211/README.md#decision).

| Pair | New hands | Reviewer’s reason |
| --- | --- | --- |
| [Approach](PairBryn.mp4) | Left | Equally prompt |
| [Interruption](PairInterruption.mp4) | Left | Same facing on return |
| [Lesson](PairLesson.mp4) | Right | Equally subtle turn |
| [Reminder](PairReminder.mp4) | Left | Turn completes in both |

Portable source checks passed. The Windows Development package passed Smithy both without graphics and with all five takes, including the side conversation, restored objective and subsequent anvil access. Packaged AnvilLesson, AnvilTrade and LeatherBench passed without graphics. Sampled views cannot establish motion quality. Full-speed human review, free play, professional comparison, final lighting, independent reproduction, performance and full verification remain with the batch. No Q4 claim.

Estimated active agent minutes from 14:16 UTC, including overlap with machine time. Brief and control 2, extra route 1, capture setup and checks 2, sample inspection 1, evidence and records 2. No adaptation, art rework or human time. Shared control, independent review and integration counted by the batch. Machine elapsed approximately 4.5 min for queued build and package, 6.5 min for the walk, 0.5 min for station tests, under 1 min for source checks and encoding. Reuse existing game assets and tools. £0 purchases, licences or new commitments. Service charges unknown.
