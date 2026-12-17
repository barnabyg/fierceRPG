#requires -Version 7.2
# An explicit cache is read-only and offline. Otherwise fetch missing inputs into the disposable stage.
param([string]$Cache)
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Scenery.ps1"
$offline = if ($Cache) { (Resolve-Path -LiteralPath $Cache).Path }
$hashes = @{
    'rock_moss_set_01.bin'   = 'DE8360E6175879AAF02C171911069CF5F1852547F9CA7F10E440085DBCC3315E'
    'rock_moss_set_01.gltf'  = 'C36675ACA9C6B2BE7785C2534CF413B03EC82A5A2A5407A2B1C0CDB0346C9727'
    'stone_fire_pit.bin'     = '83528A314AC1FF67A583A59640612E7F8DCA803DBB581188B8226D9B661EF0D6'
    'stone_fire_pit.gltf'    = 'EC9FBCBDE245600EE8EA7C53DE99599C1877E1FE10760CF90FAAC6988048C56C'
    'wooden_bucket_01.bin'   = '7DBCE867270CBB1EFE7B0970EBEB9B0D40DD53BCB62F57BFA541C04726ED4B7E'
    'wooden_bucket_01.gltf'  = 'F5338D760391B1F6183F09CBB3DFCB0D6B5D954D9A1D388E7DEBABCE46FD999D'
    'wooden_crate_01.bin'    = '85F381F8035F7A6F2F3B848640894C6D3333B261946DD8A338C0FE19E0BEA21E'
    'wooden_crate_01.gltf'   = 'FD9C6073ACFC671E12B64666053F2805AE33AFF5D3DBBCFE5C97C08C06644927'
    'wooden_lantern_01.bin'  = '65C6B1A776C66D4170DAB3657F0809B1A8A88219507589D6C9AAD70FFBE687A3'
    'wooden_lantern_01.gltf' = '2380275A5C90BF3442C426F3363E826E6B1CEFF12A7E65F83B03CC8FAC70A099'
}

$scans = $hashes.Keys | Where-Object { $_ -like '*.gltf' } | ForEach-Object { [IO.Path]::GetFileNameWithoutExtension($_) }
$finishes = @()
foreach ($scan in $scans) {
    $finishes += "Camp/${scan}_Diffuse.uasset", "Camp/${scan}_nor_dx.uasset", "Camp/${scan}_arm.uasset"
}
$meshes = 'Hearth', 'Lantern', 'Crate', 'Bucket', 'Rubble0', 'Rubble1', 'Rubble2' | ForEach-Object { "Camp/$_.uasset" }

$meshes += 'Camp/M_LanternGlass.uasset'
$meshes += $scans | ForEach-Object { "Camp/M_$_.uasset" }
Invoke-SceneryBuild -Name CampProps -Dependencies $finishes -Packages $meshes -ImportScript "$PSScriptRoot/ImportCampProps.py" -Prepare {
    param($destination)
    foreach ($scan in $scans) {
        if (!$offline) {
            $files = Invoke-RestMethod "https://api.polyhaven.com/files/$scan" -TimeoutSec 90
            $size = if ($scan -eq 'stone_fire_pit') { '2k' } else { '1k' }
            $gltf = $files.gltf.$size.gltf
            Invoke-WebRequest $gltf.url -OutFile "$destination/$scan.gltf" -TimeoutSec 180
            Invoke-WebRequest $gltf.include."$scan.bin".url -OutFile "$destination/$scan.bin" -TimeoutSec 180
        }
        foreach ($file in "$scan.gltf", "$scan.bin") {
            if ($offline) { Copy-Item -LiteralPath "$offline/$file" -Destination $destination }
            if ((Get-FileHash -LiteralPath "$destination/$file" -Algorithm SHA256).Hash -ne $hashes[$file]) {
                throw "Unexpected Poly Haven input $file"
            }
        }
    }
    Invoke-Step Export (Get-Command blender).Source @('-b', '--factory-startup', '--python-exit-code', '1', '-P', "$PSScriptRoot/ShapeCamp.py", '--', $destination) 15
}
