# What lives in the mine

How the finished creatures of the [Sealers' Mine](../sealers-mine.md) fight, what each one tells you before it strikes, and how to rebuild it. They already stand in the [rough mine](rough.md), so you can meet them there.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -RoughMine
```

## The Delver

| It moves as a heap of spoil | It comes up to listen | It bursts out |
| --- | --- | --- |
| ![A heap of broken ground with stones on it](delver-heap.jpg) | ![The Delver half out of the heap with its claws spread](delver-listens.jpg) | ![The Delver leaping from the heap](delver-burst.jpg) |

A digger as big as a badger, with claws like spades and no eyes. Its skin closed over them long ago. It knows where you are only from your footsteps.

| | |
| --- | --- |
| Health, damage, XP | 45, 14, 40 |
| How it hunts | Below the spoil, where nothing can hurt it. It follows the last footstep that it heard, within 9 m. |
| Warning | The ridge stops, and its stones rattle faster and faster. Then they fall silent for a quarter of a second, the heap sinks, and it bursts out. |
| Best answer | **Stand still when the stones rattle.** It loses you, comes up to listen and stays up for 2.3 seconds. Strike it then. |
| If you block | Right click when the rattle stops. |
| If you walk on | It bursts out where your last footstep fell. If you hurry straight away from it, it falls short. |
| Safe ground | Timber. It cannot dig through the stages or hear anyone on them. |
| After a wound | It dives in half a second, so you have time for one more blow. |

One hunts in the Stope. Two live in the Old Workings, each at its own end, and neither reaches the light under the air shaft.

`HollowVault.Delver` meets it with a sword, a dagger and an axe, with and without a shield. Standing still at every rattle beats it unhurt with each of them in four or five seconds. It also checks a timely block, a hasty one, walking on without one, a retry and the quiet ground between the pair. `HollowVault.MineRelaunch` checks that a beaten one stays beaten after you quit.

### Asset record

- **ID and owner:** [FOE-08](../asset-register.md#cast), made by Claude on 25 December 2026 for [#490](https://github.com/barnabyg/fierceRPG/issues/490). It is original work for this game. No outside models, textures, recordings or references were used.
- **Player goal:** follow the heap from 9 m, notice that it has stopped, and see at 1.5 m that the creature has no eyes and is listening.
- **Source:** [CarveDelver.py](../../Scripts/CarveDelver.py) makes six meshes, their textures and three sounds. The coat is laid over the body's own surface, so changing the body moves the hair with it. The fur texture and limb shapes come from [pelt.py](../../Scripts/Plate/pelt.py), which the vault hound now shares. The hound's meshes came out identical before and after that move.
- **Rebuild:** close Unreal, then run `pwsh -File ./Scripts/RebuildDelver.ps1`. It replaces [Content/Mine/Delver](../../Content/Mine/Delver).
- **Reuse:** `coat()` in [pelt.py](../../Scripts/Plate/pelt.py) dresses any furred creature. The Pit Ox uses it too.
- **Not checked:** nobody has listened to the sounds or judged the motion at play speed. Its grade is provisional.

## The Pit Ox

| It lowers its yoke | It hooks to the side | It falls |
| --- | --- | --- |
| ![The Pit Ox with its head down on the rails](ox-lowers.jpg) | ![The Pit Ox swinging its horns](ox-hooks.jpg) | ![The Pit Ox lying on the rails](ox-fallen.jpg) |

A draught ox, dead in its harness, that still works its shift between two tubs. An iron-shod yoke covers its front.

| | |
| --- | --- |
| Health, damage, XP | 80, 22, 70 |
| Where it fights | Along its rails. It charges at anybody on them, and hooks at anybody who comes within 1.7 m. |
| Charge | Its head goes down, the chains draw tight and the rails ring for 1.35 seconds. |
| Hook | It draws its head back for 0.85 seconds, then swings it. |
| Best answer | **Stand on the rails with a tub behind it, and step off when they ring.** It runs into the tub and is dazed for two seconds. |
| If you strike its front | The yoke turns the blow, and the game says **Yoke held**. It does not while the ox is dazed. |
| If you block | A guard on time stops both the charge and the hook. |
| Safe ground | The east wall. Fallen roof narrows it at one point, so you have to choose your moment there. |

`HollowVault.PitOx` beats it unhurt with a sword, a dagger and an axe, with and without a shield, in about ten seconds and two charges. It also checks a timely, a hasty and a missing guard against both attacks, the yoke and a retry. `HollowVault.MineFight` walks past it unhurt.

### Asset record

- **ID and owner:** [FOE-09](../asset-register.md#cast), made by Claude on 25 December 2026 for [#491](https://github.com/barnabyg/fierceRPG/issues/491). It is original work for this game, with nothing from outside.
- **Player goal:** see from the top of the Ox Road that it is big, dead and tied to its rails, and see the lowered yoke from the length of its run.
- **Source:** [CarvePitOx.py](../../Scripts/CarvePitOx.py) makes seven meshes, their textures and four sounds. Rocks, chains, timber blocks and sound files come from [carving.py](../../Scripts/Plate/carving.py), which the creatures of the mine share.
- **Rebuild:** close Unreal, then run `pwsh -File ./Scripts/RebuildPitOx.ps1`. It replaces [Content/Mine/PitOx](../../Content/Mine/PitOx).
- **Not checked:** nobody has listened to the sounds or judged the motion at play speed. Its grade is provisional.
