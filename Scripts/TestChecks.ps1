# Exercise the same runner used by editor and packaged suites without requiring Unreal.
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/Checks.ps1"
$seen = [Collections.Generic.List[string]]::new()
foreach ($ci in $false, $true) {
    $seen.Clear()
    $failure = ''
    try {
        Invoke-ScenarioSuite -Names One, Two, Three -FailFast:$ci -Run {
            param($scenario)
            $seen.Add($scenario)
            if ($scenario -ne 'Two') { throw "failed $scenario" }
        }
    }
    catch { $failure = $_.Exception.Message }
    $expected = if ($ci) { 'One' } else { 'One,Two,Three' }
    if (($seen -join ',') -ne $expected -or $failure -notmatch 'failed One' -or
        (!$ci -and $failure -notmatch 'failed Three')) { throw "Incorrect scenario failures: $seen / $failure" }
}

# A scenario that writes, changes or removes a player's file must fail. One that only reads must not.
$player = Join-Path ([IO.Path]::GetTempPath()) "HollowVault-$([guid]::NewGuid())"
$save = "$player/Saves/one.save"
try {
    foreach ($attempt in @(
            @{ Fails = $false; Run = { } }
            @{ Fails = $true; Run = { New-Item -ItemType Directory "$player/Saves" -Force } }
            @{ Fails = $true; Run = { Set-Content $save 'first' } }
            @{ Fails = $false; Run = { Get-Content $save } }
            @{ Fails = $true; Run = { Set-Content $save 'other' } }
            @{ Fails = $true; Run = { Remove-Item $save } })) {
        $failure = ''
        try { Invoke-ScenarioSuite -Names Player -PlayerFolder $player -Run $attempt.Run }
        catch { $failure = $_.Exception.Message }
        if (($failure -match 'Files changed') -ne $attempt.Fails) { throw "Player file check: $($attempt.Run) gave '$failure'" }
    }
}
finally { Remove-Item $player -Recurse -Force -ErrorAction Ignore }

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
        # The rough mine never opens the player's own saves.
        @{ Options = Get-PlayOption -RoughMine; Expected = "$trialFolder -RoughMine -RoughStart=Doors" }
        @{ Options = Get-PlayOption -RoughMine -FromForge; Expected = "$trialFolder -RoughMine -RoughStart=Forge" }
        @{ Options = Get-PlayOption -RoughMine -Trial; Expected = "$trialFolder -RoughMine" })) {
    if ($launch.Options -ne $launch.Expected) { throw "Expected play options $($launch.Expected), got $($launch.Options)" }
}
foreach ($mix in @{ FromForge = $true }, @{ RoughMine = $true; FromForge = $true; NewGame = $true },
    @{ RoughMine = $true; FromForge = $true; Trial = $true }) {
    $failure = ''
    try { Get-PlayOption @mix | Out-Null }
    catch { $failure = $_.Exception.Message }
    if ($failure -notmatch '-FromForge') { throw "Expected -FromForge to be refused with $($mix.Keys -join ', '), got '$failure'" }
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
