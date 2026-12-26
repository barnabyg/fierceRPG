# MetaHuman characters

| Speaker | Epic preset | Built as |
| --- | --- | --- |
| Bryn the blacksmith | Walter | `MHC_Smith` |
| Halvar the shopkeeper | Bruce | `MHC_Halvar` |
| Runa by the campfire | Vivian | `MHC_Runa` |
| Mara the ferry clerk | Celeste | `MHC_Mara` |
| Edda the bell tender | Grace | `MHC_Edda` |
| Aud the carver, in the mine | Vivian, as Runa | `MHC_Aud` |
| Tor the ferryman | Aoi | `MHC_Tor` |

`AVaultMetaHuman` puts each body, face, hair and set of clothes together. It gives them the same attention, glances, nods and blinks as the [project's own figures](cast-guide.md). All of them [speak every line](#give-a-line-a-voice) aloud. Hakon also speaks, but nobody else has lip movement.

## Files outside Git

This repository is public. Fab's Standard License does not allow its files here, and we have not confirmed that MetaHuman files may be shared this way. Git ignores both folders below, so **back them up separately**.

| Folder | Contents |
| --- | --- |
| `Content/MetaHumans/Source` | The editable characters. `MHC_Walter`, `MHC_Bruce`, `MHC_Vivian`, `MHC_Celeste`, `MHC_Grace` and `MHC_Aoi` already hold their rigs and textures from Epic's cloud. |
| `Content/MetaHumans/MHC_Smith`, `MHC_Halvar`, `MHC_Runa`, `MHC_Mara`, `MHC_Edda`, `MHC_Tor`, `MHC_Aud`, `Common` | The assembled characters and the shared MetaHuman assets the game loads |
| `Content/MetaHumans/Voice` | Recorded lines and the mouth movement solved from them |
| `Content/MetaHumans/Outfits` | The imported garments |
| `SourceArt/MetaHumans` | The original `.mhpkg` downloads from Fab |

Without these files the game still builds and runs. The first six then appear as the project's seated figures from `Content/Bryn`, `Content/Halvar`, `Content/Runa`, `Content/Mara`, `Content/Edda` and `Content/Tor`, and Aud borrows Edda's.

## Sources

| Item | Source | Terms |
| --- | --- | --- |
| Character, hair and idle movement | Epic Games, MetaHuman Creator Core Data for Unreal Engine 5.9 | Unreal Engine EULA |
| [Shirt V-neck with rolled sleeves](https://www.fab.com/listings/c4079e06-cef5-440c-8963-e05fd9462828) | Nyanpasinka on Fab, free | Fab Standard License |
| [Basic Sweatpants](https://www.fab.com/listings/bc90695b-485c-4c2c-b61c-e2692cfca65b) | Kurmanin Tailor on Fab, free | Fab Standard License. **Credit Kurmanin Tailor in the game.** |
| [Medieval Old Shoes](https://www.fab.com/listings/d9e8b9a5-718e-4385-8d46-f480a2c22b6c) | Snigel on Fab, free | Fab Standard License, Personal |
| The voices | Generated on this PC with [Qwen3-TTS 1.7B VoiceDesign](https://huggingface.co/Qwen/Qwen3-TTS-12Hz-1.7B-VoiceDesign) from written descriptions. They copy no real person's voice. | The model is Apache 2.0 |
| Aprons, tunics, belts, straps, leg wraps, bandages and mantles | [`costume.py`](../Scripts/MetaHumans/costume.py) | Original project work |
| Waistcoats | [`costume.py`](../Scripts/MetaHumans/costume.py) | Cut from the shape of the V-neck shirt, so the shirt's licence applies |

All three Fab listings are marked as not allowing use with AI. Do not use their files to train or develop generative AI.

## Rebuild a character

Install Blender and add **MetaHuman Creator Core Data** to Unreal Engine 5.9. Close the editor, then run this from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/MetaHumans/Rebuild.ps1 -Character Halvar
```

Use `Smith` for Bryn. This takes about three minutes and does not contact Epic's cloud. It dresses a copy of the preset, assembles it, fits the costume around the body and recolours the garments. After changing only the costume or colours, add `-Part Finish`, which takes under a minute.

## Add another character

1. Add an entry to [`characters.json`](../Scripts/MetaHumans/characters.json). Name the preset, the costume pieces in the order they are worn, the garment colours and a material for each costume slot.
2. For a preset not listed above, run `Rebuild.ps1` with `-Part Rig` once. Rig one preset at a time, because Epic's service answers a second request with "Busy". **This is the only step that contacts Epic's cloud.** It sends Epic's own preset and needs an Epic sign-in.
3. Run `Rebuild.ps1` with the new name.
4. To adjust the costume without opening Unreal, refit it and draw it again. This takes about 15 seconds and saves three views in `Saved/MetaHumans/<name>`. Finish with `-Part Finish` to bring the result into the game.

   ```powershell
   blender -b --factory-startup -P Scripts/MetaHumans/costume.py -- -Character=Halvar
   blender -b --factory-startup -P Scripts/MetaHumans/preview.py -- -Character=Halvar
   ```

5. Derive the speaker from `AVaultMetaHuman`. In its constructor call `Assemble` with the name and `Standing()`, and keep `Dress` as the fallback. [Halvar](../Source/HollowVault/VaultShop.cpp) is the shortest example. Hair, clothes, eye height and camera height follow from the built files.

| Costume piece | What it makes |
| --- | --- |
| `tunic` | A sleeveless belted tunic to the thighs. Cover its rough armholes with a `mantle`. |
| `vest` | A V-necked waistcoat with leather edges and a skirt to the thighs |
| `apron`, `straps` | A leather bib apron and its shoulder straps |
| `belt` | A leather belt with a brass buckle |
| `baldric` | A strap from the right shoulder to the left hip |
| `wraps` | Wool leg wraps |
| `bandage` | Linen strips around the right forearm |
| `mantle` | An embroidered shoulder cape, draped by cloth simulation, with a brooch. List it last. |

Pieces adjust to the body's height. A character's `mantle` entry can change its `length` and `lift` its neckline, in metres. Runa and Edda need both, because the standard cape settles out on narrow shoulders. For a plain cape, point `Embroidery` at a plain wool, as Edda does. A `hair` entry overrides the preset's hair settings. Mara turns off `Ombre` and `Highlights`, which gave her pink ends.

All characters currently wear the same three Fab garments and stand in the same idle. A seated speaker needs a new pose.

## Give a line a voice

Every conversation line in the barrow and the village is recorded, including the words that change after a discovery. All of them were recorded again on 25 December 2026, when the [dialogue was rewritten](adventure-review.md#status-after-the-fifth-revision). The two lines Tor says only in the `-DialogueRoom` test room are silent. So is Bryn's praise on the anvil's page. Everyone in the [mine](sealers-mine/layout.md) speaks as well, apart from the lines that only tell the player what they are deciding. From the repository root, this makes the sound and mouth movement for one character. Bryn's name here is `Smith`.

Nobody in [Orm's House](haunted-house.md) has been recorded yet, and neither have Halvar's lines about it. They show as text without a voice.

```powershell
pwsh -File ./Scripts/MetaHumans/Rebuild.ps1 -Character Runa -Part Voice
```

The words come from the `voice` entry in [`characters.json`](../Scripts/MetaHumans/characters.json). Keep them the same as the line's `Text` or `KnownText`. The sound comes from a file of the same name in the character's `Saved/MetaHumans` folder, such as `Runa/RunaGreeting.wav`. **To change a recording, replace its file and run the command again.** Keep copies, because Git ignores them. If a file is missing, a Windows voice reads the words as a stand-in. We have not confirmed that Windows recordings may be distributed.

Each greeting comes from a description and a seed. Another seed can sound like a different person, so all of a character's lines, the present greeting included, use the first greeting they recorded as the reference for the [Qwen3-TTS Base model](https://huggingface.co/Qwen/Qwen3-TTS-12Hz-1.7B-Base). Match new recordings to about −21.6 LUFS and add a quarter of a second of silence at the end.

Every description starts with this:

> British English accent from the north of England. Natural, unhurried film acting, close to the microphone.

| Character | Seed | Rest of the description |
| --- | --- | --- |
| Runa | 1 | A woman of about thirty with a warm, clear, mid-pitched voice. She is hurt but hopeful, earnest and trusting as she asks a stranger for help. |
| Bryn | 3 | A man in his mid sixties with a deep, gravelly voice. A blacksmith, gruff but kind, plain-spoken and steady, with quiet concern beneath the bluntness. |
| Halvar | 1 | A man of about fifty with a rich, rounded baritone voice. A village shopkeeper, hearty, welcoming and cheerful, with an easy, generous manner. |
| Mara | 2 | A young woman in her late twenties with a light, soft, precise voice. The ghost of a ferry clerk, wistful, careful and quietly haunted, speaking gently and evenly. |
| Edda | 2 | An old woman of about seventy with a low, dry, slightly cracked voice. The ghost of a bell tender, solemn, dignified and patient, speaking slowly. |
| Hakon | 4 | A man in his late forties with a deep, hoarse, powerful voice. The ghost of a mine foreman, worn out, bitter and grave, used to being obeyed, speaking slowly and firmly with controlled anger. |
| Aud | 1 | A woman in her early sixties with a low, warm, husky voice. The ghost of a carver of names, exhausted, ashamed and gentle, speaking quietly and plainly. |
| Tor | 2 | A man in his late fifties with a low, rough, weathered voice. The ghost of a drowned ferryman, weary, resigned and quiet, speaking slowly with long-held sorrow. |

The seeds of Bryn, Halvar, Mara, Edda and Tor apply when all five greetings are generated together, in that order. Those of Hakon and Aud apply to the two of them together. They were recorded on 26 December 2026. Hakon is [made of rigid parts](sealers-mine/creatures.md), so he has a voice but his lips do not move. Aud wears Runa's face, with grey hair, because she is Runa's mother.

Unreal's MetaHuman Animator then solves the mouth from the sound. The tool runs only in the editor, so the game plays a finished animation. The solve covers the mouth alone, because the game already blinks and turns the head and eyes.

A command leaves lines alone when their files are newer than their recordings. Run one character at a time, because an open editor keeps the old files locked.

To voice another line, add it to `voice` and call `Record` with the line's name in the speaker's constructor, after `Assemble`. Add a second recording if the line has `KnownText`. Without the files in `Content/MetaHumans/Voice` the conversation shows its text as before.

Going back to a greeting already heard in the same conversation, for example with **Ask something else**, shows its words without speaking them again. Answers are spoken every time they are chosen, and a new conversation speaks its greeting again.

`HollowVault.Voice` covers speaking, leaving, replying, replaying and the start of every recording on its own speaker's face. Add `-CaptureVoice` to save Runa's greeting at 30 frames per second under `Saved/Screenshots/WindowsEditor/RunaVoice`, and a picture of each recording under `Voices` beside it.

## Check in the game

Run `pwsh -File ./Scripts/Game.ps1 Play` and follow the [smithy walk](smithy.md) and the [shop visit](shop.md). Bryn should stand beside the forge in a leather apron. Halvar should stand behind his counter in a green mantle and brown tunic. Past the sun arch, Runa should stand left of the fire in a teal cape with a bloodstained bandage on her right arm. Mara should stand at her tally counter in the [Tollhouse](tollhouse.md) in a russet waistcoat. Edda should stand beside her handbell at the top of the [Registry stair](registry.md) in a cream cape and indigo tunic. Tor should stand by his split oar at the [ferry wreck](tollhouse.md) in a green waistcoat. All six should look at you as you approach and blink. Bryn, Runa, Mara, Edda and Tor should nod when you reply. `HollowVault.Smithy`, `HollowVault.Shop`, `HollowVault.Explorer`, `HollowVault.Dialogue`, `HollowVault.Tollhouse`, `HollowVault.Registry` and `HollowVault.Ferry` cover their conversations.

Halvar stands on the shop floor, lower than the raised boards behind the counter. The boards cross his shins, where the counter hides them.
