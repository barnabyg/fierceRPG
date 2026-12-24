# The first blade

**Implemented · 13 December 2026.** [PR #108](https://github.com/barnabyg/fierceRPG/pull/108) added Bryn’s lesson, material purchases, sword crafting, the sun arch gate, optional leather armour and checkpoint recovery. See [Bryn’s smithy](smithy.md) for the current walkthrough and controls.

**Still to measure.** Can a new player find the right stations and equip the first sword in under two minutes without help? Use the [first-visit observation sheet](last-crossing-review.md#first-visit-observation-sheet) to record the time and any confusion.

## Original proposal

Proposal for the opening of The Hollow Vault. A first visit to Hollowmere should teach the player to buy materials and make an iron sword in under two minutes. Leather armour is the first optional use of the same system. The goal remains bringing the Namesake home.

## A first visit

1. **Find the smith.** From the well, the player can see an open smithy on the way to the sun arch. A hanging anvil sign, firelight and the sound of hammering distinguish it from Halvar’s green PROVISIONS sign. Keep the road and the view of the arch clear. The opening objective reads “Speak to the blacksmith by the well.”
2. **Hear about Runa.** The smith is keeping the barrow gate shut after Runa came back up the steps with an injured arm. “She went straight back down to the fire. Said she’d wait there for help. I promised her the next person through would go prepared.” Choosing **Teach me** starts the lesson. Leaving the conversation early lets the player pick it up again.
3. **Buy the material.** Aim at the smith’s counter and press **E**. The first offer is one iron ingot for 2 marks. Show the balance before and after purchase. The objective changes to “Use the anvil beside the forge.” The smith sells materials only.
4. **Use the anvil.** Press **E** at the anvil, select **Iron sword** and confirm. Show the required and owned quantities before confirmation. A brief sound and visual cue accompany success. Equip the first sword stowed and show “Iron sword equipped. Press R to draw.” The smith calls out “That’ll do. Tell Runa I kept my word.” This finishes the lesson and unlocks ordinary crafting, including the leather bench.
5. **Enter the barrow.** The objective returns to finding Runa. The player can descend immediately or make armour first. Runa acknowledges the smith’s help and still gives the mural clue. Her table holds the Field journal and Rowan tonic. Remove the Sunbrand pickup and its prompt.

## Prices and progression

These are starting values for playtesting. Keep the existing 10 marks and Halvar’s prices.

| Recipe | Station | Purchased materials | Cost | Effect |
| --- | --- | --- | ---: | --- |
| Iron sword | Anvil | 1 iron ingot | 2 marks | Match the current starting sword’s combat stats and handling. |
| Leather armour | Leather bench | 2 leather at 3 marks each | 6 marks | Reduce unblocked hits by 2 health, with a minimum of 1 damage. |

After the sword, the player can afford Halvar’s 8-mark tonic or armour with 2 marks left. Keep the free camp tonic. Both routes must remain playable without armour.

- Until the first ingot is bought, reserve 2 marks against other purchases. Explain the reserve at Halvar’s counter when relevant. Buying his tonic first still works. Guarantee the first ingot is in stock and protect it from resale until crafted.
- Before the lesson ends, offer only the required purchase and recipe. On later visits, allow repeat purchases and crafting. Keep resale offers below material costs. In particular, Sunbrand’s current 16-mark resale value would break the economy on a 2-mark sword.
- Fit a visible gate at the **sun arch above the steps**, before Runa’s camp. Its locked prompt names the next missing step. First passage requires the completed anvil lesson and the crafted sword in the pack. Protect that sword from sale until passage. Drawing it is optional. Once opened, leave the way clear in both directions even after a weapon change or sale.

## Implementation order

1. **Build the smithy and lesson.** Add the smithy beside the existing shop and village scenery in `VaultVillage`. Use the shared speaker rig and dialogue discoveries for accepting and completing the lesson. Drive the HUD, pause text, gate prompt and return greetings from the same progress. Update Halvar’s directions. Give returning the Namesake priority over tutorial prompts.
2. **Connect trade to crafting.** Give `VaultFareCounter` merchant-specific stock, labels, purchase identifiers and permitted actions. Keep Halvar’s stock separate. Add stackable materials and distinct crafted items in `DefaultGame.ini`. Define recipes by station, inputs, quantities and output. In `VaultInventory`, validate the whole exchange before consuming anything. Cancellation, missing materials and failed output creation leave the pack and progress unchanged. Reuse the existing menu controls.
3. **Switch the opening in one change.** Once the first purchase and craft work, add the arch gate and remove `Camp.Blade` from the adventure in `VaultGameMode`. Update Runa’s dialogue, the shared controller walks and the walkthroughs together. Give isolated practice scenarios their own equipment where needed. Keep the treasury exit and the forge in the optional armoury independent.
4. **Add armour and retry support.** Give the pack a body slot with equip, remove and protection details. Keep both hands independent. Apply protection after successful blocks have been resolved in `VaultCombat`. Extend the existing session checkpoints to restore worn armour, lesson and gate progress, crafted item identities and material quantities alongside marks and both merchants’ stock. Keep the existing checkpoint locations.

## Acceptance checks

- Try the arch first, then after talking, then after buying. Check the directions each time and try jumping past. Leave and resume each step. Buying alone must never open the gate.
- Buy Halvar’s tonic first, finish the lesson with zero marks left and enter with one stowed sword. Check the table for the journal and tonic only. Draw with **R**. Check that revisiting the smith gives no duplicate reward.
- On a fresh run buy the sword and armour materials. Try crafting with one leather, then two. Expect 2 marks left after both crafts. Compare the same 12-point hit with armour off and on. Expect 12 and 10 damage respectively, and zero on a successful block.
- Reach the Bell Cistern checkpoint, return to town, change gear and trade, then fall and retry twice. Check the recorded gear, stock, purse and open gate each time. Finish both dungeon routes and return the Namesake at the well.
- Have a new player attempt the opening without directions. Record time to the first sword and any confusion between the speaker, counter, anvil and bench.

After implementation, use the [Windows prerequisites](../README.md#play-on-windows) and launch a fresh game from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -NewGame
```

[Make a character](routes.md#make-a-character) first.
