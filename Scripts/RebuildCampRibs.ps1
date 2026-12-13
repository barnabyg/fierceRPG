#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
$finishes = 'Vault/M_Bronze.uasset', 'Vault/M_Iron.uasset', 'Vault/M_Granite.uasset',
'Vault/rock_face_03_arm.uasset', 'Vault/rock_face_03_Diffuse.uasset', 'Vault/rock_face_03_nor_dx.uasset'
Invoke-SceneryBuild -Name CampRibs -Dependencies $finishes -Packages 'Vault/CampRib*.uasset' `
    -ExportScript "$PSScriptRoot/CarveCampRibs.py" -ImportScript "$PSScriptRoot/ImportCampRibs.py"
