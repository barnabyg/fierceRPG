#requires -Version 7.2
param([string]$Root = (Split-Path $PSScriptRoot))
$ErrorActionPreference = 'Stop'
$directory = "$Root/Plugins/FierceAssets"
$file = "$directory/pin.json"
if (!(Test-Path $file) -or (Get-FileHash $file).Hash -ne 'BD9BBD2644F9DDA667E396F1CFD0F1D88CD4A6556C3820940AA752DF34DD94C6') {
    throw 'Missing or unexpected FierceAssets pin. Restore Plugins/FierceAssets from the game commit.'
}
$pin = Get-Content $file -Raw | ConvertFrom-Json -AsHashtable
if ($pin.engine -ne (Get-Content "$Root/HollowVault.uproject" -Raw | ConvertFrom-Json).EngineAssociation) {
    throw "FierceAssets $($pin.version) requires Unreal $($pin.engine)"
}
foreach ($name in $pin.sha256.Keys) {
    if (!(Test-Path "$directory/$name") -or (Get-FileHash "$directory/$name").Hash -ne $pin.sha256[$name]) {
        throw "Missing or changed FierceAssets $($pin.version) file $name"
    }
}
foreach ($asset in Get-ChildItem "$directory/Content" -File -Recurse -Force) {
    $name = [IO.Path]::GetRelativePath($directory, $asset.FullName).Replace('\', '/')
    if (!$pin.sha256.ContainsKey($name)) { throw "Unpinned FierceAssets file $name" }
}
