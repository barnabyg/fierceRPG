# The Hollow Vault

Runa went into the barrow to recover a silver relic engraved with the names of the valley’s lost. She made it as far as the fire. Set out from Hollowmere with 10 marks, forge your first sword with Bryn, find Runa and bring the Namesake home. Then ask Bryn what else needs doing, and take the same character up the west road to [the mine that nobody will talk about](docs/sealers-mine/layout.md). When you come back, Halvar has noticed a light in the window of [an empty house](docs/haunted-house.md#play-it).

![The road into Hollowmere](docs/hollowmere-review/Approach.jpg)

## Play on Windows

Use Windows 11 x64, a DX12 graphics card, Git, PowerShell 7.2 or later, and Unreal Engine 5.9 with Windows support. In Visual Studio Community 2026, install **Game development with C++**, **MSVC Build Tools v14.50 for x64/x86**, and Windows SDK 10.0.26100.0. The tested combination is UE 5.9.0 and MSVC 14.50.35739. MSVC 14.51 can stay installed alongside 14.50.

The scripts look up the registered Unreal 5.9 installation, then check `Program Files/Epic Games/UE_5.9`. For a custom location, set `UE_ROOT` to the directory containing `Engine`. An explicit `-UE` path takes precedence in Game.ps1 and CompareRendering.ps1. The art is checked in.

Double-click `run.bat` in the repository root to start the game. The title screen offers your last character first. It opens the local packaged build if available. On a fresh checkout it builds and launches the game through Unreal.

For a fresh visit, open PowerShell 7 in the repository root. This command builds and cooks the Windows package, tests both routes without armour, then launches a new game.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Allow time for the first build and shaders. Click the game window to capture the mouse. The `-Launch` command skips the title screen and asks you to [make a character](docs/routes.md#make-a-character). Then expect to start on the road with 10 marks and directions to the blacksmith by the well. For a first-time playtest, keep this guide and the [observation sheet](docs/last-crossing-review.md#first-visit-observation-sheet) with the observer. To carry on later, open `Saved/Package/Windows/HollowVault.exe` with its sibling directories intact. For quicker development runs use `pwsh -File ./Scripts/Game.ps1 Play`. Both open the title screen with your own characters. Choose **Continue** to return to your last save.

The `-Launch` command above starts a trial character, kept apart from your own [saves](docs/persistence.md#where-they-are). `pwsh -File ./Scripts/Game.ps1 Play -NewGame` makes another trial character without packaging, and `Play -Trial` opens the title screen with the trial characters. `Play -Mine` starts one at the doors of the [second adventure](docs/sealers-mine/layout.md), and `Play -House` at the door of the [third](docs/haunted-house.md#play-it). To make another character of your own, choose **New character**. Your other characters keep their saves.

Compare [the original four speakers and seven creatures](docs/cast-review.md) in the Windows game. Meet Halvar in [his shop](docs/shop.md) and Bryn at [the smithy by the well](docs/smithy.md). The review pairs gameplay views with motion clips, [frame times](docs/cast-review.md#frame-times) and a [character rebuild](docs/cast-review.md#rebuild-a-speaker). See [Runa at the fire](docs/runa-review.md) for the original benchmark and the [cast guide](docs/cast-guide.md) to repeat the captures.

## Controls

| Action | Controls |
| --- | --- |
| Every menu | Use the mouse, or WASD or the arrow keys. A click or E chooses, and Enter does the same. Esc goes back one step. The keys drawn along the foot of a page can be clicked too. See [the menus](docs/menus.md). |
| Title screen | **Continue** names the last character played and **Load** lists them all. In that list, Delete or the button on the row asks before it deletes a character, which cannot be undone. **Settings** has volume, mouse sensitivity, inverted look and full screen or a window. **Quit** closes the game. |
| Walk and look | WASD and mouse. Hold left Shift to sprint or left Ctrl to crouch. Space jumps. |
| Talk, take or operate | Aim the centre dot at something nearby and press E. Use E again to close an ordinary door from either side. Step clear of the swing. |
| Pack, character and journal | Tab opens the pack, C the character and J the journal. They are three pages of one book, so 1, 2 and 3 or a click on a tab turn between them. In the pack, Z and X change category. The journal says what to do next and what you have done so far. The world keeps running. |
| Conversation | Press the number of a reply, or choose it and press E. Esc leaves. |
| Trade | Aim at the bronze pan in [Halvar’s shop](docs/shop.md) and press E. His goods are on the left and yours are on the right. Left and Right change sides. E buys or sells one. Esc leaves. |
| Craft | Press E at Bryn’s counter to buy materials, then at the anvil or leather bench to see what you can make there. E makes it. Esc leaves. |
| Armour | In Tab select leather armour and press E to wear or remove it. Worn armour reduces each unblocked hit by 2, down to a minimum of 1. |
| Drink | In Tab select Rowan tonic for health or Stamina draught for stamina. Press E or Enter. A full resource preserves the dose. |
| Character sheet | C opens and closes it. It shows your level, XP, attributes and skills, and what your gear comes to in a fight. The world keeps running. Choose an attribute or a [skill](docs/combat.md#skills) to read what it does. With a point waiting for it, its effect shows beside your present numbers. E or Enter asks before spending the point, and the answer starts on **No**. A spent point cannot be taken back. Strength adds [weapon damage](docs/combat.md#strength). Vigour adds 10 maximum health and Endurance adds 10 maximum stamina, and each fills its bar at once. Levels 2, 4 and 6 also bring a skill point. Points wait until you spend them. |
| Weapons | Your first sword comes equipped. Select other weapons in Tab and press E to equip. Press R outside menus to draw or stow. Click left to strike or hold and release for a stronger strike. |
| Block | With a weapon drawn, right click once just before impact. A tap covers one blow from any direction for 300 ms. A catch costs 15 stamina. Holding cannot renew it. After a catch or expiry, allow 400 ms for recovery and click afresh. |
| Shield | Equip or unequip the round shield in Tab. It stays on the off hand when you switch weapons. With a weapon drawn, a right click guards for 450 ms and a catch costs 6 stamina. See the [armoury comparison](docs/armoury.md#compare-the-shield-and-weapon-block). |
| Foe health | Aim the centre dot at a foe within 20 m to see its name, health bar and current / maximum health at the top of the screen. |
| Pause and retry | The first interaction collapses the [road hints](docs/smithy.md#first-visit-with-the-controls). Esc in the world pauses and opens a menu with the current objective, the journal, the settings and the controls. Esc resumes. Q or **Quit to title** opens the quit prompt. It says when and where the game last saved. Press Q again to return to the title screen or Esc to return to pause. If the last save failed, it asks once more. Practice rooms have no title screen, so there Q closes the game. After defeat press Enter to return to the last save. |
| Saving | The game [saves by itself](docs/retry.md#when-the-game-saves) at checkpoints, when you enter or leave Hollowmere and at the ending. **Continue** carries on from there. |

**Too early** means the blow arrived after your guard dropped. **Guard exhausted** means you lacked stamina. Rest before the next attempt. To practise, try the [echo stone](docs/combat.md) or compare the [seven enemy cues](docs/guard-cues.md).

## Short play check

Choose **Teach me** when talking to Bryn. Buy an iron ingot at **MATERIALS** for 2 marks and make the iron sword at the anvil. You can spend the remaining 8 marks on a tonic or buy two pieces of leather for 3 marks each and make [optional armour](docs/smithy.md#optional-leather-armour) at the leather bench. Crafting costs no extra marks. Both [routes](docs/routes.md) work without armour.

To try buying the tonic first, start with `Play -NewGame`, [make a character](docs/routes.md#make-a-character) and look left at the well for **PROVISIONS**. Open the plank door and aim at the bronze pan on the counter. Buy one Rowan tonic. Expect 2 marks, one dose and no tonic left in stock. [Forge your first sword and open the sun arch](docs/camp.md#hollowmere-and-the-barrow). Expect 0 marks and the sword stowed. Walk down to Runa. Take the free dose, then walk back uphill. Your pack should show two doses and Halvar should still be sold out. For a longer check, [trade and craft across two retries](docs/retry.md#back-to-the-smithy-from-bell-cistern).

The [combat HUD screenshot](docs/hud.png) shows a blocked strike, the keeper's remaining health and the stamina cost. To check the HUD in camp, aim at Runa to the left of the fire. A framed **E** should appear beside **Talk to Runa** below the centre dot. Look away to dismiss it. Sprint with Shift and W to see the stamina gauge at the lower right. Stop and let it refill to clear the gauge. Press Esc to compare the lettering and key hints with the pause menu.

See the [menus](docs/menus.md) and [current ending](docs/treasury.md). To try the menus from camp with the field journal and multi-page watch ledger available, run this from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Play -SampleBook
```

Speak to Runa and move between replies. Take the books, open the pack with Tab, select the ledger and press Enter. Turn a page with Down, then press Esc twice to return to camp. Open pause with Esc and try Q followed by Esc. The pause menu should reappear with the world still paused.

For a short pause check, speak to Runa and press Esc twice. The first press should return to the camp and the second should pause. Resume, look around and walk to the table. Repeat during the encounter and check that you take no damage until you resume. With the relic, the double gate leads back to Hollowmere. Aim at the well and press E on **Return the Namesake** to finish.

## The Last Crossing

Ask Runa about her journey. The rooms beyond the Bell Cistern hold the story of the valley’s last ferry. You pass through most of them on the way to the relic, and finishing the crossing is up to you. Mara keeps the boarding tally at the Tollhouse. Bring salvage back to [Halvar in Hollowmere](docs/inventory.md#trade-in-hollowmere) to pay for provisions. You can still bring the Namesake home without finishing the crossing.

After [the lesson](docs/camp.md#hollowmere-and-the-barrow), the path through the barrow leads down to Runa’s fire and free supplies. You can walk back to the square at any time. Follow whichever lead interests you and try to bring the relic home. The [Tollhouse](docs/tollhouse.md), [Registry](docs/registry.md) and [Belfry](docs/belfry.md) walkthroughs contain spoilers.

The old stair to the Bridge of Names has collapsed. The way on passes through the Tollhouse, the Registry and the Belfry. The armoury and chapel are an optional wing, joined to the bridge by a door that opens from the bridge side. For spoilers, see the [route scenarios and expansion playtest](docs/routes.md). Earlier captures and authoring examples are in the [original adventure review](docs/adventure.md).

## Development rooms and systems

Normal play connects [Hollowmere](docs/camp.md#hollowmere-and-the-barrow), the [camp](docs/camp.md), [mural](docs/puzzle.md), [Bell Cistern](docs/cistern.md), [two routes beyond the mural](docs/routes.md), [Vault hound](docs/hound.md), [Root Chapel](docs/chapel.md), [keeper](docs/guardian.md) and [treasury](docs/treasury.md). The [explorer](docs/dialogue.md), [pack](docs/inventory.md), [equipment](docs/equipment.md), [combat](docs/combat.md), [resources](docs/resources.md) and [retry](docs/retry.md) guides include focused checks. The [persistence guide](docs/persistence.md) explains save files and how world objects are named for them. Use `Play -OpenVault` for the [open gallery](docs/architecture.md).

### Play the traversal room

From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Play -TraversalRoom
```

Allow time for the first build and shader compilation. Click the game window to
capture the mouse. Look around, walk with WASD, hold left Shift to sprint and
press Space to jump. Walk up the steps on the left and down the other side.
Walk into the central passage standing. Its lintel should stop you. Hold left
Ctrl to enter, release halfway through and keep walking. You should stay low
until clear, stand automatically and stop at the far wall. Use Alt+F4 to quit.

See the [door interaction check](docs/interactions.md) for a separate playable
fixture with E prompts, a locked door and a wall switch.

## Verification and packaging

| When | Command, from the repository root |
| --- | --- |
| While changing one thing | `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Camp,HollowVault.Trade` |
| Before asking for a review | `pwsh -File ./Scripts/Game.ps1 Package` |
| On the commit you hand over | `pwsh -File ./Scripts/Game.ps1 Verify` |

`Test` builds the editor and runs the chosen scenarios in it. `Package` builds the game, cooks it and runs every scenario in the packaged game. `Verify` is the canonical check. It does the same as `Package`, repeats `Camp`, `SaveFiles`, `CreateRoute` and `Voice` in the editor, and adds formatting, lint, types, static analysis and the credential scan. For a fault that only the editor shows, use `Test`. Without `-Tests` it runs every scenario there.

For Verify, install Python 3.12 and the pinned check tools once from PowerShell 7.4 or newer (or install clang-format 22.1.3 through Visual Studio).

```powershell
python -m pip install clang-format==22.1.3 ruff==0.14.10 mypy==1.19.1
Install-PSResource PSScriptAnalyzer -Version 1.24.0 -Scope CurrentUser -TrustRepository
```

Hosted Windows CI runs `pwsh -File ./Scripts/Portable.ps1` on pushes and pull requests. It checks tracked C++ formatting, Git whitespace, Python formatting, lint and types, PowerShell formatting and static diagnostics, runner failure handling and credential patterns. Fix PowerShell formatting with the pinned module's default Invoke-Formatter. Python checking covers unannotated bodies but cannot validate embedded Blender and Unreal APIs or optional audio libraries without portable stubs. Revisit those named imports when stubs are available. Blender and Unreal scripts add the local helper directory to the embedded interpreter's search path before importing those helpers. Remove each inline E402 exception when its host can import the helper without this path setup. The optional art downloader compares Poly Haven's MD5 transfer checksums over HTTPS. Switch to a stronger digest when the provider supplies one.

Full Verify includes these portable checks.
The command checks C++ formatting and Git whitespace, runs Unreal's header and
compiler checks and MSVC static analysis, scans tracked
text for common private keys and token patterns, builds a Windows Development
package, runs every scenario in the packaged game and repeats four in the editor. Logs and fresh automation
reports go under Saved/Checks. Build, analysis and cook share Unreal intermediates
and run in sequence. Scenarios then run side by side, six at a time unless `-Workers`
says otherwise. Each keeps its saves, settings and Unreal logs in a folder of its own
under Saved/Checks, which the next run of that scenario empties. Run one Game.ps1 per
checkout at a time. Captures run one by one, because they share the graphics card and the
screenshot folder. In Game.ps1, `Long` starts a slow scenario first and `Alone` gives one
that measures real time the machine to itself. Local runs collect failures across the
suite. Setting CI starts nothing more after the first failure.
Both build targets wait for UnrealBuildTool. Packaging waits for AutomationTool
because worktrees share the installed engine. Unreal parallelises compilation. No project package manager
dependencies exist to audit. The credential check has limited pattern coverage.
The hosted runner has no licensed Unreal installation. Run Verify locally on the exact handoff commit for the Unreal compiler, MSVC analysis, gameplay, cook and packaged checks. Keep GPU reviews local too.

Game.ps1 capture and review switches, ReviewMarket.ps1 and ReviewDeep.ps1 reserve the GPU across worktrees for the whole command. A second review stops immediately. Run timing passes alone and close the game and editor first. The reservation cannot stop unrelated GPU traffic, builds, cooks, older checkouts or a game left open after launch.

`-Tests` takes one or more prefixes, separated by commas, with any of the three. Launch
`Saved/Package/Windows/HollowVault.exe` and keep its sibling directories intact.
Use `-Tests HollowVault.SunArch` for the lesson, refused approaches and first passage.
Use `-Tests HollowVault.Gate` to check the separate camp gate, the E prompt and passage
into the gallery. Use `HollowVault.Puzzle` for the mural, passage and return to camp. Other filters are `HollowVault.Architecture` (clear passage),
`HollowVault.Traversal`, `HollowVault.Interaction`, `HollowVault.Inventory`, `HollowVault.Dialogue` (two-speaker room), `HollowVault.Explorer` (camp conversation) and `HollowVault.Camp`. Close running game instances before
rebuilding. The automation injects controller key and mouse events at a fixed
simulation rate and checks the resulting eye position and orientation. It does
not exercise physical mouse capture or judge rendering quality.

### Packaged visual benchmark

Use the [asset register](docs/asset-register.md) to find current visual quality, evidence and priorities across the game. For a new environment asset, improvement or variant, follow the [production guide](docs/environment-art.md) and [asset record](docs/asset-record.md). [Halvar’s shop pilot](docs/halvar-art-pilot.md) and the [first pilot report](docs/halvar-pilot/economics.md) cover the trial design, packaged views, production time and purchasing decisions.

The [second Provisions pass](docs/halvar-second-pass.md) compares the corrected shop with the daylight concept and prioritises the remaining visual gaps.

See the [combined graphics review](docs/journey-final/README.md) for matched views, films and timings. The [Hollowmere journey](docs/journey-review/README.md) includes a single-pass iteration command and the paired Windows review with three separate timing runs.

### Traversal evidence

![Eye-level view of the traversal room](docs/traversal.png)

Reproduce the capture with `pwsh -File ./Scripts/Game.ps1 Test -CaptureTraversal`
on a graphics-capable machine. Look under Saved/Screenshots/WindowsEditor.

On UE 5.8.3 the running game stopped at x = 3.16 m before the lintel. Eye height
was 1.54 m standing, 0.74 m after releasing crouch under cover, 1.54 m again at
the far wall and 2.36 m during the jump. The view rose to 2.33 m on the steps.
The room is a collision fixture. Its plain surfaces are temporary.

### Engine diagnostics

Game.ps1 retains raw logs and fails on unexpected warning diagnostics. Revisit
these exceptions whenever upgrading UE or MSVC.

- AutomationTool reports waiting for another instance as a warning. Only its
  exact mutex wait notice is allowed. Recheck if Epic changes the mutex or its
  diagnostic. A timeout or failed package still fails verification.
- Scenario.ps1 turns LogWindowsStats off, because `-corelimit` makes that engine code
  size a buffer for too few cores and warn (WindowsStats.cpp, QueryMaxFrequenciesAndGroup).
  Only processor statistics are lost. Remove it when the engine sizes it for every core.
- In standalone headless play, LogEditorDataStorageUI reports widget factories
  whose purpose 0 is unregistered. These are editor outliner and asset widgets
  absent from gameplay. Recheck when the editor widget registration changes.

## Assets and rights

The [asset library strategy](docs/asset-library.md) guides new art investment. The [Containers trial](docs/pilot302/README.md) pins three derived props from the private library alongside the [independent loose pail](docs/trial320/decision334.md). The current game requires no library checkout. See the [game asset register](docs/asset-register.md) for local quality gaps and the [production guide](docs/environment-art.md) for making and reviewing changes.

See the [asset audit](docs/adventure.md#asset-audit) for engine and CC0 credits, and the [expansion asset credits](docs/routes.md#expansion-asset-credits) for the new rooms, enemies and equipment.

Bryn, Halvar, Runa, Mara, Edda and Tor are MetaHumans dressed in free Fab garments. Their files are [kept outside Git](docs/metahumans.md). A clone without them shows the project's own figures. The trousers are by Kurmanin Tailor.

The traversal layout and lighting are original project work. The project grants
no separate redistribution licence for original work. The empty Entry map,
BasicShapes Cube and its default material come from Epic Games' installed engine.
The repository references them by path. Use and distribution are subject to the
[Unreal Engine EULA](https://www.unrealengine.com/eula/unreal). Distribute engine
content only as permitted within the cooked product, retain proprietary notices,
and include Epic's required Unreal Engine credits when the product has credits.
Do not redistribute standalone engine assets with the source. No paid packs
or third-party art are needed for this room.
