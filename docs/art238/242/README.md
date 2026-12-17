# UI-07 · Salvaged ferry fitting

[Issue 242](https://github.com/barnabyg/fierceRPG/issues/242) · [Register](../../asset-register.md) · Codex · 17 December 2026, 08:56 GMT

## Before production

Importance 1, Q0 for the absent portrait, priority 3, target Q3. Inspected original packaged Before/Normal and Before/Compact PackFerryFitting.png at 1280 × 720. The 263 and 239 px views both show a compass with no clue to the material or shape above Curios, 10 marks each. Check both and 1440p with the dedicated image. Reserve switching to the passenger roll and back after salvage for integration.

Use [KIT-09](../../art225/234/README.md) unchanged across both wreck and cistern pickups. Follow its Traditional Marine open base reference for daylight under the bronze casting. Compare separation of small metal parts against a dark inventory panel with [Skyrim](../../art238/239/README.md#effort). Show both iron rivets and the angled oak scrap to distinguish this from iron stock. Use the existing transparent studio, no generated concept or outside assets.

## Render and import

Before the change, `--fitting` fell through to the default trio and failed looking for Namesake. The first dedicated view showed both dark rivets and daylight under each horn. The plain oak looked like a second bronze plate. Noise at the wrong scale blurred away. Mapping in FBX centimetres along the four-degree cant gave a distinct streaked brown edge and exposed end grain. Keep this view with the shared lights, palette for iron and bronze and 512 px transparent background. No world material or geometry changes.

PowerShell 7.2+ from the repository root with Blender 5.2.2 on PATH and [UE 5.9](../../../README.md#play-on-windows). Use a fresh checkout for empty Saved. The shared exporter writes intermediate supply FBXs there. Import only the portrait.

```powershell
New-Item -ItemType Directory Saved -Force | Out-Null
$ErrorActionPreference='Stop'
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Cleat (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/CarveSupplies.py','--',$logs) 10
Invoke-Step Fitting (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--fitting') 10
if (!(Test-Path Saved/PortraitFerryFitting.png)) {throw "missing portrait"}
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Fitting -Packages 'Supplies/PortraitFerryFitting.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-FittingAssets' -Prepare { param($logs) Copy-Item Saved/PortraitFerryFitting.png $logs }
```

Two exports and renders produced identical decoded BGRA SHA-256 `F63E50EBEAC3FBDCBEFCAE3767ED1474733FCDB568F72435DF713CA1B448F250`. Both isolated imports produced 176582 bytes, identical from offset 10834 onward. The header includes the unique stage path. Only PortraitFerryFitting changed under Content. Ruff format, Ruff check and mypy passed for both portrait scripts.

## Integration check

With the same Windows prerequisites at the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Take the fitting beside the cistern dagger with E. Follow the [ferry route](../../deep-vault/README.md), lower the water and take the matching fitting on the bow. Use Tab and Up/Down to inspect the pair in one stack at 10 marks each. Switch to the quest roll and back. Expect the cleat to return without stale art or clipping and the roll to remain readable.

Candidate only. Packaged comparisons, independent identification, appraisal, motion and p95 ≤ 16.67 ms await batch verification. No human play or grade claimed. Estimated three agent minutes including one minute of grain rework, plus about a minute of machine time. £0 purchases, no new licences, service charges unknown.
