#requires -Version 7.2
# Separate Blender processes exercise changes in mesh corner order between runs.
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Grain-$([guid]::NewGuid())"
. "$PSScriptRoot/Checks.ps1"
$blender = (Get-Command blender -CommandType Application).Source
$options = @('-b', '--factory-startup', '--python-exit-code', '1', '-P')
foreach ($pass in 'A', 'B') {
    $output = "$logs/$pass"
    New-Item -ItemType Directory -Path $output | Out-Null
    foreach ($script in 'CarveCottage', 'Village/smithy', 'Village/village', 'CarveCrab') {
        $name = Split-Path $script -Leaf
        Invoke-Step "$name-$pass" $blender ($options + @("$PSScriptRoot/$script.py", '--', $output)) 15
    }
    foreach ($mesh in 'Provisions', 'Smithy', 'Cottage', 'WreckDeck', 'WreckStrakes', 'LockWindlass') {
        if (!(Test-Path "$output/$mesh.fbx")) { throw "Missing $mesh in $output" }
    }
}
Invoke-Step Compare $blender ($options + @("$PSScriptRoot/Village/check_grain.py", '--', "$logs/A", "$logs/B")) 15
Invoke-Step Siblings $blender ($options + @("$PSScriptRoot/Village/check_siblings.py", '--', $logs)) 15
Get-Content "$logs/Compare.txt" | Select-String 'matched$'
Write-Output "Grain comparisons in $logs"
