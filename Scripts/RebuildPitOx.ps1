#requires -Version 7.2
. "$PSScriptRoot/Plate/Build.ps1"
Invoke-PlateBuild -Character 'PitOx' -Folder 'Mine/PitOx' -Source "$PSScriptRoot/CarvePitOx.py"
