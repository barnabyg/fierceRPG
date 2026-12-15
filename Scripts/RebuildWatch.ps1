#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Watch -Dependencies Vault, Supplies -Packages 'Armoury/FlangedMace.uasset' `
    -ExportScript "$PSScriptRoot/CarveArmoury.py" -ImportScript "$PSScriptRoot/ImportArmoury.py"
