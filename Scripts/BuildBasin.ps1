#requires -Version 7.2
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
$stage = "$root/Saved/Basin-$([guid]::NewGuid())"
$logs = "$stage/Saved"
New-Item -ItemType Directory -Path $logs, "$stage/Content/Cistern" | Out-Null
. "$PSScriptRoot/Checks.ps1"
'{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
Copy-Item "$root/Content/Cistern/M_StillWater.uasset" "$stage/Content/Cistern"
Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" @(
    "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
    "-script=$PSScriptRoot/Basin.py", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput'
) 15
Copy-Item "$stage/Content/Cistern/M_Basin.uasset" "$root/Content/Cistern"
Write-Output "Basin material and logs in $stage"
