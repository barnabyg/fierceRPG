#requires -Version 7.2
param([switch]$Variant, [switch]$Swords)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
# The running game's class defaults hold references to these meshes. Replacing
# rooted objects in a commandlet can crash UE. Import in an empty project.
$stage = "$root/Saved/Hands-$([guid]::NewGuid())"
New-Item -ItemType Directory -Path "$stage/Saved", "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
if ($Variant -and $Swords) { throw "Choose one model set" }
$model = if ($Swords) { "swords.py" } else { "model.py" }
$modelArgs = if ($Variant) { @("--", "--frost") } else { @() }
. "$PSScriptRoot/../Checks.ps1"
$logs = "$stage/Saved"
$engine = "$ue/Engine"
Invoke-Step -Name Export -Exe (Get-Command blender).Source -LogDirectory $logs -Arguments (@('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/$model") + $modelArgs)
$names = if ($Swords) {
    Invoke-Step -Name Portraits -Exe (Get-Command blender).Source -LogDirectory $logs -Arguments @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$root/Scripts/PackPortraits.py", '--', '--swords')
    foreach ($item in 'IronSword', 'Sunbrand') {
        Copy-Item "$root/Saved/Portrait$item.png" "$stage/Saved"
    }
    'HeldSun', 'HeldIron', 'IronSword', 'Sunbrand'
}
elseif ($Variant) { 'HeldFrost' } else { 'Grip', 'Reach' }
foreach ($name in $names) {
    $file = "$name.fbx"
    Copy-Item "$root/Saved/$file" "$stage/Saved"
}
Copy-Item "$root/Content/Explorer" "$stage/Content/Explorer" -Recurse
Invoke-Step -Name Import -Exe "$engine/Binaries/Win64/UnrealEditor-Cmd.exe" -LogDirectory $logs -Arguments @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/import_mesh.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
)
New-Item -ItemType Directory -Force "$root/Content/Supplies" | Out-Null
if ($Swords) { $names += 'PortraitIronSword', 'PortraitSunbrand' } elseif (!$Variant) { $names += 'Inlay', 'M_Glove' }
foreach ($name in $names) {
    Copy-Item "$stage/Content/Supplies/$name.uasset" "$root/Content/Supplies"
}
