#requires -Version 7.2
# Visit every pose, including skipped takes, to match animation phases across retakes.
param(
    [string]$Route,
    [Collections.Specialized.OrderedDictionary]$Groups,
    [string]$Group,
    [string[]]$Take,
    [string]$FFmpeg,
    [switch]$ValidateOnly
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly

# Check every group even on partial runs. The engine visits all poses in order.
$source = Get-Content "$root/Source/HollowVault/DeepReviewTest.cpp" -Raw
if ($source -cnotmatch "(?s)\b${Route}Views\[\]\s*=\s*\{(.*?)\};") { throw "Missing ${Route}Views array" }
$names = foreach ($view in [regex]::Matches($Matches[1], 'TEXT\("([^"]+)"\)')) {
    $view.Groups[1].Value
}
if (($Groups.Values -join ' ') -cne ($names -join ' ')) {
    throw "$Route take list must match DeepReviewTest.cpp in order. Expected: $names"
}
foreach ($name in $Take) {
    $allowed = if ($Group -eq 'All') { $names } else { $Groups[$Group].Split(' ') }
    if ($name -cnotin $allowed) { throw "Unknown take $name for $Route group $Group" }
}
if ($ValidateOnly) { return }
$FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
$logs = "$root/Saved/Checks/$Route/$Group-$([guid]::NewGuid())"
$display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
$fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound', "-${Route}Views")
# Always visit all poses so animation phases match the combined run.
$takes = foreach ($key in $Groups.Keys) {
    if ($Group -notin 'All', $key) { continue }
    foreach ($name in $Groups[$key].Split(' ')) {
        if ($Take -and $name -cnotin $Take) { continue }
        $id = [guid]::NewGuid()
        $fixed += "-Cast$name=$id"
        [pscustomobject]@{ Group = $key; Name = $name; Folder = "$game/Saved/Screenshots/Windows/Cast/$id" }
    }
}
$reservation = Enter-GpuReview
try {
    New-Item -ItemType Directory -Force "$logs/Maker", "$logs/Reserved" | Out-Null
    Write-Information -InformationAction Continue -MessageData "Saving capture to $logs"
    $takes | Export-Csv "$logs/Takes.csv" -NoTypeInformation
    ($display -join ' '), ($fixed -join ' '), $settings | Set-Content "$logs/Settings.txt"
    Invoke-Walk $Route DeepReview $fixed
}
finally { $reservation.Dispose() }

$expected = (0..59 | ForEach-Object { '{0:D4}.png' -f $_ }) -join ','
foreach ($shot in $takes) {
    $name = $shot.Name
    $folder = $shot.Folder
    $actual = (Get-ChildItem -LiteralPath $folder -File -Filter '*.png' -Name | Sort-Object) -join ','
    if ($actual -cne $expected) { throw "Expected 0000.png through 0059.png in $folder" }
    $output = if ($name.EndsWith('Back')) { "$logs/Reserved" } else { "$logs/Maker" }
    Copy-Item "$folder/0000.png" "$output/$name.png"
    Copy-Item "$folder/0059.png" "$output/${name}Near.png"
    Invoke-Step "Encode$name" $FFmpeg @('-nostdin', '-v', 'error', '-xerror', '-framerate', '30', '-i', "$folder/%04d.png",
        '-c:v', 'libx264', '-crf', '17', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$output/$name.mp4") 5
}
