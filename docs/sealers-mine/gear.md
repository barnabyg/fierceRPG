# The rewards of the mine

| The scaling bar in both hands | With the round shield | The brigandine in the pack |
| --- | --- | --- |
| ![Two gloved hands hold a long ash pole that points down the drift](bar-ready.jpg) | ![The round shield is raised beside the bar](bar-shield.jpg) | ![The brigandine and its values in the pack](brigandine-pack.jpg) |

## Scaling bar

It leans on the wall of the Stope, on the direct route and before the Pit Ox and Hakon.

| | Scaling bar | Iron sword | Hand axe | Cistern dagger |
| --- | ---: | ---: | ---: | ---: |
| Reach | **3 m** | 2.15 m | 1.85 m | 1.15 m |
| Quick, power damage | 20, 40 | 20, 45 | 26, 48 | 14, 28 |
| Time of a quick strike | 0.82 s | 0.44 s | 0.81 s | 0.26 s |
| Quick damage a second | **24** | 45 | 32 | 54 |
| Stagger | 1 | 2 | 3 | 1 |

It suits a player who wants to keep away. A miss leaves them open for longer than with any sword or dagger, and a raised shield turns it. It also blocks, and it leaves a hand for the shield. [Combat](../combat.md#strength) has its full tables.

`HollowVault.Delver`, `HollowVault.PitOx` and `HollowVault.Hakon` win with it. Hakon takes 26 seconds, against 22 with a sword and 27 with a dagger.

## Miner's brigandine

It stands on a crate in the Old Workings, which are optional. It takes 4 off each blow, where Bryn's leather takes 2. A blow of 22 from Hakon or the Ox still costs 18, so blocking matters as much as before. A sweep that nobody can block costs 18 too.

## Marks

Halvar pays half of what an item is worth.

| Find | Worth | Halvar pays |
| --- | ---: | ---: |
| Drill steels, brass lamp, ore sample | 40 each | 20 each, 60 in all |
| Scaling bar | 30 | 15 |
| Miner's brigandine | 36 | 18 |

## Levels

| | Shortest route | Everything |
| --- | --- | --- |
| Gained in the mine | 200 XP | 450 XP |
| After a quick way through the Barrow, with 350 | 550, level 5 | 800, level 6 |

The Pit Ox and the first Delver can be passed without a fight, and then the shortest route gives 200.

`HollowVault.MineRewards` takes both rewards, holds the bar with and without a shield, compares the armour and checks the prices. Add `-CaptureRoutes` for the pictures above.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.MineRewards -CaptureRoutes
```

## Asset record

![The bar, the brigandine, the drill steels, the lamp and the ore as they look in the pack](gear-portraits.jpg)

- **ID and owner:** [KIT-10, KIT-11 and KIT-12](../asset-register.md#equipment-and-interface), made by Claude on 26 December 2026 for [#494](https://github.com/barnabyg/fierceRPG/issues/494). All of it is original work for this game, with nothing from outside.
- **Player goal:** tell the bar from a sword at a glance in the hand and in the pack, and tell the brigandine from Bryn's leather.
- **Source:** [CarveMineGear.py](../../Scripts/CarveMineGear.py) makes six meshes, their textures and five pack portraits. The portraits use the same camera and lights as [the older ones](../../Scripts/PortraitStudio.py).
- **Rebuild:** close Unreal, then run `pwsh -File ./Scripts/RebuildMineGear.ps1`. It replaces [Content/Mine/Gear](../../Content/Mine/Gear).
- **Reuse:** both orders keep the passenger roll's model and portrait.
- **Not checked:** nobody has judged the lunge at play speed. The grades are provisional. Nobody has judged the finds where they lie in the [finished rooms](art.md).
- **Effort:** unverified. No log was kept.
