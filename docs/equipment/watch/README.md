# FOE-03 equipment · 15 December 2026 · #160

[Combined decision and timing](../combined/README.md) · 15 December 2026. The trial record below preserves the evidence available before integration.

[Control and placement audit](../README.md) · [study](../target.md) · 481f096

## Packaged comparison

At 13:34, Watch 45 fails the approach test. The head of the mace merges with the grey wall and shoulder. Its outline returns close up during the lift around frame 85. Preserve that cue and the contrast with the red shaft. The sun and angular dark field remain distinct against the armour from approach through close guard. Leave WatchShield as it is. Try brass on the grey facets alone. Require clearer separation without a flash or loss of focus on the figure. Reserve practice for acceptance. Carry forward Q3, P3 on the whole figure. Neither prop has a separate rating.

## First trial and reproduction

Codex · importance 4, target Q4. Existing project art only. In [CarveArmoury](../../../Scripts/CarveArmoury.py), swap the two metal assignments. The existing [figure](../../../Source/HollowVault/VaultSentinel.cpp) maps Bronze to its brass and Iron to its steel, so the large outer faces pick up the helmet accent while the centre stays cool. Preserve the hand pivot, dimensions in cm, [UV seed 347](../../../Scripts/VaultCuts.py), room light, armour, stance, contact timing, effects and sounds. No texture, map, material package, animation or collision edits.

From the root, run `pwsh -File ./Scripts/RebuildWatch.ps1` twice with Blender 5.2.2 and UE 5.9. Each invocation exports the family and imports it into a fresh Saved/Watch-* project with tracked Vault and Supplies dependencies. Only Content/Armoury/FlangedMace.uasset returns to the game. Codex compared both exports, then reloaded each project, verified material paths by slot (Vault M_* and Supplies M_Hide), re-exported the imported meshes and repeated the comparison. Following the [grain check](../../shop02/grain/README.md), compare face multisets keyed by material and sorted world position and UV corners. All matched across runs.

| Surface | Blender triangles | Unreal re-export triangles |
| --- | ---: | ---: |
| FlangedMace | 1,040 | 1,040 |
| WatchShield | 4,262 | 4,256 |
| Forge | 3,120 | 3,120 |

The six shield triangles absent after each round trip lie on the centre plane at y = 0 where mirrored trim halves meet. At 0.001 cm precision the re-export has one fewer copy of each coincident triangle, with no new triangles. The tracked shield and forge stay untouched.

## Manual check

Using the [Windows prerequisites](../../../README.md), prepare and launch from the root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Sentinel -ArmouryRoom -Launch
```

Pick up Sunbrand at the entrance. Watch the figure approach, then watch the lift, guard and recovery beside the fire. Expect a distinct silhouette without strobing, clear shield sun, readable HUD and normal access to the rack after the encounter. For the adventure angle, approach from the cistern in the [normal route](../README.md#reproduce). Manual play and the conditional Bridge of Names appearance remain unverified.

## Recheck and cost

Packaged HollowVault.Sentinel passed, including raised and lowered guard cues, recovery, gate access and repeat visit. ReviewEquipment.ps1 Dungeon and Practice passed in the [control settings](../README.md#capture-conditions) with matching 120 Watch and 150 Sentinel camera poses. [Approach](Watch45.png) and [near guard](Watch84.png) come from [Watch](Watch.mp4). Use the [second control](Control.mp4) from #158 to keep the lesson sword constant. The revised dagger in that run is out of view. The [reserve](Sentinel.mp4) pairs with the [lesson trial](../lesson/Sentinel.mp4) to hold Sunbrand constant.

In [practice 15](Sentinel15.png) the reviewer saw the diagonal stripe then helmet, slightly preferring the brass because it separates from the shoulder, though it looks flatter than the steel. [Practice 52](Sentinel52.png) tied with the helmet first and equipment obscured by the arm. The reviewer preferred the new moving sequence, connecting the gold with the sun and seeing the silhouette more clearly. This was a shuffled review using reduced frames and contact sheets. Independent real-time playback remains open.

Estimated active agent minutes, London time. One minute for control and placement review, 0.5 for colour, 0.5 for the scoped rebuild, 1.5 for the repeatability audit including the mirrored trim check, 0.5 for line ending rework and lint. No second design or shield adaptation. Machine intervals overlapped. Both Blender exports and UE imports 13:35–13:37, re-export audits 13:36–13:38, package and encounter 13:37–13:41, Dungeon 130 seconds and Practice 45 seconds. No artist time recorded. No purchases or commitments, service cost unknown.

## Verdict

The integrating agent reviewed shuffled pairs separately from the maker. At 510 px wide Watch 45 drew attention to the fire then shield. Brass won because grey merged with stone. At 84 the helmet and centre led. Brass echoed the sun and won narrowly, though the old version had stronger internal contrast. The reviewer preferred brass through the middle of the approach and tied the distant views. No distracting flash reported. On the full frames the outline against the shoulder reads clearly, though some facets merge in practice. In Watch 28–85 the peak decoded luma in a 140 × 260 region at (395,150) around the raised prop went from 221 to 222. This checks for an extreme peak only.

Keep brass for this figure and leave the shield unchanged. Both props provisionally Q3 P3. Whole figure stays Q3 P3. The study’s broad colour separation transfers better than fine ornament here. Independent gameplay reference comparison, native-size blind playback and combined timing remain open. Allow another two estimated active agent minutes for placement review, shuffled evidence and documentation, plus roughly one minute of reviewer time. The matched control arrived at 13:46.
