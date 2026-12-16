#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name LockWater -Dependencies 'Cistern/M_Basin.uasset' `
    -Packages 'Cistern/M_LockWater.uasset' -ImportScript "$PSScriptRoot/LockWater.py" -Minutes 15
