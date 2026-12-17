#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name TabletNiche -Dependencies 'Vault', 'Puzzle/M_Ivory.uasset' `
    -Packages 'Registry/TabletNiche*.uasset' -ImportArguments '-NichesOnly' `
    -ExportScript "$PSScriptRoot/CarveInkMoth.py" -ImportScript "$PSScriptRoot/ImportInkMoth.py"
