# Retry from a safe checkpoint

From the repository root with the [Windows and Unreal prerequisites](../README.md), run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Follow the [smithy lesson and sun arch walk](camp.md#hollowmere-and-the-barrow). Take the Rowan tonic from the camp table with E. Leave the field journal. Draw with R. Open the camp gate and turn the mural stones once, three times and once from left to right.
2. Walk through the raised seal onto the Bell Cistern landing. The checkpoint message names the cistern. Your current health, stamina, pack, equipped gear, experience and outstanding level choices are recorded here.
3. Follow the [ferry rooms](routes.md) to the Belfry, which saves on arrival. Defeat the bridge guard, climb the side stair and lift the chapel bar. Descend the far stairs of the bridge. The keeper approach checkpoint activates on the landing inside the burial arch, before the keeper wakes. The open shortcut and any collected gear or defeated enemies are now recorded. Return through the Belfry and its Tollhouse door to the Bell Cistern, past Runa and up the steps to Hollowmere. Walk back to the burial arch. The chapel shortcut should stay open and the keeper approach checkpoint should remain active.
4. Let the keeper hit you. Open the pack with Tab, select the tonic, and press E to drink it. Allow the keeper to defeat you. Press Enter. You should face the resting keeper from the approach with your captured health, stamina and tonic. Stamina resumes its normal recovery. Walk back through the overlook and the mural, and collect the field journal at camp.
5. Fall to the keeper and retry again. The journal should be back on the camp table, the tonic in your pack and the chapel shortcut open. Defeat the keeper, take the Namesake and walk through the [double gate](treasury.md). Return it at the well in Hollowmere when ready.

The Mourning Belfry has its own checkpoint before the Warden. It saves on your first visit. Once you hold the passenger roll and Edda’s lesson it saves again. If you reach the keeper first, you can still return to the Belfry before tolling the bell and save at its threshold, including the Namesake if you already collected it. A death before your next checkpoint restores the standing Warden, the untolled bell and the position of the double gate. Try shutting the gate after a Belfry checkpoint that recorded it open, then retry. The passage should be clear again. After the rite, crossing the keeper approach replaces the Belfry checkpoint and saves the restored crossing.

Quitting ends the session and discards your checkpoint. A retry restores the latest checkpoint, including the enemy health and experience awards recorded there. A door opened or supply collected after that checkpoint returns to its earlier state. A trip to Hollowmere leaves the checkpoint intact. Your purse, pack and both merchants’ stocks all return to their recorded quantities on retry. See [trade across a checkpoint](inventory.md#trade-across-a-checkpoint) to check a purchase and two sales over repeated defeats.

The `HollowVault.Checkpoints`, `HollowVault.Retry`, `HollowVault.Guardian` and `HollowVault.Progression` controller scenarios exercise retry, repeat deaths, backtracking and the keeper fight. The `HollowVault.Belfry` and `HollowVault.RelicBelfry` scenarios cover the optional threshold in both route orders.

## Back to the smithy from Bell Cistern

1. Start fresh. Make the [sword and armour](smithy.md), cross the arch and take the free tonic at camp. Sell it to Halvar for 4 marks. Spend 5 of your 6 marks on one ingot and one leather at Bryn’s counter. Wear the armour in **Tab**. Solve the mural and stop at **Checkpoint / Bell Cistern**.
2. Check for full health, the equipped iron sword, worn armour, one ingot, one leather and 1 mark. Take the fitting and dagger by the bell. Equip the dagger, remove the armour and walk back to town.
3. Halvar should have two tonics, one draught and one dagger. Sell your sword for 1 mark, armour for 3 and fitting for 5. Expect 10 marks. Bryn should offer the forge without another lesson. At **MATERIALS**, expect three ingots and one leather. Buy the leather.
4. Make another sword and suit at the two stations. Expect 7 marks, no materials, the dagger still equipped and **Body** empty. Sell both spare items to Halvar for 4 marks in total. Buy one tonic. Expect 3 marks and one tonic left in stock.
5. Walk through the open arch with only the dagger and tonic. Let the hound defeat you and press **Enter**. Check the landing and repeat steps 2–5 once. After the second retry, repeat steps 2–4 to check the same restored goods still work. The controller walk `HollowVault.LeatherRetry` also returns through the arch a third time.
