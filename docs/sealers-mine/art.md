# The art of the mine

The Drift is the first finished room of [The Sealers' Mine](../sealers-mine.md). It sets the look for the other seven, which stay as plain blocks until the owner has approved it. Issue [#495](https://github.com/barnabyg/fierceRPG/issues/495).

| Before | After |
| --- | --- |
| ![Stretched rock and square grey posts](rough-1-drift.jpg) | ![Round oak timbers, boarded walls and a tub road going down between lamps](drift.jpg) |

| The tally board | The lamp store |
| --- | --- |
| ![Nine brass tags hang under Below and none under Home](drift-tally.jpg) | ![A bench with jars, and twelve pegs with three lamps](drift-bench.jpg) |
| **Where the boards gave way** | **Back up to the doors** |
| ![Wet, rust-stained rock behind a broken wall, with stone on the floor](drift-slip.jpg) | ![The passage climbs from one timber set to the next](drift-back.jpg) |

![The inside of the doors, with the lamp store on the left and the tally board on the right](drift-doors.jpg)

## What the room says

- The Barrow is cut and laid stone with sun signs. The mine is broken grey shale held up by timber, and nobody decorated it.
- The boards on the walls thin out on the way down. The care that the owners took ran out with the daylight.
- Twelve pegs hold three lamps. Nine are missing, as nine tags are still hanging under BELOW.
- Rust marks the places where water comes down the walls. Green shows where the copper runs.

## Asset record

- **Designs, date and issue** — VLT-19 rock and floor, VLT-20 timber sets and boards, VLT-21 tub road and ironwork, VLT-22 tally board, lamp bench and door backs, SCN-07 the mine. 26 December 2026, #495. Made by Claude.
- **Ownership and history** — made for this game. First pass. [kit.py](../../Scripts/Mine/kit.py) makes the parts and [drift.py](../../Scripts/Mine/drift.py) places them.
- **Reuse proposal** — the hewn rock, peeled logs, split boards, bark, iron rods and broken stone in `kit.py` take sizes, tints and a seed, and know nothing about this room. The other seven rooms use them next. After that they could serve a mine, a cellar or a palisade elsewhere, so they are a candidate for a rough timber and rock family. Nothing has been extracted, and no second use outside this mine has been tried.
- **Reused designs** — VLT-04B lantern and the KIT-12 brass lamp, with no change to their files. The rock uses the scan in the Vault's granite, the bark uses the one on the camp's logs, and the timber uses the Heartwood grain. The iron, brass and cloth are those of the [rewards](gear.md). The room adds no texture.
- **Player goal** — on coming in, see at once that this is a mine and which way it goes. Read the board, find the tonic, and see the broken wall on the way down.
- **Fixed constraints** — the floor, walls, posts and bench of the rough layout. They are still there as hidden collision, so routes, clearances and sight lines are the same.
- **Pass conditions** — nothing solid moves, the way down is clear in the first view, and the board and the bench read from the middle of the passage. `HollowVault.MineRoutes`, `MineFalls` and `MineDoorway` pass.
- **Method, rights and cost** — new meshes from a Blender script over textures that the game already has. No download, purchase or outside service.
- **Private reference access** — not used. No private reference was opened for this work.
- **Effort** — unverified. No log was kept.
- **Performance** — not measured. The owner has said that it is not a concern.

### Attempts

| Attempt | Seen | Change |
| --- | --- | --- |
| 1 | The edges of the rock beds were jagged like saws | Each bed leans into the next over a few centimetres |
| 2 | In the game, the rock broke up into small blocks and the wood had bands | Each face is moved by whole repeats of the texture, so that its coordinates stay near zero |
| 3 | Sunlight came in through the back of the rock and striped the doors | The rock casts shadows from both sides |
| 4 | The boards and the bench were cold and dark | The first lamp hangs beside them and is stronger. Less daylight comes in round the doors |

### Still to check

- The brass tags look dull. They face away from the lamp.
- Loose stone at the foot of the walls has no collision, so a player's feet pass through it.
- The room opens onto the plain blocks of the Winding Hall.
- It has no sound of its own yet. The mine's sound comes with the other rooms.
- Nobody but the maker has looked at it, and nobody has walked it at play speed.

## Rebuild

With Blender 5.2 on PATH and the game closed, run this from the repository root. It writes only `Content/Mine/Rooms`.

```powershell
pwsh -File ./Scripts/Mine/BuildRooms.ps1
```

To take the pictures again, in `Saved/Screenshots/WindowsEditor`:

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.MineDoorway -CaptureRoutes
```

[Walk the room](layout.md) yourself with `pwsh -File ./Scripts/Game.ps1 Play -Mine`.
