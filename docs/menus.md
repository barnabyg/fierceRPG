# The menus

Every menu looks like something made in Hollowmere: painted teal boards in a dark timber frame, with bronze at the corners. Anything the character reads is on parchment. This is [how they looked before](menus.jpg).

| | |
| --- | --- |
| ![Title screen](menus/Title.jpg) | ![Pause menu](menus/Pause.jpg) |
| ![Pack](menus/Pack.jpg) | ![Character](menus/Character.jpg) |
| ![Journal](menus/Journal.jpg) | ![Trade](menus/Trade.jpg) |
| ![Conversation](menus/Conversation.jpg) | ![Settings](menus/Settings.jpg) |

## Try them

From the repository root, run this in PowerShell 7. It starts at Runa's camp and touches none of your saves.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

1. Talk to Runa and press **1**. She should answer that question. Point at a reply and click it. That should work too.
2. Take the books. Press **Tab**, then **J**, then **C**. The book should stay open and turn its pages. Click the tabs to do the same.
3. Press **Esc** until you are back in the camp, then once more. The pause menu should show what to do next.
4. Open **Settings** and change the mouse sensitivity. Go back, resume and look around. The change should be plain, and it should still be there when you run this again.

## One set of controls

The mouse, WASD, the arrow keys, E, Enter and Esc work in every menu. Numbers choose a reply or a page of the book. Pointing at a row chooses it only where nothing else depends on the choice, such as the title screen. In the pack or a shop it takes a click, so the description stays put while the mouse crosses the page.

## The journal

The journal lists each adventure that the character has begun, with the current one first. It gives the objective in full and the steps that they have taken. It never names a step still ahead or an adventure not yet begun. It follows from the character's record, so it adds nothing to the save format.

An adventure supplies its `Title` and `Steps` along with its objectives. See [VaultAdventure.h](../Source/HollowVault/VaultAdventure.h). Write a step as a short sentence about what the player did.

## Add or change a page

A menu is an `IVaultMenu`. It returns an `FVaultPage`, which says what the page holds and nothing about how it looks. `AVaultHUD` draws each kind of page with `FVaultPainter`, which has the colours, typefaces, panels, rows and buttons. All sizes are in units of a 1280 × 720 screen.

To make something clickable, call `Touch` with the same area and what it does. A key hint becomes clickable by itself when its key is one that `FVaultTouch::Of` knows.

`HollowVault.Menus` opens every page with keys and clicks, and saves a picture of each as `Menus720-*.png` in `Saved/Screenshots/WindowsEditor`.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Menus
```

## Asset record

- **ID and date.** UI-13, 26 December 2026. UI-01, UI-02 and UI-09 to UI-12 use it.
- **Ownership and history.** Specific to this game. First dedicated pass over the menus as a whole.
- **Reuse.** The painter and the page data know nothing of Hollowmere apart from their colours and typefaces, so another game could use them. Nothing has been taken into the asset library, and there is no catalogue ID.
- **Method and rights.** The boards, timber, parchment and bronze are drawn in code, with no image files. The typefaces are Alegreya and Alegreya SC by Huerta Tipográfica, under the [SIL Open Font License 1.1](../Content/Fonts/OFL.txt). The files are single weights made from the variable fonts, with figures that line up as the default. A name typed before the change can use a letter that Alegreya lacks, and the engine's Roboto draws that one.
- **Checked.** Still views at 1280 × 720, judged by the maker.
- **Not checked.** Independent review, and how the menus look at 2560 × 1440.
