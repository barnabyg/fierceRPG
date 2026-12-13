# Packaged acceptance check. Run after a paired capture with -ReviewJourney.
param([string]$Directory = "$PSScriptRoot/../Saved/Checks/Journey", [switch]$ViewsOnly, [switch]$Single)
$ErrorActionPreference = 'Stop'
$views = 'Road', 'Square', 'Paving', 'Shop', 'Doorway', 'Sill', 'Smithy', 'Runoff', 'Charcoal', 'Bryn', 'BrynGreeting', 'FirstSword', 'Descent', 'Arrival', 'Runner', 'Soot', 'Seep', 'Runa', 'Arches', 'Pier', 'Return', 'Chamber', 'Climb', 'Home'
$passes = if ($Single) { 'A' } else { 'A', 'B' }
foreach ($pass in $passes) {
    $poses = Get-Content "$Directory/$pass/Poses.txt"
    foreach ($view in $views) {
        if (@($poses -match "^$view\.png ").Count -ne 1) { throw "Missing or duplicate $view pose in $pass" }
        foreach ($prefix in '', 'Clean-') {
            $image = [Drawing.Image]::FromFile((Get-Item "$Directory/$pass/$prefix$view.png").FullName)
            try {
                if ($image.Width -ne 2560 -or $image.Height -ne 1440) { throw "Wrong resolution for $view" }
            }
            finally { $image.Dispose() }
        }
    }
}
if ($Single) { return }
if (Compare-Object (Get-Content "$Directory/A/Poses.txt") (Get-Content "$Directory/B/Poses.txt") -SyncWindow 0) { throw 'Journey framing changed' }
if ($ViewsOnly) { return }
# A split walk can stop recording at a prompt even though gameplay continues.
# Stage 0 covered 27.6, 13.6, 18.9, 10.5 and 19.9 seconds. Allow for movement
# and scheduling variation. Revisit these lower bounds if the itinerary changes.
$minimumSeconds = [ordered]@{ Square = 25; Descent = 12; Camp = 17; Puzzle = 9; Climb = 18 }
$timings = Import-Csv "$Directory/FrameTimes.csv"
foreach ($walk in 1..3) {
    foreach ($zone in $minimumSeconds.Keys) {
        $row = @($timings | Where-Object { $_.Walk -eq $walk -and $_.Route -eq $zone })
        if ($row.Count -ne 1 -or [double]$row[0].PeakMiB -le 0 -or [double]$row[0].P95Ms -le 0) {
            throw "Incomplete journey timing for $walk $zone"
        }
        if ([double]$row[0].MeanMs * [int]$row[0].Frames -lt 1000 * $minimumSeconds[$zone]) {
            throw "Short journey timing for $walk $zone. Check segment coverage."
        }
    }
}
if ($timings | Where-Object { [double]$_.P95Ms -gt 16.67 }) { throw 'Journey exceeded 16.67 ms p95. See FrameTimes.csv' }
if ((Get-Item "$Directory/Journey.mp4").Length -le 0) { throw 'Missing motion' }
