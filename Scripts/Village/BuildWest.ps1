#requires -Version 7.2
. "$PSScriptRoot/../Scenery.ps1"
# Leave the village meshes behind, so the import cannot change them.
$materials = 'Road', 'Grass', 'Paint', 'Slate', 'FrontageTimber', 'FrontageSlate', 'FrontageIron' |
    ForEach-Object { "Village/M_$_.uasset" }
Invoke-SceneryBuild -Name West -Dependencies (@('Vault') + $materials) -Packages 'Village/West*.uasset' `
    -ExportScript "$PSScriptRoot/west.py" -ImportScript "$PSScriptRoot/import_west.py"
