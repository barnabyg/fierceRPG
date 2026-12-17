# UI-08 · Passenger roll portrait

[Issue 243](https://github.com/barnabyg/fierceRPG/issues/243) · [Register](../../asset-register.md) · Codex · 17 December 2026

## Before production

Importance 1, Q0 for the missing portrait, priority 3, target Q3. Inspected the original packaged Before/Normal and Before/Compact PackPassengerRoll.png. At both 263 and 239 px the gold compass above Writings / Quest item offers no clue that this is a document. Keep the quest flag, page, zero value and pack layout. Reserve returning from the last name to the same selection and switching to the journal for integration at 720p and 1440p.

Reuse the [pickup and its construction references](../246/README.md). Follow the National Diet Library winding example for tight layers at the spindle and compare the dark binding contrast with the Skyrim scroll. Emphasise both rod ends and the raised lap to distinguish rolled paper from leather. Use the shared transparent studio. No generated concepts or external art.

## Trials and rebuild

Before the change, `--roll` fell through to the default FieldBook import. The pickup maker’s suggested view showed both keepers but the sheet was flat white and the spindle glossy. Turned the end towards the viewer, softened the oak and matched the leather exposure. Broad dark patches looked stained. Finer, lower contrast variation left the lap readable. The final orthographic direction is (0.85, 1, 0.94), rotation −27°, exposure −1.35. Paper noise uses object coordinates on the retained [FBX](../../../Scripts/CarveSupplies.py) in centimetres. Keep the pickup and portrait on the same revision.

Run from the repository root with PowerShell 7.2+, Blender 5.2.2 on PATH and [Unreal 5.9](../../../README.md#play-on-windows) with Python and Editor Scripting Utilities. Use a fresh Saved directory for isolated intermediates.

```powershell
New-Item -ItemType Directory Saved -Force | Out-Null
$ErrorActionPreference='Stop'
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Supply (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/CarveSupplies.py','--',$logs) 10
Invoke-Step Roll (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--roll') 10
if (!(Test-Path Saved/PortraitPassengerRoll.png)) {throw "Missing portrait"}
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Roll -Packages 'Supplies/PortraitPassengerRoll.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-RollAssets' -Prepare { param($logs) Copy-Item Saved/PortraitPassengerRoll.png $logs }
```

Two exports and renders on 8c9b064 plus this change matched decoded 512 × 512 BGRA SHA-256 `0D19C628189C5474ECCC068391BBC2614D45F90C908D8EB8DE6D9BD5520C1DF9`. Both isolated imports reported zero errors and warnings. The 146766 byte packages differed only before offset 10834 in headers containing distinct staging paths. Only PortraitPassengerRoll changed under Content. Ruff check, format check and mypy passed for both portrait scripts.

## Integration

From the repository root with the same Windows setup run

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow the [ferry route](../../deep-vault/README.md) and press E to take the roll at the bow. Open Tab and select Passenger roll with Up/Down. Expect the tied document, Quest item and zero marks. Press Enter to read through Ivar and Esc to return to the same selection. Switch to the journal and back. Expect immediate portrait changes without clipping or halos.

Provisional candidate. Packaged play, independent recognition and grading, motion and frame timing await batch review. No human play claimed. About three active agent minutes including one minute of material revisions and one additional minute waiting for tools. £0 purchases, no new licences, shared packaging counted centrally.
