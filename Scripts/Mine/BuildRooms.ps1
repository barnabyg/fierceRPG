#requires -Version 7.2
. "$PSScriptRoot/../Scenery.ps1"
# The rooms borrow every texture, so the build adds none.
Invoke-SceneryBuild -Name Rooms -Dependencies 'Vault', 'Camp', 'Puzzle', 'Mine/Gear' -Packages 'Mine/Rooms/*.uasset' `
    -ExportScript "$PSScriptRoot/drift.py" -ImportScript "$PSScriptRoot/import_rooms.py"
