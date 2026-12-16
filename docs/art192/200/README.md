# Bryn recognises a returning player

16 December 2026 · 09:15 UTC · [#200](https://github.com/barnabyg/fierceRPG/issues/200) · NPC-01 and SCN-02

Start from eda562f with [the fitted pose](../199/README.md) and revised fir. Keep the 40 cm seat, knees, forward hands, light, camera and interaction bounds. Aim for Q4. Compare acknowledgement in the 67° portrait at 1.17 m from the eyes and return to work at the 90° prompt. Reserve the counter side and reminder. Inspect the existing packaged Smithy walkthrough for unbroken eye contact between exchanges, premature head turns and planted fingers. Verify the lesson can be declined and offered again immediately.

## Sightline and trial

The [reference and contact checks](../199/README.md#fit) still apply. Before this change, both the close position and anvil side showed the same uninterrupted stare. The existing shared rig could look aside during dialogue but already faced a nearby player at full strength before the exchange. It had little change left to show a greeting or withdrawal.

Bryn faces south at (−1950, 390, 301) cm. The eyes are approximately (−1954, 364, 413) and the anvil inspection point (−2120, 280, 390). A direct look would turn about 63° towards the anvil. Try a partial turn of −36° and lower the gaze by 14° from the bind pose, which already looks up by 7°. Leave 36% of normal player tracking on approach. This shifts her attention partway towards the visitor while keeping the work in view. On speaking, use full tracking. Keep the rig’s faster eye movement, slower chin, breath and blinks. Increase the reply glance from −5° to −8° towards the anvil. Preserve the supported hands and seat. No camera, dialogue, interaction, geometry, material or lighting changes.

## Rebuild and play

Use [Windows prerequisites](../../../README.md#play-on-windows), Unreal 5.9 and Blender 5.2.2 for regeneration. Edit [Bryn’s motion](../../../Scripts/Humans/Bryn.json), then run from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 Bryn Presentation
```

Two exports produced identical [headers](../../../Source/HollowVault/Presentation/Bryn.h) with SHA-256 c0f9f490c415ab8454836f73d12a1d7eb5c3fcbc373562bc795299b1cb53e271. A separate generation of all six headers matched the checked-in files after formatting. The other five omit [PromptFocus](../../speaker-presentation.md#set-a-speakers-pose-and-camera) and retain 100% of their previous tracking. This presentation-only rebuild requires no reimport. See [#199](../199/README.md#packaged-comparison) for the mesh checks.

Prepare and launch from the same directory with one command. Regeneration is optional.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
```

Approach from the well, check the prompt and press E. Expect eye contact before the prompt and a slight chin lift. Choose **Leave** and press E immediately. Check that Bryn holds your gaze through the interruption. Choose **Teach me** and check the glance, nod and iron ingot instruction. Close the conversation and watch her look back towards the anvil. Check either side at close range for sliding fingers or a collar crossing the jaw. Return from the well for the reminder. Buy an ingot at MATERIALS and craft at the anvil. Buy two hides and craft at the leather bench. Expect clear prompts, a sword and leather armour.

## Matched capture

Follow the [station walkthrough](../../art165/169/README.md#packaged-comparison). Replace `-CaptureRoutes` with `-BrynViews -JourneyViews` for stills. Use `-BrynViews` and a distinct fresh GUID for each of `-CastBryn=`, `-CastInterruption=`, `-CastLesson=` and `-CastReminder=` for motion. Use the same [Smithy extension](../../../Source/HollowVault/SmithyTest.cpp) in both builds. The extra visit after Leave is confined to the inspection route. Epic, 2560 × 1440, DX12, 100% scale, fixed 60 Hz, no sound. Extracts at 1600 × 900, 30 fps for video. Only the three inspection stills hide the HUD.

The packaged walks matched all 31 still camera records and 557 motion camera records in sequence. The clips are continuous within each take. They omit the walks away between visits. The reminder ends as the controls page opens.

| State | Control | Trial | Maker’s observations |
| --- | --- | --- | --- |
| Approach film and post-purchase still | [Motion](Control/Bryn.mp4) · [prompt](Control/Bryn.jpg) | [Motion](Anvil/Bryn.mp4) · [prompt](Anvil/Bryn.jpg) | The prompt remains readable. The film shows the initial visit. The still is the later visit after buying iron. The face now turns during the move in. The camera movement masks part of that turn. |
| Interruption | [First](Control/BrynFirst.jpg) · [motion](Control/Interruption.mp4) · [again](Control/BrynAgain.jpg) | [First](Anvil/BrynFirst.jpg) · [motion](Anvil/Interruption.mp4) · [again](Anvil/BrynAgain.jpg) | The portrait settles almost identically. At about 2.5 s the head starts to turn away, then lifts again for the second greeting. The hands stay down. |
| Inspection | [Near](Control/BrynNear.jpg) · [anvil](Control/BrynAnvil.jpg) · [reserved side](Control/BrynSide.jpg) | [Near](Anvil/BrynNear.jpg) · [anvil](Anvil/BrynAnvil.jpg) · [reserved side](Anvil/BrynSide.jpg) | Less direct stare. A strong profile from the counter. The braid and nose stand against the dark hearth. No obvious jaw or sleeve crossing. |
| Lesson | [Motion](Control/Lesson.mp4) | [Motion](Anvil/Lesson.mp4) | The nod is subtle. The strongest difference comes after dismissal when the gaze drops. |
| Later visit | [Reminder](Control/Reminder.mp4) · [last portrait](Control/BrynGreeting.jpg) | [Reminder](Anvil/Reminder.mp4) · [last portrait](Anvil/BrynGreeting.jpg) | The view holds on the smith as she returns to work. The final settled portrait still looks serious and static around the mouth. |

## Decision and effort

Initial preference for the clearer change in attention superseded by the [lesson handoff](#lesson-handoff). Retain NPC-01 Q2 P1 and SCN-02 Q3 P2 pending independent grades, blind pairs and combined review. The next check is whether the turn survives the camera move at play speed. [Register history](../../asset-register.md#assessment-history).

Packaged Smithy passed in both builds with graphics and without. The revision also passed packaged AnvilLesson, AnvilTrade, LeatherBench, Camp, Shop and Dialogue without graphics. Checked sampled frames from all four pairs of clips. Human full-speed viewing, free play, visual checks of other speakers, independent reproduction and [#192](https://github.com/barnabyg/fierceRPG/issues/192) timing and combined acceptance remain open. These fixed-step captures give no performance result.

Estimated active agent minutes from 09:14 UTC, including overlap with machine work. Brief and route 3, sightline and one trial 2, regeneration and other speaker checks 1, inspection and records 3. No second placement, manual play, art rework or purchase. Machine time about 3.5 minutes for the first package including queueing, 1.6 for the second, 13 for capture, 6 waiting for graphics, 1 for other checks and encoding. Use existing project art and motion only. No new licence, external asset, commitment or charge for assets. Service cost unknown. Shared review and verification belong to the batch.

## Lesson handoff

16 December 2026 · 10:59 UTC · #200 revision. The blind reviewer preferred the control on approach, at the side and through interruption, tied the second portrait and preferred the trial for lesson and reminder. Test full tracking until the lesson discovery with the same Smithy route. Require eye contact before E and through brief Leave, then the original trial’s gradual turn after teaching and reminder. Watch jaw, sleeves and planted hands in the same frames.

The [pose update](../../../Source/HollowVault/VaultRuna.cpp) reads the existing conversation milestone. **Leave** keeps full nearby tracking. After **Teach me**, the 36% weight applies outside conversation, including later approaches. Dialogue always gets full tracking. Only Bryn sets this weight. The other five speakers keep their original tracking and skip the milestone lookup. No new save state or changes to dialogue, interaction, camera or rig.

Repeat the [same walk](#matched-capture) on the 62d5ed4 integration base with this code change. Copy the first `Bryn.png` before the next visit overwrites it. The original comparison preserved the **last** prompt after buying iron. Compare first approach using the films and compare the last prompts directly. The integrated fir and lighting differ from the earlier builds. These captures predate the [root revision](../197/README.md#root-spread--16-december-2026).

| Check | Revision | Observation |
| --- | --- | --- |
| First visit | [Approach](Lesson/Bryn.mp4) · [first prompt](Lesson/FirstPrompt.jpg) | Facing the player by the prompt, with the objective still asking for the blacksmith. |
| Decline | [Greeting](Lesson/BrynFirst.jpg) · [Leave and re-entry](Lesson/Interruption.mp4) · [again](Lesson/BrynAgain.jpg) | Both arms remain down with fingers on the thighs at both settled portraits. |
| Close inspection | [Counter](Lesson/BrynSide.jpg) · [near](Lesson/BrynNear.jpg) · [anvil](Lesson/BrynAnvil.jpg) | Clearer eye contact across the counter. No visible jaw or sleeve crossing in these samples. |
| Teaching | [Lesson](Lesson/Lesson.mp4) · [reminder](Lesson/Reminder.mp4) | Watch the chin and braid after dismissal. |
| After buying iron | [Prompt](Lesson/Bryn.jpg) · [conversation](Lesson/BrynGreeting.jpg) | Attention remains divided until E, as in the original trial. This preserves the work pose at the cost of less direct contact on subsequent approaches. |

All 31 still and 557 motion camera records matched the original trial in sequence. Sampled all four films against both prior builds. At 1.0–1.7 s on approach and 2.5–2.7 s during interruption, Bryn faces the visitor as in the control. The turn back to work survives at 1.8–2.6 s in the lesson and 2.8–3.7 s in the reminder. Retain this revision pending independent review. The camera still moves during the transition. Hold NPC-01 Q2 P1 and SCN-02 Q3 P2 provisionally.

Portable source checks and packaged Smithy passed, including both graphics walks. Packaged AnvilLesson, AnvilTrade, LeatherBench, Camp, Shop and Dialogue passed without graphics. Human full-speed review, free play, other speaker visuals and combined timing remain open.

Estimated revision effort in active agent minutes, overlapping machine work, was 2 for diagnosis and design, 1 for the motion change, 3 for capture setup and checks and 3 for inspection and records. About 4 machine minutes packaging, 4.6 waiting for graphics, 6.5 capturing, under 1 for encoding and samples. No new assets, licences or purchases. Service cost unknown.
