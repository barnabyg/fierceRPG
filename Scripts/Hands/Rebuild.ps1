#requires -Version 7.2
param([switch]$Variant, [switch]$Swords, [switch]$Dagger, [switch]$Pair, [switch]$Dye)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$ue = & "$PSScriptRoot/../Get-UnrealRoot.ps1"
# The running game's class defaults hold references to these meshes. Replacing
# rooted objects in a commandlet can crash UE. Import in an empty project.
$stage = "$root/Saved/Hands-$([guid]::NewGuid())"
New-Item -ItemType Directory -Path "$stage/Saved", "$stage/Content" | Out-Null
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
if ([int][bool]$Variant + [int][bool]$Swords + [int][bool]$Dagger + [int][bool]$Pair + [int][bool]$Dye -gt 1) { throw "Choose one model set" }
$models = 'model.py'
$portraits = @()
$names = if ($Swords) {
    $models = 'swords.py'
    $portraits = 'IronSword', 'Sunbrand'
    $set = 'Swords'
    'HeldSun', 'HeldIron', 'IronSword', 'Sunbrand'
}
elseif ($Dagger) {
    $models = 'dagger.py'
    $portraits = @('Dagger')
    $set = 'Dagger'
    'HeldDagger', 'Dagger'
}
elseif ($Pair) {
    $models = '../CarveAxe.py', '../CarveShield.py'
    $portraits = 'HandAxe', 'RoundShield'
    Copy-Item "$root/docs/equipment/refinement/Axe.png" "$stage/Saved/NightWatch.png"
    Copy-Item "$root/docs/equipment/refinement/Shield.png" "$stage/Saved/StarOak.png"
    Copy-Item "$root/docs/equipment/refinement/Reverse.png" "$stage/Saved/WornOak.png"
    $set = 'Pair'
    'HeldAxe', 'HandAxe', 'RoundShield'
}
elseif ($Dye) {
    $models = @()
    New-Item -ItemType Directory "$stage/Content/Supplies" | Out-Null
    Copy-Item "$root/Content/Supplies/M_Glove.uasset" "$stage/Content/Supplies"
}
elseif ($Variant) { 'HeldFrost' } else { 'Grip', 'Reach' }
$modelArgs = if ($Variant) { @("--", "--frost") } else { @() }
. "$PSScriptRoot/../Checks.ps1"
$logs = "$stage/Saved"
$engine = "$ue/Engine"
$blender = (Get-Command blender).Source
$flags = '-b', '--factory-startup', '--python-exit-code', '1', '-P'
foreach ($model in $models) {
    Invoke-Step -Name "Export-$([IO.Path]::GetFileNameWithoutExtension($model))" -Exe $blender -LogDirectory $logs -Arguments ($flags + "$PSScriptRoot/$model" + $modelArgs)
}
$extra = @()
if ($portraits) {
    $extra = @("-${set}Assets")
    Invoke-Step -Name Portraits -Exe $blender -LogDirectory $logs -Arguments ($flags + "$root/Scripts/PackPortraits.py" + '--' + "--$($set.ToLowerInvariant())")
    foreach ($item in $portraits) {
        Copy-Item "$root/Saved/Portrait$item.png" "$stage/Saved"
    }
}
foreach ($name in $names) {
    $file = "$name.fbx"
    Copy-Item "$root/Saved/$file" "$stage/Saved"
}
$script = if ($Dye) { 'dye.py' } else { 'import_mesh.py' }
Copy-Item "$root/Content/Explorer" "$stage/Content/Explorer" -Recurse
Invoke-Step -Name Import -Exe "$engine/Binaries/Win64/UnrealEditor-Cmd.exe" -LogDirectory $logs -Arguments (@(
        "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
        "-script=$PSScriptRoot/$script", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
        '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
    ) + $extra)
New-Item -ItemType Directory -Force "$root/Content/Supplies" | Out-Null
if ($Pair) { $names += 'NightWatch', 'StarOak', 'M_NightWatch', 'M_StarOak', 'WornOak', 'M_WornOak' }
foreach ($item in $portraits) { $names += "Portrait$item" }
if ($Dye) { $names = @('M_GloveDye') }
elseif (!$portraits -and !$Variant) { $names += 'Inlay', 'M_Glove' }
foreach ($name in $names) {
    Copy-Item "$stage/Content/Supplies/$name.uasset" "$root/Content/Supplies"
}
