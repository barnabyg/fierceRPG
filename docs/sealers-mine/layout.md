# The mine's rooms

How [The Sealers' Mine](../sealers-mine.md) is laid out, how long it takes to walk and how to try it. The [creatures](creatures.md), the [rewards](gear.md), the story and the voices are finished. The [Drift](art.md) has its art. The other rooms are still plain blocks until [#495](https://github.com/barnabyg/fierceRPG/issues/495).

## Play it

In an ordinary game, return the Namesake, ask Bryn **Is there more I can do?** and follow the west road. Before that, the doors are locked and say to ask at Bryn's forge. A character saved before the mine opened can go straight in if Bryn has already told them about it.

To start at the doors with a character who is ready for it, run this from the project root:

```powershell
pwsh -File ./Scripts/Game.ps1 Play -Mine
```

This is Walker, a Fighter at level 4 with 350 XP, which is what the shortest Barrow earns. Walker has an iron sword, a round shield, leather armour, a tonic, 24 marks and points to spend on the character sheet (**C**).

| To | Add |
| --- | --- |
| Start beside Bryn's forge | `-FromForge` |
| Carry on with an earlier trial | `-Trial`, then choose **Continue** |

These characters live with the other [trial saves](../persistence.md#where-they-are), never with your own.

## A short walk

1. Press **R** to draw your sword, then **E** at the doors. The screen goes dark for a moment and you stand in the Drift.
2. Go down into the Winding Hall. You should hear two knocks and a long scrape, again and again.
3. Enter the **Count House** and take the order from the hatch. It opens to read, and the way down is clear.
4. Cross the Stope, by the timber stages on the left or over the spoil past the Delver.
5. Follow the Ox Road. Stay by the east wall, and step off the rails when they ring.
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

Yes, against each of them. [Their page](creatures.md) has the measurements. `HollowVault.MineFight` also walks past the Pit Ox by the east wall without a scratch.

## Still to do

- **Seven rooms are plain blocks.** [#495](https://github.com/barnabyg/fierceRPG/issues/495) dresses them once the owner has approved the [Drift](art.md).
- **The doors do not open.** The hill behind them is one solid model with its surface below the lintel, and the doors are part of the front. The game takes you through in the dark. The finished entrance needs a cut in the hill and doors that move.
- Stairs stand in for ladders in the shaft and the Stope. The game has no climbing.
- Signs on the walls name things that the finished rooms should show.
- The other eight miners are heard but never seen.
- Nobody has listened to the knocking or the voices in the game.

## Checks

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Mine
```

| Scenario | Covers |
| --- | --- |
| `MineShut` | An ordinary launch keeps the doors locked until Bryn has given the lead, and depth rises smoothly on the way in |
| `MineRoutes` | The three routes, from the forge and back |
| `MineFalls` | A drop from the open edges of the shaft, the stages, the stair and the Old Workings, and the cage with somebody above, below and in it |
| `MineStory` | Every line spoken where its recording is installed, neither offer before Hakon falls, **Not yet**, every row of the table of cases, checkpoints, retry and the save that keeps the choice |
| `MineFight` | The Ox passed at a walk |
| `MineRelaunch` | Quitting and carrying on twice in one adventure |
| `MineDoorway`, `MineForge` | The two starts, and a blow from every foe |

**What they skip.** Every foe that has to fall in `MineRoutes`, `MineFalls`, `MineStory` and `MineRelaunch` is killed at once, so their times and XP say nothing about fighting. `MineRoutes` walks all the way. The others jump from place to place, and `MineFalls` starts most of its drops in mid-air.

`Test -Tests HollowVault.MineDoorway -CaptureRoutes` takes the pictures.
