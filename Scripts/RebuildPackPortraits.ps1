#requires -Version 7.2
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/Scenery.ps1"

# Invoke-Step runs Blender in $root. Keep FBXs and renders together in a fresh Saved.
$root = "$(Split-Path $PSScriptRoot)/Saved/Portraits-$([guid]::NewGuid())"
$logs = "$root/Saved"
New-Item -ItemType Directory -Path $logs | Out-Null
$blender = (Get-Command blender).Source
$options = '-b', '--factory-startup', '--python-exit-code', '1', '-P'
Invoke-Step Supply $blender ($options + @("$PSScriptRoot/CarveSupplies.py", '--', $logs)) 10

$portraits = [ordered]@{
    Ingot   = 'IronIngot'
    Leather = 'Leather'
    Armour  = 'LeatherArmour'
    Fitting = 'FerryFitting'
    Roll    = 'PassengerRoll'
    Book    = 'FieldBook'
}
foreach ($key in $portraits.Keys) {
    $portrait = "Portrait$($portraits[$key])"
    $render = "$logs/$portrait.png"
    Invoke-Step $key $blender ($options + @("$PSScriptRoot/PackPortraits.py", '--', "--$($key.ToLowerInvariant())")) 10
    Invoke-SceneryBuild -Name $portrait -Packages "Supplies/$portrait.uasset" `
        -ImportScript "$PSScriptRoot/ImportPackPortraits.py" -ImportArguments "-${key}Assets" `
        -Prepare { param($destination) Copy-Item -LiteralPath $render -Destination $destination }
}
