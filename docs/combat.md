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

1. Open Tab, select Sunbrand with Up or Down, then press Enter. Highlight the dagger. Its portrait and handling appear alongside Sunbrand's values. Sunbrand has 2.15 m reach, costs 20 stamina on a quick cut and has 2 stagger. The dagger has 1.15 m reach, costs 12 stamina and has 1 stagger. The main-hand label stays on Sunbrand until you confirm the swap.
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

`FVaultAttributes` in [VaultAttributes.h](../Source/HollowVault/VaultAttributes.h) works out the damage, along with maximum health and stamina. `FVaultBuild` adds the [skills](#skills). Combat, the HUD, the pack and the character sheet all ask them. A menu can ask it about a point that is not spent yet.

A fighter can have at most 7 points: 2 at creation and one for each [level](inventory.md#level-increases) from 2 to 6. The barrow gives level 3 before the keeper, so at most 4 points count there.

### Hits to kill

The columns are points of Strength. The frost keeper appears only with `-FrostKeeper`.

<!-- strength-table -->

| Weapon | Attack | Against | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | Quick | Damage | 20 | 23 | 26 | 29 | 32 | 35 | 38 | 41 |
| Iron sword, Sunbrand | Quick | Ink moth, Root wisp, 40 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Iron sword, Sunbrand | Quick | Silt Crab, 50 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Vault hound, 55 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Bell Warden, Oathbound sentinel, 60 health | 3 | 3 | 3 | 3 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Frost keeper, 65 health | 4 | 3 | 3 | 3 | 3 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Quick | Barrow keeper, 90 health | 5 | 4 | 4 | 4 | 3 | 3 | 3 | 3 |
| Iron sword, Sunbrand | Power | Damage | 45 | 46 | 47 | 48 | 49 | 50 | 51 | 52 |
| Iron sword, Sunbrand | Power | Ink moth, Root wisp, 40 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Iron sword, Sunbrand | Power | Silt Crab, 50 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Iron sword, Sunbrand | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Frost keeper, 65 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Iron sword, Sunbrand | Power | Barrow keeper, 90 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Quick | Damage | 14 | 16 | 18 | 20 | 22 | 24 | 26 | 28 |
| Cistern dagger | Quick | Ink moth, Root wisp, 40 health | 3 | 3 | 3 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Quick | Silt Crab, 50 health | 4 | 4 | 3 | 3 | 3 | 3 | 2 | 2 |
| Cistern dagger | Quick | Vault hound, 55 health | 4 | 4 | 4 | 3 | 3 | 3 | 3 | 2 |
| Cistern dagger | Quick | Bell Warden, Oathbound sentinel, 60 health | 5 | 4 | 4 | 3 | 3 | 3 | 3 | 3 |
| Cistern dagger | Quick | Frost keeper, 65 health | 5 | 5 | 4 | 4 | 3 | 3 | 3 | 3 |
| Cistern dagger | Quick | Barrow keeper, 90 health | 7 | 6 | 5 | 5 | 5 | 4 | 4 | 4 |
| Cistern dagger | Power | Damage | 28 | 31 | 34 | 37 | 40 | 43 | 46 | 49 |
| Cistern dagger | Power | Ink moth, Root wisp, 40 health | 2 | 2 | 2 | 2 | 1 | 1 | 1 | 1 |
| Cistern dagger | Power | Silt Crab, 50 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Vault hound, 55 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Bell Warden, Oathbound sentinel, 60 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Frost keeper, 65 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Cistern dagger | Power | Barrow keeper, 90 health | 4 | 3 | 3 | 3 | 3 | 3 | 2 | 2 |
| Hand axe | Quick | Damage | 26 | 29 | 33 | 36 | 40 | 43 | 47 | 50 |
| Hand axe | Quick | Ink moth, Root wisp, 40 health | 2 | 2 | 2 | 2 | 1 | 1 | 1 | 1 |
| Hand axe | Quick | Silt Crab, 50 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Hand axe | Quick | Vault hound, 55 health | 3 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Bell Warden, Oathbound sentinel, 60 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Frost keeper, 65 health | 3 | 3 | 2 | 2 | 2 | 2 | 2 | 2 |
| Hand axe | Quick | Barrow keeper, 90 health | 4 | 4 | 3 | 3 | 3 | 3 | 2 | 2 |
| Hand axe | Power | Damage | 48 | 50 | 53 | 55 | 58 | 60 | 63 | 65 |
| Hand axe | Power | Ink moth, Root wisp, 40 health | 1 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Silt Crab, 50 health | 2 | 1 | 1 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Vault hound, 55 health | 2 | 2 | 2 | 1 | 1 | 1 | 1 | 1 |
| Hand axe | Power | Bell Warden, Oathbound sentinel, 60 health | 2 | 2 | 2 | 2 | 2 | 1 | 1 | 1 |
| Hand axe | Power | Frost keeper, 65 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 1 |
| Hand axe | Power | Barrow keeper, 90 health | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 2 |

<!-- /strength-table -->

### Why these amounts

Foes have between 40 and 90 health, so a little extra damage often changes no hit count at all. These were chosen by comparing whole numbers from 1 to 5 for quick strikes and 0 to 5 for power strikes. The axe was compared again on 24 December 2026 with halves, thirds and quarters from 0 to 6.

- **Few wasted points.** With the dagger and the axe, every point saves a hit against someone in the adventure. **The sixth point saves none with either sword.** It still counts towards the seventh, and nobody can reach it in the barrow. Filling that gap would take +5 to quick strikes. A sword would then kill a sentinel in two quick strikes after two points.
- **Why the axe has halves.** At +3 and +2 its third point saved no hit, and a player can have three before the keeper. Whole numbers fill that gap only with +3 to power strikes, which would fell a sentinel in one at 4 points, or +5 to quick strikes, which would fell a wisp in one after three. +3.5 and +2.5 is the smallest change in halves that wastes none of the seven points while the axe hits at least as hard as a sword and no strike fells a sentinel at 4 points. The third point now fells the hound with one power strike, and the fourth fells a wisp or moth with one quick strike.
- **Each weapon keeps its use.** The swords gain most from quick strikes and keep their reach. The dagger gains most from power strikes, which stay cheap at 26 stamina but need the player within 1.15 m. The axe still opens a raised shield and hits hardest of all with both strikes.
- **Fights stay fights.** A sword power strike already fells a wisp or moth. With up to 4 points no sword fells anything larger in one hit. The dagger fells a wisp or moth from the fourth. The axe fells the crab from the first point, but only from the side, because the shell turns every strike from the front. It fells the hound from the third, but the axe lies beyond the hound. No weapon fells a sentinel, the Bell Warden or the keeper in one hit with 4 points.

These are hit counts, not play results. Nobody has yet measured how the fights feel with points spent.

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
| **Heavy Hand** | A power strike takes 30% less time to charge: 336 ms with a sword, 266 ms with the dagger and 476 ms with the axe | The weapon rises faster and **Power   Release** comes sooner |
| **Breaker** | A power strike has 1 more [stagger](#stagger). A sword's then breaks a raised shield, for half damage. An axe's stops an attack that a foe is winding up. | **Breaker** after the health that is left, and a low ring, when the strike did either |
| **Steady Breath** | Stamina returns 40% faster, 35 a second instead of 25 | The stamina gauge pales while it fills |

**Blocked** and its ring always come first, and so does the word for a hit. The cues reuse the sounds of a block, a swing and a hit at other pitches.

- **Riposte** counts from the block to the release of the quick strike. A miss, or a shield in the way, uses it up. A power strike neither gets the bonus nor uses it. Stowing, opening the pack, the sheet or any other menu, a retry and loading all clear it. Nothing about it is saved.
- **Second Wind** pays after the block. The player needs the full cost first, and spending the last of their stamina still exhausts them until 30.
- **Breaker** changes no quick strike. A dagger's power strike has 2 stagger with it, which is too light for either effect. The description says so, and the sheet shows the stagger of a power strike with the equipped weapon.
- **Steady Breath** leaves the 0.65 second wait before stamina returns as it was. An exhausted player still has to reach 30.
- Learning a skill changes nothing in progress. A guard that is already up keeps its time.

### Stagger

| Stagger | Strikes that have it | What it does |
| --- | --- | --- |
| 1 | Dagger | A raised shield turns it |
| 2 | Sword, and the dagger's power strike with Breaker | A raised shield turns it |
| 3 | Axe, and the sword's power strike with Breaker | Breaks a sentinel's raised shield and leaves it open for 1.48 seconds |
| 4 | The axe's power strike with Breaker | Also stops the hound during its scrape, the keeper during its warning or the crab with its claw raised. They stay open for 1.75, 0.94 and 0.75 seconds, as they do after an attack. |

More stagger also makes a foe jolt further, and delays a surviving wisp's next bolt by 0.35 seconds a point. Nothing stops a hound that has sprung. No stagger opens the front of the crab's shell or the Bell Warden's guard.

### Why these skill amounts

These are first choices for [#481](https://github.com/barnabyg/fierceRPG/issues/481) to tune. They come from the numbers in the game, not from play.

- **Long Guard adds the same time to every guard.** That is a third more with a blade and a little less than a quarter with the shield, so it helps most where the timing is tightest. Every foe warns for at least 780 ms, and a shield guard still ends after 550. Raising it at the first sign of an attack still fails, and so does holding it. The 400 ms recovery is unchanged.
- **Riposte adds damage instead of multiplying it.** Half as much again would let an axe with 4 points of Strength fell a sentinel or the Bell Warden with one quick strike, which [no strike should](#why-these-amounts). With 10 it does 50. Without Strength, two ripostes save at least one hit against the hound, a sentinel and the keeper with every weapon, as the table shows. It is still weaker than a power strike and costs 20 stamina instead of 45.
- **1.5 seconds** is about as long as a sentinel stays open after its swing (1.48 s). The keeper (0.94 s) and the crab (0.98 s after the snap begins) recover sooner, so there the foe sets the limit.
- **Second Wind is a share of the cost**, so no block can ever gain stamina, whatever the guard costs. A flat 7 would have made shield blocks a source of it. A sword block and a quick strike together cost 28 instead of 35.

- **Heavy Hand takes a share of the charge**, so it works alike with every weapon. At 30% quick strikes still do more damage in the same time and power strikes cost as much stamina as before, so tapping keeps its use. A third would bring a sword's power strikes all but level with its quick ones. The gain is in short openings: an axe's power strike lands 886 ms after the press instead of 1,090, inside the keeper's 940 ms.
- **Breaker adds 1.** With 2 the dagger would break shields for the 26 stamina of an axe's quick strike, and the sword would stop attacks as well.
- **The shield takes half of a blow that only Breaker forces through.** At full damage a sword would fell a sentinel for 65 stamina in 1.32 seconds, sooner and cheaper than an axe without Strength. With half, the axe always costs less, as the table below shows, though without 2 points of Strength the sword is still 0.15 seconds quicker overall. It also breaks a shield with any strike, needs no skill for it, and opens the guard in 290 ms against 730 ms, or 586 ms with Heavy Hand. A sword keeps its longer reach. With the axe itself nothing is halved.
- **An axe user gets something else**, because their strikes break shields already. Only 4 stagger stops an attack, and only the axe can reach it, so no fight changes for a character without Breaker. Without Strength, the axe leaves the hound at 7, the crab at 2 and the keeper at 42 health, so stopping the attack spares the player a blow. From 3 points of Strength the hound falls to that strike anyway, and the crab from 1. Against the keeper it always counts.
- **Breaker is not for a dagger user.** All it gives them is a slightly longer pause from a wisp.
- **Steady Breath changes the rate, not the wait.** A shorter wait would help the slow axe most, whose quick strikes already leave room to recover, and would do little for a sword between quick strikes. 40% gives 10 more stamina for each second of rest. A point of Endurance gives 10 more once, before the first rest. Endurance does not speed up rest, and Steady Breath does not make one long exchange any longer, so neither replaces the other. From empty, exhaustion lasts 1.51 seconds instead of 1.85, and a full 100 takes 3.51 instead of 4.65.

Power strikes against quick strikes, without Strength. The time runs from the press until the next strike can start.

| Weapon | Strike | Time | Damage a second | Damage per stamina |
| --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | Quick strike | 0.44 s | 45.5 | 1.00 |
| Iron sword, Sunbrand | Power strike | 1.16 s | 38.8 | 1.00 |
| Iron sword, Sunbrand | Power strike with Heavy Hand | 1.02 s | 44.3 | 1.00 |
| Cistern dagger | Quick strike | 0.26 s | 53.8 | 1.17 |
| Cistern dagger | Power strike | 0.82 s | 34.1 | 1.08 |
| Cistern dagger | Power strike with Heavy Hand | 0.71 s | 39.7 | 1.08 |
| Hand axe | Quick strike | 0.81 s | 32.1 | 1.00 |
| Hand axe | Power strike | 1.77 s | 27.1 | 0.98 |
| Hand axe | Power strike with Heavy Hand | 1.57 s | 30.7 | 0.98 |

Felling a sentinel through its raised shield, from the first press to the last hit. The sword opens with a power strike and Breaker, then taps. The axe only taps and has no skill.

| Strength | Sword | Axe |
| --- | --- | --- |
| 0 or 1 | 85 stamina, 1.76 s | 78 stamina, 1.91 s |
| 2 to 4 | 85 stamina, 1.76 s | 52 stamina, 1.10 s |

Quick strikes to kill without Strength, when at most none, one or two of them are ripostes:

| Weapon | Foe's health | None | One | Two |
| --- | --- | --- | --- | --- |
| Iron sword, Sunbrand | 40 | 2 | 2 | 2 |
| Iron sword, Sunbrand | 50 | 3 | 2 | 2 |
| Iron sword, Sunbrand | 55 | 3 | 3 | 2 |
| Iron sword, Sunbrand | 60 | 3 | 3 | 2 |
| Iron sword, Sunbrand | 65 | 4 | 3 | 3 |
| Iron sword, Sunbrand | 90 | 5 | 4 | 4 |
| Cistern dagger | 40 | 3 | 3 | 2 |
| Cistern dagger | 50 | 4 | 3 | 3 |
| Cistern dagger | 55 | 4 | 4 | 3 |
| Cistern dagger | 60 | 5 | 4 | 3 |
| Cistern dagger | 65 | 5 | 4 | 4 |
| Cistern dagger | 90 | 7 | 6 | 5 |
| Hand axe | 40 | 2 | 2 | 2 |
| Hand axe | 50 | 2 | 2 | 2 |
| Hand axe | 55 | 3 | 2 | 2 |
| Hand axe | 60 | 3 | 2 | 2 |
| Hand axe | 65 | 3 | 3 | 2 |
| Hand axe | 90 | 4 | 4 | 3 |

`HollowVault.SkillRules` checks the amounts and who may learn a skill. `HollowVault.SkillFight` fights the echo stone with and without each of the three guard skills. `HollowVault.SkillStrikes` does the same for the other three, and takes Breaker to a sentinel, the hound, the keeper and the crab.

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

- **Heavy Hand.** Hold left for about four tenths of a second with Sunbrand. **Power   Release** should already show. Without the skill it needs half a second.
- **Breaker.** Hold a power strike with Sunbrand, walk up to the bridge guard while its shield is up and release. Expect **Hit   38 health   Breaker**, a twist to one side and time for two quick cuts, which fell it.
- **Steady Breath.** Sprint until exhausted and stop. The gauge should turn pale after a moment and fill in about three seconds.

### Add a skill

Add a row to the `VaultSkills` section of [DefaultGame.ini](../Config/DefaultGame.ini) with an ID that never changes. In its description, write the name of a value in braces, such as `{GuardMs}`, to show the number. For an effect that no skill has yet, add a value to `FVaultSkill`, use it in `FVaultBuild`, and let combat and the sheet ask for the result there.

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
