#requires -Version 7.2
. "$PSScriptRoot/Plate/Build.ps1"
Invoke-PlateBuild -Character 'Delver' -Folder 'Mine/Delver' -Source "$PSScriptRoot/CarveDelver.py"
