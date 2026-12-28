# Exercise the same runner used by editor and packaged suites without requiring Unreal.
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
$bench = Join-Path ([IO.Path]::GetTempPath()) "HollowVault-$([guid]::NewGuid())"
# Not in the bench, because a job that writes here is meant to fail.
$player = "$bench-player"
New-Item -ItemType Directory $bench | Out-Null
try {
    $probe = "$bench/Probe.ps1"
    # Each job leaves its start and end times, in ticks.
    @'
param($Name, $Bench, $Milliseconds = 0, [switch]$Fails)
$start = [DateTime]::UtcNow.Ticks
Start-Sleep -Milliseconds $Milliseconds
"$start $([DateTime]::UtcNow.Ticks)" | Set-Content "$Bench/$Name.txt"
if ($Fails) { throw "broken $Name" }
'@ | Set-Content $probe
    function Get-ProbeJob($Name, $Milliseconds = 0, [switch]$Fails, [switch]$Long, [switch]$Alone) {
        @{ Name = $Name; Long = $Long; Alone = $Alone; Settings = @{ Name = $Name; Bench = $bench; Milliseconds = $Milliseconds; Fails = $Fails } }
    }
    function Get-ProbeTime($Name) { [long[]]((Get-Content "$bench/$Name.txt") -split ' ') }

    # Local runs report every failure. Fail-fast runs start nothing after the first.
    foreach ($ci in $false, $true) {
        Remove-Item "$bench/*.txt"
        $failure = ''
        try {
            Invoke-ScenarioSuite -Script $probe -FailFast:$ci -PlayerFolder $player -Jobs (Get-ProbeJob One -Fails), (Get-ProbeJob Two), (Get-ProbeJob Three -Fails) 6>$null
        }
        catch { $failure = $_.Exception.Message }
        $seen = @('One', 'Two', 'Three' | Where-Object { Test-Path "$bench/$_.txt" }) -join ','
        $expected = if ($ci) { 'One' } else { 'One,Two,Three' }
        if ($seen -ne $expected -or $failure -notmatch 'broken One' -or
            (!$ci -and $failure -notmatch 'broken Three')) { throw "Incorrect scenario failures: $seen / $failure" }
    }

    # Two workers overlap, the longest starts first and a job marked Alone waits for the rest.
    Remove-Item "$bench/*.txt"
    Invoke-ScenarioSuite -Script $probe -Workers 2 -PlayerFolder $player -Jobs (Get-ProbeJob Alone 200 -Alone), (Get-ProbeJob Short 1500), (Get-ProbeJob Later 1500), (Get-ProbeJob Long 1500 -Long) 6>$null
    $short, $later, $long, $alone = 'Short', 'Later', 'Long', 'Alone' | ForEach-Object { , (Get-ProbeTime $_) }
    if ($short[0] -ge $long[1] -or $long[0] -ge $short[1]) { throw 'Two workers did not run side by side' }
    if ($later[0] -lt [Math]::Min($long[1], $short[1])) { throw 'A third job started with two workers busy' }
    if ($alone[0] -lt ($short[1], $later[1], $long[1] | Measure-Object -Maximum).Maximum) { throw 'A job marked Alone had company' }

    # A scenario that writes, changes or removes a player's file must fail. One that only reads must not.
    $save = "$player/Saves/one.save"
    $attempts = @(
        @{ Fails = $false; Run = '' }
        @{ Fails = $true; Run = "New-Item -ItemType Directory '$player/Saves' -Force" }
        @{ Fails = $true; Run = "Set-Content '$save' 'first'" }
        @{ Fails = $false; Run = "Get-Content '$save'" }
        @{ Fails = $true; Run = "Set-Content '$save' 'other'" }
        @{ Fails = $true; Run = "Remove-Item '$save'" })
    foreach ($attempt in $attempts) {
        Set-Content "$bench/Player.ps1" $attempt.Run
        $failure = ''
        try { Invoke-ScenarioSuite -Script "$bench/Player.ps1" -PlayerFolder $player -Jobs @{ Name = 'Player' } 6>$null }
        catch { $failure = $_.Exception.Message }
        if (($failure -match 'Files changed') -ne $attempt.Fails) { throw "Player file check: $($attempt.Run) gave '$failure'" }
    }
}
finally { Remove-Item $bench, $player -Recurse -Force -ErrorAction Ignore }

$root = Split-Path $PSScriptRoot
$logs = Join-Path $root 'Saved/Checks'
New-Item -ItemType Directory -Force $logs | Out-Null
$probe = '[Console]::WriteLine("before timeout"); $child = Start-Process pwsh -WindowStyle Hidden -ArgumentList "-NoProfile -Command Start-Sleep 120" -PassThru; [Console]::WriteLine("child=$($child.Id)"); [Console]::Error.WriteLine("stderr marker"); Start-Sleep 120'
$failure = ''
try {
    Invoke-Step -Name TimeoutProbe -Exe (Get-Command pwsh).Source -Arguments @('-NoProfile', '-Command', $probe) -Minutes 0.1
}
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'timed out') { throw "Expected timeout, got $failure" }
$trace = Get-Content "$logs/TimeoutProbe.txt" -Raw
if ($trace -notmatch 'before timeout' -or $trace -notmatch 'stderr marker') { throw 'Lost timeout output' }
if ($trace -notmatch 'child=(\d+)') { throw 'Timeout probe never launched its child' }
if (Get-Process -Id $Matches[1] -ErrorAction Ignore) { throw 'Timeout left a child running' }

# Only a plain Play may reach the player's own saves. Everything else tries things out in a folder of its own.
if (Get-PlayOption) { throw 'A plain Play must use the player''s saves' }
$trialFolder = "-SaveDir=""$root/Saved/Trial"""
foreach ($launch in @(
        @{ Options = Get-PlayOption -NewGame; Expected = "$trialFolder -NewGame" }
        @{ Options = Get-PlayOption -Trial; Expected = $trialFolder }
        @{ Options = Get-PlayOption '-HoundRoom'; Expected = "$trialFolder -HoundRoom" }
        # A trial of the mine never opens the player's own saves.
        @{ Options = Get-PlayOption -Mine; Expected = "$trialFolder -Mine -MineStart=Doors" }
        @{ Options = Get-PlayOption -Mine -FromForge; Expected = "$trialFolder -Mine -MineStart=Forge" }
        @{ Options = Get-PlayOption -Mine -Trial; Expected = "$trialFolder -Mine" }
        @{ Options = Get-PlayOption -House; Expected = "$trialFolder -House -HouseStart=Door" }
        @{ Options = Get-PlayOption -House -FromShop; Expected = "$trialFolder -House -HouseStart=Shop" }
        @{ Options = Get-PlayOption -House -Trial; Expected = "$trialFolder -House" })) {
    if ($launch.Options -ne $launch.Expected) { throw "Expected play options $($launch.Expected), got $($launch.Options)" }
}
foreach ($mix in @{ FromForge = $true }, @{ Mine = $true; FromForge = $true; NewGame = $true },
    @{ Mine = $true; FromForge = $true; Trial = $true }) {
    $failure = ''
    try { Get-PlayOption @mix | Out-Null }
    catch { $failure = $_.Exception.Message }
    if ($failure -notmatch '-FromForge') { throw "Expected -FromForge to be refused with $($mix.Keys -join ', '), got '$failure'" }
}
foreach ($mix in @{ FromShop = $true }, @{ House = $true; FromShop = $true; NewGame = $true }, @{ House = $true; Mine = $true }) {
    $failure = ''
    try { Get-PlayOption @mix | Out-Null }
    catch { $failure = $_.Exception.Message }
    if ($failure -notmatch '-House') { throw "Expected $($mix.Keys -join ', ') to be refused, got '$failure'" }
}
$openings = @(Select-String "$PSScriptRoot/*.ps1" -Pattern '^\s*Start-Process\b')
$unsafe = @($openings | Where-Object Line -NotMatch 'Get-PlayOption')
if ($openings.Count -lt 3 -or $unsafe) { throw "Launches must take their options from Get-PlayOption. $unsafe" }

# Scenarios start in the world as the standard fighter unless they ask for the title screen.
foreach ($case in @(
        @{ Case = @{}; Expected = '-StandardFighter' }
        @{ Case = @{ Fixture = '-NewGame' }; Expected = '-StandardFighter -NewGame' }
        @{ Case = @{ FromTitle = $true }; Expected = '' }
        @{ Case = @{ FromTitle = $true; Fixture = '-NewGame' }; Expected = '-NewGame' })) {
    $options = @(Get-ScenarioOption $case.Case) -join ' '
    if ($options -cne $case.Expected) { throw "Expected scenario options '$($case.Expected)', got '$options'" }
}
$runners = @(Get-ChildItem "$PSScriptRoot/*.ps1" -Exclude TestChecks.ps1 | Where-Object { Select-String -Quiet $_ -Pattern 'RunTests' })
$unsafe = @($runners | Where-Object { !(Select-String -Quiet $_ -Pattern "'-StandardFighter'|Get-ScenarioOption") })
if ($runners.Count -lt 4 -or $unsafe) { throw "Automated launches must choose how they start. $unsafe" }

. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
'JourneySegment 1 Road', 'JourneySegment 2 Row', 'JourneySegment 4 Ridge', 'JourneySegment 3 Fair', 'JourneySegment 5 Shop' | Set-Content "$logs/MarketProbe.txt"
$failure = ''
try { Test-MarketMapping "$logs/MarketProbe.txt" @('Road', 'Row', 'Ridge', 'Fair', 'Shop') }
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'Expected segment 4 Fair') { throw "Swapped market labels went undetected. $failure" }

'JourneySegment 1 Road', 'JourneySegment 2 Row', 'JourneySegment 4 Fair', 'JourneySegment 3 Ridge', 'JourneySegment 5 Shop',
'JourneyFrame 1 10.00', 'JourneyPeak 1 1048576' | Set-Content "$logs/MarketShort.txt"
$failure = ''
try { Get-ReviewTiming "$logs/MarketShort.txt" Market 1 }
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'Short Road') { throw "A truncated market walk must fail at Road. $failure" }

# An isolated name keeps portable checks independent of live captures.
$probeName = "HollowVault-$([guid]::NewGuid())"
$reservation = Enter-GpuReview $probeName
try {
    $failure = ''
    try { (Enter-GpuReview $probeName).Dispose() }
    catch { $failure = $_.Exception.Message }
    if ($failure -notmatch 'GPU review already running') { throw "Concurrent review was not refused. $failure" }
}
finally { $reservation.Dispose() }
(Enter-GpuReview $probeName).Dispose()

'DrainFrame 1 9.0', 'DrainPeak 1 1048576' | Set-Content "$logs/DrainShort.txt"
$failure = ''
try { Get-ReviewTiming "$logs/DrainShort.txt" Drain 1 }
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'Incomplete live drain') { throw "An unfinished gate lift must fail. $failure" }

& "$PSScriptRoot/ReviewWayside.ps1" -ValidateOnly
& "$PSScriptRoot/ReviewTraces.ps1" -ValidateOnly
& "$PSScriptRoot/ReviewTraces.ps1" -ValidateOnly -Group A -Take Runner, BedrollBack
$failure = ''
try { & "$PSScriptRoot/ReviewTraces.ps1" -ValidateOnly -Group B -Take Runner }
catch { $failure = $_.Exception.Message }
if ($failure -notmatch 'Unknown take') { throw "Retakes outside the group must fail. $failure" }
