#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name ApseRoots -Dependencies 'Puzzle/M_Ivory.uasset', 'Vault/rock_face_03_Diffuse.uasset', 'Vault/rock_face_03_nor_dx.uasset' `
    -Packages 'Supplies/ApseRoots.uasset' `
    -ExportScript "$PSScriptRoot/CarveRootChapel.py" -ImportScript "$PSScriptRoot/ImportApseRoots.py"
