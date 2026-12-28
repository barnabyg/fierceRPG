# Walk the dungeon route

This guide covers the Barrow and the way on to [the mine](#on-to-the-mine) and [the old house](#on-to-the-old-house).

From the repository root on a Windows machine with the [game prerequisites](../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

The command builds and cooks the Windows game, checks three journeys and opens a fresh game in Hollowmere. This is a trial, kept apart from your own saves. To [carry on](retry.md) with it after quitting, use `pwsh -File ./Scripts/Game.ps1 Play -Trial` and choose **Continue**. Use `Play -NewGame` for another first visit. The scenarios below contain spoilers.

## Make a character

A new game first asks you to make a character, one step at a time. **Enter** goes on and **Esc** goes back.

1. Type any name.
2. Keep the Fighter.
3. Spend both points. **Right** adds one to the selected attribute.
4. Pick a pair of gloves.
5. Check the summary and press **Enter** to begin on the road to Hollowmere.

The guides give health, stamina and damage before any points are spent. To compare them exactly, allow for 10 more health or stamina from each point of Vigour or Endurance, and [more damage](combat.md#strength) from Strength. Practice rooms skip this and use a character with no points.

## The route

1. Walk with WASD and look with the mouse. Follow the [smithy lesson and sun arch walk](camp.md#hollowmere-and-the-barrow) to Runa’s camp. Open the gate and turn the three mural stones to **pine, sun, waves** from left to right. Walk through the raised seal.
2. At the [cistern threshold](cistern.md), sight the bronze bell suspended over the basin. The stair beyond it has collapsed, but the bridge and its guard show through the gap. Take the round shield from the watch post beside the walkway and read the orders behind it. They say who guards each room. Look left for the lit Tollhouse and right for the amber lantern.
3. **Through the ferry rooms.** Draw the iron sword with R. Dodge the hound at the bell and cut it during recovery. Turn left into the [Tollhouse](tollhouse.md) and pass Mara. Take the Registry door at the back, deal with the [Ink Moth](moth.md) and climb the stone stair to Edda. The doorway beside her, marked **Mourning Belfry**, leads down to the bell floor. Shelter behind the piers from the [Bell Warden](belfry.md) or fight it, then leave by the north stair to the Bridge of Names. One Oathbound sentinel keeps the bridge. The mural, hound, moth and sentinel give 200 XP, enough for level 3 before the keeper. The Belfry door to the Tollhouse opens from inside and shortens the way back.
4. **Optional wing.** Before or after the ferry rooms, turn right at the bell. Pass the lantern and follow the armoury aisle to the forge. Block the [sentinel's](armoury.md) mace, strike during recovery and take the axe from the opened rack. It opens a raised shield, so it suits the bridge guard. Continue into the [Root Chapel](chapel.md). Approach the wisp under cover of the pillars and visit the shrine on the upper landing. The armoury sentinel gives 40 XP, the wisp 25 and the shrine 25, which all count towards [level 4](inventory.md#level-increases). The chapel door is barred from the bridge side, so this wing leads back to the bell. From the bridge, climb the side stair and lift the bar with E to join the two.
5. Make sure your weapon is drawn (R toggles draw and stow), face the keeper, right click as its hands start down, then hold and release left mouse to strike. After victory enter the treasury, take the Namesake from the shrine on the left and open the double gate. Walk through to Hollowmere. The village objective should now read **Return the Namesake at the well.**
6. Stop by the well. For the ordinary ending, press **E** on **Return the Namesake**. **Adventure complete** describes the families reading the names. If you have read the boarding tally, found the passenger roll or learned the burial rite, the well first asks, because the twelve names can never be restored after that. Choose **Not yet** to restore them first. Either way, closing the ending with **E** or **Esc** leaves you by the well with 50 XP more, and you can [play on](treasury.md#after-the-ending). The barrow steps still lead to the open seal.

### Two ways to restore the crossing

Both orders work with just the lesson sword and no armour. Follow the [Tollhouse directions](tollhouse.md) to Mara’s tally and the [Registry guide](registry.md) to Edda.

- **Ferry first.** Recover the passenger roll. Try the Mourning Belfry door and check which lead it names. Learn the rite from Edda, return to the Belfry, defeat the Warden and toll the bell. Try the restored rope by Mara and ask about Ivar. Take the stair to the bridge, defeat its guard and the keeper, and collect the Namesake.
- **Relic first.** Pass Edda and the Warden without stopping, take the Namesake and use the double gate. Leave the well without handing it over. Talk to Bryn and close the conversation. The objective should still direct you to the well. Go back through the open arch. Visit Edda first. The Belfry door in the Tollhouse should still ask for the roll. Recover it at the ferry and [complete the rite](belfry.md). Check your pack for Ivar’s name.

After either sequence, return the Namesake at the well. The ending should describe Runa finding Ivar. The controller walks `HollowVault.Belfry` and `HollowVault.RelicBelfry` cover these sequences. `RouteDirect` and `RouteChapel` in the launch command take the ordinary ending.

![The Bridge of Names and burial arch from the west landing](story-route/Bridge.jpg)

![The collapsed stair seen from the cistern, with the bridge guard beyond](story-route/Collapse.jpg)

Throughout the route, check that the Belfry stairs and the chapel landing clear the standing player in both directions, that the armoury bend hides the exit until you turn, and that the bridge and burial arch are visible from the overlook. The armoury and Root Chapel occupy the optional wing.

The automation scenarios `HollowVault.RouteDirect` and `HollowVault.RouteChapel` walk from Hollowmere to the treasury and back to the well using player controls, without and with the optional wing. `HollowVault.RouteFerry` checks the watch post, the collapse, the doorway by Edda, the ravine and the bridge from the cistern. Passing `-CaptureRoutes` to the test runner records eye-height views under `Saved/Screenshots/WindowsEditor` in the editor and `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows` in the package.

The engraved parapets, five pairs of stone arches, cutwater piers, flagstones, corbels and overhead ribs are original Blender geometry in `Scripts/CarveBridge.py`. They share the [vault kit materials](architecture.md). If you drop into the ravine, follow the stair along the south wall back to the west end of the span.

## On to the mine

The same character carries on. Both endings of the Barrow lead here.

1. Close the ending at the well and talk to Bryn. Choose **Is there more I can do?** Until you do, the mine's doors are locked and say to ask at the forge.
2. Follow the road out of the west gate to the doors. The [mine's own guide](sealers-mine/layout.md#a-short-walk) takes you through its eight rooms and shows a map.
3. When you have given the order to Hakon or to Aud, ride the cage up and tell Bryn. The adventure ends there.

| A whole life | Barrow | Mine | Total |
| --- | ---: | ---: | ---: |
| Everything, with the ferry's dead named | 490 XP | 450 XP | **940 XP**, level 6 |
| Only what both endings need | 250 XP | 200 XP | **450 XP**, level 4 |

`HollowVault.JourneyRead` and `HollowVault.JourneyBurn` make a new character on the title screen and play these two lives. They quit and start again in the Barrow, in Hollowmere and in the mine. They count the XP, marks and pack each time, and at the end they try everything again to see that it pays nothing more. They jump between places and win each fight at once, because other scenarios walk the ground and fight the foes.

To start at the mine's doors with a character who is ready:

```powershell
pwsh -File ./Scripts/Game.ps1 Play -Mine
```

## On to the old house

1. Finish the mine and talk to Halvar at his shop. Ask him **Is anything else worrying you?** He gives you the key.
2. Go up the west road to the level rest half way. The house is on the right, with one window lit.
3. Halvar's advice about the lamps is the one thing to remember inside. Beat Orm in the study, choose what to do with the candle, and tell Halvar.

Everything in the house gives 400 XP. Orm and telling Halvar give 190 of it.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -House
```

## Expansion playtest

| Check | What the player should see |
| --- | --- |
| Main journey | The collapsed stair cannot be climbed. The way through the ferry rooms reaches the bridge with the iron sword alone. The chapel bar lifts from the bridge side. The locked treasury opens after the keeper falls. Trying the last door before taking the Namesake explains what is missing. |
| Optional wing | Take the dagger and shield by the bell and the axe from the forge. Visit the shrine twice. The chapel door should resist E from inside. Defeat the bridge guard, lift the bar and return to the bell through the wing. Tab shows level 3, with two attribute points and a skill point waiting. |
| Equipment | At the armoury sparring sentinel, the same overhead blow costs 15 stamina with each weapon alone and 6 with each weapon and shield. Health stays unchanged. The dagger lands a close thrust on the recovering hound. The axe opens the sentinel's raised shield. |
| Consumables | At full health or stamina, trying to drink preserves the selected stack. A wound makes Rowan tonic usable. At zero stamina the last draught restores 40 stamina, clears exhaustion and disappears from the pack. Drinking one dose from a two-dose stack leaves one. |
| Retry | The cistern checkpoint returns its dagger, shield and hound after defeat. The Belfry saves on arrival, again once both leads are in hand, and on a return from the keeper. After a visit to Hollowmere each checkpoint saves again. At the keeper approach the optional journey banks its gear, draught, cleared bridge and health increase. Spend the other choice on stamina, sprint back along the cleared bridge until exhausted, drink the draught and fall to the keeper. Two retries restore the banked pack and stats, the pending choice and the dose. |

### Shield visibility at the overlook

These views predate the fixed bridge guard, which now stands alone.

Drawing Sunbrand with a shield equipped hid both bridge defenders behind the idle shield on the chapel overlook. Lowering the resting hand by 16 cm and moving it 5 cm outward exposes the wisp and the sentinel’s head and upper body. Raising the guard still brings the shield up to meet the blow. The paired views use the same approach, facing and 1280 × 720 viewport.

| Original resting pose | Revised resting pose |
| --- | --- |
| ![The resting shield hides the wisp and sentinel](bridge-shield-before.jpg) | ![The wisp and sentinel are visible above the resting shield](bridge-shield-after.jpg) |

### First visits

The original target was 25–35 minutes from camp to the outer gate. For the Hollowmere journey, time the full trip from the village approach to returning the Namesake at the well. No uncoached fresh-player observations have been supplied for either route. First-visit duration, missed exits, attack readability and players’ reasons for choosing equipment remain unmeasured. The controller runs deliberately revisit rooms and retry fights.

Use the [first-visit observation sheet](last-crossing-review.md#first-visit-observation-sheet) to record the revision, timing, route and actual decisions. Keep the walkthrough with the observer.

### Deep room review

Compare the [packaged room views and movement](deep-vault/README.md), including the climb out of the ravine, both water levels and the three speakers on the ferry quest.

### Packaged frame times

Measured on the earlier layout, with a wisp and a sentinel on the bridge.

From the repository root after packaging, run `pwsh -File ./Scripts/MeasureCistern.ps1 -ChapelRoute`. The warm-up and two repeat runs render the moving player’s viewpoint while the cistern hound approaches and while the sentinel fights on the bridge. The offscreen DX12 viewport is native 2560 × 1440 at 100% primary and secondary scale, Epic quality and temporal AA, with sound, dynamic resolution, VSync and the frame cap disabled. The 60 FPS frame budget is 16.67 ms. Logs are in `Saved/Checks/RouteChapel{Warmup,Pass1,Pass2}.txt`.

The reference PC ran Windows 11, a Ryzen 5 7600, RTX 3090 driver 621.47 and the Unreal 5.8.3 Development package (DX12 SM5). The timer buffers consecutive wall-clock game frames. The cistern sample spans the hound approach, sidestep, counterattacks and return to its carcass. The bridge sample starts at the chapel-side threshold, follows the descent and both fights, then ends after the pack inspection. Screenshots are taken in a separate run. Startup, display presentation and the rest of the route fall outside these samples.

These measurements predate Hollowmere and were taken on 11 December 2026. The two repeat runs recorded 7,797 intervals across the two encounters. The slowest took 9.19 ms. Both encounters met the 16.67 ms budget on every sampled frame at the current quality settings.

| Run | Encounter | Frames | Mean ms | p95 ms | p99 ms | Worst ms | Over budget |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Warm-up | Cistern | 1,417 | 5.96 | 6.59 | 6.82 | 8.24 | 0 |
| Warm-up | Bridge | 2,815 | 6.02 | 6.54 | 6.76 | 7.92 | 0 |
| Pass 1 | Cistern | 1,318 | 6.40 | 7.02 | 7.27 | 8.42 | 0 |
| Pass 1 | Bridge | 2,636 | 6.42 | 6.94 | 7.16 | 9.19 | 0 |
| Pass 2 | Cistern | 1,285 | 6.57 | 7.23 | 7.47 | 8.60 | 0 |
| Pass 2 | Bridge | 2,558 | 6.62 | 7.17 | 7.36 | 8.57 | 0 |

### Expansion asset credits

| Content | Origin |
| --- | --- |
| Bell Cistern, dagger and Vault Hound | Original Blender stonework, bell, basin, blade, articulated hound and synthesized scrape. See the [cistern](cistern.md) and [hound](hound.md) guides. |
| Collapsed Armoury | Original forge, barred rack, sentinel, hand axe, round shield, portraits and synthesized iron cues. The amber entrance lantern reuses James Ray Cock’s CC0 Wooden Lantern 01. See the [armoury](armoury.md) and [camp credits](camp.md#sources-and-rights). |
| Root Chapel | Original apse roots, shrine, hovering wisp, projectile, synthesized charge call and stamina phial. The pack portrait uses the phial model. See the [chapel guide](chapel.md). |
| Bridge of Names | Original Blender masonry and memorial carvings. Architecture throughout the expansion reuses the vault kit, including CC0 Poly Haven materials from Rob Tuytel, Amal Kumar, Dario Barresi and Rico Cilliers. See the [vault kit credits](architecture.md#source-and-rights). |

The expansion uses the project's existing Unreal runtime and engine shapes. Original project art carries the same terms as the [original asset audit](adventure.md#asset-audit).
