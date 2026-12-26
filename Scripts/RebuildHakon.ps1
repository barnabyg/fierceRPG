#requires -Version 7.2
. "$PSScriptRoot/Plate/Build.ps1"
Invoke-PlateBuild -Character 'Hakon' -Folder 'Mine/Hakon' -Source "$PSScriptRoot/CarveHakon.py"
