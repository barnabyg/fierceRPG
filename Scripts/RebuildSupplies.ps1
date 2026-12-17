#requires -Version 7.2
param([Parameter(Mandatory)][ValidateSet('Trestle', 'FieldBook', 'PassengerRoll')][string]$Name)

. "$PSScriptRoot/Scenery.ps1"
$arguments = if ($Name -eq 'PassengerRoll') { '-PassengerRollAssets' }
$materials = 'Vault/M_Iron.uasset', 'Vault/M_Bronze.uasset', 'Vault/M_Oak.uasset',
'Vault/medieval_wood*.uasset', 'Supplies/M_Hide.uasset', 'Supplies/M_Paper.uasset',
'Supplies/M_Ruby.uasset', 'Supplies/M_Silver.uasset'

Invoke-SceneryBuild -Name $Name -Packages "Supplies/$Name.uasset" -Dependencies $materials `
    -ExportScript "$PSScriptRoot/CarveSupplies.py" -ImportScript "$PSScriptRoot/ImportSupplies.py" -ImportArguments $arguments
