# Bryn’s smithy

Use the [Windows and Unreal prerequisites](../README.md#play-on-windows) and stereo headphones. In PowerShell 7 at the repository root, run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

[Make a character](routes.md#make-a-character) first.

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

## First visit with the controls

Use a fresh player for each resolution. Keep this section with the observer. On a Windows 11 PC with DX12, Unreal Engine 5.9 and the [Windows C++ tools](../README.md#play-on-windows), run this from the repository root in PowerShell 7.2 or later.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

The game opens at 1280 × 720 after both route checks. For 2560 × 1440, use a display that fits the window and enter `r.SetRes 2560x1440w` in the game console before handing over. Click inside the window.

1. Ask the player to find the blacksmith and learn to make a sword. Give no key names. Note which controls they discover on the road. Walking or pressing E into empty air should leave the hints visible.
2. After the first interaction, wait until the player is back in the world. Ask them to show how to open their pack using the on-screen help. The one-line objective should remain beside the sun seal. **Esc Controls** should open the paused controls list with **Tab Open pack**. Esc resumes with the smaller HUD.
3. Let the player finish unaided. Watch for a readable talk prompt, **Teach me**, the instruction to buy an ingot, the anvil recipe and the objective to find Runa. Check that the pack shows the equipped sword.

| Record per visit | 1280 × 720 | 2560 × 1440 |
| --- | --- | --- |
| Build, date, anonymous player ID | Pending | Pending |
| First controls found and first interaction | — | — |
| How they recovered controls and resumed | — | — |
| Lesson outcome, misread text and help needed | — | — |

The automated Smithy walk checks the initial hints, an empty interaction, the smaller objective, recall and resuming. AnvilLesson checks the completed sword. These walks cannot establish that a first-time player will find the controls.

### Packaged HUD check

These are the 720p views from the HUD change on top of `303af4f`. They show the original village lighting. The initial plate is 141 pixels high. After interaction the one-line objective occupies 47 pixels, with the prompt below Bryn’s hands. The pause menu gives the current direction, every introductory binding and a way to resume.

| [Road](smithy-review/RoadControls.jpg) | [After interaction](smithy-review/LessonObjective.jpg) | [Control recall](smithy-review/Controls.jpg) |
| --- | --- | --- |
| ![Road hints](smithy-review/RoadControls.jpg) | ![Objective and talk prompt](smithy-review/LessonObjective.jpg) | ![Exploration and combat keys](smithy-review/Controls.jpg) |

The packaged Smithy walk passed at 1280 × 720 and 2560 × 1440 with Epic settings and 100% render resolution. At both sizes the objective, interaction prompt, dialogue, recipe and pause labels fit their panels. AnvilLesson passed separately without rendering. These fixed-step captures measure layout only. See the [journey review](../README.md#packaged-visual-benchmark) for the separate motion and performance procedure.

## Optional leather armour

Start a fresh game with the **Play** command above. Make your first sword and keep the remaining 8 marks for leather.

1. Buy one leather for 3 marks. At the leather bench beside the anvil, try to make armour. You should see that you need one more piece. Check **Tab** for one leather and 5 marks.
2. Buy the second piece. Open the recipe and press **Esc**. Both pieces should stay in your pack. Return to the bench and press **E** or **Enter** to craft. Expect one suit, no leather and 2 marks.
3. In **Tab**, select **Leather armour** under **Equipment**. Press **E** to wear or remove it. **Body** should change between **Leather armour** and **Empty**. Your sword stays drawn or stowed as you left it. Changing either hand also leaves the suit in place.
4. At Halvar’s pan, try to sell the worn suit. He should refuse. Remove it to see his 3-mark offer, then back out and wear it again. Making a second suit adds a spare. Wearing the spare replaces the first suit.
5. Pass the mural wearing the armour. Remove it at the Bell Cistern checkpoint, fall to the hound and press **Enter**. The armour should be back on. A hound hit costs 12 health without it and 10 while worn. Armour reduces each unblocked hit by 2, down to a minimum of 1. A successful block with the iron sword alone still costs 15 stamina and no health.

For the recipe and pack views, run `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.LeatherBench -CaptureRoutes`. The same screenshot directory contains `LeatherRecipe.png` and `LeatherPack.png`. The `HollowVault.LeatherGuard` walk checks retry, a spare suit, hand changes and repeated hits from the chapel wisp.

## After the Namesake

Finishing an adventure [fills Bryn's counter again](inventory.md#stock-after-an-adventure). Bryn also thanks the player, in different words if the twelve names were restored. Choose **Is there more I can do?** to hear about the mine up the west road. That starts the [next adventure](persistence.md#adventures). Bryn repeats it whenever asked, until the player has also seen that the mine is shut. A player who saw the mine first still hears the lead once.

## Rebuilding the art

Bryn is a [MetaHuman kept outside Git](metahumans.md). A clone without his files shows the earlier seated figure, which also appears in the older views on this page.

The rest of the smithy and the seated figure use checked-in assets. To regenerate them with Blender 5.2 and the project’s Unreal toolchain, use `pwsh -File ./Scripts/RebuildSmithy.ps1` for the shelter and stations, or `pwsh -File ./Scripts/Humans/Rebuild.ps1 -Character Bryn` for the speaker and portrait settings.
