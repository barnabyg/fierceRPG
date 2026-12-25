# The rough mine

A playable sketch of [The Sealers' Mine](../sealers-mine.md), in plain blocks and borrowed creatures. It is there to test the routes, the pace and the story in [#489](https://github.com/barnabyg/fierceRPG/issues/489) before anyone makes art for it. It exists only with the `-RoughMine` option. An ordinary game keeps its shut doors.

## Play it

From the project root:

```powershell
pwsh -File ./Scripts/Game.ps1 Play -RoughMine
```

You start at the mine's doors as Walker, a Fighter at level 4 with 350 XP, which is what the outline's shortest Barrow earns. Walker has an iron sword, a round shield, leather armour, a tonic, 24 marks and points to spend on the character sheet (**C**).

| To | Add |
| --- | --- |
| Start beside Bryn's forge | `-FromForge` |
| Carry on with an earlier trial | `-Trial`, then choose **Continue** |

These characters live with the other [trial saves](../persistence.md#where-they-are), never with your own. Carry on with them only with `-RoughMine`. Without it the ground under a save in the mine is not there, and the mine's papers and salvage leave the pack.

## A short walk

1. Press **R** to draw your sword, then **E** at the doors. The screen goes dark for a moment and you stand in the Drift.
2. Go down into the Winding Hall. You should hear two knocks and a long scrape, again and again.
3. Enter the **Count House** and take the order from the hatch. It opens to read, and the way down is clear.
4. Cross the Stope, by the timber stages on the left or over the spoil past the Delver.
5. Follow the Ox Road. The Pit Ox lets you by along the east wall and fights if you come close.
6. At the Fall, talk to Aud. She takes nothing until you have heard Hakon. Go through the **Drain**.
7. Beat Hakon and talk to him. **Not yet** comes first. Either give him the order or take it back to Aud. The game saves as soon as you choose.
8. The objective now says to ride the cage up. Pull the lever by the lamp, ride the cage up and go home. Tell Bryn. The adventure ends there, with 550 XP if you fought only Hakon.

Then try jumping down the shaft. You should land on the jammed cage or the stair round it, with a way back up.

## Map

North is at the top. Heights are in metres above the Barrow's floor.

```text
        3 Count House 9.6      4 Stope 9.6 down to 4.4
              |      \________________/         \
              |                                  5 Ox Road 4.4
 [doors] -- 1 Drift -- 2 Winding Hall 9.6        |      \
          12.4 to 9.6     :  shaft and cage      |       6 Old Workings 5.6
                          :                      |            |
                       7 The Fall 1.2 -----------+    one-way drop to 7
                          |  drain
                       8 Deep Heading 0.0 -- Refuge
```

The mine runs west from the doors, and the Ox Road is its far end. The slope down to the Fall comes back east, so the Fall lies under the Winding Hall.

| Room | Metres, long by wide by high | Picture |
| --- | --- | --- |
| Entrance | | ![The doors](rough-entrance.jpg) |
| 1 The Drift | 14 x 3 x 2.6 | ![The Drift](rough-1-drift.jpg) |
| 2 The Winding Hall | 10 x 10 x 4.7 | ![The Winding Hall](rough-2-winding-hall.jpg) |
| 3 The Count House | 6 x 5 x 2.8 | ![The Count House](rough-3-count-house.jpg) |
| 4 The Stope | 15 x 8, sloping | ![The Stope](rough-4-stope.jpg) |
| 5 The Ox Road | 25 x 5 x 3.2 | ![The Ox Road](rough-5-ox-road.jpg) |
| 6 The Old Workings | 11 x 10 x 2.2 | ![The Old Workings](rough-6-old-workings.jpg) |
| 7 The Fall | 18 x 8 x 6.8 | ![The Fall](rough-7-fall.jpg) |
| 8 The Deep Heading | 14 x 14 x 4.5 | ![The Deep Heading](rough-8-deep-heading.jpg) |

## Length

Measured by `HollowVault.MineRoutes`, which walks each route with the player's keys. These times are for walking only. They leave out fights, reading, talking, looking round and the cage ride of about four seconds. The shortest route runs from the hatch to the Fall. The others walk throughout.

| Leg | Shortest | Ordinary | Thorough |
| --- | ---: | ---: | ---: |
| Forge to doors | 60 m, 21 s | 60 m, 21 s | 60 m, 21 s |
| Doors to Hakon | 116 m, 35 s | 132 m, 47 s | 142 m, 51 s |
| Hakon to doors | 53 m, 19 s, by Aud and the cage | 49 m, 18 s, by the cage | 112 m, 39 s, on foot |
| Doors to forge | 60 m, 21 s | 60 m, 21 s | 60 m, 21 s |
| **Total** | **289 m, 96 s** | **301 m, 107 s** | **374 m, 132 s** |
| XP at the end, from 350 | 550 | 660 | 800 |

## Can Walker win?

`HollowVault.MineFight` fights Hakon's stand-in with real key presses, with Walker's points unspent and full health at the start. It drinks no tonic.

| Script | Walker's health at the end | Hakon |
| --- | ---: | --- |
| Blocks every blow | 100 of 100 | Falls after 7 blows, 16 s |
| Blocks half of them | 60 of 100 | Falls after 5 blows, 13 s |
| Never blocks | 0 | 10 health left |
| Walks past the Pit Ox by the east wall | 100 of 100 | |

Nothing has fought the Ox or a Delver to the end. Hakon himself will fight differently, so these figures say only that the stand-in is fair.

## What stands in for what

| In the rough mine | Stands in for |
| --- | --- |
| Vault hound, 45 health, 40 XP | Delver. It hunts by sight, so standing still does nothing. |
| Silt crab, 80 health, 70 XP | Pit Ox. It fights within 1.7 m and does not charge along the rails. |
| Keeper, 150 health, 160 XP | Hakon, fighting. His blows do not knock or scrape, and the lamps stay lit. |
| Tor's figure once he has fallen, seated, or standing with the licensed figures | Hakon, kneeling |
| Edda's figure | Aud |
| Stairs in the shaft and the Stope, and steps up to the Old Workings | Ladders and climbs. The game has no climbing. |
| Hand axe | Scaling bar |
| Leather armour, protection 2 | Miner's brigandine, protection 4 |
| Ferry fittings in the pack | Drill steels, brass lamp and ore sample |
| Crab shell and grinding stone, lower in pitch | The knocks and the scrape |
| Signs on the walls | Things that finished art would show |
| Draft lines, without voices | The lines and recordings of [#493](https://github.com/barnabyg/fierceRPG/issues/493) |

Every ID begins with `Rough.` and every item with `Rough`. None is permanent, and a later build may drop them all.

## What to judge

- **Pace.** The walking is short. Is there enough between one event and the next, and is anything too close to its neighbour?
- **Direction.** Where did you hesitate? Could you tell from the Winding Hall that the Count House is the way down?
- **Scale.** Do the rooms feel different from each other? Is any too tight to fight in?
- **Creatures.** Is each in the right place, with room to pass or to step back? Judge how they fight in [#491](https://github.com/barnabyg/fierceRPG/issues/491), not here.
- **Story.** Before you chose, did you know who was knocking, who shut the doors and whose mother she is? When did you know?
- **The question.** Did both answers seem open? Did you go back to Aud?
- **The way home.** Did you find the lever? Did you know to go to Bryn?

## Known gaps

- **The doors do not open.** The hill behind them is one solid model with its surface below the lintel, and the doors are part of the front. The rough mine takes you through in the dark. The finished entrance needs a cut in the hill and doors that move.
- The sign beside the doors still says **CLOSED**.
- Bryn talks of new iron after the order is read, but the counter does not sell any.
- The sounds have been checked in code only. Nobody has listened to them.
- The nine themselves are not shown.
- The Pit Ox can also be passed at a walk. The outline expects that to take some care.

## Taking it out

When the finished mine replaces this one, delete `VaultRough*`, `Rough*Test.cpp` and this page's `Mine...` scenarios. These hooks in shared code go too, unless the finished mine needs them:

| File in `Source/HollowVault` | Hook |
| --- | --- |
| `VaultGameMode.cpp` | Builds the rough mine in `InitGame` |
| `VaultTitle.cpp` | Starts Walker for `-RoughStart` |
| `VaultSave.cpp` | Sends `-RoughMine` saves to `Saved/Trial` |
| `VaultSnapshot.cpp` | Keeps the state of the cage |
| `VaultAutosave` | `Start` at a chosen landing, and `SaveAt` |
| `VaultInventory` | `AddProvisionalItem` |
| `VaultHound` | `Sanctuary`, for the timber stages |
| `VaultSiltCrab` | `bHoldsBankOnly` |
| `VaultPlace.cpp` | How deep the mine counts as being. Fit it to the finished rooms. |
| `VaultHUD.cpp`, `VaultPlace` | Keeps the objective in view in the mine, through `IsInMine`. The finished mine should keep this. |
| `VaultStableIdCheck.h` | The cage in `IsStateful` |

In `Scripts`, `-RoughMine` and `-FromForge` are in `Game.ps1`, `Checks.ps1` and `TestChecks.ps1`. The [README](../../README.md) and the [persistence guide](../persistence.md#where-they-are) mention the option.

## Checks

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Mine
```

| Scenario | Covers |
| --- | --- |
| `MineShut` | An ordinary launch has none of this |
| `MineRoutes` | The three routes, from the forge and back |
| `MineFalls` | A drop from the open edges of the shaft, the stages, the stair and the Old Workings, and the cage with somebody above, below and in it |
| `MineStory` | Neither offer before Hakon falls, **Not yet**, every row of the table of cases, checkpoints, retry and the save that keeps the choice |
| `MineFight` | Hakon beaten with real strikes and blocks, and the Ox passed at a walk |
| `MineRelaunch` | Quitting and carrying on twice in one adventure |
| `MineDoorway`, `MineForge` | The two starts, and a blow from every stand-in |

**What they skip.** Every foe that has to fall in `MineRoutes`, `MineFalls`, `MineStory` and `MineRelaunch` is killed at once, so their times and XP say nothing about fighting. `MineRoutes` walks all the way. The others jump from place to place, and `MineFalls` starts most of its drops in mid-air. `MineFight` starts at the end of the drain.

`Test -Tests HollowVault.MineDoorway -CaptureRoutes` takes the pictures.
