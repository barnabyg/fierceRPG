#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name FoundersBell -Packages 'Cistern/FoundersBell.uasset' `
    -Dependencies 'Cistern/M_CastBronze.uasset', 'Vault/M_Iron.uasset', 'Vault/M_Oak.uasset', 'Vault/medieval_wood_*.uasset' `
    -ExportScript "$PSScriptRoot/CarveFoundersBell.py" -ImportScript "$PSScriptRoot/ImportFoundersBell.py"
