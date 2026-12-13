#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
# Stage only input materials so Unreal always imports fresh station geometry.
$materials = 'Vault', 'Camp', 'Supplies', 'Village/M_Timber.uasset', 'Village/M_Paint.uasset', 'Village/M_Slate.uasset'
$materials += 'Timber', 'Slate', 'Paint', 'Iron' | ForEach-Object { "Village/M_Frontage$_.uasset" }
Invoke-SceneryBuild -Name Smithy -Dependencies $materials -Packages 'Village/Smithy/*.uasset' `
    -ExportScript "$PSScriptRoot/Village/smithy.py" -ImportScript "$PSScriptRoot/Village/import_smithy.py"
