# KIT-09 Ferry fitting · [KIT-07 family](../../asset-register.md#kit-07) (#234, #225)

2026-12-17. Begin effort log before research. Test a clearer bronze cleat on cistern stone and wreck timber. I3 Q2 to Q3 P3 pending packaged checks. Reserve reverse wreck angle. Preserve both pickups, gameplay and neighbours.

Codex • 06:19 UTC • [Register](../../asset-register.md) • [Parent](https://github.com/barnabyg/fierceRPG/issues/225).
Fresh Epic 2560 × 1440 packaged Deep Cistern.png from the d424d5c batch baseline shows a straight, evenly lit bar beside the dagger. Ferry.png is too distant to grade. [Earlier wreck at 4.3 s](../../art165/189/Roll.mp4) supplies secondary evidence for the flat top near the peg. Hold Q2 provisionally on the component and family. Reserve new close views.

Use the two supports and rounded ends of [Traditional Marine’s open base cleats](https://traditionalmarine.com/wp-content/uploads/marine-hardware/catalogue.pdf#page=12) and judge contrast in shade against [the project’s Skyrim comparison](../../art165/references.md). Reference only. Reuse project surfaces and original mesh recipe to keep the rivets and fit. A decal cannot open the gap. No third-party assets, generated studies or spend.

Trial 1. Sweep a waisted bronze casting with a chased centre groove, leaving daylight under the horns. Expect shifting highlights and a legible gap from both approaches, distinguishable from the peg before the prompt. Preserve 23 × 9 cm canted scrap, 23.2 cm span, 8.25 cm height, rivets, lighting, surrounding props and pickup transforms at (3289, −80, 78) and (2330, −2635, 1) cm.

## Rebuild

From the repository root with PowerShell 7.2+, Blender 5.2.2 on PATH and Unreal 5.9 with Python. [Generator](../../../Scripts/CarveSupplies.py) uses cm, +X along the horns, Z up and the timber underside as origin. No random inputs. The nine half sections control the width, lift and chase depth (0–3.2 mm). The shared exporter also produces sibling FBXs. Stage a copy of its scripts because the dagger uses the source directory to locate Saved. [Importer](../../../Scripts/ImportSupplies.py) selects the fitting alone. Keep only /Game/Supplies/FerryFitting.

```powershell
$ErrorActionPreference='Stop'
. ./Scripts/Checks.ps1
$ue = & ./Scripts/Get-UnrealRoot.ps1
$scripts = "$PWD/Scripts"
$root = "$PWD/Saved/Cleat-$([guid]::NewGuid())"
$logs = "$root/Saved"
New-Item -ItemType Directory $logs, "$root/Content/Supplies" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$root/Art.uproject"
New-Item -ItemType Directory "$root/Scripts/Hands", "$root/Scripts/Explorer" | Out-Null
Copy-Item Scripts/Hands/dagger.py "$root/Scripts/Hands"
Copy-Item Scripts/Explorer/vault_geometry.py "$root/Scripts/Explorer"
Copy-Item Scripts/CarveSupplies.py "$root/Scripts"
Copy-Item Content/Vault "$root/Content" -Recurse
Copy-Item Content/Supplies/M_*.uasset "$root/Content/Supplies"
Invoke-Step Export (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P',"$root/Scripts/CarveSupplies.py")
Write-Output $root
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$root/Art.uproject",'-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities','-run=pythonscript',
    "-script=$scripts/ImportSupplies.py",'-FerryAssets','-unattended','-nullrhi','-stdout','-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
Copy-Item "$root/Content/Supplies/FerryFitting.uasset" Content/Supplies
```

Codex repeated the isolated recipe twice. Reopened Blender FBX triangle count went from 540 to 952. SHA-256 prefix of the Python representation of sorted triangles with material names and sorted vertex position and UV pairs went from b8286a6bdc69 to 91b9fa3a3f59 on both runs. Bronze, Oak and Iron slots retained. Same check matched baseline for FieldBook, Flask, Trestle, RootPhial and PassengerRoll (b377d7e90cbb), plus both dagger geometries where absent attributes were skipped. Vertex colours unverified. No sibling packages changed. Both imports use complex as simple collision and report ±11.7615 × ±5.2668 cm with Z 0–8.25 cm. Package hashes differ (f2e76461, 6a768ed2). FBX paths vary by staging folder. Other binary differences and cooked appearance remain unverified.

## Check in play

From the repository root with [Windows prerequisites](../../../README.md#play-on-windows).

```powershell
pwsh -File ./Scripts/Game.ps1 Play -ResourceRoom
```

Check the stone ledge beside the dagger, move sideways and approach until “[E] Take Salvaged ferry fitting” appears. Take it and check Tab for “10 marks each”. Follow the [lock and ferry route](../../deep-vault/README.md), lower the water, cross past Tor and inspect the bow from both sides. The horns should stand apart from the peg during approach. Take the fitting and recover the roll independently.

Decision deferred to #225. No maker play, independent grades, blind votes, moving review or timings yet. Compare both prompts and nearest angles in packaged play. Require p95 ≤16.67 ms per measured segment. Estimated agent effort from 06:19 to 06:25 UTC, five minutes active including one minute staging rework and one minute repeat checks. About a minute of machine time. No placement or human review time. Shared packaging and review separate. No subscription or purchases, service costs unknown.
