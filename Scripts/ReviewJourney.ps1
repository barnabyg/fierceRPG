# Called by ReviewVault.ps1. Capture passes warm the route before the serial profiles.
$logs = if ($JourneyPreview) { "$logs/JourneyPreview" } else { "$logs/Journey" }
$base = "$game/Saved/Screenshots/Windows"
New-Item -ItemType Directory -Force $logs | Out-Null
@(
    git rev-parse HEAD
    git status --short
    (Get-CimInstance Win32_Processor).Name
    Get-CimInstance Win32_VideoController | ForEach-Object { "$($_.Name) $($_.DriverVersion)" }
    $display -join ' '
    $settings
) | Set-Content "$logs/Build.txt"
$takes = [ordered]@{}
$passes = if ($JourneyPreview) { 'A' } else { 'A', 'B' }
foreach ($pass in $passes) {
    $out = "$logs/$pass"
    New-Item -ItemType Directory -Force $out | Out-Null
    $mode = @('-Journey', '-JourneyViews', '-UseFixedTimeStep', '-FPS=60')
    # Each walk command has one recorder. Record the two directions on separate passes.
    if (!$JourneyPreview) {
        $pans = if ($pass -eq 'A') { 'ReversePan', 'Stairs' } else { 'StreetPan', 'CampPan', 'SmithyPan' }
        foreach ($pan in $pans) {
            $takes[$pan] = [guid]::NewGuid()
            $mode += "-Cast$pan=$($takes[$pan])"
        }
    }
    $start = [datetime]::UtcNow
    Invoke-Walk "Walk$pass" Camp $mode
    $poses = Select-String -Path "$logs/Walk$pass.txt" -Pattern 'JourneyPose (.+)' | ForEach-Object { $_.Matches[0].Groups[1].Value }
    $poses | Set-Content "$out/Poses.txt"
    foreach ($pose in $poses) {
        $file = ($pose -split ' ')[0]
        foreach ($prefix in '', 'Clean-') {
            $image = Get-Item "$base/$prefix$file"
            if ($image.LastWriteTimeUtc -lt $start) { throw "Stale $pass $image" }
            Copy-Item $image.FullName $out
        }
    }
}
& "$PSScriptRoot/TestJourney.ps1" -Directory $logs -ViewsOnly -Single:$JourneyPreview
if ($JourneyPreview) { return }
$inputs = foreach ($pan in 'StreetPan', 'ReversePan', 'CampPan', 'SmithyPan', 'Stairs') {
    $folder = "$base/Cast/$($takes[$pan])"
    $frames = if ($pan -eq 'Stairs') { 270 } else { 120 }
    foreach ($index in 0..($frames - 1)) {
        if (!(Test-Path ('{0}/{1:D4}.png' -f $folder, $index))) { throw "Incomplete $pan at $index" }
    }
    '-framerate', '30', '-i', "$folder/%04d.png"
}
Invoke-Step EncodeJourney $FFmpeg (@('-nostdin', '-y', '-v', 'error', '-xerror') + $inputs + @(
        '-filter_complex', 'concat=n=5:v=1:a=0,scale=1280:720', '-c:v', 'libx264', '-crf', '19', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/Journey.mp4")) 15
$zones = 'Square', 'Descent', 'Camp', 'Puzzle', 'Climb'
$results = foreach ($walk in 1..3) {
    $name = "WalkTime$walk"
    Invoke-Walk $name Camp @('-Journey', '-ProfileVault')
    $samples = Select-String -Path "$logs/$name.txt" -Pattern 'JourneyFrame (\d+) ([0-9.]+)' | ForEach-Object {
        [pscustomobject]@{ Stage = [int]$_.Matches[0].Groups[1].Value; Ms = [double]$_.Matches[0].Groups[2].Value }
    }
    foreach ($id in 1..$zones.Count) {
        $peak = @(Select-String -Path "$logs/$name.txt" -Pattern "JourneyPeak $id (\d+)")
        if ($peak.Count -ne 1) { throw "Expected one peak for $name segment $id" }
        $row = Get-Timing $zones[$id - 1] ($samples | Where-Object Stage -EQ $id).Ms 16.67
        $row | Add-Member Walk $walk
        $row | Add-Member PeakMiB ([long]$peak[0].Matches[0].Groups[1].Value / 1MB)
        $row | Add-Member Pass ($row.P95Ms -le 16.67)
        $row
    }
}
$results | Export-Csv "$logs/FrameTimes.csv" -NoTypeInformation
$results | Format-Table Walk, Route, Frames, P95Ms, P99Ms, WorstMs, OverBudget, PeakMiB, Pass
& "$PSScriptRoot/TestJourney.ps1" -Directory $logs
