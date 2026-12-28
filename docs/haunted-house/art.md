# The art of Orm's House

The outside, seven rooms, two stairs and everyone in [Orm's House](../haunted-house.md). Made on 26 December 2026 and judged by its maker from still views. The owner has not seen it yet.

| From the road | The hall |
| --- | --- |
| ![A shuttered house of stone and timber with one lit window under a scorched eave](front.jpg) | ![A gallery on two posts, with the burned side of the hall in the dark](hall.jpg) |
| **What is left of the main stair** | **The dining room** |
| ![Five steps climb into blackened plaster](burned-stair.jpg) | ![A long table under a cloth, laid at the far end](dining.jpg) |
| **The kitchen** | **The gallery** |
| ![A fire burns in the hearth, with a skeleton on the flags](kitchen.jpg) | ![Lamps along a wall where the plaster has come away](gallery.jpg) |
| **The portrait** | **Eira's room** |
| ![A tall man in black behind a small girl with a candle](portrait.jpg) | ![A pale girl on a stool under a bright window, with burned walls round it](eira-room.jpg) |
| **The study** | **The cellar** |
| ![Orm at a lamp, between bookshelves and a desk](study.jpg) | ![Racks of jars and barrels, and a skeleton on the floor](cellar.jpg) |

## The dead

| A shade in the dark | A shade in lamplight |
| --- | --- |
| ![A hanging blue sheet with a hollow face, and the skeleton in the next room seen through it](shade-dark.jpg) | ![The same sheet, white beside a lit lamp](shade-lit.jpg) |
| **Orm calls for every lamp** | **Orm on his knees** |
| ![A tall figure with both arms raised in a dark room](orm-moans.jpg) | ![A gaunt, bearded face with long wet hair](orm-kneels.jpg) |
| **Eira** | **The two together** |
| ![A girl with a plait, pale blue at the edges](eira.jpg) | ![Eira in warm light beside her father](together.jpg) |

- **Light tells the player the rule.** A shade is blue and can be seen through while a blade would pass through it, and white and solid when it can be hurt.
- **Orm is black against the dark** with a thin pale edge, so he is seen by what he hides.
- **Eira is the one warm thing upstairs.** Her candle stands in the window behind her.
- **The burn runs through the house.** Soot spreads from the stair up to her door, and her window is scorched outside.
- With every lamp out, a little moonlight still shows walls and skeletons. The first build was completely black.

## Asset record

- **Designs, date and issue** — VIL-21 the outside of the house, VLT-27 its walls, floors and ceilings, VLT-28 its furniture and lamps, SCN-08 the whole house, NPC-09 Eira, FOE-11 shade, FOE-12 bones, FOE-13 Orm, KIT-13 Orm's sabre, KIT-14 candle and candlesticks. 26 December 2026. Made by Claude at the owner's request for a haunted house.
- **Ownership and history** — made for this game. First pass. [build.py](../../Scripts/House/build.py) has the walls, floors and furniture, and [rooms.py](../../Scripts/House/rooms.py), [front.py](../../Scripts/House/front.py) and [figures.py](../../Scripts/House/figures.py) place and shape everything. They use the mine's [kit.py](../../Scripts/Mine/kit.py) and [carpentry.py](../../Scripts/Mine/carpentry.py). Eira comes from the [project's own figure builder](../cast-guide.md), from [Eira.json](../../Scripts/Humans/Eira.json).
- **Reuse proposal** — `Room` in `build.py` makes a plastered room with openings, panelling, boards or flags, beams and soot from a few numbers. It could serve any old house. Nothing has been extracted, and no use outside this house has been tried. This is the second place to use the mine's kit, which supports [that proposal](../sealers-mine/art.md#asset-record).
- **Reused designs** — textures from the Vault, the camp, the mine and its rewards, and the passenger roll for Halvar's letter. The house adds no texture.
- **Player goal** — from the road, notice the one lit window. In each room, see the lamps, the way on and anything that can be read or taken.
- **Pass conditions** — no gap shows the sky or the next room, a shade that can be hurt looks different from one that can't, and a skeleton can be made out with every lamp out. `HollowVault.HouseDoorway`, `HouseRoutes`, `HouseStory`, `HouseLight`, `HouseFight`, `HouseShop` and `HouseReturn` pass.
- **Method, rights and cost** — new meshes from Blender scripts, and sounds made from noise and sine waves by [sounds.py](../../Scripts/House/sounds.py). No recording, download, purchase or outside service. The [terms of the older inputs](../adventure.md#asset-audit) still apply to the textures.
- **Private reference access** — not used.
- **Effort** — unverified. No log was kept.
- **Performance** — not measured. The owner has said that it is not a concern.

### Attempts

| Attempt | Seen | Change |
| --- | --- | --- |
| 1 | Sky showed between floorboards, behind lost plaster and through the windows | A dark box stands round the rooms and another inside the outer walls, and a dark sheet lies under the boards |
| 2 | Lost plaster had square edges like missing tiles | The plaster thins and sinks behind the stone instead of being cut |
| 3 | Orm was flat blue, and Eira glowed too strongly to have a face | Weaker edges, a small light from one side of him and one in front of her |
| 4 | When the candle was lit, Eira stood behind the dialogue box | She stands beside her father at the height of his face |
| 5 | Nothing at all could be seen with the lamps out | Fifteen times the moonlight, with none of it caught in the haze |
| 6 | Unreal warned about squeezed textures and faces with no width | The export leaves out such faces and maps the rest again |

### Rebuild

From the repository root, with Blender 5.2 and Unreal 5.9:

```powershell
pwsh -File ./Scripts/House/Build.ps1
```

```powershell
pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Eira
```

The first takes about two minutes and writes `Content/OrmsHouse`. The second writes `Content/Eira`.

### Still to check

- Nobody has listened to the sounds in the game. They were judged from their spectrum.
- Nobody has watched the shades, the bones or Orm move at play speed.
- The front of the house faces away from the sun, so it is dark all day.
- The portrait is simple close up.
- Eira looks older than ten.
