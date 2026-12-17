#requires -Version 7.2
. "$PSScriptRoot/Scenery.ps1"
Invoke-SceneryBuild -Name Billet -Dependencies 'Camp/pine_bark_Diffuse.uasset', 'Camp/pine_bark_nor_dx.uasset' `
    -Packages 'Camp/Billet.uasset', 'Camp/M_pine_bark.uasset' `
    -ExportScript "$PSScriptRoot/CarveBillet.py" -ImportScript "$PSScriptRoot/ImportBillet.py"
