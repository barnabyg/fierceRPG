#requires -Version 7.2
# Only install the two ferry meshes. The lock and sounds share the original exporter.
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
$stage = "$root/Saved/Ferry-$([guid]::NewGuid())"
$logs = "$stage/Saved"
New-Item -ItemType Directory -Path $logs | Out-Null
. "$PSScriptRoot/Checks.ps1"
$blender = (Get-Command blender -CommandType Application).Source
Invoke-Step Export $blender @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/CarveCrab.py", '--', $logs) 15
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
foreach ($folder in 'Vault', 'Supplies', 'Puzzle') {
    New-Item -ItemType Directory -Path "$stage/Content/$folder" | Out-Null
}
Copy-Item "$root/Content/Vault/M_Iron.uasset", "$root/Content/Vault/M_Bronze.uasset", "$root/Content/Vault/M_Oak.uasset", "$root/Content/Vault/medieval_wood*.uasset" "$stage/Content/Vault"
Copy-Item "$root/Content/Puzzle/*Heartwood*.uasset" "$stage/Content/Puzzle"
Copy-Item "$root/Content/Supplies/M_Hide.uasset" "$stage/Content/Supplies"
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/ImportCrab.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
    '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
) 15
$packages = foreach ($name in 'WreckDeck', 'WreckStrakes') {
    $file = Get-Item "$stage/Content/Crab/$name.uasset"
    if (!$file.Length) { throw "Empty mesh $name" }
    $file.FullName
}
Copy-Item -LiteralPath $packages -Destination "$root/Content/Crab"
Write-Output "Ferry sources and logs in $logs"
