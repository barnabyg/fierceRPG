#requires -Version 7.2
# Rebuild the blacksmith from his rigged MetaHuman and the Fab garments. See docs/metahumans.md.
[CmdletBinding()]
param([ValidateSet('All', 'Finish')][string]$Part = 'All')
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$logs = "$root/Saved/MetaHumans"
$editor = "$(& "$PSScriptRoot/../Get-UnrealRoot.ps1")/Engine/Binaries/Win64/UnrealEditor.exe"
$needed = @("$root/Content/MetaHumans/Source/MHC_Walter.uasset")
$needed += 'shirt_01', 'basesweatpants', 'shoseoldwhite' | ForEach-Object { "$root/SourceArt/MetaHumans/oa_$_.mhpkg" }
foreach ($file in $needed) {
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing $file. See docs/metahumans.md" }
}
New-Item -ItemType Directory -Force $logs | Out-Null
. "$PSScriptRoot/../Checks.ps1"

function Invoke-Editor($Name, $Message, [string[]]$Options) {
    # The character tools need a full editor, which reports script failures only in its log.
    Remove-Item -LiteralPath "$logs/$Name.log" -ErrorAction Ignore
    Invoke-Step "Editor$Name" $editor (@("$root/HollowVault.uproject",
            '-EnablePlugins=MetaHumanCharacter,PythonScriptPlugin,EditorScriptingUtilities', '-d3d12', '-unattended', '-nosplash',
            '-nosound', "-abslog=$logs/$Name.log", "-ExecCmds=py $PSScriptRoot/$Name.py") + $Options) 15
    if (!(Select-String -Quiet -Path "$logs/$Name.log" -SimpleMatch "METAHUMAN $Message")) {
        throw "$Name did not finish. See $logs/$Name.log"
    }
}

if ($Part -eq 'All') { Invoke-Editor -Name assemble -Message assembled }
Invoke-Step Apron (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/apron.py")
Invoke-Editor -Name finish -Message finished -Options @('-RenderOffscreen', '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0')
