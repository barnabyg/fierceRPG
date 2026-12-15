# Chapel lift · VLT-12

[Assessment history](../../asset-register.md#assessment-history)

Codex · 15 December 2026 · [#182](https://github.com/barnabyg/fierceRPG/issues/182) · [Register](../../asset-register.md)

## Trial

I3 Q2 targeting Q4, score 6 P2. SCN-05 Q3. At the [bar prompt](../../deep-vault/Play-ChapelBar.jpg) the grain cuts across ten upright boards. Rows of nails have no corresponding hardware. The timber floats 2 cm above its brackets and the ends project 7.5 cm into each jamb. Keep the 250 × 290 cm opening, floor pivot, full lift, one-sided use, light, camp door and other gates. Target continuous upright grain, one lighter crosspiece and riveted iron seats in the existing diamond language. No new concept needed. Require readable prompt and unobstructed passage at eye height. Reserve the reverse. Integrated Deep budget p95 ≤16.67 ms for each segment on each of three runs.

## Build and reuse

The [control lift](Control.mp4) is the packaged a40c0fc build with a capture marker in HollowVault.Chapel. The standard Deep views in Art165Base miss the working face of this bar. Use [Bar](Trial.mp4) for the matched trial. Both clips show the first six seconds at game speed. Windows Development, Epic D3D12, 1280 × 720 at 100%, fixed 60 Hz sampled at 30 fps, 90° horizontal field of view. The eye is 1.54 m from the leaf centre plane. The hold at the end checks the other side of the open passage. It cannot show the closed rear.

The [generator](../../../Scripts/CarveOak.py) uses the [ferry projection](../../../Scripts/Ferry.py) with zero wetness. Heartwood repeats every 185 cm along each member. Ten dry stains separate the vertical boards. A honey-coloured crosspiece sits on four shoes with diamond heads. The extra front studs travel with the nonblocking bar. The new leaf copies Gate's collision geometry with complex collision, including the original rear studs. Both pieces move together as before. Do not use these shoes on a swinging door. No material edits, save migration, new lights or new coupling to ferry gameplay. Existing [asset terms](../../../README.md#assets-and-rights) apply.

From the root with Blender 5.2.2 and Unreal 5.9, create Saved if absent and rebuild with

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
Blender -b --factory-startup --python-exit-code 1 -P ./Scripts/CarveOak.py
$ue = ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$PWD/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities -run=pythonscript "-script=$PWD/Scripts/ImportOak.py" -ChapelOnly -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

Keep only Content/Puzzle/ChapelLeaf.uasset and ChapelBar.uasset. The [placement](../../../Source/HollowVault/VaultRoutes.cpp) loads them at (6250, 700, 320) cm with yaw 90°. Seed 347 in VaultCuts. Repeated twice in empty content projects using the repository’s M_Iron, M_Bronze and Heartwood assets. The raw FBX order differed. Sorting triangles by material and corner position/UV pairs gave zero differences across 3,600 leaf triangles and 3,900 bar triangles. OakLeaf and OakFrame also matched across exports. Neither was installed. Both imports produced the same bounds. The shared Gate remains on the keeper and village routes. Rebuild by another maker and inspection of the second import in game remain open.

## Play

From the repository root in PowerShell 7 with [Windows prerequisites](../../../README.md#play-on-windows)

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Chapel -ChapelRoom -Launch
```

Defeat the root wisp, climb the stairs and face the timber door to the left of the shrine. Approach one shoe and step back. Expect the crosspiece to sit flat with clear ends. Press E at **Lift chapel bar**. The prompt should disappear, the full leaf rise without a snag and the opening stay clear after walking through and turning back. Use `Package -CaptureCast Bar` for motion and `Package -Tests HollowVault.Chapel -CaptureChapel` for the HUD inspection.

## Findings

| Check | Evidence and outcome |
| --- | --- |
| Prompt | [Control](Control0026.jpg) and [trial](Trial0026.jpg) at 0.87 s. The rows of baked nail heads are gone. Grain now follows each timber. The knot to the left of the prompt belongs to the beam. |
| Nearest | [Straight on](ChapelNear.jpg) after walking into the collision stop. Board edges remain visible and the prompt survives. The beam softens and shows individual texels. The [oblique shoe](ChapelSeat.jpg) meets its support but loses most metal detail in shadow. No matched close control. |
| Lift | [Control](Control0044.jpg) and [trial](Trial0044.jpg) at 1.47 s. The prompt clears and all four shoes rise with the bar. No visible change in clearance at the middle of the opening. |
| Reserved reverse | [Control](Control0158.jpg) and [trial](Trial0158.jpg) at 5.27 s. No obstruction or lingering label. This verifies access only. |
| Tests | HollowVault.Chapel passed packaged with and without rendering, including a repeated use during movement and the return after retry. All 269 eye poses and fields of view matched across the two recorded runs. Packaged RouteChapel and RouteDirect passed without rendering, including the closed side refusing entry. |

**Absolute review.** Maker and independent reviewer both rate VLT-12 Q3, I3 score 3 P3. Before the comparison the independent reviewer saw clear horizontal grain and convincing contact shadow. The left brackets read black, the plank seams almost disappear compared with the [Skyrim smithy](https://cdn.mos.cms.futurecdn.net/cBDKoHMm4Muojpu7EuUFJ9.jpg), and the return path looks inviting. The smithy compares board separation in different lighting. SCN-05 holds Q3 P3. No human play or manual recognition test. Integrated timings and independent real-time motion review remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

**Blind review.** Randomised A/B clips and matched frames at the prompt, during the lift and after passage are prepared for independent review. Record preference, tie or rejection separately under #165. Retain the chapel variant provisionally. The next trial should separate the boards and recover the left shoe in shadow before extending this design to another gate.

**Cost.** Estimated agent minutes, excluding shared setup. Baseline and brief 1, first adaptation 2, inspection and motion tooling 2, reproduction 1, review and record 3. No variant placement or additional human labour recorded. Machine waits overlapped work. Two Blender exports and Unreal imports about 4.5 min, three package and test cycles about 10 min including queueing, three rendered walks about 3 min plus about 2 min GPU queue, source checks and two additional routes under 1 min. First comparison used unstable index order, corrected to corner pairs. Two busy GPU reservations deferred captures. No purchase, proposal or commitment, £0 spent. Service charges unknown.
