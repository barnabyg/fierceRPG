#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Lock -Dependencies 'Vault/M_Iron.uasset', 'Vault/M_Bronze.uasset', 'Puzzle/*Heartwood*.uasset' `
    -Packages 'Crab/LockIntake.uasset', 'Crab/LockReturn.uasset', 'Crab/LockRail.uasset',
'Crab/LockGauge.uasset', 'Crab/M_GaugeBrass.uasset' `
    -ExportScript "$PSScriptRoot/CarveLock.py" -ImportScript "$PSScriptRoot/ImportLock.py" -Minutes 15
