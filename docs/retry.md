# Retry from the last save

The game saves by itself, and defeat returns you to the latest save. Quitting and choosing **Continue** on the title screen returns you to the same place. There is no other penalty and nothing to choose. See the decisions on [one autosave per character](adr/0001-one-autosave-per-character.md) and [retry](adr/0003-retry-loads-the-last-save.md).

## When the game saves

| When | You return to |
| --- | --- |
| A new character starts | The road at the edge of Hollowmere |
| You reach a checkpoint in a dungeon | The checkpoint, facing onward |
| You enter Hollowmere, up through the sun arch or by the double gate | The square, facing the well |
| You leave through the sun arch | The village side of the arch, facing out |
| You climb the [western road](west-road/README.md) as far as the level rest | The rest, facing the mine |
| You come back through the west gate | Inside the gate, facing the village |
| You return the Namesake at the well | The well, with the relic on its rim and the [reward](inventory.md#level-increases) counted |

A line on screen says **Checkpoint** or **Game saved**. Waiting under the arch, or between the west gate and the rest, does not save again. If the game cannot write the save, it says **The game could not be saved**. You can still retry from there. The game keeps trying to write that save, and says **Game saved** when it works. If it never does, the quit prompt warns you, and leaving returns you to the save before.

Inside a dungeon, checkpoints only move forward. Going back to an earlier one does not save. Each dungeon has its own, so how far you are in one never affects another. A save in Hollowmere or in another dungeon makes every checkpoint count again, so the next one you reach saves and becomes the return point.

This replaces the older rule, where a trip to Hollowmere left the last checkpoint in place and a retry undid any trade. **Trade and crafting now stand once you walk back out through the arch or up the western road.** What you do in Hollowmere before then is lost if you quit.

Practice rooms keep their checkpoints for a retry until you close them. They never load or write a save.

## Try it

From the repository root with the [Windows and Unreal prerequisites](../README.md), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

[Make a character](routes.md#make-a-character) first.

This starts a trial character. Your own saves are left alone.

1. Follow the [smithy lesson and sun arch walk](camp.md#hollowmere-and-the-barrow). Take the Rowan tonic from the camp table with E. Leave the field journal. Draw with R. Open the camp gate and turn the mural stones once, three times and once from left to right.
2. Walk through the raised seal onto the Bell Cistern landing. The checkpoint message names the cistern. Your current health, stamina, pack, equipped gear, experience and unspent points are recorded here.
3. Follow the [ferry rooms](routes.md) to the Belfry, which saves on arrival. Defeat the bridge guard, climb the side stair and lift the chapel bar. Descend the far stairs of the bridge. The keeper approach checkpoint activates on the landing inside the burial arch, before the keeper wakes. The open shortcut and any collected gear or defeated enemies are now recorded. Return through the Belfry and its Tollhouse door to the Bell Cistern, past Runa and up the steps to Hollowmere. **Game saved** appears in the square, and again as you leave through the arch. Walk back to the burial arch. The chapel shortcut should stay open. The cistern, Belfry and keeper approach should each save again as you pass.
4. Let the keeper hit you. Open the pack with Tab, select the tonic, and press E to drink it. Allow the keeper to defeat you. Press Enter. You should face the resting keeper from the approach with your captured health, stamina and tonic. Stamina resumes its normal recovery. Walk back through the overlook and the mural, and collect the field journal at camp.
5. Fall to the keeper and retry again. The journal should be back on the camp table, the tonic in your pack and the chapel shortcut open. Defeat the keeper, take the Namesake and walk through the [double gate](treasury.md). Return it at the well in Hollowmere when ready. **E** or **Esc** closes the ending, and you can walk on.
   The game saved as the ending appeared. Fall to a foe after this and you retry with the relic still on the rim and its 50 XP counted once.
6. Press Esc, then Q. The prompt should say when and where the game last saved. Press Q again to return to the title screen. **Continue** should name the same place. Choose **Quit**, launch with `pwsh -File ./Scripts/Game.ps1 Play -Trial` and choose **Continue**. You should stand at that place with the same gear, facing a sensible way. The road hints should stay away, because you have already used E. Items you took should not be back, and anything after the save should be undone.

The Mourning Belfry has its own checkpoint before the Warden. It saves on your first visit. Once you hold the passenger roll and Edda’s lesson it saves again, unless you have already returned the Namesake. If you reach the keeper first, you can still return to the Belfry before tolling the bell and save at its threshold, including the Namesake if you already collected it. A death before your next checkpoint restores the standing Warden, the untolled bell and the position of the double gate. Try shutting the gate after a Belfry checkpoint that recorded it open, then retry. The passage should be clear again. After the rite, crossing the keeper approach replaces the Belfry checkpoint and saves the restored crossing.

A retry restores the latest save, including the enemy health and experience awards recorded there. A door opened or supply collected after it returns to its earlier state. Your purse, pack and both merchants’ stocks are saved together, so nothing can be sold twice. See [trade across a checkpoint](inventory.md#trade-across-a-checkpoint) to check a purchase and two sales over repeated defeats.

The `HollowVault.Checkpoints`, `HollowVault.Adventure`, `HollowVault.Guardian` and `HollowVault.Progression` controller scenarios exercise retry, repeat deaths, backtracking and the keeper fight. The `HollowVault.Belfry` and `HollowVault.RelicBelfry` scenarios cover the optional threshold in both route orders. `HollowVault.Autosave` covers the village saves, the return of each checkpoint after a visit, a failed write, and files that are busy or damaged. `HollowVault.Dungeons` adds a second dungeon in the west and moves between it, the Barrow and Hollowmere, with retries and reloads. `HollowVault.Relaunch` quits and starts the game again, and `HollowVault.TitleSwitch` returns to the title screen and plays someone else. The [`HollowVault.Resume` scenarios](persistence.md#tests-that-quit-and-start-again) do so at every checkpoint, in both quest orders.

## Back to the smithy from Bell Cistern

1. Start with `Play -NewGame` and [make a character](routes.md#make-a-character). Make the [sword and armour](smithy.md), cross the arch and take the free tonic at camp. Sell it to Halvar for 4 marks. Spend 5 of your 6 marks on one ingot and one leather at Bryn’s counter. Wear the armour in **Tab**. Solve the mural and stop at **Checkpoint / Bell Cistern**.
2. Check for full health, the equipped iron sword, worn armour, one ingot, one leather and 1 mark. Take the fitting and dagger by the bell. Equip the dagger, remove the armour and walk back to town.
3. Halvar should have two tonics, one draught and one dagger. Sell your sword for 1 mark, armour for 3 and fitting for 5. Expect 10 marks. Bryn should offer the forge without another lesson. At **MATERIALS**, expect three ingots and one leather. Buy the leather.
4. Make another sword and suit at the two stations. Expect 7 marks, no materials, the dagger still equipped and **Body** empty. Sell both spare items to Halvar for 4 marks in total. Buy one tonic. Expect 3 marks and one tonic left in stock.
5. Walk through the open arch with only the dagger and tonic. Let the hound defeat you and press **Enter**. You should be at the landing with the dagger, one tonic and 3 marks, because the trip saved your trade. Fall and retry once more and expect the same. Walk back to town. Halvar should have one tonic left, and Bryn three ingots and no leather. The controller walk `HollowVault.LeatherRetry` follows these steps.
