# The treasury and the well

From the repository root with the [Windows prerequisites](../README.md#play-on-windows), run this in PowerShell 7 to build, check and launch the focused treasury.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -TreasuryRoom -Launch
```

Walk between the standards towards the split bronze sun. Try **E** at the gate before taking the relic. It should direct you to the shrine. Turn left, aim at the small silver sun and press **E** twice. Check **Tab** for a single Namesake relic. Close the pack with **Esc**.

Press **E** to open the double gate. Watch the sun split and listen for two stops as the leaves settle. Step just past the sill, turn around and try to close the gate. It should reopen around you. Walk towards the lit stairs. You emerge on the road facing Hollowmere’s square.

At the well, check that you can move around, inspect your pack and walk away. Aim at the stone rim and press **E** on **Return the Namesake**. If you hold a lead to the [last ferry](belfry.md), choose **Return the Namesake** again to confirm. The families can read the names again. **Tab** and movement leave the ending in place. **E**, **Enter** or **Esc** closes it and leaves you where you stood. The relic has gone from your pack and rests on the rim of the well.

The game completes the adventure, takes the relic, gives 50 XP and saves, all before the ending appears. A reload is therefore either wholly before the return or wholly after it. This practice room is not saved.

## After the ending

- The well shows **The Namesake rests on the rim** and asks for nothing more.
- The double gate opens and leads home without the relic, and the sun arch opens even if you have sold the iron sword.
- Doors stay as you left them, defeated foes stay down, and no item or award comes twice.
- If you did not finish the [last crossing](belfry.md), it can no longer be finished. The bell says that the Namesake is too far away to take the names. The Belfry door stops asking for the roll and the rite, and opens from both sides.
- Everyone in Hollowmere and the barrow [speaks of the ending](dialogue.md#after-an-ending). The merchants [restock once](inventory.md#stock-after-an-adventure), and the road says **Ask Bryn what comes next.**
- A save made at the ending of an older version still has the relic in the pack. Return it once more to get the reward and play on.

![The Namesake on the rim of the well after the ending](AfterReturn.jpg)

`HollowVault.Homecoming` checks all of this, with a new save and an old one. `HollowVault.ResumeFerry` and `HollowVault.ResumeRelic` check it after the restored ending.

## In the full adventure

Follow [either route](routes.md). The gate is a shortcut. You can also retrace your steps through the burial hall, the Bell Cistern and Runa’s camp. You can visit the shop or return to the barrow before or after using the well. Complete [the burial rite](belfry.md) before handing over the relic to hear how Runa finds Ivar’s name. Only the focused treasury fixture closes off the rest of the dungeon.

[Watch the paired gate open in the Windows game](treasury-gate.mp4). The clip is silent. Use the live game to hear the two pins and stops.

| Treasury | Homecoming |
| --- | --- |
| ![The split sun from the processional aisle](Treasury.png) | ![The well offers a choice](Homecoming.png) |
| ![The Namesake on the shrine](Namesake.png) | ![The standard ending](Departure.png) |

## Running-game checks

`HollowVault.Camp` visits the well empty-handed. `HollowVault.Treasury`, `RouteDirect` and `RouteChapel` check the lock, pickup, obstruction, return and standard ending. `Belfry` finishes after the rite. `RelicBelfry` uses the shortcut, defers the handover, returns through the barrow, retries at the Belfry with the relic, checks that retry reopened the gate and completes the restored ending.

For new captures, run the following from the root with FFmpeg on PATH. The clip goes to `Saved/Checks/Treasury.mp4`. The stills go to `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows`.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Treasury
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -CaptureTreasury
```

## Sources and rebuilding

The standards, shrine, Namesake, gate, synthesised sounds, layout and text are original project work. See the [vault kit](architecture.md), [supply finishes](inventory.md) and [engine terms](../README.md#assets-and-rights) for third-party sources.

The assets are checked in. To rebuild from the repository root with Blender 5.2, Python and Unreal’s Python plugin, keep the existing kit and supply materials in place and run

```powershell
New-Item -ItemType Directory -Force Saved | Out-Null
blender -b --python-exit-code 1 -P Scripts/CarveTreasury.py
blender -b --python-exit-code 1 -P Scripts/CarveHomeGate.py
python Scripts/OakSounds.py --treasury
$ue = & ./Scripts/Get-UnrealRoot.ps1
$editor = "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe"
$common = @("$pwd/HollowVault.uproject", '-EnablePlugins=PythonScriptPlugin', '-run=pythonscript', '-unattended', '-nullrhi', '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0')
& $editor @common "-script=$pwd/Scripts/ImportSupplies.py" -TreasuryAssets
& $editor @common "-script=$pwd/Scripts/ImportOak.py" -TreasuryGate
```
