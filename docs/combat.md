# The echo stone

Use the [Windows, PowerShell 7 and Unreal 5.9 prerequisites](../README.md#play-on-windows). From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Timing -Launch -CombatRoom
```

Take Sunbrand and the Cistern dagger from the table on your left with E. Take the round shield from the right table. Press R to draw Sunbrand. Leave the shield in the pack for the first attempt.

## Practise a block

Face the echo stone straight ahead. Press E to call a returning blow without damaging the stone. Watch the orange glow brighten. **Right click once when it flashes white.** Look for recoil, a metallic ring and **Blocked**. With full stamina, Sunbrand leaves you at 85. For the same exercise with the round shield, equip it in Tab, let stamina refill and repeat. A catch leaves you at 94.

Unequip the shield and try holding right mouse about half a second after pressing E. Sunbrand drops after 300 ms. The shield lasts 450 ms. Once the guard drops, the next 400 ms are recovery. A hit then shows **Too early** and costs 20 health. Holding or clicking again during recovery cannot start another attempt. Release and click afresh after recovery. A late click leaves damage in place. **Guard exhausted** means you need to rest.

Each attempt protects against one hit from any direction. A miss costs no stamina. Esc freezes the window. Opening the pack or stowing cancels it. A click during a committed strike is ignored.

## Compare weapons

Aim the centre dot at the stone. The bar at the top of the screen should read **Echo stone** and **100 / 100**. After two close dagger thrusts it should read **72 / 100**. Look away to hide it, then aim back to check the remaining health. The same display works on dungeon foes.

1. Open Tab, select Sunbrand, then press Enter. Highlight the dagger. Its portrait and handling appear alongside Sunbrand's values. Sunbrand has 2.15 m reach, costs 20 stamina on a quick cut and has 2 stagger. The dagger has 1.15 m reach, costs 12 stamina and has 1 stagger. The main-hand label stays on Sunbrand until you confirm the swap.
2. Equip the dagger and close Tab. Press R to draw, then tap left mouse from your starting position. The thrust falls short. Step closer and tap twice, about a third of a second apart. Each thrust removes 14 health from the stone. With the shield unequipped, right click on the flash to catch the returning echo for 15 stamina. Press R to stow.
3. Switch to Sunbrand in Tab and draw again. Tap left mouse twice with a short recovery between presses for a crossing cut and a rising return cut. Hold left until **Power** appears and release for an overhead cut. Right click on the flash to see the weapon recoil. Either weapon can block.
4. Step back and tap repeatedly. Misses still spend stamina. At exhaustion another tap should request rest. Wait for recovery and try again. Opening Tab or the character sheet during a hold cancels it, even if you release after closing it.

## Strength

Every point of Strength adds damage to a weapon's strikes. Two properties of the item set the amount. The total is rounded down, so with the axe a point adds 3 and 4 to a quick strike in turn. The [character sheet](inventory.md#character-sheet) shows what the next point adds.

| Weapon | Quick damage per point | Power damage per point |
| --- | --- | --- |
| Iron sword, Sunbrand | +3 | +1 |
| Cistern dagger | +2 | +3 |
| Hand axe | +3.5 | +2.5 |
| Scaling bar | +3 | +2 |
| Orm's sabre | +2 | +3 |

`FVaultAttributes` in [VaultAttributes.h](../Source/HollowVault/VaultAttributes.h) works out the damage, along with maximum health and stamina. `FVaultBuild` adds the [skills](#skills). Combat, the HUD, the pack and the character sheet all ask them. A menu can ask it about a point that is not spent yet.

A fighter can have at most 7 points: 2 at creation and one for each [level](inventory.md#level-increases) from 2 to 6. The barrow gives level 3 before the keeper, so at most 4 points count there. The Delver, the Pit Ox and Hakon are in [the mine](sealers-mine/creatures.md), where all seven can count. The scaling bar comes from there too.

The dead of [Orm's House](haunted-house.md#light) are in the tables too, and so is the sabre from its cellar. The numbers count only strikes that land in lamplight: a shade or Orm takes nothing in the dark, and bones get up again. The dark man is Orm, before the player knows his name.

### Hits to kill

The columns are points of Strength. The frost keeper appears only with `-FrostKeeper`.

<!-- strength-table -->

| Weapon | Attack | Against | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | Quick | Damage | 20 | 23 | 26 | 29 | 32 | 35 | 38 | 41 |
| Iron sword, Sunbrand | Quick | Ink moth, Root wisp, Shade, 40 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Iron sword, Sunbrand | Quick | Delver, 45 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Bones, Silt Crab, Steward's bones, 50 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Vault hound, 55 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Bell Warden, Oathbound sentinel, 60 health | 3 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Frost keeper, 65 health | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Pit Ox, 80 health | 4 | 4 | 4 | 3 | 3 | 3 | 3 | 2 |
| Iron sword, Sunbrand | Quick | Barrow keeper, 90 health | 5 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |
| Iron sword, Sunbrand | Quick | Hakon, 150 health | 8 | 7 | 6 | 6 | 5 | 5 | 4 | 4 |
| Iron sword, Sunbrand | Quick | The dark man, 160 health | 8 | 7 | 7 | 6 | 5 | 5 | 5 | 4 |
| Iron sword, Sunbrand | Power | Damage | 45 | 46 | 47 | 48 | 49 | 50 | 51 | 52 |
| Iron sword, Sunbrand | Power | Ink moth, Root wisp, Shade, 40 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Iron sword, Sunbrand | Power | Delver, 45 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Iron sword, Sunbrand | Power | Bones, Silt Crab, Steward's bones, 50 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Iron sword, Sunbrand | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Frost keeper, 65 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Pit Ox, 80 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Barrow keeper, 90 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Hakon, 150 health | 4 | 4 | 4 | 4 | 4 | 3 | 3 | 3 |
| Iron sword, Sunbrand | Power | The dark man, 160 health | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 4 |
| Cistern dagger | Quick | Damage | 14 | 16 | 18 | 20 | 22 | 24 | 26 | 28 |
| Cistern dagger | Quick | Ink moth, Root wisp, Shade, 40 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Quick | Delver, 45 health | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Cistern dagger | Quick | Bones, Silt Crab, Steward's bones, 50 health | 4 | 4 | 3 | 3 | 3 | 3 | 2 | 2 |
| Cistern dagger | Quick | Vault hound, 55 health | 4 | 4 | 4 | 3 | 3 | 3 | 3 | 2 |
| Cistern dagger | Quick | Bell Warden, Oathbound sentinel, 60 health | 5 | 4 | 4 | 3 | 3 | 3 | 3 | 3 |
| Cistern dagger | Quick | Frost keeper, 65 health | 5 | 5 | 4 | 4 | 3 | 3 | 3 | 3 |
| Cistern dagger | Quick | Pit Ox, 80 health | 6 | 5 | 5 | 4 | 4 | 4 | 4 | 3 |
| Cistern dagger | Quick | Barrow keeper, 90 health | 7 | 6 | 5 | 5 | 5 | 4 | 4 | 4 |
| Cistern dagger | Quick | Hakon, 150 health | 11 | 10 | 9 | 8 | 7 | 7 | 6 | 6 |
| Cistern dagger | Quick | The dark man, 160 health | 12 | 10 | 9 | 8 | 8 | 7 | 7 | 6 |
| Cistern dagger | Power | Damage | 28 | 31 | 34 | 37 | 40 | 43 | 46 | 49 |
| Cistern dagger | Power | Ink moth, Root wisp, Shade, 40 health | 2 | 2 | 2 | 2 | 1 | 1 | 1 | 1 |
| Cistern dagger | Power | Delver, 45 health | 2 | 2 | 2 | 2 | 2 | 2 | 1 | 1 |
| Cistern dagger | Power | Bones, Silt Crab, Steward's bones, 50 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Bell Warden, Oathbound sentinel, 60 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Frost keeper, 65 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Pit Ox, 80 health | 3 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Barrow keeper, 90 health | 4 | 3 | 3 | 3 | 3 | 3 | 2 | 2 |
| Cistern dagger | Power | Hakon, 150 health | 6 | 5 | 5 | 5 | 4 | 4 | 4 | 4 |
| Cistern dagger | Power | The dark man, 160 health | 6 | 6 | 5 | 5 | 4 | 4 | 4 | 4 |
| Hand axe | Quick | Damage | 26 | 29 | 33 | 36 | 40 | 43 | 47 | 50 |
| Hand axe | Quick | Ink moth, Root wisp, Shade, 40 health | 2 | 2 | 2 | 2 | 1 | 1 | 1 | 1 |
| Hand axe | Quick | Delver, 45 health | 2 | 2 | 2 | 2 | 2 | 2 | 1 | 1 |
| Hand axe | Quick | Bones, Silt Crab, Steward's bones, 50 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Hand axe | Quick | Vault hound, 55 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Bell Warden, Oathbound sentinel, 60 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Frost keeper, 65 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Pit Ox, 80 health | 4 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Barrow keeper, 90 health | 4 | 4 | 3 | 3 | 3 | 3 | 2 | 2 |
| Hand axe | Quick | Hakon, 150 health | 6 | 6 | 5 | 5 | 4 | 4 | 4 | 3 |
| Hand axe | Quick | The dark man, 160 health | 7 | 6 | 5 | 5 | 4 | 4 | 4 | 4 |
| Hand axe | Power | Damage | 48 | 50 | 53 | 55 | 58 | 60 | 63 | 65 |
| Hand axe | Power | Ink moth, Root wisp, Shade, 40 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Delver, 45 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Bones, Silt Crab, Steward's bones, 50 health | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Vault hound, 55 health | 2 | 2 | 2 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Hand axe | Power | Frost keeper, 65 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Hand axe | Power | Pit Ox, 80 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Power | Barrow keeper, 90 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Power | Hakon, 150 health | 4 | 3 | 3 | 3 | 3 | 3 | 3 | 3 |
| Hand axe | Power | The dark man, 160 health | 4 | 4 | 4 | 3 | 3 | 3 | 3 | 3 |
| Scaling bar | Quick | Damage | 20 | 23 | 26 | 29 | 32 | 35 | 38 | 41 |
| Scaling bar | Quick | Ink moth, Root wisp, Shade, 40 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Scaling bar | Quick | Delver, 45 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Quick | Bones, Silt Crab, Steward's bones, 50 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Quick | Vault hound, 55 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Quick | Bell Warden, Oathbound sentinel, 60 health | 3 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Scaling bar | Quick | Frost keeper, 65 health | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Scaling bar | Quick | Pit Ox, 80 health | 4 | 4 | 4 | 3 | 3 | 3 | 3 | 2 |
| Scaling bar | Quick | Barrow keeper, 90 health | 5 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |
| Scaling bar | Quick | Hakon, 150 health | 8 | 7 | 6 | 6 | 5 | 5 | 4 | 4 |
| Scaling bar | Quick | The dark man, 160 health | 8 | 7 | 7 | 6 | 5 | 5 | 5 | 4 |
| Scaling bar | Power | Damage | 40 | 42 | 44 | 46 | 48 | 50 | 52 | 54 |
| Scaling bar | Power | Ink moth, Root wisp, Shade, 40 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Scaling bar | Power | Delver, 45 health | 2 | 2 | 2 | 1 | 1 | 1 | 1 | 1 |
| Scaling bar | Power | Bones, Silt Crab, Steward's bones, 50 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Scaling bar | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Power | Frost keeper, 65 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Power | Pit Ox, 80 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Power | Barrow keeper, 90 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Scaling bar | Power | Hakon, 150 health | 4 | 4 | 4 | 4 | 4 | 3 | 3 | 3 |
| Scaling bar | Power | The dark man, 160 health | 4 | 4 | 4 | 4 | 4 | 4 | 4 | 3 |
| Orm's sabre | Quick | Damage | 18 | 20 | 22 | 24 | 26 | 28 | 30 | 32 |
| Orm's sabre | Quick | Ink moth, Root wisp, Shade, 40 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Quick | Delver, 45 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Quick | Bones, Silt Crab, Steward's bones, 50 health | 3 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Orm's sabre | Quick | Vault hound, 55 health | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Orm's sabre | Quick | Bell Warden, Oathbound sentinel, 60 health | 4 | 3 | 3 | 3 | 3 | 3 | 2 | 2 |
| Orm's sabre | Quick | Frost keeper, 65 health | 4 | 4 | 3 | 3 | 3 | 3 | 3 | 3 |
| Orm's sabre | Quick | Pit Ox, 80 health | 5 | 4 | 4 | 4 | 4 | 3 | 3 | 3 |
| Orm's sabre | Quick | Barrow keeper, 90 health | 5 | 5 | 5 | 4 | 4 | 4 | 3 | 3 |
| Orm's sabre | Quick | Hakon, 150 health | 9 | 8 | 7 | 7 | 6 | 6 | 5 | 5 |
| Orm's sabre | Quick | The dark man, 160 health | 9 | 8 | 8 | 7 | 7 | 6 | 6 | 5 |
| Orm's sabre | Power | Damage | 32 | 35 | 38 | 41 | 44 | 47 | 50 | 53 |
| Orm's sabre | Power | Ink moth, Root wisp, Shade, 40 health | 2 | 2 | 2 | 1 | 1 | 1 | 1 | 1 |
| Orm's sabre | Power | Delver, 45 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Orm's sabre | Power | Bones, Silt Crab, Steward's bones, 50 health | 2 | 2 | 2 | 2 | 2 | 2 | 1 | 1 |
| Orm's sabre | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Power | Frost keeper, 65 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Power | Pit Ox, 80 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Orm's sabre | Power | Barrow keeper, 90 health | 3 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Orm's sabre | Power | Hakon, 150 health | 5 | 5 | 4 | 4 | 4 | 4 | 3 | 3 |
| Orm's sabre | Power | The dark man, 160 health | 5 | 5 | 5 | 4 | 4 | 4 | 4 | 4 |

<!-- /strength-table -->

### Why these amounts

Foes in the barrow have between 40 and 90 health, so a little extra damage often changes no hit count at all. These were chosen by comparing whole numbers from 1 to 5 for quick strikes and 0 to 5 for power strikes. The axe was compared again on 24 December 2026 with halves, thirds and quarters from 0 to 6.

- **Few wasted points.** Every point saves a hit against someone with every weapon. A sword's sixth point helps only against Hakon, and nobody can reach it in the barrow.
- **Why the axe has halves.** At +3 and +2 its third point saved no hit, and a player can have three before the keeper. Whole numbers fill that gap only with +3 to power strikes, which would fell a sentinel in one at 4 points, or +5 to quick strikes, which would fell a wisp in one after three. +3.5 and +2.5 is the smallest change in halves that wastes none of the seven points while the axe hits at least as hard as a sword and no strike fells a sentinel at 4 points. The third point now fells the hound with one power strike, and the fourth fells a wisp or moth with one quick strike.
- **Each weapon keeps its use.** The swords gain most from quick strikes and keep their reach. The dagger gains most from power strikes, which stay cheap at 26 stamina but need the player within 1.15 m. The axe still opens a raised shield and hits hardest of all with both strikes.
- **The scaling bar buys distance.** It strikes from 3 m, against 2.15 m for a sword, and does as much with each quick strike. It pays with time: 0.82 seconds for a quick strike instead of 0.44, and the least damage a second of any weapon. With 1 stagger, a raised shield turns it. Hakon falls to it in 26 seconds, where a sword takes 22.
- **The sabre buys time.** It strikes from 1.95 m, a little less than a sword, and a quick strike takes 0.34 seconds. That suits the short time that a shade stands in the light. A blow does 18, so against most foes it needs one strike more, and a raised shield turns it.
- **Fights stay fights.** A sword power strike already fells a wisp or moth. With up to 4 points no sword fells anything larger in one hit. The dagger fells a wisp or moth from the fourth. The axe fells the crab from the first point, but only from the side, because the shell turns every strike from the front. It fells the hound from the third, but the axe lies beyond the hound. No weapon fells a sentinel, the Bell Warden or the keeper in one hit with 4 points.

These are hit counts, not play results. [Scripted fighters](#builds-in-the-barrow) have played the direct route with points spent. How the fights feel to a person is still unknown.

`HollowVault.Attributes` works the table out from the foes in the adventure and the items in the game, and compares it with this page. It also names the points that save no hit, and checks that no strike with 4 points fells a foe with 60 health or more. If you change a foe, a weapon or the rule on purpose, run it, replace the table with the `StrengthTable` rows from `Saved/Checks/TestsAttributes.txt` and check the reasons above.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Attributes
```

## Skills

A fighter earns a skill point at levels 2, 4 and 6 and learns skills on the [character sheet](inventory.md#character-sheet). A learned skill cannot be changed for another.

| Skill | What it does | What the player notices |
| --- | --- | --- |
| **Long Guard** | A guard lasts 100 ms longer: 400 ms with a weapon and 550 ms with the shield | **Blocked   Long Guard** and a low ring, when the blow lands in the added time |
| **Riposte** | The first quick strike within 1.5 seconds of a block does 10 more damage | **Riposte ready** and a high ring after the block. The words stay until the bonus goes. **Riposte** and a sharper blow when it lands. |
| **Second Wind** | A block gives back half its stamina cost, rounded down: 7 of 15 with a weapon and 3 of 6 with the shield | **+7 stamina** beside **Blocked**, and a breath |
| **Heavy Hand** | A power strike takes 40% less time to charge: 288 ms with a sword, 228 ms with the dagger, 408 ms with the axe and 330 ms with the scaling bar | The weapon rises faster and **Power   Release** comes sooner |
| **Breaker** | A power strike has 1 more [stagger](#stagger). A sword's then breaks a raised shield, for half damage. An axe's stops an attack that a foe is winding up. | **Breaker** after the health that is left, and a low ring, when the strike did either |
| **Steady Breath** | Stamina returns 40% faster, 35 a second instead of 25 | The stamina gauge pales while it fills |

**Blocked** and its ring always come first, and so does the word for a hit. The cues reuse the sounds of a block, a swing and a hit at other pitches.

- **Riposte** counts from the block to the release of the quick strike. A miss, or a shield in the way, uses it up. A power strike neither gets the bonus nor uses it. Stowing, opening the pack, the sheet or any other menu, a retry and loading all clear it. Nothing about it is saved.
- **Second Wind** pays after the block. The player needs the full cost first, and spending the last of their stamina still exhausts them until 30.
- **Breaker** changes no quick strike. A power strike of the dagger or the bar has 2 stagger with it, which is too light for either effect. The description says so, and the sheet shows the stagger of a power strike with the equipped weapon.
- **Steady Breath** leaves the 0.65 second wait before stamina returns as it was. An exhausted player still has to reach 30.
- Learning a skill changes nothing in progress. A guard that is already up keeps its time.

### Stagger

| Stagger | Strikes that have it | What it does |
| --- | --- | --- |
| 1 | Dagger, scaling bar | A raised shield turns it |
| 2 | Sword, and a power strike of the dagger or the bar with Breaker | A raised shield turns it |
| 3 | Axe, and the sword's power strike with Breaker | Breaks a sentinel's raised shield and leaves it open for 1.48 seconds |
| 4 | The axe's power strike with Breaker | Also stops the hound during its scrape, the keeper during its warning or the crab with its claw raised. They stay open for 1.75, 0.94 and 0.75 seconds, as they do after an attack. |

More stagger also makes a foe jolt further, and delays a surviving wisp's next bolt by 0.35 seconds a point. Nothing stops a hound that has sprung. No stagger opens the front of the crab's shell or the Bell Warden's guard.

### Why these skill amounts

These come from the numbers in the game. [Builds in the barrow](#builds-in-the-barrow) tests them in fights. Those fights changed Heavy Hand from 30% to 40%.

- **Long Guard adds the same time to every guard.** That is a third more with a blade and a little less than a quarter with the shield, so it helps most where the timing is tightest. Every foe warns for at least 780 ms, and a shield guard still ends after 550. Raising it at the first sign of an attack still fails, and so does holding it. The 400 ms recovery is unchanged.
- **Riposte adds damage instead of multiplying it.** Half as much again would let an axe with 4 points of Strength fell a sentinel or the Bell Warden with one quick strike, which [no strike should](#why-these-amounts). With 10 it does 50. Without Strength, two ripostes save at least one hit against the hound, a sentinel and the keeper with every weapon, as the table shows. It is still weaker than a power strike and costs 20 stamina instead of 45.
- **1.5 seconds** is about as long as a sentinel stays open after its swing (1.48 s). The keeper (0.94 s) and the crab (0.98 s after the snap begins) recover sooner, so there the foe sets the limit.
- **Second Wind is a share of the cost**, so no block can ever gain stamina, whatever the guard costs. A flat 7 would have made shield blocks a source of it. A sword block and a quick strike together cost 28 instead of 35.

- **Heavy Hand takes a share of the charge**, so it works alike with every weapon. At 40% power strikes draw level with quick ones: 2% more damage in the same time with a sword, the same with the axe and less with the dagger. They cost as much stamina as before. A quick strike still starts at once and wastes less on a foe that is nearly dead, so tapping keeps its use. The gain is in short openings: an axe's power strike lands 818 ms after the press instead of 1,090, inside the keeper's 940 ms. At 30% it was useless with a sword, as [the fights showed](#what-each-choice-is-worth).
- **Breaker adds 1.** With 2 the dagger would break shields for the 26 stamina of an axe's quick strike, and the sword would stop attacks as well.
- **The shield takes half of a blow that only Breaker forces through.** At full damage a sword would fell a sentinel for 65 stamina in 1.32 seconds, sooner and cheaper than an axe without Strength. With half, the axe always costs less, as the table below shows, though without 2 points of Strength the sword is still 0.15 seconds quicker overall. It also breaks a shield with any strike, needs no skill for it, and opens the guard in 290 ms against 730 ms, or 538 ms with Heavy Hand. A sword keeps its longer reach. With the axe itself nothing is halved.
- **An axe user gets something else**, because their strikes break shields already. Only 4 stagger stops an attack, and only the axe can reach it, so no fight changes for a character without Breaker. Without Strength, the axe leaves the hound at 7, the crab at 2 and the keeper at 42 health, so stopping the attack spares the player a blow. From 3 points of Strength the hound falls to that strike anyway, and the crab from 1. Against the keeper it always counts.
- **Breaker is not for a dagger or a scaling bar.** All it gives them is a slightly longer pause from a wisp.
- **Steady Breath changes the rate, not the wait.** A shorter wait would help the slow axe most, whose quick strikes already leave room to recover, and would do little for a sword between quick strikes. 40% gives 10 more stamina for each second of rest. A point of Endurance gives 10 more once, before the first rest. Endurance does not speed up rest, and Steady Breath does not make one long exchange any longer, so neither replaces the other. From empty, exhaustion lasts 1.51 seconds instead of 1.85, and a full 100 takes 3.51 instead of 4.65.

Power strikes against quick strikes, without Strength. The time runs from the press until the next strike can start.

| Weapon | Strike | Time | Damage a second | Damage per stamina |
| --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | Quick strike | 0.44 s | 45.5 | 1.00 |
| Iron sword, Sunbrand | Power strike | 1.16 s | 38.8 | 1.00 |
| Iron sword, Sunbrand | Power strike with Heavy Hand | 0.97 s | 46.5 | 1.00 |
| Cistern dagger | Quick strike | 0.26 s | 53.8 | 1.17 |
| Cistern dagger | Power strike | 0.82 s | 34.1 | 1.08 |
| Cistern dagger | Power strike with Heavy Hand | 0.67 s | 41.9 | 1.08 |
| Hand axe | Quick strike | 0.81 s | 32.1 | 1.00 |
| Hand axe | Power strike | 1.77 s | 27.1 | 0.98 |
| Hand axe | Power strike with Heavy Hand | 1.50 s | 32.0 | 0.98 |
| Scaling bar | Quick strike | 0.82 s | 24.4 | 1.00 |
| Scaling bar | Power strike | 1.63 s | 24.5 | 1.00 |
| Scaling bar | Power strike with Heavy Hand | 1.41 s | 28.4 | 1.00 |
| Orm's sabre | Quick strike | 0.34 s | 52.9 | 1.29 |
| Orm's sabre | Power strike | 1.00 s | 32.0 | 1.00 |
| Orm's sabre | Power strike with Heavy Hand | 0.82 s | 38.8 | 1.00 |

Felling a sentinel through its raised shield, from the first press to the last hit. The sword opens with a power strike and Breaker, then taps. The axe only taps and has no skill.

| Strength | Sword | Axe |
| --- | --- | --- |
| 0 or 1 | 85 stamina, 1.76 s | 78 stamina, 1.91 s |
| 2 to 4 | 85 stamina, 1.76 s | 52 stamina, 1.10 s |

Quick strikes to kill without Strength, when at most none, one or two of them are ripostes:

| Weapon | Foe's health | None | One | Two |
| --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | 40 | 2 | 2 | 2 |
| Iron sword, Sunbrand | 45 | 3 | 2 | 2 |
| Iron sword, Sunbrand | 50 | 3 | 2 | 2 |
| Iron sword, Sunbrand | 55 | 3 | 3 | 2 |
| Iron sword, Sunbrand | 60 | 3 | 3 | 2 |
| Iron sword, Sunbrand | 65 | 4 | 3 | 3 |
| Iron sword, Sunbrand | 80 | 4 | 4 | 3 |
| Iron sword, Sunbrand | 90 | 5 | 4 | 4 |
| Iron sword, Sunbrand | 150 | 8 | 7 | 7 |
| Iron sword, Sunbrand | 160 | 8 | 8 | 7 |
| Cistern dagger | 40 | 3 | 3 | 2 |
| Cistern dagger | 45 | 4 | 3 | 2 |
| Cistern dagger | 50 | 4 | 3 | 3 |
| Cistern dagger | 55 | 4 | 4 | 3 |
| Cistern dagger | 60 | 5 | 4 | 3 |
| Cistern dagger | 65 | 5 | 4 | 4 |
| Cistern dagger | 80 | 6 | 5 | 5 |
| Cistern dagger | 90 | 7 | 6 | 5 |
| Cistern dagger | 150 | 11 | 10 | 10 |
| Cistern dagger | 160 | 12 | 11 | 10 |
| Hand axe | 40 | 2 | 2 | 2 |
| Hand axe | 45 | 2 | 2 | 2 |
| Hand axe | 50 | 2 | 2 | 2 |
| Hand axe | 55 | 3 | 2 | 2 |
| Hand axe | 60 | 3 | 2 | 2 |
| Hand axe | 65 | 3 | 3 | 2 |
| Hand axe | 80 | 4 | 3 | 3 |
| Hand axe | 90 | 4 | 4 | 3 |
| Hand axe | 150 | 6 | 6 | 5 |
| Hand axe | 160 | 7 | 6 | 6 |
| Scaling bar | 40 | 2 | 2 | 2 |
| Scaling bar | 45 | 3 | 2 | 2 |
| Scaling bar | 50 | 3 | 2 | 2 |
| Scaling bar | 55 | 3 | 3 | 2 |
| Scaling bar | 60 | 3 | 3 | 2 |
| Scaling bar | 65 | 4 | 3 | 3 |
| Scaling bar | 80 | 4 | 4 | 3 |
| Scaling bar | 90 | 5 | 4 | 4 |
| Scaling bar | 150 | 8 | 7 | 7 |
| Scaling bar | 160 | 8 | 8 | 7 |
| Orm's sabre | 40 | 3 | 2 | 2 |
| Orm's sabre | 45 | 3 | 2 | 2 |
| Orm's sabre | 50 | 3 | 3 | 2 |
| Orm's sabre | 55 | 4 | 3 | 2 |
| Orm's sabre | 60 | 4 | 3 | 3 |
| Orm's sabre | 65 | 4 | 4 | 3 |
| Orm's sabre | 80 | 5 | 4 | 4 |
| Orm's sabre | 90 | 5 | 5 | 4 |
| Orm's sabre | 150 | 9 | 8 | 8 |
| Orm's sabre | 160 | 9 | 9 | 8 |

`HollowVault.SkillRules` checks the amounts and who may learn a skill. It also works out the three tables above from the game and fails if this page differs. After a deliberate change, copy its `SkillTable` rows from `Saved/Checks/TestsSkillRules.txt`. `HollowVault.SkillFight` fights the echo stone with and without each of the three guard skills. `HollowVault.SkillStrikes` does the same for the other three, and takes Breaker to a sentinel, the hound, the keeper and the crab.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Skill
```

### Try the skills

From the repository root, start the resource room and solve the mural as in [level increases](inventory.md#level-increases).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

1. Press C, go down to **Riposte** and learn it. **Riposte damage** should go from **None** to 30 with Sunbrand equipped.
2. Fight the hound in the cistern. Block with a right click as the mask lifts. Expect **Blocked   Riposte ready**. Click left at once. The notice should say **Riposte** and the hound should lose 30 health. The next cut takes 20.
3. Block again and wait two seconds. **Riposte ready** should go, and a cut takes 20.

To feel the other three, start a new fight for each one. Skills cannot be exchanged, so launch again before learning the next.

- **Heavy Hand.** Hold left for about a third of a second with Sunbrand. **Power   Release** should already show. Without the skill it needs half a second.
- **Breaker.** Hold a power strike with Sunbrand, walk up to the bridge guard while its shield is up and release. Expect **Hit   38 health   Breaker**, a twist to one side and time for two quick cuts, which fell it.
- **Steady Breath.** Sprint until exhausted and stop. The gauge should turn pale after a moment and fill in about three seconds.

### Add a skill

Add a row to the `VaultSkills` section of [DefaultGame.ini](../Config/DefaultGame.ini) with an ID that never changes. In its description, write the name of a value in braces, such as `{GuardMs}`, to show the number. For an effect that no skill has yet, add a value to `FVaultSkill`, use it in `FVaultBuild`, and let combat and the sheet ask for the result there.

## Builds in the barrow

Three contrasting builds and a fighter who spends nothing. Points and skills are the ones that the XP allows at each fight: 3 points and a skill from the mural on, and the fourth point at 200 XP.

| Build | Points | Skill | Gear in the table |
| --- | --- | --- | --- |
| Standard fighter | None | None | Iron sword |
| Shieldbreaker | Strength | Breaker | Hand axe, from the armoury on |
| Duellist | Vigour | Riposte | Cistern dagger and round shield |
| Heavy hitter | Endurance | Heavy Hand | Iron sword |

Strikes to kill, with their stamina in brackets. **After blocks** counts quick strikes that each follow a block. The last column is how many blows the fighter survives from full health without blocking or armour, with the damage of each in brackets. A raised shield or shell has to be opened or passed first.

| Build | Against | Weapon | Quick strikes | Power strikes | After blocks | Blows survived |
| --- | --- | --- | --- | --- | --- | --- |
| Standard fighter | Vault hound, 55 health | Iron sword | 3 (60) | 2 (90) | – | 8 (12) |
| Standard fighter | Armoury sentinel, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Standard fighter | Root wisp, 40 health | Iron sword | 2 (40) | 1 (45) | – | 8 (12) |
| Standard fighter | Silt Crab, 50 health | Iron sword | 3 (60) | 2 (90) | – | 6 (16) |
| Standard fighter | Ink moth, 40 health | Iron sword | 2 (40) | 1 (45) | – | 4 (24) |
| Standard fighter | Bell Warden, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Standard fighter | Oathbound sentinel, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Standard fighter | Barrow keeper, 90 health | Iron sword | 5 (100) | 2 (90) | – | 4 (20) |
| Shieldbreaker | Vault hound, 55 health | Iron sword | 2 (40) | 2 (90) | – | 8 (12) |
| Shieldbreaker | Armoury sentinel, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Shieldbreaker | Root wisp, 40 health | Hand axe | 2 (52) | 1 (49) | – | 8 (12) |
| Shieldbreaker | Silt Crab, 50 health | Hand axe | 2 (52) | 1 (49) | – | 6 (16) |
| Shieldbreaker | Ink moth, 40 health | Hand axe | 2 (52) | 1 (49) | – | 4 (24) |
| Shieldbreaker | Bell Warden, 60 health | Hand axe | 2 (52) | 2 (98) | – | 4 (24) |
| Shieldbreaker | Oathbound sentinel, 60 health | Hand axe | 2 (52) | 2 (98) | – | 4 (24) |
| Shieldbreaker | Barrow keeper, 90 health | Hand axe | 3 (78) | 2 (98) | – | 4 (20) |
| Duellist | Vault hound, 55 health | Cistern dagger | 4 (48) | 2 (52) | 3 (36) | 10 (12) |
| Duellist | Armoury sentinel, 60 health | Cistern dagger | 5 (60) | 3 (78) | 3 (36) | 5 (24) |
| Duellist | Root wisp, 40 health | Cistern dagger | 3 (36) | 2 (52) | 2 (24) | 10 (12) |
| Duellist | Silt Crab, 50 health | Cistern dagger | 4 (48) | 2 (52) | 3 (36) | 8 (16) |
| Duellist | Ink moth, 40 health | Cistern dagger | 3 (36) | 2 (52) | 2 (24) | 5 (24) |
| Duellist | Bell Warden, 60 health | Cistern dagger | 5 (60) | 3 (78) | 3 (36) | 5 (24) |
| Duellist | Oathbound sentinel, 60 health | Cistern dagger | 5 (60) | 3 (78) | 3 (36) | 5 (24) |
| Duellist | Barrow keeper, 90 health | Cistern dagger | 7 (84) | 4 (104) | 4 (48) | 6 (20) |
| Heavy hitter | Vault hound, 55 health | Iron sword | 3 (60) | 2 (90) | – | 8 (12) |
| Heavy hitter | Armoury sentinel, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Heavy hitter | Root wisp, 40 health | Iron sword | 2 (40) | 1 (45) | – | 8 (12) |
| Heavy hitter | Silt Crab, 50 health | Iron sword | 3 (60) | 2 (90) | – | 6 (16) |
| Heavy hitter | Ink moth, 40 health | Iron sword | 2 (40) | 1 (45) | – | 4 (24) |
| Heavy hitter | Bell Warden, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Heavy hitter | Oathbound sentinel, 60 health | Iron sword | 3 (60) | 2 (90) | – | 4 (24) |
| Heavy hitter | Barrow keeper, 90 health | Iron sword | 5 (100) | 2 (90) | – | 4 (20) |

The same builds at level 3, as at the keeper. A block is the stamina that it costs, and rest is the stamina that returns each second.

| Build | Gear | Health | Stamina | Block | Guard | Charge | Rest |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Standard fighter | Iron sword | 100 | 100 | 15 | 300 ms | 480 ms | 25 |
| Shieldbreaker | Hand axe | 100 | 100 | 15 | 300 ms | 680 ms | 25 |
| Duellist | Cistern dagger, Round shield | 140 | 100 | 6 | 450 ms | 380 ms | 25 |
| Heavy hitter | Iron sword | 100 | 140 | 15 | 300 ms | 288 ms | 25 |

`HollowVault.BalanceTable` works both tables out from the foes, items and skills in the game, and fails if this page differs. After a deliberate change, copy its `BalanceTable` rows from `Saved/Checks/TestsBalanceTable.txt`.

### The direct route in play

`HollowVault.BalanceRoute` plays the hound, moth, bridge guard and keeper in their own rooms through the player's keys. Every build has the iron sword, one tonic and no armour. It spends its points on the sheet as the XP comes, and rests to full stamina before each fight. It drinks the tonic, which heals 40, between fights when at least 40 health down. `RouteDirect` walks the way between the rooms.

- **Perfect** blocks every blow 0.15 seconds before it lands.
- **Slips** fails half its guards: of every four blows, one guard goes up 0.35 seconds early and one not at all.

Both wait 0.25 seconds after an attack before striking back. Results of 24 December 2026:

| Build | Hands | Finished | Blows faced | Damage taken | Tonics used | Wounds healed by points | Health left | Stamina spent |
| --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Standard fighter | Perfect | Yes | 7 | 0 | 0 | 0 | 100 of 100 | 365 |
| Standard fighter | Slips | Yes | 6 | 64 | 0 | 0 | 36 of 100 | 305 |
| Shieldbreaker | Perfect | Yes | 5 | 0 | 0 | 0 | 100 of 100 | 285 |
| Shieldbreaker | Slips | Yes | 5 | 44 | 0 | 0 | 56 of 100 | 255 |
| Duellist | Perfect | Yes | 5 | 0 | 0 | 0 | 140 of 140 | 315 |
| Duellist | Slips | Yes | 5 | 44 | 0 | 24 | 120 of 140 | 285 |
| Duellist, healing withheld | Slips | Yes | 5 | 44 | 0 | 0 | 96 of 140 | 285 |
| Heavy hitter | Perfect | Yes | 5 | 0 | 0 | 0 | 100 of 100 | 340 |
| Heavy hitter | Slips | Yes | 5 | 44 | 0 | 0 | 56 of 100 | 310 |

**A point of Vigour does two things.** It raises maximum health by 10 and heals every wound. The moth takes 24 from the slipping Duellist and the point at level 3 gives all of it back. An extra run keeps the 10 and withholds the healing. The Duellist still wins, so the healing does not decide whether any of these builds lives. The test checks that damage, tonics and healed wounds account for the health left in every run.

A point of Endurance fills stamina in the same way. It gave the Heavy hitter 66 back in all, but the scripted fighter rests to full before each fight anyway, so that changed no result here.

A perfect fighter shows only that the damage, stamina and openings add up to a win. The other shows that a build survives a set pattern of mistakes. Neither misreads an attack, panics, is cornered or misses a strike, and both know every opening. They do not show how hard the fights are for a person, or which build is more fun.

### What each choice is worth

The survey changes one thing at a time: four points in one attribute, or one skill. It repeats the route with the sword, dagger and axe and four ways of striking, and adds a fighter who never blocks. The four points are there only from the keeper on, as in play. **Useless** would be no gain with any weapon or way of striking. **Required** would be that a careful fighter loses without it.

Results of 24 December 2026. Each cell gives the blows that a perfect fighter faces, the damage that one who slips takes and the damage that one who never blocks takes. The last two columns also strike the keeper early in its warning. Everyone who blocks finishes. **Falls** means that whoever never blocks loses to the keeper, always with the tonic already drunk.

| Iron sword | Quick strikes | Power first | Quick, early too | Power first, early too |
| --- | --- | --- | --- | --- |
| Nothing | 7 / 64 / 120 | 8 / 68 / falls | 6 / 44 / 80 | 7 / 68 / 104 |
| 4 Strength | 5 / 44 / 100 | 6 / 68 / 124 | 4 / 44 / 80 | 5 / 48 / 104 |
| 4 Vigour | 7 / 64 / 120 | 8 / 68 / 144 | 6 / 44 / 80 | 7 / 68 / 104 |
| 4 Endurance | 6 / 64 / 120 | 7 / 68 / falls | 5 / 44 / 80 | 6 / 68 / 104 |
| Long Guard | 7 / 20 / 120 | 8 / 44 / falls | 6 / 20 / 80 | 7 / 24 / 104 |
| Riposte | 5 / 44 / 120 | 6 / 68 / falls | 5 / 44 / 80 | 6 / 48 / 104 |
| Second Wind | 6 / 64 / 120 | 7 / 68 / falls | 5 / 44 / 80 | 6 / 68 / 104 |
| Heavy Hand | 7 / 64 / 120 | 5 / 44 / 100 | 6 / 44 / 80 | 6 / 44 / 80 |
| Breaker | 7 / 64 / 96 | 7 / 64 / 96 | 6 / 44 / 56 | 6 / 44 / 56 |
| Steady Breath | 6 / 64 / 120 | 7 / 68 / falls | 6 / 44 / 80 | 7 / 68 / 104 |

| Cistern dagger | Quick strikes | Power first | Quick, early too | Power first, early too |
| --- | --- | --- | --- | --- |
| Nothing | 7 / 68 / falls | 7 / 88 / falls | 8 / 68 / 104 | 7 / 68 / 104 |
| 4 Strength | 5 / 44 / 100 | 7 / 68 / falls | 4 / 44 / 80 | 6 / 48 / 104 |
| 4 Vigour | 7 / 68 / 144 | 7 / 88 / 164 | 8 / 68 / 104 | 7 / 68 / 104 |
| 4 Endurance | 7 / 68 / falls | 8 / 88 / falls | 6 / 68 / 104 | 6 / 68 / 104 |
| Long Guard | 7 / 24 / falls | 7 / 24 / falls | 8 / 24 / 104 | 7 / 24 / 104 |
| Riposte | 5 / 44 / falls | 7 / 88 / falls | 5 / 44 / 104 | 6 / 68 / 104 |
| Second Wind | 7 / 68 / falls | 8 / 88 / falls | 7 / 68 / 104 | 6 / 68 / 104 |
| Heavy Hand | 7 / 68 / falls | 8 / 88 / falls | 8 / 68 / 104 | 7 / 68 / 104 |
| Breaker | 7 / 68 / falls | 7 / 88 / falls | 8 / 68 / 104 | 7 / 68 / 104 |
| Steady Breath | 7 / 68 / falls | 8 / 88 / falls | 7 / 68 / 104 | 7 / 68 / 104 |

| Hand axe | Quick strikes | Power first | Quick, early too | Power first, early too |
| --- | --- | --- | --- | --- |
| Nothing | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 88 |
| 4 Strength | 6 / 64 / 96 | 6 / 64 / 96 | 5 / 44 / 56 | 5 / 44 / 56 |
| 4 Vigour | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 88 |
| 4 Endurance | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 88 |
| Long Guard | 8 / 20 / 128 | 8 / 20 / 128 | 7 / 0 / 68 | 7 / 0 / 88 |
| Riposte | 6 / 64 / 128 | 7 / 32 / 128 | 5 / 44 / 68 | 6 / 32 / 88 |
| Second Wind | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 88 |
| Heavy Hand | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 68 |
| Breaker | 6 / 32 / 68 | 6 / 32 / 68 | 6 / 32 / 48 | 6 / 32 / 48 |
| Steady Breath | 8 / 52 / 128 | 8 / 52 / 128 | 7 / 32 / 68 | 7 / 32 / 88 |

No choice is required. The standard fighter wins with every weapon and way of striking, perfect or slipping. Someone who never blocks still wins with some of them, after a tonic.

**What the survey cannot show**

- **It checks nothing by itself.** It prints results and fails no build. `BalanceRoute` without the switch checks only the standard fighter, the three builds above and the Duellist without healing.
- **That every build can win is an inference.** The survey plays four points in one attribute or one skill, never a mixture. The reasons for it are that no point or skill lowers any number, and that the fighter without either already wins all 24 runs with perfect or slipping hands. The most damage that anyone who slips takes is 88, which 100 health survives without the tonic. A mixture could still move the mistakes on to harder foes, as some choices here do, and 12 health is the margin for that. The inference does not hold for a player who makes more mistakes than that.
- **The axe comes too early.** The survey carries it from the first fight. In play it lies in the optional wing, beyond the hound.
- **The slips follow a fixed pattern.** Every fourth guard is 0.35 seconds early, which is just what Long Guard forgives. A build that ends a fight sooner also moves the later mistakes on to other foes.
- **It leaves out** the shield, armour, the optional fights and fighting while tired.

Small differences in the damage of a slipping fighter can be luck. Fewer blows move the mistakes on to other foes, so 4 Strength with the axe took 64 damage where nothing took 52, and Riposte did the same with quick strikes.

- **Strength: neither.** For someone who taps, no skill saves more blows with any weapon.
- **Vigour: neither.** It saves no blow. Its two effects were played apart, for someone who never blocks:

  | Weapon and strikes | Nothing | Only the 40 maximum health | With the healing too |
  | --- | --- | --- | --- |
  | Iron sword, quick | 20 left after a tonic | 60 left after a tonic | 80 left, no tonic |
  | Iron sword, power | Falls to the keeper | 36 left after a tonic | 80 left, no tonic |
  | Cistern dagger, quick | Falls to the keeper | 36 left after a tonic | 80 left, no tonic |
  | Cistern dagger, power | Falls to the keeper | 16 left after a tonic | 60 left, no tonic |
  | Hand axe, quick | 12 left after a tonic | 52 left after a tonic | 60 left after a tonic |

  The maximum is what turns those three defeats into wins. The healing decides none of them, but it is worth more than a tonic there: 84 health, for free, if the player spends each point as it comes and is hurt by then. A perfect fighter gets nothing from it. With neither the healing nor a tonic, the three would fall, because they take 144 or 164 damage and have 140 health. That last step is arithmetic and was not played.
- **Endurance: neither, but narrow.** This is the value of the 40 maximum stamina alone. The points also gave back up to 62 stamina, which only shortened the rest before a fight, so what that is worth to someone who does not rest is unmeasured. The maximum saves one blow with the sword in all four ways of striking, because the last strike of an opening is no longer short of stamina. It cuts no damage for a fighter who slips. With the dagger it saves one or two for someone who strikes early in the warning, and costs one with power strikes alone. It does nothing for the axe, whose openings end before its stamina does.
- **Long Guard: neither.** It turns the early guard into a block, so 64 damage becomes 20. The pattern of slips contains just such a mistake, so this is its best case. For perfect hands it does nothing.
- **Riposte: neither.** It is worth about 4 points of Strength to someone who blocks, and nothing to someone who does not.
- **Second Wind: neither.** It saves a blow with the sword and 10 to 17% of the stamina with any weapon, for perfect hands. With the shield it gives back only 3, because the shield has already saved 9.
- **Heavy Hand: useless at 30%, so changed to 40%.** At 30% a sword fighter who opened with power strikes still faced 8 blows and took 68 damage, as without it. At 40% a sword's power strike and a quick one fit the same openings with time to spare, and it matches Riposte. Someone who also taps early in the keeper's warning gains nothing from it. 50% gave the sword the same result, so the smaller change stands. It gives the dagger nothing, and with power strikes one blow more. With the axe it spares one blow of 20, and only for someone who never blocks and also presses the keeper.
- **Breaker: neither.** The sword fells the bridge guard without waiting for its attack. With the axe, holding a strike ready stops the keeper's first attack. That takes a slipping fighter's damage from 52 to 32, and that of one who never blocks from 128 to 68. It does nothing for the dagger, as its description says.
- **Steady Breath: neither, but the weakest.** It saves one blow with the sword for someone who strikes only in openings, as 4 points of Endurance do, and one with the dagger in one way of striking. In another it costs one. 60% saved no more, so the amount stays. The survey rests to full before each fight, so it leaves out what faster rest is worth between fights and after a sprint.

The survey takes about seven minutes. Read the `BalanceRoute` rows in `Saved/Checks/TestsBalanceRoute.txt`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.BalanceRoute -SurveyBuilds
```

### Can Breaker keep a foe from acting?

No. Only the axe's power strike stops the hound, crab or keeper. It does at least 48 damage and they have 55, 50 and 90 health, so the second one fells any of them. Each can be stopped once at most, and `BalanceTable` fails if that changes. If the player waits instead, the next attack comes, which `SkillStrikes` checks.

A stopped foe settles from its pose over a quarter of a second, and so does the mace of a sentinel whose shield is forced. `SkillStrikes` fails if any part of one jumps 15 cm in a frame. To see them, run `pwsh -File ./Scripts/Game.ps1 Test -CaptureCast Stops`.

## Review evidence

[Listen to the game mix](combat-echo.wav). The sequence covers the quick action, block, power action and unblocked return. These recordings predate timed blocking. The sampled 1280 × 720 frames show distinct poses and readable health and stamina. The raised guard briefly covers the centre mark. Check other aspect ratios, physical mouse response and subjective sound balance in play.

![Quick contact](combat-Quick.jpg)
![Prevented damage](combat-Block.jpg)
![Power ready](combat-Power.jpg)
![Unblocked return](combat-Wound.jpg)

Run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Combat -CaptureCombat` for fresh frames under Saved/Screenshots/WindowsEditor and EchoStone.wav under Saved/BouncedWavFiles. This mode needs graphics and audio. The ordinary automated check runs headless at a fixed simulation rate. It drives player input and reads HUD outcomes, including one health change per action, timed catches, cancellation, stowing, misses, exhaustion and reuse after rest. `HollowVault.Timing` compares weapon and shield against the same echo at 60 and 120 frames per second. `HollowVault.GuardEdges` checks the last protected frame and exact expiry at both rates, including health and stamina costs. It cannot judge animation or sound.

## Reuse

On a held item in Config/DefaultGame.ini, choose `Gesture=Cut` or `Gesture=Thrust`. Set `ChargeTime` (seconds held for a power attack), `QuickImpact` / `PowerImpact` (seconds from release to contact), and `QuickRecovery` / `PowerRecovery` (seconds from contact until the next attack). Set QuickDamage, PowerDamage, QuickPerStrength, PowerPerStrength, QuickCost, PowerCost, BlockCost, ActionReach (centimetres), Stagger, GestureScale and ActionPitch. For example, adding `GestureScale=0.8,ActionPitch=1.2` to Sunbrand gives shorter motions and higher sounds with the same bindings. Use positive durations, costs and scales. The pack compares reach, quick stamina cost and stagger with the equipped main hand. The shared poses assume the [held mesh frame](equipment.md).

A target needs visibility collision and a UVaultVitality component. Set Label and Health and bind OnHit to react to remaining health and incoming stagger. Zero health signals defeat. Each action checks the first visible surface once at the animation peak. The default reach is 2.15 m. For a returning effect call AVaultCharacter::ReceiveImpact once. The stone builds one echo at a time and returns it after 0.95 s within 3 m. This stationary fixture is separate from the guardian.

## Sources and rights

The dagger mesh and portrait, poses, stone arrangement and four sounds are original project work with no additional attribution or separate redistribution licence. The stone reuses the [vault materials](architecture.md) and Epic cube under the [engine terms](../README.md#assets-and-rights). The recording includes the existing [camp mix](camp.md). No external sound samples or paid tools are needed.

Scripts/CombatSounds.py renders the swing, hit, block and wound effects offline. Listen for a brief rush on a miss, a heavier impact on contact and a bright metallic ring on a block. The imported assets are checked in. Follow the [sound rebuild steps](camp.md#rebuild-just-the-sound-effects) to regenerate them.
