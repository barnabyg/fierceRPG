# KIT-02 · 15 December 2026 · #156

[Combined decision and timing](../combined/README.md) · 15 December 2026. The trial record below preserves the evidence available before integration.

[Control, placement audit, costs and reserve](../README.md) · [study](../target.md) · ab5693a

## Packaged comparison

At 13:02 the existing Day 30 fails the player brief. The glove leaves several rings of exposed handle, and the broad shape reads short. Both items have the same red and gold decoration. In the same 1280 × 720 framing require a longer, slimmer outline and a glove filling most of the grip, also through the draw and below ground. Require independent identification by motif and finish before keeping separate art. Preserve the current Q3 shared design if neither candidate wins. Reserve the late turn and practice run for acceptance.

## First trial

[Day 30](Day.jpg) · [daylight draw, pack and turn](Day.mp4) · [below 30](Below.jpg) · [vault pan](Below.mp4) · [practice approach](Sentinel.mp4)

The [source](../../../Scripts/Hands/swords.py) uses a single outline with continuous light and dark bands, shortened russet centre, small stepped badge and existing Inlay material. The iron version has a charcoal centre and warm diamond. The second reuses the outline with pale silver, a midnight stripe, gold rays and a red stone. The slight lean inside the fist is baked into the art. No change to animation, items beyond the iron art references, lighting or camera. The pickup keeps its former footprint and the two portraits use those same pickup models.

In daylight the tip now reaches roughly row 90, previously 150, and the broadest visible band is about 45 pixels across instead of 70. The hand covers the wrap down to the lower trim. The tip is easiest to lose on dark trees during the turn. At the arch the exposure lifts both glove and iron but the dark stripe stays visible. In the [practice ready view](Ready.jpg) the blue and red survive beside the fire. In motion the tip can leave the top of the image during guard. The ready position clears the interaction area. Watch the full [control](../Sentinel.mp4) and [trial](Sentinel.mp4) for transient overlap.

The [practice supply table](Supplies.jpg) has clearance for the journal and tonic. Compare the [iron portrait](IronPack.jpg) at 720p and [Sunbrand](PackEquipment.jpg) at 1440p. Both read as long diagonals. The grey versus gold difference survives better than the fine rays. Iron has no dedicated pickup and Sunbrand remains a practice item. No new shop stock.

## Reproduction and gameplay checks

Two Blender 5.2.2 exports and two UE 5.9 commandlet imports into separate empty projects on Windows 11. From the root run `pwsh -File ./Scripts/Hands/Rebuild.ps1 -Swords` twice. Each Saved/Hands-* folder retains the FBX files and portraits in Saved and its own imported Content. The initial render emitted a Blender deprecation notice for setting use_nodes. Removing that redundant assignment left both decoded images unchanged and cleared the notice.

The [grain check](../../shop02/grain/README.md) method adapted locally to include vertex dye compared unordered face multisets with sorted world position, UV and colour corners. Reloaded each Unreal project, checked slot 0 was /Game/Supplies/Inlay and re-exported with vertex colours for a second comparison. No differing faces across runs. Counts in each column compare like with like because the engine triangulates on import.

| Asset | Blender faces | Unreal re-export faces |
| --- | ---: | ---: |
| HeldIron | 994 | 2,082 |
| IronSword | 994 | 2,106 |
| HeldSun | 2,674 | 5,698 |
| Sunbrand | 2,674 | 5,738 |

PNG file metadata varied. FFmpeg decoded pixel MD5 matched twice for IronSword (c1d35092b213d5fb547886787e9e44c6) and Sunbrand (cf4b704567506e993f8d5809c3f0bd83). No new grain maps or material packages. Only six supply assets changed. The [control settings and hardware](../README.md#reproduce) and all 390 recorded camera poses matched for Day, Below and Sentinel. Use ReviewEquipment.ps1 Lesson and Practice after packaging. The three additional SampleBook stills above use Game.ps1 Package -Tests HollowVault.Inventory -CaptureInventory at native 2560 × 1440.

Packaged Inventory, Equipment (Lesson), Sentinel (Practice), Smithy, Combat, Chapel, Hound, Resource and Keeper passed. The last six used null RHI for interaction checks. No claim of additional visual coverage there. The separate Blender exports and portrait renders for dagger, axe and shield also ran clean after skipping a redundant join of the single held dagger object. No imports for these neighbours. Manual play remains open.

With the [project prerequisites](../../../README.md), from the root in PowerShell 7 run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../../routes.md#make-a-character) first.

Take Bryn’s lesson, buy an ingot, craft, draw with R and inspect Tab. Turn past the trees, then descend to the arch. Look for a long silhouette, minimal uncovered wrap, steady highlights, legible objective and unchanged prompts. Separately use [SampleBook](../../equipment.md) for the table, portrait and sun motif.

## Cost

London time, 15 December. Estimated active agent minutes for the first design were 1 for control review, 1.5 for art and 1 for shared import and portrait setup. Sunbrand added about 0.5 for the palette and relief. Allow 1 for lint, Blender and script rework, 2 for the independent rebuild comparison and placement checks and 2 for evidence and write-up. The [earlier study](../target.md) is shared. Machine intervals overlapped active work. First export and import 13:04–13:07 including roughly 145 seconds waiting on the Unreal build tool. Build, package, Inventory, Lesson and Practice 13:07–13:11. Repeat generation and both import audits about 50 seconds concurrent. No recorded hands-on artist time, purchases or commitments. Service charges unknown.

## Independent comparison and decision

A fresh reviewer saw shuffled, equally encoded frames before the brief. The sign and gate took focus in Day 30, fire and door in Below 30, the inventory before the portrait in Day 52. The longer silhouette read as a full sword. The reviewer slightly preferred the new daylight view for the spare shape and sign clearance, preferred the new underground view for hand fit and room above, and chose the new portrait as ordinary iron. At Day 110 the previous warmer ornament had a slight advantage against the timber, though the new shape stayed clear and fit the glove better. No apparent floating or finger clipping. In Sentinel 42 the new diagonal led to the helmet and sun, with less crowding at the cuff. The tip left the frame and the lower end blended into the shield. After choosing, the reviewer matched the plain lesson iron and the gold radial on blue to the intended briefs.

Keep both treatments at provisional Q3, P2. The small loss of dark detail on the turn affects ornament, with the silhouette still readable. Check that trade-off in manual movement. No claim of Q4 or of independent real-time playback. The combined timing gate belongs to the integration pass.
