#requires -Version 7.2
[CmdletBinding(DefaultParameterSetName = 'Full')]
param(
    [Parameter(ParameterSetName = 'Visit')][switch]$Visit,
    [Parameter(ParameterSetName = 'Preview')][switch]$Preview,
    [Parameter(ParameterSetName = 'Benchmark')][switch]$Benchmark,
    [Parameter(ParameterSetName = 'Film')][switch]$FilmOnly,
    [string]$FFmpeg = 'ffmpeg.exe'
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Market"
New-Item -ItemType Directory -Path $logs -Force | Out-Null
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
$reservation = Enter-GpuReview
try {
    $base = "$game/Saved/Screenshots/Windows"
    $mode = @('-JourneyViews', '-UseFixedTimeStep', '-FPS=60')
    $takes = [ordered]@{}
    if (!$Preview -and !$Benchmark) {
        $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
        if ($Visit) {
            $take = [guid]::NewGuid()
            $mode += @('-ProvisionsVisit', "-CastVisit=$take")
        }
        else {
            foreach ($pan in 'LoftPan', 'RowPan', 'FairPan', 'RidgePan', 'Halvar') {
                $takes[$pan] = [guid]::NewGuid()
                if ($pan -ne 'Halvar') { $mode += "-Cast$pan=$($takes[$pan])" }
            }
        }
    }
    $start = [datetime]::UtcNow
    $walkName = if ($Visit) { 'Visit' } else { 'Views' }
    Invoke-Walk $walkName Market $mode
    $poses = Select-String -Path "$logs/$walkName.txt" -Pattern 'JourneyPose (.+)' | ForEach-Object { $_.Matches[0].Groups[1].Value }
    $poseFile = if ($Visit) { 'VisitPoses.txt' } else { 'Poses.txt' }
    $poses | Set-Content "$logs/$poseFile"
    $expected = if ($Visit) { 2 } else { 19 }
    if ($poses.Count -ne $expected) { throw 'Incomplete market walk' }
    foreach ($pose in $poses) {
        $file = ($pose -split ' ')[0]
        foreach ($prefix in '', 'Clean-') {
            $image = Get-Item "$base/$prefix$file"
            if ($image.LastWriteTimeUtc -lt $start) { throw "Stale $image" }
            $frame = [Drawing.Image]::FromFile($image.FullName)
            try {
                if ($frame.Width -ne 2560 -or $frame.Height -ne 1440) { throw "Wrong resolution for $image" }
            }
            finally { $frame.Dispose() }
            Copy-Item $image.FullName $logs
        }
    }
    if ($Preview) { return }
    if ($Visit) {
        $folder = "$base/Cast/$take"
        $frames = @(Select-String -Path "$logs/Visit.txt" -SimpleMatch 'CastFrame Visit ')
        if ($frames.Count -lt 300 -or $frames.Count -ge 900) { throw 'Visit missed part of the walk' }
        foreach ($index in 0..($frames.Count - 1)) {
            if (!(Test-Path ('{0}/{1:D4}.png' -f $folder, $index))) { throw "Missing visit frame $index" }
        }
        Invoke-Step EncodeVisit $FFmpeg @('-nostdin', '-y', '-v', 'error', '-xerror', '-framerate', '30',
            '-i', "$folder/%04d.png", '-c:v', 'libx264', '-crf', '20', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/Visit.mp4") 15
        return
    }
    if (!$Benchmark) {
        # The greeting shares its still with the moving camera. Record this exchange
        # on a separate pass so neither request can displace the other's frame.
        Invoke-Walk Greeting Market @('-UseFixedTimeStep', '-FPS=60', "-CastHalvar=$($takes['Halvar'])")
        $inputs = foreach ($take in $takes.Values) {
            $folder = "$base/Cast/$take"
            $last = if ($take -eq $takes['Halvar']) { 269 } else { 119 }
            foreach ($index in 0..$last) {
                if (!(Test-Path ('{0}/{1:D4}.png' -f $folder, $index))) { throw "Incomplete take $take at $index" }
            }
            '-framerate', '30', '-i', "$folder/%04d.png"
        }
        Invoke-Step EncodeMarket $FFmpeg (@('-nostdin', '-y', '-v', 'error', '-xerror') + $inputs + @(
                '-filter_complex', 'concat=n=5:v=1:a=0,scale=1280:720', '-c:v', 'libx264', '-crf', '20', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/Market.mp4")) 15
    }
    if ($FilmOnly) { return }
    $results = foreach ($walk in 1..3) {
        $name = "MarketTime$walk"
        Invoke-Walk $name Market '-ProfileVault'
        Get-ReviewTiming "$logs/$name.txt" Market $walk
    }
    $results | Export-Csv "$logs/FrameTimes.csv" -NoTypeInformation
    $results | Format-Table Walk, Route, Frames, P95Ms, P99Ms, WorstMs, OverBudget, PeakMiB
    if ($results | Where-Object P95Ms -GT 16.67) { throw 'Market p95 exceeded 16.67 ms' }
}
finally { $reservation.Dispose() }
