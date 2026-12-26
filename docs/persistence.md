# Persistence

The decisions are in the ADRs on [saving the world with the character](adr/0002-save-the-world-with-the-character.md) and [one continuous world](adr/0004-one-continuous-world.md).

## Snapshots

`FVaultSnapshot` in [VaultSnapshot.h](../Source/HollowVault/VaultSnapshot.h) holds one moment of the game: the character record, the return point with its name and the way the character faces, and the world state. It contains plain values keyed by stable ID, never actors. Every autosave takes one, retry restores it and the save file stores it.

- `AVaultCharacter::LastSnapshot` returns the latest autosave, or the one from a practice room’s latest checkpoint.
- `AVaultCharacter::RestoreSnapshot` puts the character and the world back and makes that moment the latest autosave. It gives the same result in the running world and in a newly built one. Call it once play has begun, because enemies record their posts then.
- `VaultSnapshot::CaptureWorld` and `RestoreWorld` handle the world alone.

### What is not stored

Anything that follows from other saved facts is worked out again on restore.

| Object | Follows from |
| --- | --- |
| Bell, toll rope and ferry stone | The burial rite discovery |
| Wall switch | Whether its door is locked |
| Root shrine | The shrine award |
| Water, sluice wheels and towpath gate | The flood level |
| Enemy phase, collision and visibility | Health |
| Unused skill points | The level and the skills learned |
| Whether an adventure not yet started is available | Whether the adventure before it is complete |

A door's lock message is not stored either, only whether the door is locked. The hound is the one enemy with a saved resting place, because retry leaves its body where it fell. The others vanish or lie at their posts.

### Caught in motion

Doors and lifts continue from where they were. A stone settles on the mark it was leaving. Water settles at its new level. The bell stops ringing and hangs still.

### Changes between versions

- An object in the world but not in the snapshot keeps its opening state. An uncollected pickup is not listed, so a new pickup starts uncollected.
- An ID in the snapshot but not in the world is ignored.
- Goods that a merchant has started to stock since the save appear at their opening quantity.
- A door that no longer has a lock stays unlocked, whatever the save says.
- An item that is no longer in the game leaves the pack, and the slot it was equipped in.
- A learned [skill](combat.md#skills) that this build does not know has no effect and is not shown. The character keeps its ID, and the next save writes it back, so it works again in a build that has it. **It still uses its skill point.** Otherwise moving a save between builds would give a character more skills than their level allows.
- An [adventure](#adventures) that this build does not know has no effect and is not shown. The character keeps its ID and status, and the next save writes them back.
- An adventure that the save lacks has its opening status, so a later build can add one.
- A [glove colour](gloves/colours/README.md) that this build does not know shows the default gloves. The character keeps its ID, and the next save writes it back, so the colour returns in a build that has it.
- A [landing](../GLOSSARY.md) that is no longer in the game counts as no checkpoint reached. The character still returns to the saved point, and the next checkpoint they reach takes over.

A merchant numbers the pack instances they sell, and the count is saved with their stock. If a merchant's counter is ever replaced under a new ID, give its purchases a new name too. Otherwise its numbers start again and match items already in the pack.

### Adding state for a new kind of object

1. Give the object a stable ID, as described below.
2. Check that the state cannot be worked out from something already saved. If it can, restore it from that at the end of `RestoreWorld`.
3. Otherwise add a plain struct or value to `FVaultWorldState`, in a map keyed by stable ID. Store what happened, such as a level or a mark. Leave out timers, sounds and display text. Add it to the comparison.
4. Give the actor a `Snapshot` and a `Restore`. `Restore` must set everything the state implies, including collision, ticking, visibility and pose, and clear anything left from later play. It must not grant awards or start one-off effects.
5. Decide what happens to an object caught in motion. It must end up somewhere usable.
6. Add the object to `CaptureWorld` and `RestoreWorld`, and leave it alone if its ID is missing from the snapshot.
7. Add it to the save format, as described in [adding a field](#adding-a-field).
8. Extend [SnapshotTest.cpp](../Source/HollowVault/SnapshotTest.cpp) so the state differs from its opening value when the snapshot is taken.

New enemies need only a `UVaultVitality` and a handler for its `OnRestore`. Enum values in `VaultSnapshot.h` are stored as numbers, so never renumber them.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Snapshot
```

The scenario plays to the Bell Cistern with doors, lift, sluice and bell in motion, then restores that snapshot into the running world and into a reloaded map. It compares the state and what the player can see in both. It also restores a snapshot with missing and unknown IDs. The reloaded map gets its snapshot from a save file.

## Adventures

`FVaultAdventure` in [VaultAdventure.h](../Source/HollowVault/VaultAdventure.h) defines an adventure. The character's record holds their progress in it.

| Status | Meaning | Stored |
| --- | --- | --- |
| Unavailable | The adventure before it is not complete | No |
| Available | It can be started | No |
| Active | The character has made the discovery that starts it | Yes |
| Complete | It is finished, and never goes back | Yes |

The road, the pause menu and the [journal](menus.md#the-journal) show the objective of the current adventure. That is the active one, or else the first available one. If two are active, the one registered later counts. If nothing is left to do, they say so.

To add an adventure

1. Define it in a file of its own, as [VaultNamesake.cpp](../Source/HollowVault/VaultNamesake.cpp) does. Give it an ID, the adventure before it if there is one, the discovery that starts it and its two objectives.
2. Add it to `Adventures` in `AVaultGameMode::BuildHollowmere`, in the order of the story.
3. Add its ID to the list in [StableIdTest.cpp](../Source/HollowVault/StableIdTest.cpp). It is as permanent as a [stable ID](#never-rename-or-reuse).
4. Call `AVaultCharacter::CompleteAdventure` when it ends. This changes the status and [fills the merchants' shelves](inventory.md#stock-after-an-adventure), once for each adventure. Give any reward and take any quest item in the same moment, then save once, as `AVaultWell::End` does for the Namesake. One snapshot then holds the whole ending or none of it.
5. Work out what the world shows afterwards from the status, as the relic on the rim of the well does, rather than saving it separately.

The second adventure, `WesternRoad`, is the [mine](sealers-mine.md) at the end of the [western road](west-road/README.md). `WesternRoad.Lead` is the discovery that starts it, from Bryn, and opens the doors. Telling Bryn who shut them completes it. Everything else in the mine begins with `Mine.`. Older saves can also hold `WesternRoad.Entrance`, which recorded that the player had seen the mine while it was shut. Nothing reads it now.

The third adventure, `HauntedHouse`, is [Orm's House](haunted-house.md) on the same road. It becomes available when the mine is complete. `HauntedHouse.Lead` is the discovery that starts it, from Halvar, and unlocks the front door. Telling Halvar what happened completes it. Everything else in the house begins with `House.`. Lamps are part of the world state, so a retry puts them back as they were.

An adventure whose starting discovery came too early starts as soon as it becomes available.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Objectives
```

## Autosaves

`FVaultAutosave` in [VaultAutosave.h](../Source/HollowVault/VaultAutosave.h) decides when to save the character being played. The game mode owns one. [Retry](retry.md#when-the-game-saves) lists when the game saves and where the player returns.

- `Start` plays a new character and saves them. `Resume` plays one whose save is good, and writes that save again so that its time says when they were last played. [The title screen](#the-title-screen) calls them. Until then, nothing is saved.
- `Update` runs each frame. It saves at checkpoints and on taking a way in or out of Hollowmere. The last save says whether the character was in the village, so it needs no other state.
- `Finish` saves the ending at the well, once the adventure is complete, the relic is out of the pack and the reward is given.

Each save captures one snapshot, makes it the retry point and writes it. If the write fails, the retry point still moves and the player is told. The game then tries again every 10 seconds, when the player asks to quit, when they confirm it and as the world closes, until it works or a newer save replaces it. It writes the snapshot it took at the time, never a newer moment, because the player may since have walked into a fight. The player hears once that it failed and once that it worked. If they leave while it has still not worked, a second page says what they will lose.

`UseDisk` turns on loading and writing, and only the normal world calls it. Any new practice room or review fixture must leave it off.

### The title screen

`FVaultTitle` in [VaultTitle.h](../Source/HollowVault/VaultTitle.h) decides who to play. The game mode owns one, and `Begin` opens it at the end of `StartPlay`, before the first frame. It is a menu over the village, so the HUD, combat, pause and autosaves do nothing while it is open, and nothing can hurt the waiting character.

- **Continue** names the first in the [list of characters](#several-characters) and loads them. **Load** offers everyone. Both make the character the last one played.
- **New character** opens [character creation](#character-creation), and going back from its first step returns here. `FVaultTitle::NewCharacter` is the one place where a new character begins.
- **Delete** is a key and a button within **Load**, well away from **Continue**. It asks first, with **No** selected. A deletion that fails is reported, and the character stays in the list.
- **Settings** and **Controls** are the same pages that the pause menu opens. `UVaultSettings` keeps the settings in `GameUserSettings.ini`. They belong to the computer and never go into a save. Automated runs use the defaults and write nothing.
- **Q** twice from the pause menu reloads the map with the option `?Title`. Each character therefore gets an untouched world, and nothing in memory passes from one to the next. The option opens the title screen whatever the launch options say. Keep any state that must not outlive a character in the world, never in a static variable.

Launch options can skip the title screen the first time. `-NewGame` opens character creation. `-StandardFighter` carries on as described [below](#the-standard-fighter). Practice rooms never show it.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Title
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.TitleLoad -CaptureTitle 1440
```

The second command saves pictures under Saved/Screenshots/WindowsEditor. Use `720` for the smaller size.

### Which character

The file `LastPlayed` in the save folder holds the ID of the last character played. **Continue** offers them, whether or not their save can be opened, so damage never passes unnoticed. `FVaultSaveStore::ReadLatest` makes the same choice for `-StandardFighter`.

If the record is missing, damaged or names someone without files, the first in the [list of characters](#several-characters) carries on and is recorded. That is the one with the newest save time. A file that cannot be opened counts by its time on disk. A wrong clock can mislead only this choice.

Loading a character counts as playing them. `LastPlayed` names only one, so when they are deleted the times of the saves decide who comes next. That is why `Resume` writes the loaded save again with the present time.

- It writes the snapshot as it was read, including any ID that this build does not know. A save in an older format is written in the present one.
- The save it replaces becomes the backup, with the same progress. After a `Recovered` load the backup stays and the damaged file goes.
- The quit prompt and the page about an earlier save still give the age of the progress, not of this copy.
- If the disk refuses, the player is told and the game tries again, but nothing of theirs would be lost.

A new character is recorded as soon as they have a save. The old record is deleted first, so an interrupted write leaves no record in place of a wrong one. If the old record cannot be deleted, the game counts that as a failed save and tells the player.

| Chosen character | What happens |
| --- | --- |
| None | Only `-StandardFighter` can meet this. A new standard fighter starts. |
| `Loaded` | They carry on. |
| `Recovered` | They carry on from the backup, and a page says so. |
| `Unread` | A page asks the player to try again or go back. |
| `Damaged` or `TooNew` | A page explains and leads back. The files stay as they are. |

A new character gets a new ID and is recorded, so **Continue** names them next. Older characters keep their files.

The launch option `-NewGame` opens [character creation](#character-creation) whatever is saved. With `-StandardFighter`, it starts a new [standard fighter](#the-standard-fighter). `Game.ps1` passes it for `Play -NewGame`, `Package -Launch` and the game that opens after a review, all of which make a [trial character](#where-they-are).

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Autosave
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Relaunch
```

### Character creation

`FVaultCreation` in [VaultCreation.h](../Source/HollowVault/VaultCreation.h) asks for a name, a class, two attribute points and a glove colour, then shows a summary. The [title screen](#the-title-screen) owns it, and the world waits untouched behind both. Until the player confirms the summary there is no character ID and nothing is written. Then `FVaultAutosave::Start` puts the character at the edge of Hollowmere with full health and stamina and makes the first save.

- **Name.** `VaultName` holds the rules. A name has up to 18 characters as the player sees them, so an accented letter counts once. A name that long still fits the **Continue** row in the widest letter of the font. Extra spaces go, and so does anything the game's own font cannot draw.
- **Class.** The classes are in the `VaultClasses` section of [DefaultGame.ini](../Config/DefaultGame.ini), with their starting attributes and marks. A save stores the ID, so never rename one. Show the label from `UVaultClasses::LabelOf`.
- **Gloves.** [VaultGloves.h](../Source/HollowVault/VaultGloves.h) lists the [colours](gloves/colours/README.md), and the first is the default. The step holds both gloves up beside the panel with `AVaultCharacter::ShowGloves`, and puts them away on every other step. The waiting character's record does not change.
- **Steps.** To add one, put it in `FVaultCreation::Steps` in its place, give it a case in `Page` and show the choice in `AddSummary`.

Typed letters come through `UVaultViewport`, the game's viewport client, because only Windows knows what a key makes with Shift, accents and the player's keyboard layout. A menu takes them while its `IsTyping` is true, and no other binding then hears a key that can make a letter. Development builds would otherwise open the gameplay debugger on an apostrophe. If **E** opened the menu, nothing is typed until it is let go. `DefaultEngine.ini` names the class, so the packaged game uses it too.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Create
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Create -CaptureCreation 1440
```

The second command saves pictures of each step, and of long names on the title screen, as `Create*.png` in `Saved/Screenshots/WindowsEditor`. Use `720` for 1280 × 720.

### The standard fighter

Automated scenarios need a known character. `FVaultCharacterRecord::StandardFighter` makes them from the same Fighter class data as [character creation](#character-creation): 100 health, 100 stamina, 10 marks and no skills. They have no name and no attribute points spent.

- The launch option `-StandardFighter` carries on with the last character in the save folder. If there is none, a standard fighter starts. Later launches of one scenario therefore keep their character.
- The game ignores the option unless automation tests are running or `-ExecCmds` asks for them, so a player never gets a standard fighter in their saves.
- `Game.ps1` passes it to every scenario. One that tests the title screen or character creation sets `FromTitle = $true` in `$cases` to do without. A script that runs tests in another way must pass the option itself.
- Practice rooms always use the standard fighter, with whatever the room adds to the pack. They need no option, because they save nothing.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Fighter
```

### Tests that quit and start again

These scenarios start the game several times with one save folder.

| Scenario | Launches | What it covers |
| --- | --- | --- |
| `Relaunch` | 3 | A short quit and return, with a failed save that closing the window completes. The second launch quits through the pause menu and the title screen. The others end at once when the test does, which skips anything the game does on closing. |
| `FighterStart` | 2 | The standard fighter starts, is carried on with and gives way to a new one with `-NewGame` |
| `ResumeTrade` | 5 | The village saves, and trading, taking or selling just before a quit |
| `ResumeFerry` | 7 | The ferry before the relic, with the cistern, both Belfry saves before the rite, the keeper approach after it, and the ending |
| `ResumeRelic` | 5 | The relic before the ferry, with the keeper approach and the Belfry on the way back |
| `ResumeFiles` | 6 | Saves that are damaged, missing or from a later version, with the page the player sees |

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Resume
```

The `Resume` scenarios are in [ResumeTest.cpp](../Source/HollowVault/ResumeTest.cpp). Before each quit they write down what the running game shows, as plain text beside the save. The next launch must show the same. The text does not come from the save, so it also catches state that nobody thought to save. They skip the walking and the fights, which other scenarios cover.

To add one, give the scenario `Launches = 2` or more in `Game.ps1` and read `-Visit=` in the test to see which launch it is.

`Game.ps1` compares the names, sizes and times of the files in `%LOCALAPPDATA%/HollowVault` before and after every scenario. It fails the scenario if anything changed. Playing the game during a test run has the same effect.

## Save files

`FVaultSaveStore` in [VaultSave.h](../Source/HollowVault/VaultSave.h) keeps snapshots on disk. `Write` stores one for a character and `Read` returns it with one of these results.

| Result | Meaning |
| --- | --- |
| `Loaded` | The latest save. |
| `Recovered` | The latest save was missing or damaged, so this is the one before. Tell the player. |
| `None` | This character has no save. |
| `Damaged` | Neither file is good. Tell the player. Both files stay where they are. |
| `TooNew` | A later version of the game wrote it. It is never changed. |
| `Unread` | A file is there but could not be read for half a second, usually because another program has it open. It may be good, so the backup is not used in its place and nothing is written. |

`Write` returns false if the disk refuses, the character has a save from a later version, or the snapshot holds a value that loading would refuse. Any earlier save is still readable. A defeated character cannot be saved, because every load would find them defeated.

### Several characters

`List` returns every character with a save or backup: their ID, one of the results above and the header. The one whom `ReadLatest` would carry on with comes first, and the others follow by time, latest first. If the `LastPlayed` file is busy, time alone decides the order, and `ReadLatest` returns `Unread`. Names may be the same or empty, so use the ID to tell characters apart. Load the chosen one with `Read`.

- The list checks each file for damage but does not decode the world. In the rare case that a file is intact but its world makes no sense, `Read` refuses a save that was listed as good.
- A character whose files cannot be opened is still listed, with the time on disk and no name.
- Busy files share one wait of half a second, however many there are.

`Delete` removes a character for good, whatever state their files are in. It removes `.new`, then `LastPlayed` if it names them, then the backup and then the current save. No older save can come back if this stops halfway, and the record never names someone who is gone. It stops at the first file that it cannot remove and returns false. The character may by then have lost their backup and their place as the last one played, but the current save stays and they can be deleted again.

**Only the title screen may delete.** A game in progress would write its character again at the next autosave.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Characters
```

The scenario lists good, damaged, missing, busy and later saves, and interrupts a deletion at every step.

### Where they are

Saves are in `%LOCALAPPDATA%/HollowVault/Saves`, outside the game's folder, because packaging the game again can delete that. The launch option `-SaveDir=` names another folder. Every automated scenario gets a new folder under `Saved/Checks`, so tests never touch a player's files.

In `Game.ps1`, only a plain `Play` uses the player's own saves, as `run.bat` does. Every other launch to play by hand keeps a trial character in `Saved/Trial`, and `Play -Trial` opens the title screen with them. A new launch must take its options from `Get-PlayOption` in [Checks.ps1](../Scripts/Checks.ps1), which decides this. `-Mine` and `-House` use that folder even when the game starts without `Game.ps1`, because it makes a character of its own.

The game guards the player's folder too. While automation tests run, or `-ExecCmds` asks for them, a launch without `-SaveDir=` saves in a new folder under `Saved/TestSaves`.

Each character has a `FGuid` that names their files and says nothing about them.

| File | Contents |
| --- | --- |
| `<id>.save` | The latest save |
| `<id>.backup` | The previous good save |
| `<id>.new` | A save being written. It is never read, and nobody is listed for it. |
| `LastPlayed` | The ID of the last character played, as 32 hexadecimal digits |

A write fills `.new` and flushes it to disk, then deletes the old backup, renames the current save to the backup and renames `.new` to the current save. One of the two readable files is good at every step. A damaged current save is deleted and never becomes the backup.

### Format

Numbers are little-endian. The first 16 bytes are the envelope.

| Offset | Size | Field |
| --- | --- | --- |
| 0 | 4 | `HVSV` |
| 4 | 4 | Format version, now 4 |
| 8 | 4 | Size of the body in bytes |
| 12 | 4 | CRC-32 (`FCrc::MemCrc32`, the same as zlib) of bytes 0 to 11 followed by the body |

**The envelope is the same in every version.** That is how an older game recognises a later save and can tell it from a damaged one. A file is at most 16 MiB.

The body starts with a header for the [list of characters](#several-characters). It holds the name, class, level, place and the time they were last played, in UTC. `VaultSave::DecodeHeader` reads it without decoding the rest. The snapshot follows. The functions ending in `Fields` in [VaultSave.cpp](../Source/HollowVault/VaultSave.cpp) are the full list of fields in order, and both reading and writing use them.

- Text is UTF-8 with its size in bytes first, up to 512 bytes. Names and stable IDs are stored as text.
- Lists, sets and maps start with a count. Sets and maps are sorted by name, so equal snapshots give equal files.
- Flags and enums take one byte.

Loading checks every size, count, enum and number, and refuses the whole file if one makes no sense. Give each new field the widest range that the game can use safely, since narrowing it later makes old saves unreadable.

### Adding a field

Once a build that writes saves has shipped:

1. Raise `VaultSave::Version`, once for each release that changes the format.
2. Add the field to the matching `Fields` function, read or written only from that version. An older file leaves the default in place, so choose a default that suits it.

   ```cpp
   if (Fields.Version >= 5)
       Fields.Whole(Character.Renown);
   ```

3. Never remove, reorder or narrow an existing field. If one is no longer needed, keep reading it from the versions that have it, as `AttributeFields` does.
4. Add the field to the sample for the new version in [SaveTest.cpp](../Source/HollowVault/SaveTest.cpp), and add a refused value to `CheckValues`.
5. Run the test, which writes `Sample.save` to its save folder. Copy that to `Tests/Saves` under the name of the new version, such as `Version5.save`, and check that it loads beside the older samples.

### Versions

| Version | Change |
| --- | --- |
| 1 | The first format. It stored the largest health and stamina. |
| 2 | The points spent on Strength, Vigour and Endurance take the place of those two numbers. The glove colour is new, and an empty one means the default. |
| 3 | The IDs of learned skills are new. |
| 4 | The IDs and statuses of active and complete [adventures](#adventures) are new. |

Loading version 1 turns each 10 above 100 into a point of Vigour or Endurance. Current health and stamina and unspent points stay as they were. The character wears the default gloves. The game itself only ever saved whole tens. For any other number the points round up, and anything below 100 counts as 100, so nobody loses health or stamina and no file that version 1 accepted is refused.

A character from version 1 or 2 has learned no skills. Skill points are not stored in any version, because they follow from the level and the number of skills learned. Someone who was already past level 1 therefore finds one or more waiting. A character without a class, as in the first saves, may learn any skill.

Versions 1 to 3 had only the Namesake and did not store its status. Loading one makes it active if the character has had Bryn's lesson, and otherwise leaves it available. A save made at the ending still holds the relic, so its adventure is active too. The player returns the relic again, gets the reward once and plays on. `HollowVault.Homecoming` does this with a version 3 file.

**XP from before level 4 existed.** XP used to stop at 200, yet each later award was still recorded and could never pay again. Loading version 1 or 2 with exactly 200 XP adds up what the recorded awards were worth. If that comes to more, the character gets the difference and a point for each level it reaches. For example, a character who had earned everything has 440 XP and level 4 with one more point. This is exact, because awards had the same amounts in every build that wrote saves. `RestoreCappedExperience` keeps those amounts, so leave them alone if a reward changes. XP now counts in full, so nobody gets the difference twice. The list of characters shows the old level until the character has been played.

### Sample saves

[Tests/Saves](../Tests/Saves) holds one save from each format version, and the test compares each with known values. **Never change or replace a sample.** If an old sample stops loading, players' saves have stopped loading too, so fix the code. When a new version adds a field, the expected snapshot for an older sample keeps the default, or whatever loading works out for it.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.SaveFiles
```

The scenario round-trips a save, loads the samples, and tries cut, altered and nonsensical files. It interrupts a write at every step and checks that a good save is still there.

## Stable IDs

Every world object whose state goes into a snapshot has a stable ID. That covers pickups, doors and gates, enemies, merchants' counters, the flooded lock, the registry lift and the mine's cage. Engine actor names and spawn order change between versions, so nothing saved may depend on them.

Assign the ID where the actor is spawned, and read it from any actor with `Of`:

```cpp
UVaultStableId::Assign(*Hound, TEXT("Barrow.Cistern.Hound"));
const FName Id = UVaultStableId::Of(*Hound);
```

`Of` returns `NAME_None` for an actor without an ID.

### Choosing an ID

- Write `Place.Area.Object`, such as `Barrow.Cistern.Hound` or `Hollowmere.Shop.Door`. The place is `Hollowmere` or the name of the dungeon.
- Name what the object is. Leave out its position, item statistics and anything else that may change.
- Write the whole name in the source. Do not build it from a counter, an actor name or a position.
- IDs ignore case, so `Barrow.Camp.Door` and `barrow.camp.door` are the same.
- Objects that only appear in a practice room or behind a review switch use the place `Practice`. They never appear in a normal world.

### Never rename or reuse

An ID is permanent once a build that writes saves has shipped. Keep it when the object moves, changes its look or gets a new label. If the object is removed, retire the ID and give any replacement a new one. An old save would otherwise apply the old object's state to the new object.

Landings have IDs of their own in `FVaultLanding`, and the same rules apply. A place that saves at different points of the story has one for each. Each landing states where the character stands and which way they face.

- **Dungeons.** `AVaultGameMode::Dungeons` lists the dungeons of the world, and each owns its checkpoints in the order that the player reaches them. The player approaches a checkpoint the way that it faces, so the area that saves turns with it. The game looks for the last save in the list of the checkpoint being tested. A save anywhere else counts as no progress there.
- **Story conditions.** A checkpoint may have a function that says whether the story allows it. Keep it with the dungeon, as [VaultRoutes.cpp](../Source/HollowVault/VaultRoutes.cpp) does for the Barrow.
- **Ways in and out of Hollowmere.** `AVaultGameMode::VillageWays` lists them. Each has a landing for coming in, one for going out, and the two lines that the character crosses. The village lies inside every entry line, so a dungeon beyond a way is never taken for the village. Register a way for each side that has a dungeon.

| Landing ID | Where and when |
| --- | --- |
| `Hollowmere.Arrival` | A new character, at the edge of the village |
| `Hollowmere.Square` | Entering Hollowmere by the sun arch or the double gate |
| `Hollowmere.SunArch` | Leaving through the sun arch |
| `Hollowmere.WestGate` | Entering Hollowmere by the west gate |
| `Hollowmere.WestRoad` | Leaving by the west gate, at the level rest half way to the mine |
| `Hollowmere.Well` | The ending at the well |
| `Barrow.Cistern` | Bell Cistern |
| `Barrow.Belfry` | Mourning Belfry |
| `Barrow.Belfry.WithLeads` | Mourning Belfry with both leads, until the Namesake is returned |
| `Barrow.Keeper` | Keeper approach |
| `Barrow.Belfry.Return` | Mourning Belfry on the way back from the keeper, with both leads, until the Namesake is returned |
| `Barrow.Keeper.AfterRite` | Keeper approach after the burial rite |
| `Mine.Drift` | Inside the mine's doors, until the player has chosen what to do with the order |
| `Mine.OxRoad` | The Ox Road, until the choice |
| `Mine.Fall` | The Fall, until the choice |
| `Mine.DeepHeading` | The Deep Heading, as soon as Hakon is beaten and until the choice |
| `Mine.Fall.WithSecond` | The Fall with the second order found, until the choice |
| `Mine.Read` | Reading the order to Hakon |
| `Mine.Burned` | Giving the order to Aud |
| `Mine.Fall.Home` | The Fall on the way home, after the order was read |
| `Mine.OxRoad.Home` | The Ox Road on the way home |
| `Mine.Drift.Home` | The Drift on the way home |
| `House.Hall` | Inside the front door, until the choice |
| `House.Gallery` | The top of the servants' stair, until the choice |
| `House.Study` | The study, as soon as Orm is beaten and until the choice |
| `House.Lit` | Lighting the candle in front of Orm |
| `House.Kept` | Leaving the candle unlit |

Pack items have their own instance names, such as `Camp.Flask`, and enemies have XP award names, such as `Cistern.Hound`. Both are recorded with the character and are just as permanent. They are separate from stable IDs because one names what the character holds or has earned, and the other names an object in the world.

### Adding an object

1. Assign its ID beside the spawn.
2. Add the ID to the list in [StableIdTest.cpp](../Source/HollowVault/StableIdTest.cpp).
3. If it is a new kind of stateful object, add its class to `IsStateful` in the same file.

Then run

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.StableIds
```

The test builds the normal world and compares its landings with a list. It names any stateful object without an ID, any duplicate, and any ID that is not on the list or has gone from the world.

### Retired IDs

None.
