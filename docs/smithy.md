# Bryn’s smithy

Use the [Windows and Unreal prerequisites](../README.md#play-on-windows) and stereo headphones. In PowerShell 7 at the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play
```

1. Check the arrival objective and press Esc. Both should point to the blacksmith by the well. Resume and follow the road. From the well look right towards the sun arch. A gold anvil hangs over the open workshop. Listen for blows from the forge that fade as you walk away.
2. Aim at the leather bench, the anvil in front of the fire and the counter marked **MATERIALS**. Each should show its own prompt. Press E at each before taking the lesson. Each should direct you to the blacksmith.
3. Talk to Bryn, choose **Leave**, then come back. Choose **Teach me** this time. Expect the direction to buy one iron ingot. Walk back to the well and check Esc again. Return to Bryn and expect the same instruction, with no second **Teach me**.
4. Aim at **MATERIALS** and press **E**. Bryn offers one iron ingot for 2 marks. **Esc** closes the list without buying. Reopen it and press **E** or **Enter** to buy. Expect 8 marks, one ingot in **Tab**, zero left in the lesson and directions to the anvil. Repeat confirmation and revisit the counter. Neither should charge another 2 marks.
5. Visit [Halvar](shop.md). He should still have all three goods. Try to sell the ingot. Halvar should remind you to take it to the anvil. You can spend the remaining 8 marks on a tonic.
6. Use the anvil beside the forge. Check that **Iron sword** needs one ingot and that you own one. Choose **Leave** or press **Esc**. The ingot should still be in your pack. Reopen the recipe, choose the sword with **Up / Down** and press **E** or **Enter**. Listen for the ring of the anvil and read Bryn’s closing words. **Tab** should show one equipped, stowed iron sword and no ingot. The forge charges no marks. Press **R** outside menus to draw or stow it. Your objective should point you to Runa.
7. Start another game and buy Halvar’s 8-mark tonic before visiting Bryn. The lesson should still leave you with your tonic, your sword and 0 marks.
8. On a visit without the tonic, return to Bryn’s counter after the lesson. Buy one leather and two ingots. Craft another sword while the first is drawn. The first should stay drawn and the pack should hold a spare sword, one ingot, one leather and 1 mark. Equip the spare. Halvar should refuse the first sword before your first passage through the sun arch. Equip the original again and sell the spare for 1 mark.
9. Walk between Bryn and the materials counter into the market. Return around the well. The road, Halvar’s shop and the stairs under the sun arch should remain accessible.

For a repeatable walk and offscreen views, use `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Smithy -CaptureRoutes`. The images are in `Saved/Screenshots/WindowsEditor`.

## Optional leather armour

Start a fresh game with the **Play** command above. Make your first sword and keep the remaining 8 marks for leather.

1. Buy one leather for 3 marks. At the leather bench beside the anvil, try to make armour. You should see that you need one more piece. Check **Tab** for one leather and 5 marks.
2. Buy the second piece. Open the recipe and press **Esc**. Both pieces should stay in your pack. Return to the bench and press **E** or **Enter** to craft. Expect one suit, no leather and 2 marks.
3. In **Tab**, select **Leather armour** under **Equipment**. Press **E** to wear or remove it. **Body** should change between **Leather armour** and **Empty**. Your sword stays drawn or stowed as you left it. Changing either hand also leaves the suit in place.
4. At Halvar’s pan, try to sell the worn suit. He should refuse. Remove it to see his 3-mark offer, then back out and wear it again. Making a second suit adds a spare. Wearing the spare replaces the first suit.
5. Pass the mural wearing the armour. Remove it at the Bell Cistern checkpoint, fall to the hound and press **Enter**. The armour should be back on. A hound hit costs 12 health without it and 10 while worn. Armour reduces each unblocked hit by 2, down to a minimum of 1. A successful block with the iron sword alone still costs 15 stamina and no health.

For the recipe and pack views, run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.LeatherBench -CaptureRoutes`. The same screenshot directory contains `LeatherRecipe.png` and `LeatherPack.png`. The `HollowVault.LeatherGuard` walk checks retry, a spare suit, hand changes and repeated hits from the chapel wisp.

## Rebuilding the art

The game uses the checked-in assets. To regenerate them with Blender 5.2 and the project’s Unreal toolchain, use `pwsh -File ./Scripts/RebuildSmithy.ps1` for the shelter and stations, or `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Bryn` for the speaker and portrait settings.
