# VLT-04C · Runa’s supply crate

Codex · 17 December 2026 · [#314](https://github.com/barnabyg/fierceRPG/issues/314)
· [Register](../../asset-register.md). One previous dedicated game pass
[#280](../../art264/280/README.md), [baseline and references](../303/README.md).
Importance 3, priority P3, Q2 provisional, game target Q3.
Trial of [containers / coffer v0.2.0](https://github.com/barnabyg/fierceAssets/blob/v0.2.0/catalogue/coffer.md)
with independent Q4 target. The library owns the editable scan adaptation,
variation limits, credits and finishes. The game owns the camp, guard boxes,
light and interactions. A second use as market stores should need no new
modelling. Freight is a separate dock variant outside this selection.

Look for two seated skids, readable planks and grips in shadow and a level
lit lid at 30 cm from the aisle and bucket. Preserve the 72 cm profile,
floor contact, latch, bucket clearance and three original lantern placements.
Keep the low lid and its raised details clear of the lantern foot.

## Reproduce and recover

From a fresh checkout at this adoption, use Windows, PowerShell 7 and the
[Unreal 5.9 prerequisites](../../../README.md). From the game root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Stores -Launch
```

[Forge the sword and open the sun arch](../../camp.md#hollowmere-and-the-barrow).
Use WASD and mouse to approach from the bucket and the gate end, look down
at the grip and lit lid, turn quickly and walk back. Expect a clear aisle,
no prompt or climb onto the crate and no lamp floating above it. Press E
on Runa, ask about the mural and exit with Esc. Take the Field journal at
the table. Use Tab and Enter to read it, Esc to return, then take the
Rowan tonic. Check one dose and walk to the door. Expect **Open door**.
Free play remains a separate owner check.

For the matched camera moves after closing the game, use FFmpeg on PATH
and run `pwsh -File ./Scripts/ReviewWayside.ps1 -Group Camp`. Compare
Stores and CrateLight at the [control settings](../303/README.md).
The [walk](../../../Source/HollowVault/CampTest.cpp) checks both approaches,
turn, guard traces, floor and lamp transforms, dialogue, reading, dose
and aisle. A mesh bound alone cannot establish lid contact.

The [installer](https://github.com/barnabyg/fierceAssets/blob/v0.2.0/install.py)
at c460529 takes `0.2.0 chestnut oak coffer` and a fresh project directory.
Keep the full [selection](../../../Plugins/FierceAssets/pin.json) and its
hash in [CheckAssets](../../../Scripts/CheckAssets.ps1) together. Revert
the #314 commit as a unit on its parent to restore the wagon-only selection,
the original hook, scan pipeline, materials, mesh and test set. For an
unchanged pre-pilot game use [the control revision](../303/README.md)
in a clean checkout and its launch command. Never mix old cooked files
with a new pin.

## Scan rebuild and support

[Blender 5.2.2 comparison](Support.txt). Two isolated stages ran
[RebuildCampProps](../../../Scripts/RebuildCampProps.ps1) before and after
removing the local crate. The original failed without its crate glTF.
The new stage used only the four remaining SHA-256-pinned pairs.
Both full inputs imported through Unreal 5.9. Compare the two digest
columns for each surviving FBX after reimport in Blender. They cover
positions, polygons, slot indices and names, UVs, colours and corner normals.
The last number is vertex count. Keep all six original Unreal meshes and
their finishes, including shared glass. No rebuilt sibling binaries ship.

At the game transforms in cm, cast down from Z 32 through each of the 16
lamp vertices within 2 mm of the foot. All hit level wood at Z 30 on
both FBXs. Six touching polygon pairs reduce to zero with a diagnostic
0.1 mm lift. No game offset applied. The bucket intersects neither crate.
Nearest sampled crate vertex to bucket surface changed from 11.54 to
11.49 cm. The original guard remains 70 × 34 × 30 cm. Protruding grips
and raised nail heads are decorative.

## Integration

V1 used [v0.2.0](https://github.com/barnabyg/fierceAssets/releases/tag/v0.2.0)
and UE 5.9.0 CL 61469031. On top of [#313](../313/README.md),
the installer added 2,484,993 bytes including the pin change for a total of
21,800,861. Removing the five original camp packages saved 2,428,830 bytes.
Net tracked game content and plugin change +56,163 bytes.
[UnrealPak inventory](Cooked.csv) lists exactly three meshes, three materials,
nine maps and nine bulk entries. Of 23,680,467 cooked plugin bytes,
2,722,124 belong to Coffer, Cord and the three crate maps. These are
chunk sizes excluding alignment and shared shaders. No local crate,
Freight or extra container assets appeared in the cooked inventory.

Portable checks passed. A fresh Git index export of the plugin, project
descriptor and checker validated without a library checkout. The original
editor walk failed only on the old crate path. The adopted build passed
the editor and packaged Stores walk plus packaged Wagon.

## Packaged views

| Control | Trial | Maker observations |
|---|---|---|
| [Stores](../303/Stores.mp4) | [Stores](Stores.mp4) | The lantern still leads. The horizontal courses now separate from the floor across the shaded face. The shadow under the skids still hides some floor contact. The pail overlaps the left grip in projection. |
| [CrateLight](../303/CrateLight.mp4) | [CrateLight](CrateLight.mp4) | The lamp sits squarely with no visible gap. The iron catch and end battens read. Pale grain runs strongly across the lit boards, with some repeated striping. The grip is hard to distinguish from the shadow even near. |

The held-back angle and independent real-time judging belong to the
pilot review. Neither free play nor independent Q4 assessment is claimed.

All 120 logged Stores and CrateLight frame poses matched the control in
order. DeepReview, Market (38 stills), Journey (48) and Vault (10) passed
in the same V1 package. [Journey arrival and conversation, Vault hearth,
near and exit, Journey arches](Camp.jpg). The broad Journey shots mainly
show the route and Runa. Vault shows the lamp behind the pail. Use the
matched moves for the lid and shaded front.

About 18 agent minutes elapsed including coordination, a mesh pointer
compile fix, the negative tests and overlapping machine time. Two isolated
Blender and Unreal imports plus comparison took about 45 seconds.
The game compile took 41 seconds, BuildCookRun 20.36 seconds and combined
GPU evidence about 6.5 minutes shared with the pilot. No measured human
time. No purchases or new subscriptions. Service cost unknown.
