#requires -Version 7.2
# Run after packaging. Keep screenshot readback separate from uncapped profiling.
param(
    [ValidateSet('All', 'Pack', 'World', 'Film', 'Transitions')][string]$Part = 'All',
    [switch]$Landmarks
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Supplies"
if ($Landmarks) {
    if ($Part -in 'Pack', 'Transitions') { throw 'Use World, Film or All with Landmarks' }
    $logs = "$root/Saved/Checks/Landmarks"
}
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
$large = $display
$base = "$game/Saved/Screenshots/Windows"
$small = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
$fixed = @('-UseFixedTimeStep', '-FPS=60')
$reservation = Enter-GpuReview
try {
    New-Item -ItemType Directory -Force "$logs/Film" | Out-Null
    function Export-SupplyTake($scenario, $flags, $subjects, $frames) {
        $takes = @{}
        foreach ($subject in $subjects) {
            $takes[$subject] = [guid]::NewGuid()
            $flags += "-Cast$subject=$($takes[$subject])"
        }
        Invoke-Walk "Film$scenario" $scenario ($fixed + $flags)
        foreach ($subject in $subjects) {
            $folder = "$base/Cast/$($takes[$subject])"
            $count = @(Get-ChildItem "$folder/*.png").Count
            if ($count -ne $frames) { throw "Got $count for $subject" }
            Invoke-Step "Encode$subject" (Get-Command ffmpeg.exe).Source @('-y', '-nostdin', '-v', 'error', '-xerror', '-framerate', '30', '-i', "$folder/%04d.png", '-c:v', 'libx264', '-crf', '17', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/Film/$subject.mp4") 5
            "$subject $folder" | Add-Content "$logs/Takes.txt"
        }
    }
    $details = @('Trestle', 'Boards', 'Binding', 'Clasp', 'Receipts', 'Slots', 'ClerkWall', 'Ties', 'Rod', 'Salvage', 'Capital', 'Bands', 'Bases', 'Piers')
    $route = '-SupplyViews'
    if ($Landmarks) {
        $route = '-LandmarkViews'
        $details = @('Plinth', 'Cap', 'Inlay', 'Spokes', 'Grates', 'Lip', 'Chimney', 'Straps',
            'Counter', 'Tally', 'Line', 'Coil', 'Flags', 'Bed', 'Eclipse', 'Reveal', 'Aisle',
            'Border', 'Altar', 'Crown', 'Fourth', 'Rim', 'Hood')
    }
    if (!$Landmarks -and $Part -in 'All', 'Pack') {
        foreach ($size in 'Normal', 'Compact', 'Large', 'Reduced') {
            $display = if ($size -in 'Normal', 'Compact') { $small } else { $large }
            $flags = $fixed + @('-CaptureInventory', '-nosound')
            if ($size -in 'Compact', 'Reduced') { $flags += '-CompactPack' }
            $start = [datetime]::UtcNow
            Invoke-Walk $size PackArt $flags
            New-Item -ItemType Directory -Force "$logs/$size" | Out-Null
            $files = @(Get-ChildItem "$base/*.png" | Where-Object LastWriteTimeUtc -GT $start)
            if ($files.Count -ne 15) { throw "Expected an empty pack and 14 portraits for $size, got $($files.Count) images" }
            $files | Copy-Item -Destination "$logs/$size"
        }
    }
    if (!$Landmarks -and $Part -in 'All', 'Transitions') {
        $display = $small
        $start = [datetime]::UtcNow
        Invoke-Walk Transitions PackArt ($fixed + @('-CaptureInventory', '-PackTransitions', '-nosound'))
        New-Item -ItemType Directory -Force "$logs/Transitions" | Out-Null
        foreach ($item in 'PackFallback', 'PackReading', 'PackReturned') {
            $file = Get-Item "$base/$item.png"
            if ($file.LastWriteTimeUtc -lt $start) { throw "Stale $item" }
            Copy-Item $file.FullName "$logs/Transitions"
        }
        Export-SupplyTake -Scenario PackArt -Flags @('-PackTransitions', '-nosound') -Subjects @('Reading') -Frames 90
    }
    if ($Part -in 'All', 'World') {
        $display = $large
        $start = [datetime]::UtcNow
        Invoke-Walk Details DeepReview ($fixed + @($route, '-DeepStills', '-nosound'))
        New-Item -ItemType Directory -Force "$logs/Details" | Out-Null
        foreach ($item in $details) {
            $file = Get-Item "$base/$item.png"
            if ($file.LastWriteTimeUtc -lt $start) { throw "Stale $item" }
            Copy-Item $file.FullName "$logs/Details"
        }
    }
    if ($Part -in 'All', 'Film') {
        $display = $small
        Export-SupplyTake -Scenario DeepReview -Flags @($route, '-nosound') -Subjects $details -Frames 60
        if (!$Landmarks) {
            Export-SupplyTake -Scenario PackArt -Flags @('-nosound') -Subjects @('Pack') -Frames 150
        }
    }
}
finally { $reservation.Dispose() }
