#requires -Version 7.2
# Run after packaging. Send makers only the relevant files from Maker.
param(
    [ValidateSet('All', 'Road', 'Market', 'Camp')] [string]$Group = 'All',
    [string]$FFmpeg = 'ffmpeg.exe',
    [switch]$ValidateOnly
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly

$groups = [ordered]@{
    Road   = 'WagonRun WagonWheel WagonBack LogsRun LogsWheel LogsBack Seat SeatBack'
    Market = 'Rim Windlass WellBack Wares WaresLamp WaresBack Greens GreensLamp GreensBack'
    Camp   = 'SquareRing SquareBack LoosePail BenchLight WaresLight GreensLight GateNorth GateSouth Landing StepsLight Bank Ring RingBack Stores StoresBack CrateLight EntryLight ExitLight Moss MossBack Edge FarEdge TollLight ArmouryLight'
}
# Check every group even on partial runs. The engine visits all poses in order.
$source = Get-Content "$root/Source/HollowVault/DeepReviewTest.cpp" -Raw
if ($source -cnotmatch '(?s)\bWaysideViews\[\]\s*=\s*\{(.*?)\};') { throw 'Missing WaysideViews array' }
$names = foreach ($view in [regex]::Matches($Matches[1], 'TEXT\("([^"]+)"\)')) {
    $view.Groups[1].Value
}
if (($groups.Values -join ' ') -cne ($names -join ' ')) {
    throw "Wayside take list must match DeepReviewTest.cpp in order. Expected: $names"
}
if ($ValidateOnly) { return }
$FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
$logs = "$root/Saved/Checks/Wayside/$Group-$([guid]::NewGuid())"
$display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
$fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound', '-WaysideViews')
# Always visit all poses so animation phases match the combined run.
$takes = foreach ($key in $groups.Keys) {
    if ($Group -notin 'All', $key) { continue }
    foreach ($name in $groups[$key].Split(' ')) {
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
    Invoke-Walk Wayside DeepReview $fixed
}
finally { $reservation.Dispose() }

$expected = (0..59 | ForEach-Object { '{0:D4}.png' -f $_ }) -join ','
foreach ($take in $takes) {
    $name = $take.Name
    $folder = $take.Folder
    $actual = (Get-ChildItem -LiteralPath $folder -File -Filter '*.png' -Name | Sort-Object) -join ','
    if ($actual -cne $expected) { throw "Expected 0000.png through 0059.png in $folder" }
    $output = if ($name.EndsWith('Back')) { "$logs/Reserved" } else { "$logs/Maker" }
    Copy-Item "$folder/0000.png" "$output/$name.png"
    Copy-Item "$folder/0059.png" "$output/${name}Near.png"
    Invoke-Step "Encode$name" $FFmpeg @('-nostdin', '-v', 'error', '-xerror', '-framerate', '30', '-i', "$folder/%04d.png",
        '-c:v', 'libx264', '-crf', '17', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$output/$name.mp4") 5
}
