#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Deep -Dependencies 'Vault' `
    -Packages 'Deep/*.uasset' -ExportScript "$PSScriptRoot/CarveDeep.py" -ImportScript "$PSScriptRoot/ImportDeep.py"
