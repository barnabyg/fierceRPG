# The western road

A road climbs from the west side of Hollowmere to an [old mine](../sealers-mine/layout.md). A gate stands across it until the character has returned the Namesake. Issue [#486](https://github.com/barnabyg/fierceRPG/issues/486).

| Shut | Open |
| --- | --- |
| ![Two shut gate leaves with a bar across them and a board that says Road shut](Shut.jpg) | ![The same leaves folded back against the walls, with the road rising between them](Open.jpg) |

| Up from the rest | Back down to the village |
| --- | --- |
| ![Dirt road between boulders and firs, with the mine at the top](Road.jpg) | ![Rooftops, the market and the sun arch beyond the gate](Back.jpg) |

![Barred timber doors in a low stone face, with a tablet beside them](Mine.jpg)

## How it works

- `WestLine` in [VaultWestRoad.cpp](../../Source/HollowVault/VaultWestRoad.cpp) and `ROUTE` in [west.py](../../Scripts/Village/west.py) hold the same line. Change both together. The walk in `HollowVault.WestRoad` fails if they part.
- The hills have no collision. The player walks on the drawn road, and hidden walls close both sides from the gate to the mine.
- The road lies on top of the hills, so nothing in the shared hill mesh changed.
- The gate reads the adventure status from the character. Nothing about it is saved. It is therefore right after the ending, a load, a retry or a new character.
- The road is a [way in and out of Hollowmere](../persistence.md#never-rename-or-reuse). It saves at the level rest on the way up and inside the gate on the way back.
- The mine's doors are locked until [Bryn](../smithy.md) has told the player about the mine. [Behind them](../sealers-mine/layout.md) is the second adventure.
- [Orm's House](../haunted-house.md) stands on the north bank of the level rest. Its front door leads to rooms that are built elsewhere, as the mine's are.
- `VaultPlace` in [VaultPlace.h](../../Source/HollowVault/VaultPlace.h) says how far a point is inside a dungeon. The haze, the fog and the objective ask it. The inside of the mine counts as underground.
- Boulders and firs that stood in the way are hidden after they are placed. Removing them would move everything that is placed after them. Hidden pieces still cast their shadows, because one of those shadows falls across the first view of the village.

## Asset record

- **Designs, date and issue** — VIL-18 road and banks, VIL-19 gate and field walls, VIL-20 mine entrance, SCN-06 the whole road. 25 December 2026, #486. Made by Claude.
- **Ownership and history** — made for this game. The source is `west.py`, apart from the timber of the mine entrance, which had a second pass in #495 and comes from [entrance.py](../../Scripts/Mine/entrance.py).
- **Reuse proposal** — none yet. Dry stone walls, split rails and the gate could serve another village. Nobody has asked for a second use, so they stay in this repository.
- **Reused designs** — VIL-02 firs, VIL-04 grass, VIL-11 bench, VIL-17 light, VLT-04B lantern and VLT-04E rubble, with no change to their files. The materials are those of the village, except that the iron is the Vault's, as on the doors of the barrow and the shop. The tablet uses the Vault's ashlar.
- **Player goal** — on turning round at the start, see that the road west is shut. At the gate, read why. Afterwards, see the mine from the rest place half way up and the village from the same spot.
- **Fixed constraints** — the first view of the village, every existing asset, the random order of the village's rocks and trees, and the place where the west bank stopped the player.
- **Pass conditions** — written down after the work, from the goal and the checks below. In the main view, the gate reads as shut from the start and its board can be read from the road. In the nearest view, the straps, bar and lock are clear at the gate and at the mine. The first view of the village keeps its composition. `HollowVault.WestRoad` passes, so nothing traps the player or lets them off the road. No held-back view was set aside. Performance has no budget.
- **Method, rights and cost** — new meshes from a Blender script. No download, purchase or outside service.
- **Private reference access** — not used. No private reference was opened for this work.
- **Effort** — unverified. No log was kept, so there are no minutes to give for the making, the checks or the rework.
- **Performance** — not measured. The owner has said that it is not a concern.

### Attempts

| Attempt | Seen | Change |
| --- | --- | --- |
| 1 | Hiding a fir took its shadow off the road in the first view | Hidden pieces keep their shadows. The first view now matches the old one apart from the flame and small changes in the leaves |
| 2 | The bench and the back of the gate pier caught a player who leaned into the bank | Bench and spare props moved behind the bank. The road narrows before the gate |
| 3 | A fir covered a third of the view up the first slope. Sky showed over the mine doors. The tablet did not stand out | Hid the fir, closed the gap and used a different stone |
| 4 | The village's `M_FrontageIron` has a pale blue-grey colour of its own and ignores the tint of the mesh, so the straps looked bright blue in shade | The gate, notice and mine use the Vault's `M_Iron`. The straps, staples, rings and lock now read as dark iron in the [shut](Shut.jpg) and [mine](Mine.jpg) views. No shared material or other mesh changed |
| 5 | The [owner](../sealers-mine.md#the-owners-walk) saw the tub rails and the stacked props at the mine hang in the air. They were level, and the yard falls about 1.2 m along them | Rails, sleepers and props take their height from the ground. The rails bend over the lip of the yard, and two stakes hold the props |
| 6 | The owner found the entrance short of detail on the same walk, and it looked plain beside the finished rooms | The doorway, doors, tub road and spare props are [made again](../sealers-mine/art.md#the-entrance) from the mine's own round oak, bark and iron |

### Decision

Keep, all provisional. The maker reviewed these views. The owner has walked the road, and has not seen the entrance since it was made again. Still to check are the road in motion, the sound and a packaged build.

## Rebuild

With Blender 5.2 on PATH and the game closed, run this from the repository root.

```powershell
pwsh -File ./Scripts/Village/BuildWest.ps1
```

It writes only `Content/Village/West*.uasset`. It rebuilds the hills in its scratch folder to measure them, and does not import them.

## Check it

This leans and jumps against the shut gate and its walls, returns the Namesake, then walks from the well to the mine and back with a player's keys. It repeats the road along both edges and checks the saves, a load, a retry, the haze and the reach of the wind. It runs without a sound device, so listen to the road yourself.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.WestRoad
```

Add `-CaptureRoutes` for the views, in `Saved/Screenshots/WindowsEditor`.
