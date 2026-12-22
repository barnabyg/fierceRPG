# MetaHuman characters

Bryn the blacksmith is a MetaHuman based on Epic's **Walter** preset. The other speakers still use the [project's own figures](cast-guide.md). `AVaultMetaHuman` puts his body, face, hair and clothes together. It gives him the same attention, glances, nods and blinks as the other speakers. He has no lip movement.

## Files outside Git

This repository is public. Fab's Standard License does not allow its files here, and we have not confirmed that MetaHuman files may be shared this way. Git ignores both folders below, so **back them up separately**.

| Folder | Contents |
| --- | --- |
| `Content/MetaHumans/Source` | The editable characters. `MHC_Walter` already holds its rig and textures from Epic's cloud. |
| `Content/MetaHumans/MHC_Smith`, `Common` | The assembled blacksmith and the shared MetaHuman assets the game loads |
| `Content/MetaHumans/Outfits` | The imported garments |
| `SourceArt/MetaHumans` | The original `.mhpkg` downloads from Fab |

Without these files the game still builds and runs. Bryn then appears as the project's seated figure from `Content/Bryn`.

## Sources

| Item | Source | Terms |
| --- | --- | --- |
| Character, hair and idle movement | Epic Games, MetaHuman Creator Core Data for Unreal Engine 5.9 | Unreal Engine EULA |
| [Shirt V-neck with rolled sleeves](https://www.fab.com/listings/c4079e06-cef5-440c-8963-e05fd9462828) | Nyanpasinka on Fab, free | Fab Standard License |
| [Basic Sweatpants](https://www.fab.com/listings/bc90695b-485c-4c2c-b61c-e2692cfca65b) | Kurmanin Tailor on Fab, free | Fab Standard License. **Credit Kurmanin Tailor in the game.** |
| [Medieval Old Shoes](https://www.fab.com/listings/d9e8b9a5-718e-4385-8d46-f480a2c22b6c) | Snigel on Fab, free | Fab Standard License, Personal |
| Apron, belt, straps and leg wraps | [`apron.py`](../Scripts/MetaHumans/apron.py) | Original project work |

All three Fab listings are marked as not allowing use with AI. Do not use their files to train or develop generative AI.

## Rebuild

Install Blender and add **MetaHuman Creator Core Data** to Unreal Engine 5.9. Close the editor, then run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/MetaHumans/Rebuild.ps1
```

This takes about three minutes and does not contact Epic's cloud. It dresses a copy of `MHC_Walter`, assembles him, makes the apron around his body and recolours the garments. After changing only the apron or colours, add `-Part Finish`.

A new face or a different preset needs a new rig and textures from Epic's cloud. Make those in MetaHuman Creator first.

## Check in the game

Run `pwsh -File ./Scripts/Game.ps1 Play` and follow the [smithy walk](smithy.md). Bryn should stand beside the forge in a leather apron, look at you as you approach, blink and nod when you reply. `HollowVault.Smithy` covers the conversation and the lesson.
