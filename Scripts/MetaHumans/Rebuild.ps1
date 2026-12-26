#requires -Version 7.2
# Build one NPC from an Epic preset, the Fab garments and characters.json. See docs/metahumans.md.
# Only -Part Rig contacts Epic's cloud. A new preset needs it once.
[CmdletBinding()]
param(
    [Parameter(Mandatory)][string]$Character,
    [ValidateSet('Rig', 'All', 'Finish', 'Voice')][string]$Part = 'All'
)
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path "$PSScriptRoot/../..").Path
$logs = "$root/Saved/MetaHumans/$Character"
$plugins = 'MetaHumanCharacter,PythonScriptPlugin,EditorScriptingUtilities'
if ($Part -eq 'Voice') { $plugins += ',MetaHuman' }
$editor = "$(& "$PSScriptRoot/../Get-UnrealRoot.ps1")/Engine/Binaries/Win64/UnrealEditor.exe"
$entry = (Get-Content "$PSScriptRoot/characters.json" -Raw | ConvertFrom-Json -AsHashtable)[$Character]
if (!$entry) { throw "Add $Character to characters.json first" }
New-Item -ItemType Directory -Force $logs | Out-Null
. "$PSScriptRoot/../Checks.ps1"

function Invoke-Editor($Name, $Message, [string[]]$Options) {
    # The character tools need a full editor, which reports script failures only in its log.
    Remove-Item -LiteralPath "$logs/$Name.log" -ErrorAction Ignore
    Invoke-Step "Editor$Name" $editor (@("$root/HollowVault.uproject",
            "-EnablePlugins=$plugins", '-d3d12', '-unattended', '-nosplash',
            '-nosound', "-Character=$Character", "-abslog=$logs/$Name.log", "-ExecCmds=py $PSScriptRoot/$Name.py") + $Options) 15
    if (!(Select-String -Quiet -Path "$logs/$Name.log" -SimpleMatch "METAHUMAN $Message")) {
        throw "$Name did not finish. See $logs/$Name.log"
    }
    # The editor tolerates a broken reference, but packaging does not. This step replaces everything
    # in Look, which the game's own classes miss as the editor starts.
    $broken = "load package /Game/MetaHumans/MHC_$Character/\S+, a dependent package (?!\S+/Look/)\S+ .*was not available"
    $lost = Select-String -Path "$logs/$Name.log" -Pattern $broken | Select-Object -First 1
    if ($Name -eq 'finish' -and $lost) { throw "Broken reference: $($lost.Line)" }
}

if ($Part -eq 'Rig') {
    Invoke-Editor -Name rig -Message rigged
    return
}
if ($Part -eq 'Voice') {
    if (!$entry.voice) { throw "Add a voice line for $Character to characters.json first" }
    # A recording placed in this folder is used as it is. Otherwise a Windows voice stands in for the actor.
    foreach ($line in $entry.voice.Keys) {
        $recording = "$logs/$line.wav"
        # The game's own classes hold these files open in the editor, so clear old ones before it starts.
        foreach ($made in "$line.uasset", "${line}_Lips.uasset") {
            $asset = "$root/Content/MetaHumans/Voice/$made"
            if ((Test-Path -LiteralPath $asset) -and (Test-Path -LiteralPath $recording) -and
                (Get-Item -LiteralPath $asset).LastWriteTime -lt (Get-Item -LiteralPath $recording).LastWriteTime) {
                Remove-Item -LiteralPath $asset
            }
        }
        if (Test-Path -LiteralPath $recording -PathType Leaf) { continue }
        Add-Type -AssemblyName System.Speech
        $reader = [Speech.Synthesis.SpeechSynthesizer]::new()
        try {
            $reader.SelectVoice('Microsoft Hazel Desktop')
            $reader.Rate = -1
            $reader.SetOutputToWaveFile($recording, [Speech.AudioFormat.SpeechAudioFormatInfo]::new(48000, 'Sixteen', 'Mono'))
            $reader.Speak($entry.voice[$line])
        }
        finally { $reader.Dispose() }
    }
    Invoke-Editor -Name voice -Message voiced
    return
}
$needed = @("$root/Content/MetaHumans/Source/MHC_$($entry.preset).uasset")
$needed += 'shirt_01', 'basesweatpants', 'shoseoldwhite' | ForEach-Object { "$root/SourceArt/MetaHumans/oa_$_.mhpkg" }
foreach ($file in $needed) {
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing $file. See docs/metahumans.md" }
}
# The game's own classes hold these files open in the editor, so clear them before it starts.
$built = "$root/Content/MetaHumans/MHC_$Character"
if ($Part -eq 'All') {
    $previous = "$logs/previous"
    if (Test-Path -LiteralPath $previous) { Remove-Item -LiteralPath $previous -Recurse }
    if (Test-Path -LiteralPath $built) { Move-Item -LiteralPath $built -Destination $previous }
    try { Invoke-Editor -Name assemble -Message assembled }
    catch {
        if (Test-Path -LiteralPath $built) { Remove-Item -LiteralPath $built -Recurse }
        if (Test-Path -LiteralPath $previous) { Move-Item -LiteralPath $previous -Destination $built }
        throw
    }
}
Invoke-Step Costume (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/costume.py", '--', "-Character=$Character")
if (Test-Path -LiteralPath "$built/Look") { Remove-Item -LiteralPath "$built/Look" -Recurse }
Invoke-Editor -Name finish -Message finished -Options @('-RenderOffscreen', '-ini:Engine:[ConsoleVariables]:Interchange.FeatureFlags.Import.FBX=0')
