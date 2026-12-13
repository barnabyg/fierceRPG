#requires -Version 7.2
param(
    [ValidateSet('Views', 'Motion', 'Time')] [string]$Pass = 'Views',
    [string]$FFmpeg = 'ffmpeg.exe'
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Deep"
New-Item -ItemType Directory -Force $logs | Out-Null
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
$base = "$game/Saved/Screenshots/Windows"
$fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
if ($Pass -eq 'Views') {
    $start = [datetime]::UtcNow
    Invoke-Walk DeepViews DeepReview ($fixed + '-DeepStills')
    $poses = @(Select-String -Path "$logs/DeepViews.txt" -Pattern 'DeepPose (.+)' | ForEach-Object { $_.Matches[0].Groups[1].Value })
    if ($poses.Count -ne 27) { throw 'Incomplete survey' }
    $poses | Set-Content "$logs/Poses.txt"
    foreach ($pose in $poses) {
        $name = ($pose -split ' ')[0]
        $image = Get-Item "$base/$name.png"
        if ($image.LastWriteTimeUtc -lt $start) { throw "Stale $name" }
        Copy-Item $image.FullName $logs
    }
    return
}
if ($Pass -eq 'Motion') {
    $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
    $takes = [ordered]@{}
    foreach ($pose in Get-Content "$logs/Poses.txt") {
        $name = ($pose -split ' ')[0]
        $takes[$name] = [guid]::NewGuid()
        $fixed += "-Cast$name=$($takes[$name])"
    }
    $display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
    ($display -join ' '), $settings | Set-Content "$logs/MotionSettings.txt"
    Invoke-Walk DeepMotion DeepReview $fixed
    $inputs = foreach ($id in $takes.Values) {
        $folder = "$base/Cast/$id"
        if (@(Get-ChildItem "$folder/*.png").Count -ne 60) { throw "Incomplete $folder" }
        '-threads', '1', '-framerate', '30', '-i', "$folder/%04d.png"
    }
    Invoke-Step EncodeDeep $FFmpeg (@('-nostdin', '-y', '-v', 'error', '-xerror') + $inputs + @(
            '-filter_complex', "concat=n=$($takes.Count):v=1:a=0", '-c:v', 'libx264', '-crf', '20', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/Deep.mp4")) 15
    return
}
$zones = 'Cistern', 'Armoury', 'Chapel', 'Bridge', 'Burial', 'Tollhouse', 'Registry', 'Ferry', 'Belfry'
$lengths = 6, 4, 6, 8, 8, 4, 6, 6, 6
$results = foreach ($walk in 1..3) {
    $name = "DeepTime$walk"
    Invoke-Walk $name DeepReview '-ProfileVault'
    foreach ($id in 1..$zones.Count) {
        $peak = @(Select-String -Path "$logs/$name.txt" -Pattern "DeepPeak $id (\d+)")
        if ($peak.Count -ne 1) { throw "Missing memory for $name segment $id" }
        $samples = Select-String -Path "$logs/$name.txt" -Pattern "DeepFrame $id ([0-9.]+)" | ForEach-Object { [double]$_.Matches[0].Groups[1].Value }
        $row = Get-Timing $zones[$id - 1] $samples 16.67
        if ($row.Frames * $row.MeanMs -lt 980 * $lengths[$id - 1]) { throw "Short $name segment $id" }
        $row | Add-Member Walk $walk
        $row | Add-Member PeakMiB ([long]$peak[0].Matches[0].Groups[1].Value / 1MB)
        $row | Add-Member Pass ($row.P95Ms -le 16.67)
        $row
    }
}
$results | Export-Csv "$logs/FrameTimes.csv" -NoTypeInformation
$results | Format-Table Walk, Route, Frames, P95Ms, P99Ms, WorstMs, OverBudget, PeakMiB, Pass
if ($results.Pass -contains $false) { throw 'Deep vault p95 over 16.67 ms' }
