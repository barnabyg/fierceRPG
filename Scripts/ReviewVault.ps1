param([switch]$NoPlay, [switch]$FunctionsOnly)
# Called by Game.ps1 after packaging. Keep writes and screenshot readback out of timing runs.
$game = "$root/Saved/Package/Windows/HollowVault"
$exe = "$game/Binaries/Win64/HollowVault.exe"
$settings = 'Scalability 3,r.DynamicRes.OperationMode 0,r.ScreenPercentage 100,r.SecondaryScreenPercentage.GameViewport 100,r.AntiAliasingMethod 2,r.VSync 0,t.MaxFPS 0'
$display = @('-windowed', '-ForceRes', '-ResX=2560', '-ResY=1440', '-d3d12', '-NoVSync')
function Invoke-Walk($name, $scenario, $mode) {
    Invoke-Step $name $exe ($display + @("-SaveDir=$logs/Saves/$([guid]::NewGuid())", '-StandardFighter', '-RenderOffscreen', '-unattended', '-nosplash', '-stdout', '-FullStdOutLogOutput',
            '-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0') + @($mode) + @(
            "-ExecCmds=$settings,Scalability,r.ScreenPercentage,r.SecondaryScreenPercentage.GameViewport,r.DynamicRes.OperationMode,r.AntiAliasingMethod,r.VSync,t.MaxFPS,r.DynamicGlobalIlluminationMethod,r.Shadow.Virtual.Enable,r.Nanite,Automation SetFilter Product;RunTests HollowVault.$scenario", '-TestExit=Automation Test Queue Empty')) 15
    if (!(Select-String -Quiet -Path "$logs/$name.txt" -SimpleMatch "Result={Success} Name={$scenario} Path={HollowVault.$scenario}")) {
        throw "Incomplete $scenario walk. See $logs/$name.txt"
    }
}
function Test-MarketMapping($Path, $Zones) {
    $segments = @(Select-String -Path $Path -Pattern 'JourneySegment (\d+) (\w+)')
    if ($segments.Count -ne $Zones.Count) { throw "Incomplete market segments in $Path" }
    $seen = @{}
    foreach ($segment in $segments) {
        $id = [int]$segment.Matches[0].Groups[1].Value
        if ($id -lt 1 -or $id -gt $Zones.Count -or $seen[$id]) { throw "Unexpected segment $id in $Path" }
        $seen[$id] = $true
        if ($segment.Matches[0].Groups[2].Value -cne $Zones[$id - 1]) { throw "Expected segment $id $($Zones[$id - 1]) in $Path" }
    }
}
function Get-Timing($label, [double[]]$frames, [double]$Budget = (1000 / 60)) {
    if (!$frames.Count -or ($frames | Where-Object { $_ -le 0 })) { throw "Invalid $label timing" }
    [array]::Sort($frames)
    $n = $frames.Count
    $mean = ($frames | Measure-Object -Average).Average
    [pscustomobject]@{
        Route      = $label
        Frames     = $n
        FPS        = 1000 / $mean
        MeanMs     = $mean
        P50Ms      = $frames[[math]::Ceiling(.50 * $n) - 1]
        P95Ms      = $frames[[math]::Ceiling(.95 * $n) - 1]
        P99Ms      = $frames[[math]::Ceiling(.99 * $n) - 1]
        WorstMs    = $frames[-1]
        OverBudget = @($frames | Where-Object { $_ -gt $Budget }).Count
        Over50ms   = @($frames | Where-Object { $_ -gt 50 }).Count
    }
}
function Get-MinimumDuration([ValidateSet('Journey', 'Market', 'Deep', 'Drain')]$Route) {
    switch ($Route) {
        # Stage 0 covered 27.6, 13.6, 18.9, 10.5 and 19.9 seconds. Allow for scheduling and movement.
        Journey { [ordered]@{ Square = 25; Descent = 12; Camp = 17; Puzzle = 9; Climb = 18 } }
        # Market covered 12, 19.6, 20.4, 25.3 and 21.1 seconds. Revisit when the itinerary changes.
        Market { [ordered]@{ Road = 11; Row = 18; Ridge = 18; Fair = 23; Shop = 19 } }
        # Two seconds per camera with 2% tolerance for frame boundaries.
        # Two live drops at 0.9 levels/s plus the walk between wheels.
        Drain { [ordered]@{ Drain = 2.2 } }
        Deep { [ordered]@{ Cistern = 5.88; Armoury = 3.92; Chapel = 5.88; Bridge = 7.84; Burial = 7.84; Tollhouse = 3.92; Registry = 5.88; Ferry = 5.88; Belfry = 5.88 } }
    }
}
function Get-ReviewTiming($Path, $Route, $Walk) {
    $minimum = Get-MinimumDuration $Route
    $zones = @($minimum.Keys)
    if ($Route -eq 'Market') { Test-MarketMapping $Path $zones }
    $prefix = if ($Route -in 'Deep', 'Drain') { $Route } else { 'Journey' }
    $samples = @{}
    $peaks = @{}
    foreach ($record in Select-String -Path $Path -Pattern "${prefix}(Frame|Peak) (\d+) ([0-9.]+)") {
        $fields = $record.Matches[0].Groups
        $id = [int]$fields[2].Value
        if ($fields[1].Value -eq 'Peak') {
            if ($peaks.ContainsKey($id)) { throw "Duplicate peak for segment $id in $Path" }
            $peaks[$id] = [long]$fields[3].Value / 1MB
        }
        else {
            if (!$samples.ContainsKey($id)) { $samples[$id] = [Collections.Generic.List[double]]::new() }
            $samples[$id].Add([double]$fields[3].Value)
        }
    }
    if ($Route -eq 'Drain') {
        $complete = @(Select-String -Path $Path -Pattern 'DrainComplete (\d+)')
        if ($complete.Count -ne 1 -or !$samples.ContainsKey(1) -or $samples.Count -ne 1 -or
            $samples[1].Count -ne [int]$complete[0].Matches[0].Groups[1].Value) {
            throw "Incomplete live drain in $Path"
        }
    }
    foreach ($id in 1..$zones.Count) {
        $zone = $zones[$id - 1]
        if ($peaks[$id] -le 0) { throw "Missing peak for $zone in $Path" }
        $row = Get-Timing -Label $zone -Frames $samples[$id] -Budget 16.67
        if ($row.Frames * $row.MeanMs -lt 1000 * $minimum[$zone]) { throw "Short $zone timing in $Path" }
        # Preserve the published CSV column order for each review.
        if ($Route -eq 'Market') { $row | Add-Member PeakMiB $peaks[$id] }
        $row | Add-Member Walk $Walk
        if ($Route -ne 'Market') {
            $row | Add-Member PeakMiB $peaks[$id]
            $row | Add-Member Pass ($row.P95Ms -le 16.67)
        }
        $row
    }
}
if ($FunctionsOnly) { return }
if ($JourneyPreview -or $ReviewJourney) {
    & "$PSScriptRoot/ReviewJourney.ps1"
    return
}
$start = [datetime]::UtcNow
if ($ReviewAdventure) {
    # Fixed simulation keeps screenshot readback stalls out of input timing.
    Invoke-Walk -Name AdventureViews -Scenario Adventure -Mode @('-CaptureGuardian', '-CaptureTreasury', '-UseFixedTimeStep', '-FPS=60', '-nosound')
    $views = 'Arrival', 'Runa', 'Gate', 'Chamber', 'Lifting', 'Passage', 'Pause', 'Fallen', 'Restored', 'Pursuit', 'Guard', 'Fall', 'Released', 'Treasury', 'Namesake', 'Departure'
}
else {
    Invoke-Walk -Name ReviewViews -Scenario Camp -Mode '-ReviewViews'
    $views = 'Hollowmere', 'Square', 'Barrow', 'Descent', 'Arrival', 'Hearth', 'Exit', 'Climb', 'Home'
}
foreach ($name in $views) {
    $file = Get-Item "$game/Saved/Screenshots/Windows/$name.png"
    if ($file.LastWriteTimeUtc -lt $start) { throw "Stale capture $name" }
    $image = [Drawing.Image]::FromFile($file.FullName)
    try {
        if ($image.Width -ne 2560 -or $image.Height -ne 1440) { throw "Wrong resolution for $name" }
    }
    finally { $image.Dispose() }
    Copy-Item $file.FullName "$logs/$name.png"
}
$routes = if ($ReviewAdventure) { 'Adventure' } else { 'Camp', 'Gate' }
$results = foreach ($scenario in $routes) {
    Invoke-Walk -Name "Profile$scenario" -Scenario $scenario -Mode '-ProfileVault'
    $samples = @(Select-String -Path "$logs/Profile$scenario.txt" -Pattern 'VaultFrame (\d+) ([0-9.]+)' | ForEach-Object {
            [pscustomobject]@{ Stage = [int]$_.Matches[0].Groups[1].Value; Ms = [double]$_.Matches[0].Groups[2].Value }
        })
    Get-Timing $scenario $samples.Ms
    if ($scenario -eq 'Camp') {
        $village = @(Select-String -Path "$logs/ProfileCamp.txt" -Pattern 'HollowmereFrame (\d+) ([0-9.]+)' | ForEach-Object {
                [pscustomobject]@{ Stage = [int]$_.Matches[0].Groups[1].Value; Ms = [double]$_.Matches[0].Groups[2].Value }
            })
        $zones = 'Hollowmere', 'Descent', 'Climb'
        for ($i = 0; $i -lt $zones.Count; $i++) {
            Get-Timing $zones[$i] ($village | Where-Object Stage -EQ $i).Ms
        }
    }
    if ($scenario -eq 'Adventure') {
        $zones = 'Paused', 'Camp', 'Gate', 'Puzzle', 'Seal', 'Encounter', 'Treasury threshold', 'Treasury'
        for ($i = 0; $i -lt $zones.Count; $i++) {
            Get-Timing $zones[$i] ($samples | Where-Object Stage -EQ $i).Ms
        }
    }
    if ($scenario -eq 'Gate') { Get-Timing 'After E' ($samples | Where-Object Stage -EQ 2).Ms }
}
$results | Export-Csv "$logs/FrameTimes.csv" -NoTypeInformation
$results | Format-Table
if ($ReviewAdventure) {
    Invoke-Walk -Name AdventureAudio -Scenario Adventure -Mode '-RecordAdventure'
    $wave = Get-Item "$game/Saved/BouncedWavFiles/Adventure.wav"
    if ($wave.LastWriteTimeUtc -lt $start) { throw 'Stale audio capture' }
    Copy-Item $wave.FullName "$logs/Adventure.wav"
}
if (!$NoPlay) {
    Start-Process $exe -WorkingDirectory $root -ArgumentList (@('-windowed', '-ResX=1280', '-ResY=720', '-d3d12', "-ExecCmds=""$settings""", (Get-PlayOption -NewGame)))
}
