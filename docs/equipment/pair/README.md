# KIT-04 and KIT-05 · Codex · 15 December 2026 · #159

[Combined decision and timing](../combined/README.md) · 15 December 2026. The trial record below preserves the evidence available before integration.

## Before editing

[Control records and placement audit](../README.md) · [shared target and references](../target.md) · [grades](../../asset-register.md)

13:34 London. Keep original profiles, pivots and placements. Reuse the [lesson](../lesson/README.md) finish on original project art, £0. Check each at rack distance, nearest pickup, glove and native pack size before judging the pair. Require independent primary preference without regressions. Hold back late pan, daylight return and practice guard. Same budget and constraints as the control.

- KIT-04, importance 3, Q3 to Q4, P3. In [Rack 18](../Rack.jpg) the handle merges with the shelf. In [Pair 49](../Pair.jpg) the central shape is almost black above a grey striped handle. Require dark steel to read separately from warm wood, without losing the outline.
- KIT-05, importance 4, ungraded to Q4, Review. The face in Rack reads as a pale disc in a brown frame. The dark edge in Pair barely separates from the rack and the reverse grain looks bleached. Require bronze and planks to stay distinct in shadow.

## First trial

Use the same three game meshes and two renders. Keep the 55.4 cm profile and 50.6 cm round silhouette, existing pickup and hand axes in [KIT-04](../../../Scripts/CarveAxe.py) and [KIT-05](../../../Scripts/CarveShield.py). The [colour pass](../../../Scripts/ArmouryDye.py) assigns warm alternating planks, blue-grey shading and bronze using the existing Inlay shader. The axe gains a bordered diamond. The shield has two pale trim lines on both sides and studs on its rear crosspieces. A first portrait preview looked washed out. Lowering only the Blender portrait exposure by 1.4 stops preserves the difference between wood and metal. No change to game lighting or exposure.

### Rebuild audit

From the repository root with Blender 5.2 and UE 5.9, run twice in PowerShell 7.

```powershell
pwsh -File ./Scripts/Hands/Rebuild.ps1 -Pair
```

Each invocation writes its own Saved/Hands-* project, exporting and importing from scratch. Keep the three meshes and two portraits copied to Content/Supplies. No hand edits. Following the [lesson audit](../lesson/README.md), compare unordered faces including position, UV and vertex colour, both before import and after reloading each project and re-exporting with colours. Verified one /Game/Supplies/Inlay slot and the original complex collision setting on every import. No new maps. All six within-stage comparisons matched exactly. The engine re-export has fewer triangles than Blender. This comparison checks repeatability at each stage, without assuming every source triangle survives import.

| Asset | Blender triangles | Unreal re-export triangles | Decoded RGBA portrait MD5, both runs |
| --- | ---: | ---: | --- |
| HeldAxe | 6,100 | 5,956 | Uses pickup portrait |
| HandAxe | 6,100 | 5,956 | 57bd0bffa9025483879b948d01948db3 |
| RoundShield | 12,374 | 11,543 | cbb27dea9241594f10c07663dd45de79 |

### Play and compare

From the repository root in PowerShell 7 with the [Windows prerequisites](../../../README.md), launch the packaged [armoury practice](../../armoury.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Sentinel -ArmouryRoom -Launch
```

Take Sunbrand and follow the aisle to the forge. After the grille rises, check both rewards and the adjacent practice dagger. Use E to collect, Tab to select and compare portraits, E to equip each, then close the pack and use R. Turn past the forge and right click to check the reverse. Expect clear prompts and sightlines, warm wood separate from cool iron, a visible bronze border and no glove gap. The extra practice opponent offers a second angle. The daylight return requires the full adventure. Manual play remains open.

### Packaged comparison

The matched control uses 481f096 with the new test steps only. Same [settings, hardware, route and view history](../README.md#capture-conditions) on both runs. The first-person sword differs from #155. After packaging, run these captures separately.

```powershell
pwsh -File ./Scripts/ReviewEquipment.ps1 Armoury
pwsh -File ./Scripts/ReviewEquipment.ps1 Guard
```

Armoury walks the adventure from the lesson to the rack and back to the village. Guard repeats the practice encounter under its extra lamp at fixed 60 Hz. Compare 1280 × 720 frames at full size, including prompts, the 720p menu and neighbouring props.

| Player view | Control | Trial |
| --- | --- | --- |
| KIT-04 alone in practice | [Ready](control/AxeReady.jpg) · [action](control/AxeOpening.jpg) | [Ready](AxeReady.jpg) · [action](AxeOpening.jpg) |
| KIT-05 in practice | [Reverse](control/RoundShieldGuard.jpg) · [recoil](control/RoundShieldRecoil.jpg) | [Reverse](RoundShieldGuard.jpg) · [recoil](RoundShieldRecoil.jpg) |
| UI-03 · Rack 172 and 179 | [Axe](control/AxePack.jpg) · [shield](control/ShieldPack.jpg) | [Axe](AxePack.jpg) · [shield](ShieldPack.jpg) |
| Nearest pickups · Rack 90 and 116 | [Axe](control/Axe.jpg) · [shield](control/Shield.jpg) | [Axe](Axe.jpg) · [shield](Shield.jpg) |
| [Rack](Rack.poses) · 18 | [Approach](control/Rack.jpg) · [clip](control/Rack.mp4) | [Approach](Rack.jpg) · [clip](Rack.mp4) |
| [Pair](Pair.poses) · 49 and 108 | [Draw](control/Pair.jpg) · [turn](control/Turn.jpg) · [clip](control/Pair.mp4) | [Draw](Pair.jpg) · [turn](Turn.jpg) · [clip](Pair.mp4) |
| [Outside](Outside.poses) · 20 and 39 | [Ready](control/Day.jpg) · [guard](control/Guard.jpg) · [clip](control/Outside.mp4) | [Ready](Day.jpg) · [guard](Guard.jpg) · [clip](Outside.mp4) |

## Review

Both Inventory runs passed. Both Equipment runs passed with and without rendering. Each of the 390 recorded poses matched. Both Sentinel captures passed, including the pack swaps, practice checks and guard. These comparisons isolate #159 on 481f096 so the neighbouring practice dagger and sentinel have their earlier finishes. The [dagger](../pool/README.md) and [watch](../watch/README.md) reviews cover their separate changes. After integrating both at 553b106 the packaged Sentinel and Equipment return checks passed again without rendering.

An independent reviewer saw shuffled pairs of equally encoded game frames, with the first six choices locked before seeing the joint views or the target. The first six preferences were B, A, A, A, A, B, all the trial.

- KIT-04. The sentinel crest and shield led in practice. Blue-grey and warm wood read separately, though the wrist looked bright. The shelf prompt drew the eye and partly covered both versions. Colour separated the revised item from the shelf. In the pack the selected row led, then the cooler face and outlined mark gave a slight advantage.
- KIT-05. Attention went to the round centre on the shelf. The dome and continuous border stood out. Seams softened but lost the old tiled appearance. The bands and studs were clear at guard, though the quieter interior looked flat. The pack image won narrowly for its alternating planks and double outline, with a matte centre.

### Paired and held-back views

For the seven remaining stills the reviewer chose B, A, B, A, B, A, A. The shelf shield led the eye on approach. Both items stood out. The doorpost and then the fallen figure drew attention during the turn. Colours separated from the brickwork, though the rim looked bright and slightly blurry. The arch led the daylight view. A vertical reflection drew attention to the handle, with the shield interior dark. The raised reverse won narrowly. Its bands and boards read through mottling and glare better than the old checkerboard. In practice the diagonal shape led at contact, with a clearer diamond but flat wood. The helmet led during recoil, with a slight preference for the new lower left.

The last three pairs used 12 sampled views per clip at 384 × 216 and 2, 3 and 4 fps respectively. The reviewer chose A, B, B, again the trial. Both pickups carried through to inventory, the prompt overlap persisted, and the turn stayed clear. Outside, the arch and then the raised shield took focus. The bright flash and mottling made this a narrow win. Continuous flicker remains unverified.

**Keep both at Q3, P3 for these placements.** The broad contrast from the lesson survives the forge. The glove closes on the same part of each item. No new obstruction was apparent. The daylight close view still falls short on reflections and wood texture. Check real-time motion and the combined timing gate before final acceptance. No Q4 claim or full UI-03 grade.

## Effort and spend

15 December, London time. Estimated active agent minutes, including overlap with the machine intervals. Allow 1 for shared controls, 2 for the return and capture steps, 1.5 for the first colour treatment and KIT-04, 1 for KIT-05 adaptation, 1 for import and portrait changes including rework, 1.5 for reproduction and integration checks, and 2 for comparison and records. The reusable import setup and concept are costed in the linked reviews. Machine intervals were 13:36–13:40 for the control build including a wait for the shared packager, 13:40–13:42 for two imports and two export audits, 13:42 for the trial package and 13:46–13:50 for the four serial captures. Integration packaging and checks ran 13:50–13:53. No recorded hands-on artist time, purchases, recurring commitments or proposals. Service charges unknown.
