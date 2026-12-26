#requires -Version 7.2
. "$PSScriptRoot/Plate/Build.ps1"
Invoke-PlateBuild -Character 'MineGear' -Folder 'Mine/Gear' -Source "$PSScriptRoot/CarveMineGear.py"
