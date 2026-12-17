#requires -Version 7.2
param([ValidateSet('PierCollar', 'ClerkShelves')][string]$Mesh = 'PierCollar')

. "$PSScriptRoot/Scenery.ps1"
$finishes = 'Vault/M_Bronze.uasset', 'Vault/M_Iron.uasset', 'Vault/M_Granite.uasset',
'Vault/rock_face_03_arm.uasset', 'Vault/rock_face_03_Diffuse.uasset', 'Vault/rock_face_03_nor_dx.uasset',
'Vault/M_Oak.uasset', 'Vault/medieval_wood_arm.uasset', 'Vault/medieval_wood_Diffuse.uasset',
'Vault/medieval_wood_nor_dx.uasset', 'Cistern/M_CastBronze.uasset', 'Supplies/M_Paper.uasset'
Invoke-SceneryBuild -Name Belfry -Dependencies $finishes -Packages "Belfry/$Mesh.uasset" `
    -ExportScript "$PSScriptRoot/CarveBelfry.py" -ImportScript "$PSScriptRoot/ImportBelfry.py"
