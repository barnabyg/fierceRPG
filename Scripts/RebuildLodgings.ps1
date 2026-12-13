#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Lodgings -Dependencies 'Vault/M_Bronze.uasset', 'Vault/M_Iron.uasset' `
    -Packages 'Lodgings/*.uasset' -ExportScript "$PSScriptRoot/WeaveCamp.py" -ImportScript "$PSScriptRoot/ImportLodgings.py"
