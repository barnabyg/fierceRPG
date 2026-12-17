#requires -Version 7.2
# Each import uses a fresh project. Copy only the requested landmarks back.
param(
    [ValidateSet('BladeRest', 'Crossing', 'SunSeat', 'SluiceRing', 'Flue', 'CountingDesk',
        'Mooring', 'TollingFloor', 'EclipseFacing', 'ProcessionalWay')]
    [string[]]$Name
)
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Scenery.ps1"

function Invoke-LandmarkGroup {
    param($Selection, $Folder, $Assets, $Carver, $Importer, $Dependencies = @('Vault'), $Flags = @())
    $packages = @(
        foreach ($asset in $Assets) {
            if (!$Selection -or $asset -in $Selection) { "$Folder/$asset.uasset" }
        }
    )
    if (!$packages.Count) { return }
    Invoke-SceneryBuild -Name "Landmarks$Folder" -Packages $packages -Dependencies $Dependencies `
        -ExportScript "$PSScriptRoot/$Carver.py" -ImportScript "$PSScriptRoot/$Importer.py" -ImportArguments $Flags
}

Invoke-LandmarkGroup -Selection $Name -Folder Cistern -Assets @('BladeRest', 'Crossing') -Carver CarveCistern -Importer ImportCistern -Flags '-LandmarkAssets'
Invoke-LandmarkGroup -Selection $Name -Folder Supplies -Assets SunSeat -Carver CarveTreasury -Importer ImportSupplies -Flags '-SunSeatAssets' `
    -Dependencies @('Vault', 'Supplies/M_*.uasset')
Invoke-LandmarkGroup -Selection $Name -Folder Deep -Assets @('SluiceRing', 'Flue', 'CountingDesk', 'Mooring', 'TollingFloor',
    'EclipseFacing', 'ProcessionalWay') -Carver CarveDeep -Importer ImportDeep
