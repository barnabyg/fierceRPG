# Player checks for the pack and vault

From the repository root in PowerShell 7 with the [Windows build tools and Unreal 5.9](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Click in the window. Move with WASD, look with the mouse and interact with E. Tab opens the pack. Use Left and Right for categories, Up and Down for items, Enter to act and Esc to return. Draw with R. Guard with the right mouse button and hold then release the left to strike. Keep the HUD visible.

1. **Bryn’s lesson.** Choose Teach me and buy one iron ingot for 2 marks. Inspect the end faces and stamp. Cancel at the anvil, check the ingot remains, then forge. Check the sword replaces the bar without leaving the old image behind.
2. **Leather bench.** Keep the remaining 8 marks. Buy one hide for 3 marks, try the bench and expect a shortfall of one. Check the folded edge and the 5 marks left. Buy another and cancel crafting. Expect two hides and 2 marks. Craft, check for a stitched torso, wear it and remove it. Only Body should change. See the [lesson walkthrough](../../smithy.md).
3. **Camp.** Descend through the sun arch. Approach the book from both ends of the table before the prompt appears. Circle the legs, check visibility of Runa and take the journal and tonic. Watch for unsupported objects or unexpected collision. Compare the cover with its pack image, read the clue and close it. Expect the same selected row. The watch ledger belongs only to the sample game. Set the stones to pine, sun and waves.
4. **Tollhouse.** Collect the fitting beside the cistern dagger. Follow the [vault route](../../art225/236/Play.md) to Mara. Look above the counter on approach, inspect the shelves from the side, then turn between Registry and Flooded Lock. Look for grounded stacks and wound receipts. The papers should stay decorative, with the signs and clerk easy to find.
5. **Wreck.** Follow the [ferry instructions](../../tollhouse.md#flooded-lock-and-ferry-grave). Look from the ribs towards the bow. Identify the roll and metal fitting before aiming at them. Take each separately. Check the fitting stack at 10 marks each, switch to the quest roll and read through Ivar. Return to the same row. Switch quickly between the roll, journal and fitting. Repeat with an unspent level point. Look for clipping, stale images, lost contrast or a stall.
6. **Mourning Belfry.** Learn Edda’s rite. Circle each pier during the fight, watch the Warden through lift, strike and recovery and step out from cover. Inspect the bases and capitals after the fight. Look for gaps, intermittent shine and false cover. Toll the bell and return to Mara.

For the extra tables use the [practice launch](../244/README.md). For the ledger use the [book scenario](../245/README.md). Record the tested build, window size, settings, route and any interruption. Report the position, direction and selected item for each fault. Human free play remains unrecorded.

## Missing portrait and reading

With the Windows package built above and FFmpeg on PATH, run this from the same directory.

```powershell
pwsh -File ./Scripts/ReviewSupplies.ps1 -Part Transitions
```

Open `Saved/Checks/Supplies/Film/Reading.mp4`. The clip starts just after the switch from the sword to a tonic whose portrait is temporarily unassigned. Expect the compass in place of the sword. The journal text should replace the pack, then closing the page should return to the journal with its cover visible. The three stills in `Saved/Checks/Supplies/Transitions` let you inspect each state separately. Ordinary play keeps the tonic portrait.
