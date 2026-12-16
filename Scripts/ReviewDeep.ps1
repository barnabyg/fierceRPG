#requires -Version 7.2
param(
    [ValidateSet('Views', 'Motion', 'Time', 'Drain')] [string]$Pass = 'Views',
    [string]$FFmpeg = 'ffmpeg.exe'
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Deep"
New-Item -ItemType Directory -Force $logs | Out-Null
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
$reservation = Enter-GpuReview
try {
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
    $route = if ($Pass -eq 'Drain') { 'Drain' } else { 'Deep' }
    $scenario = if ($Pass -eq 'Drain') { 'Ferry' } else { 'DeepReview' }
    $csv = if ($Pass -eq 'Drain') { 'DrainTimes.csv' } else { 'FrameTimes.csv' }
    $results = foreach ($walk in 1..3) {
        $name = "${route}Time$walk"
        Invoke-Walk $name $scenario '-ProfileVault'
        Get-ReviewTiming "$logs/$name.txt" $route $walk
    }
    $results | Export-Csv "$logs/$csv" -NoTypeInformation
    $results | Format-Table Walk, Route, Frames, P95Ms, P99Ms, WorstMs, OverBudget, PeakMiB, Pass
    if ($results.Pass -contains $false) { throw "$route p95 over 16.67 ms" }
}
finally { $reservation.Dispose() }
