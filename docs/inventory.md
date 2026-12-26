# Camp supplies

Use the [Windows prerequisites](../README.md) and run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

[Make a character](routes.md#make-a-character) first.

Press Tab on the road into Hollowmere. The pack should be empty. Close it with Escape, complete [Bryn’s lesson](camp.md#hollowmere-and-the-barrow), descend to camp and turn left towards the wooden table before the fire. Look down at the journal until its name appears. Open the pack and try E, W and mouse look. The view should stay still and the journal should remain on the table.

Close the pack, take the journal with E and press E again without moving. Take the red flask. Both pickups should be gone and the rest of the table should have no prompts. Tab should show the journal, one Rowan tonic and your equipped iron sword. Use Up and Down to inspect the descriptions and revisit the journal clue. Escape or Tab should restore walking, looking and interaction. Inventory inspection does not pause the simulation.

When wounded, select Rowan tonic and press E or Enter. One dose leaves the selected stack only when health increases. See the [damage fixture](resources.md) for a repeatable check. To make another healing item, set `Healing` to the number of points per dose and leave `Pages` empty. For a stamina provision, set `StaminaRestore` to the amount per dose. Set `bStackable=True` to combine separate pickups of that definition in one pack row. Readable pages take priority.

## Marks and appraisals

From the repository root in PowerShell 7, launch the adventure with the [Windows prerequisites](../README.md).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

Open the empty pack on the village road. The purse shows 10 marks above the item details. Close and reopen it to check the balance. Complete [Bryn’s lesson](camp.md#hollowmere-and-the-barrow) without buying anything extra. Check for 8 marks before walking down the steps. Take the Rowan tonic from the camp table and inspect it. Its appraisal reads **8 marks each** for any stack size.

Follow the mural through to the Bell Cistern. Just inside, the stone plinth on the left holds the Cistern dagger and a small bronze mooring cleat. Aim at the cleat and press E to take the **Salvaged ferry fitting**. Inspect both items in the pack. The fitting is worth 10 marks each and the dagger is worth 20. Collecting either leaves the purse at 8. The Stamina draught in the Root Chapel is worth 6 marks per dose.

In the treasury, take the Namesake and inspect it before using the outer gate. Its details show **Quest item** and **60 marks each**. The Field journal and the passenger roll from the Ferry Grave also carry the quest designation. For catalogue additions, set `BaseValue` to the whole-number appraisal for one unit and set `bQuestItem=True` on protected story objects. The purse belongs to the player's pack and restores with it on retry.

## Trade in Hollowmere

From the repository root in PowerShell 7, start a fresh game with the [Windows prerequisites](../README.md#play-on-windows).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

At the well, look left for [PROVISIONS](shop.md). Open the door with **E**. Aim at Halvar to talk or at the bronze pan to trade. His goods are on the left and yours on the right. **Left** and **Right** change sides, and **Up** and **Down** choose a row and show its price, your purse and Halvar’s stock. Press **E** or **Enter** to exchange one unit. **Esc** leaves.

| Opening stock | Quantity | Price |
| --- | ---: | ---: |
| Rowan tonic | 1 | 8 marks |
| Strong rowan tonic | 1 | 15 marks |
| Stamina draught | 1 | 6 marks |
| Heather ale | 1 | 13 marks |
| Oatcake | 3 | 3 marks |
| Smoked trout | 1 | 7 marks |
| Cistern dagger | 1 | 20 marks |
| Mail shirt | 1 | 24 marks |

[What each is for](#food-drink-and-mail) explains the prices.

Highlight the tonic and press **Esc**. Check **Tab** for 10 marks and an empty pack. Reopen the counter and buy one tonic. Expect 2 marks, one dose and **Sold out**. Try the tonic again, then try the draught. Neither should change your purse, pack or Halvar’s stock. A free dose still waits by Runa’s fire.

Halvar reserves 2 marks for the first iron ingot. Sell the tonic back for 4 marks and try buying the draught with your 6 marks. The reserve should prevent the purchase. Visit [Bryn](smithy.md), choose **Teach me** and buy the ingot. Expect 4 marks. If you kept the tonic, the same purchase leaves 0 marks.

### Sell salvage and return

Start a fresh game and skip Halvar’s shop. Complete [Bryn’s lesson](camp.md#hollowmere-and-the-barrow) and descend to Runa’s camp. Take the Field journal and Rowan tonic. Draw your iron sword with **R**, solve the [mural](puzzle.md) and defeat the hound. Take the **Salvaged ferry fitting** and Cistern dagger from the plinth beside the bell. Take the optional path to the [armoury](armoury.md), defeat the sentinel and collect the hand axe. Retrace your steps through the open seal and past the fire to Hollowmere.

Press **Right** at Halvar’s pan to sell. Try the journal and equipped sword. Both stay protected. Highlight the fitting for a 5-mark offer. Leave with **Esc**, then come back and sell the fitting. Expect 13 marks and no fitting. Sell the hand axe for another 13 to reach 26. A spare item sells for half its appraisal rounded down. You can sell a spare copy while keeping the equipped one.

Buy the tonic. Expect 18 marks and two tonic doses. Sell one tonic to bring the balance to 22 marks. For the spare equipment check in `HollowVault.TradeSale`, equip the dagger in **Tab**. Sell the unequipped iron sword for 1 mark. Buy Halvar’s dagger for 20, then sell the spare for 10. Buy the draught for 6. You should have 7 marks and one dagger still equipped.

Walk back down to the plinth. Both pickups should be gone. On the next visit to Halvar, expect one tonic, one dagger and no draught left in stock. Visit Bryn, buy one ingot and craft another sword. The dagger stays equipped, the new sword goes into the pack and 5 marks remain.

### Food, drink and mail

| Item | Restores or protects | Price | What the price buys |
| --- | --- | ---: | --- |
| Rowan tonic | 40 health | 8 | 5 health a mark |
| Strong rowan tonic | 70 health | 15 | 4.7 health a mark, in one drink |
| Oatcake | 15 health | 3 | 5 health a mark, in small pieces |
| Stamina draught | 40 stamina | 6 | 6.7 stamina a mark |
| Heather ale | 80 stamina | 13 | 6.2 stamina a mark, in one drink |
| Smoked trout | 20 health and 20 stamina | 7 | The same as buying each at the usual rate |
| Leather armour | 2 off each hit | 6 in leather | |
| Mail shirt | 3 off each hit | 24 | |
| Miner's brigandine | 4 off each hit | Found in the mine, worth 36 | |

The pack does not pause a fight, so one large dose is safer than several small ones and costs a little more. A new player cannot afford the mail. It is something to save for, and salvage from the Barrow pays for it. The brigandine is still the best armour.

Food says **Eat** where a drink says **Drink**. Set `bFood=True` on an item for that. A provision with both `Healing` and `StaminaRestore` restores both, and can be used while either is short. `HollowVault.ShopGoods` buys and uses each of these and checks how the prices compare.

### Stock after an adventure

Finishing an adventure fills both counters once. Each of Halvar's and Bryn's goods goes back up to its opening quantity. Goods that already have more, such as those the player has sold, stay as they are. This happens before the ending is saved, so a reload is either wholly before it or wholly after it. `HollowVault.Restock` trades on both sides of the ending and reloads each time.

Trading cannot make marks without end. Prices never change and Halvar pays half, rounded down. A forged sword costs 2 marks in iron and sells for 1. Leather armour costs 6 in leather and sells for 3. `HollowVault.TradeCycles` checks every item and recipe, so it fails if a new one could be bought or made and sold at a gain.

### Trade across a checkpoint

In a new game (`Play -NewGame`) [make a character](routes.md#make-a-character), buy the tonic and then forge your sword before entering the barrow. Take the free dose at camp. Leave the dagger and fitting by the bell. Carry both doses across the bridge until the keeper approach checkpoint appears.

Backtrack to the cistern. Take both pickups and equip the dagger. Talk to Mara at the [Tollhouse](tollhouse.md) before reading the tally. She should direct you to the board. Return to Halvar and sell the fitting and one dose. Expect 9 marks. Descend again, read the tally and ask Mara about the twelve fares.

The game saved as you left Hollowmere and again at each checkpoint on the way back, so the trade stands. Let the keeper defeat you and press **Enter**. Expect the dagger equipped, one dose and 9 marks. Fall and retry again and expect the same. Walk back to the cistern. Neither pickup should be by the bell. Return to Halvar. He should have one tonic in stock, and you should have no second fitting to sell. The controller scenario `HollowVault.TradeRetry` follows this route.

## Level increases

To review both rewards and retry, use the Windows prerequisites above. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

1. Open Tab at camp. Expect level 1 and zero XP. Close the pack, take Sunbrand and draw it with R.
2. Solve the mural by turning the left stone once, the centre three times and the right once. A brief level 2 notice appears, counts the points to spend and points to **C**. Leave the point unspent. Trying a solved stone again leaves the reward unchanged.
3. Walk through the seal and follow the [ferry rooms](routes.md) to the keeper. Fight only the hound, the moth and the bridge guard on the way. The guard's fall shows the level 3 notice. Defeat the keeper, which opens the treasury. Open Tab. The header shows level 3 with 100 / 150 XP. The line beside the pack controls counts two attribute points and one skill point and says that **C** spends them. Keep the skill point.
4. With some health missing (press H outside the pack if needed), close the pack and press C for the [character sheet](#character-sheet). Press Down for Vigour. The sheet should show maximum health going from 100 to 110. Press Enter, then Enter again on **No**. Nothing should change. Press Enter, Down and Enter to answer yes. Health should immediately read 110 / 110, with one point left. Close the sheet and sprint until exhausted. Open it again and raise Endurance in the same way. Stamina should immediately read 110 / 110 and exhaustion should clear. The sheet should say that no attribute points are left, and the line in the pack should count only the skill point.
5. Close the pack and press H four times. The resource fixture supplies two tonics and the H key deals 30 damage per press. Press Enter to retry. Expect level 3 with 0 / 150 XP, both points waiting, both maxima at 100, a live keeper and a locked treasury. Raise Strength on the sheet. Sunbrand's damage should rise from 20 quick and 45 power to 23 and 46, there and in the pack. Health and stamina stay as they were. Defeat the keeper again to regain its 100 XP.

Each award has a stable discovery or encounter ID. The character grants it once per checkpoint history. `FVaultExperience` in [VaultCharacterRecord.h](../Source/HollowVault/VaultCharacterRecord.h) holds the table of levels and works out the level, the XP to the next one and the points earned.

| Level | Total XP | Points gained |
| --- | --- | --- |
| 2 | 100 | 1 attribute, 1 skill |
| 3 | 200 | 1 attribute |
| 4 | 350 | 1 attribute, 1 skill |
| 5 | 550 | 1 attribute |
| 6 | 800 | 1 attribute, 1 skill |

The pack shows the XP gained within the present level. Its last line counts the points to spend. Skill points show there only while a skill is left to learn. An award that crosses several levels gives every point at once. Past level 6 the record still counts XP.

The barrow gives 340 XP before the keeper, which is level 3. The keeper adds 100, so a character who does everything leaves at level 4 with 440. Returning the Namesake at the well adds 50, for 490 in all. `HollowVault.Levels` earns every award in the ordinary world and checks the three totals.

The record stores the points spent and the skills learned. `FVaultAttributes` in [VaultAttributes.h](../Source/HollowVault/VaultAttributes.h) and `FVaultBuild` in [VaultBuild.h](../Source/HollowVault/VaultBuild.h) work out every value that follows from them.

## Character sheet

Press **C** in the world to open the sheet and **C** or **Esc** to close it. From the pack or the journal, C turns to this page. C does nothing while a conversation, a shop, the pause menu or the title screen is open. In a name it types a letter. Opening the sheet leaves the world running and cancels a charge, a guard or a strike that has not landed, exactly as opening the pack does.

The left side lists the attributes and the [skills](combat.md#skills) in one list, with the points that wait. The middle says what the chosen one does and what it costs. The right side shows health, stamina and what the equipped gear comes to, drawn or stowed. While a point is waiting for the chosen row, the numbers that it would change show both values. A point is spent and a skill learned only when the player answers yes. Defeat, a retry or quitting before then changes nothing. The game saves at its usual places, so a retry also undoes what was spent and learned since the last save.

The list has room for three attributes and six skills at 1280 × 720. The numbers beside it have room for fourteen rows. `HollowVault.SheetSix` shows them all.

`FVaultSheet` in [VaultSheet.h](../Source/HollowVault/VaultSheet.h) asks `FVaultBuild` and `UVaultInventory` for every number, as combat does. `HollowVault.SheetFight` reads the sheet and then checks each number in a fight. `HollowVault.SheetSpend`, `HollowVault.SheetLearn` and `HollowVault.SheetKeys` cover spending, learning and the keys. To capture the pages, run this with `720` or `1440`. The images go to `Saved/Screenshots/WindowsEditor`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Sheet -CaptureSheet 720
```

## Add an item

The catalogue here defines gameplay items. The [asset library catalogue](asset-library.md#maintained-records) tracks reusable art and releases. Keep item IDs, attributes and actions in this game. Link a shared model to its portrait and pickup in the asset record so an upgrade prompts checks of both. The steps below use the current game-local packaging layout.

The Tab menu displays the main hand, off hand, body, health and stamina above the pack. Select [leather armour](smithy.md) and use E or Enter to wear or remove it. Both hands and the draw state stay unchanged. Set `Protection=2` for an item that reduces an unblocked hit by 2 while worn. In Equipment, use E on the round shield to equip or remove it. Changing the main hand preserves the off hand. The selected item's portrait, description and attributes appear on the right. Use Left and Right to cycle through the categories you carry, then Up and Down to choose a stack. E or Enter performs the available action. Returning from a book keeps its category and selection.

For a new portrait, set the item's optional `Portrait` to a transparent texture asset path. Items without a portrait use the compass engraving. The original supply portraits use the same models as the world pickups. Rebuild [both swords](equipment.md) separately with the Hands script. After generating the FBX files with CarveSupplies.py and CarveTreasury.py, run Scripts/PackPortraits.py in Blender from the repository root and Scripts/ImportPackPortraits.py with the Unreal Python commandlet. Portraits listed in Scripts/PackPortraits.json rebuild with one command, such as `pwsh -File ./Scripts/RebuildPackPortraits.ps1 -Only Trout,Mail`. Without `-Only` it rebuilds them all.

1. Put a static mesh under `Content/Supplies`. Use centimetres and a pivot at the base. The packaging settings cook this directory because the catalogue resolves meshes by path.
2. Add a unique `+Items` line in the VaultInventory section of `Config/DefaultGame.ini`. Set the definition ID, player-facing label, description and mesh object path. Keep descriptions short enough to read alongside six rows. To try a variant, copy the tonic definition with a new ID and label.
3. In `AVaultGameMode::BuildAntechamber`, place a stack with the Supply helper. For example, `Supply({TEXT("Camp.Reserve"), TEXT("Potion"), 2}, {55, 15, 78});` puts two doses in one stack at the right end of the table. The offset is relative to the table base. Replace Potion with the variant ID to use the new definition. Keep the first ID unique and stable across edits. Separate placements retain distinct identities even if they share a definition.
4. Relaunch and collect the new pickup. Expect its own row and quantity unless the definition is stackable. A stackable pickup increases the existing row’s quantity. The pickup transfers its instance, definition ID and quantity to the character's inventory. The catalogue remains unchanged.

For equipment, set the optional [held model](equipment.md) on the definition.

## Extend item actions

Use the character's `UVaultInventory` component. `Has(Item)` checks ownership by definition ID. `Consume(Item)` spends one unit from the first matching stack and returns false if none remains. Handle selected-item actions in `Confirm` and spend an item only when its effect succeeds. Add each available key and action to `Page().Help` as an `FVaultBinding`. The HUD draws those bindings in order in the footer. Gate separate world actions with `AVaultCharacter::HasMenu()`.

## Read the journal and a longer sample

With the same prerequisites, run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

Take the Field journal on the left of the supply table. Aim at the flask, press Tab and select the journal. E or Enter should open Runa's instructions for matching the mural. Press E again while reading. Escape should return to the same single copy, ready to reread. Close the pack and check that the flask is still there.

The switch adds the Watch ledger at the right end of the table. Collect it and open it from the pack. Down advances from first bell to second bell to last bell. Up turns back. Tab or Escape returns to the selected entry, then to play.

To write another book, add `Pages=("First passage.","Next passage.")` to an item in `Config/DefaultGame.ini`. Each string starts a new page. Keep each to a short paragraph like the ledger entries. The reader wraps words and scales down dense pages. Split longer prose across more entries to retain large type. Relaunch after edits.

## Sources

The prop geometry, colour finishes, text and menu layout are original project work with no separate redistribution licence. The trestle reuses the [architecture kit](architecture.md) oak finish with Rob Tuytel's CC0 Medieval Wood maps from Poly Haven. Credit is optional and redistribution is permitted. Epic's engine font is subject to the [engine terms](../README.md#assets-and-rights).

The meshes and materials are checked in. CarveSupplies.py also generates the ferry fitting and the passenger roll. Add `-FerryAssets` or `-PassengerRollAssets` to the Unreal import command below to import the corresponding mesh. To regenerate the original camp supplies with Blender 5.2 and the installed Unreal Python plugin, keep the vault kit in place and run from the repository root.

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
blender -b --python-exit-code 1 -P Scripts/CarveSupplies.py
$ue = & ./Scripts/Get-UnrealRoot.ps1
& "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" "$pwd/HollowVault.uproject" -EnablePlugins=PythonScriptPlugin -run=pythonscript "-script=$pwd/Scripts/ImportSupplies.py" -unattended -nullrhi '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
```

## Running-game evidence

These captures use the practice table with Sunbrand and the ledger. Repeat the controller scenario and captures with `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Inventory -CaptureInventory`. Images go under Saved/Screenshots/WindowsEditor. The running game showed one journal after a repeated E press, then three separate rows after collecting the tonic and sword. While the pack was open, movement, jumping, looking and E left the player and journal in place. Movement and look resumed after closing. Inspect the captures for lighting and readability.

![Journal, flask and sword on the camp table](Supplies.png)

![Descriptions and quantities in the pack](Inventory.png)

The same scenario opens the journal beside the flask, returns to the pack, reopens the journal and turns through the ledger in both directions. These 2560 × 1440 game captures show the clue and the longest ledger entry.

![Field journal mural instructions](Journal.png)

![Second bell in the Watch ledger](Ledger.png)
