#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Basin -Dependencies 'Cistern/M_StillWater.uasset' `
    -Packages 'Cistern/M_Basin.uasset' -ImportScript "$PSScriptRoot/Basin.py" -Minutes 15
