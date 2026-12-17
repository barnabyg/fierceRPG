#requires -Version 7.2
function Invoke-SceneryBuild {
    param(
        [string]$Name, [string[]]$Dependencies, [string]$ExportScript, [string]$ImportScript,
        [string[]]$Packages, [scriptblock]$Prepare, [int]$Minutes = 90, [string[]]$ImportArguments = @()
    )
    $ErrorActionPreference = 'Stop'
    $root = Split-Path $PSScriptRoot
    . "$PSScriptRoot/Checks.ps1"
    $ue = & "$PSScriptRoot/Get-UnrealRoot.ps1"
    $stage = "$root/Saved/$Name-$([guid]::NewGuid())"
    $logs = "$stage/Saved"
    New-Item -ItemType Directory -Path $logs | Out-Null
    '{"FileVersion":3,"EngineAssociation":"5.9"}' | Set-Content "$stage/Art.uproject"
    foreach ($folder in $Dependencies) {
        $parent = Split-Path "$stage/Content/$folder"
        New-Item -ItemType Directory -Path $parent -Force | Out-Null
        Copy-Item -Path "$root/Content/$folder" -Destination $parent -Recurse
    }
    if ($ExportScript) {
        Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', $ExportScript, '--', $logs) $Minutes
    }
    if ($Prepare) { & $Prepare $logs }
    Invoke-Step Import "$ue/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" (@(
            "$stage/Art.uproject", '-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities', '-run=pythonscript',
            "-script=$ImportScript", '-unattended', '-nullrhi', '-stdout', '-FullStdOutLogOutput',
            '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0'
        ) + $ImportArguments) $Minutes
    $outputs = foreach ($package in $Packages) {
        $files = Get-Item -Path "$stage/Content/$package"
        if (!$files) { throw "Missing scenery package $package" }
        foreach ($file in $files) {
            if (!$file.Length) { throw "Empty package $file" }
            $file
        }
    }
    foreach ($file in $outputs) {
        $destination = [IO.Path]::GetRelativePath("$stage/Content", $file.DirectoryName)
        New-Item -ItemType Directory -Force "$root/Content/$destination" | Out-Null
        Copy-Item -LiteralPath $file.FullName -Destination "$root/Content/$destination"
    }
    Write-Output "$Name art and logs in $logs"
}
