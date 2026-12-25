#requires -Version 7.2
# Run one gameplay scenario in the editor or the packaged game. Game.ps1 runs several of these at once.
param(
    [Parameter(Mandatory)] [string]$Scenario,
    [Parameter(Mandatory)] [hashtable]$Case,
    [Parameter(Mandatory)] [string]$Exe,
    [string[]]$Prefix = @(),
    [switch]$Packaged,
    [string]$CaptureCast,
    [string[]]$Subjects = @(),
    [string]$FFmpeg,
    # Capture at 2560 by 1440.
    [switch]$Large
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks"
. "$PSScriptRoot/Checks.ps1"
$name = if ($Packaged) { "Packaged$Scenario" } else { "Tests$Scenario" }
$filter = "HollowVault.$Scenario"
$options = @(Get-ScenarioOption $Case)
$capture = $Case.Capture
$speakerExchange = $CaptureCast -in 'Speakers', 'Speakers1440'
# Everything this scenario writes goes in a folder of its own, emptied first, so that others can run beside it.
$folder = "$logs/$name"
if (Test-Path $folder) { Remove-Item $folder -Recurse -Force }
New-Item -ItemType Directory $folder | Out-Null
# Captures run alone, and their screenshots and sounds stay where the guides look for them.
# Two cores each finish as soon as twelve would, and leave more for the others. The engine's own processor statistics
# do not work with that limit, and it would warn. Editors that start together would also race to start one trace server.
if (!$capture -and !$CaptureCast) {
    $options += "-UserDir=$folder/user/", '-corelimit=2', '-LogCmds=LogWindowsStats off', '-notraceserver'
}
$render = if ($CaptureCast) {
    $takes = @{}
    foreach ($subject in $Subjects) {
        $takes[$subject] = [guid]::NewGuid()
        "-Cast$subject=$($takes[$subject])"
    }
    if ($speakerExchange) {
        '-Journey', '-SpeakerExchanges'
    }
    if ($CaptureCast -eq 'Flicker') { '-Journey' }
    @('-RenderOffscreen', '-d3d12', '-windowed', '-ForceRes')
    if ($CaptureCast -eq 'Speakers1440') { '-ResX=2560', '-ResY=1440' }
    else { '-ResX=1280', '-ResY=720' }
}
elseif ($capture) {
    $size = if ($Large -or $Scenario -in 'Inventory', 'Gloves', 'Cistern', 'Hound') { '-ForceRes', '-ResX=2560', '-ResY=1440' } else { '-ResX=1280', '-ResY=720' }
    @($capture, '-RenderOffscreen', '-windowed') + $size
}
else { @('-nullrhi') }
# Record the offscreen mix in real time. Unreal otherwise mutes unfocused windows.
$timing = if (!$CaptureCast -and $capture -in '-CaptureCamp', '-CaptureCombat', '-CaptureArmoury') {
    @('-AudioMixer', '-ini:Engine:[Audio]:UnfocusedVolumeMultiplier=1.0')
}
else { @('-nosound', '-UseFixedTimeStep', '-FPS=60') }
$quality = if ($CaptureCast) { 'Scalability 3,r.ScreenPercentage 100,' }
# Every launch of a scenario shares one save folder, so a later launch finds what an earlier one saved.
$launches = $Case.Launches ?? 1
foreach ($launch in 1..$launches) {
    $suffix = if ($launches -gt 1) { "-$launch" } else { '' }
    $log = "$name$suffix"
    $visit = if ($launches -gt 1) { @("-Visit=$launch") } else { @() }
    # -TestExit ends the process before the world closes. These scenarios quit by themselves instead.
    $exit = if (!$Case.Quits) { @('-TestExit=Automation Test Queue Empty') } else { @() }
    # Cooked builds omit the editor HTML report template. Require the named success event there.
    $export = if (!$Packaged) { @("-ReportExportPath=$folder/report$suffix") }
    Invoke-Step $log $Exe ($Prefix + $export + "-SaveDir=$folder/saves" + $visit + $render + $options + $timing + @('-game', '-unattended', '-nosplash',
            '-stdout', '-FullStdOutLogOutput', "-ExecCmds=${quality}Automation SetFilter Product;RunTests $filter") + $exit) 30
    if ($Packaged) {
        if (!(Select-String -Quiet -Path "$logs/$log.txt" -SimpleMatch "Result={Success} Name={$Scenario} Path={$filter}")) {
            throw "Packaged $Scenario did not pass. See $logs/$log.txt"
        }
    }
    else {
        $result = Get-Content "$folder/report$suffix/index.json" -Raw | ConvertFrom-Json
        if (!$result.succeeded -or $result.failed -or $result.notRun -or $result.succeededWithWarnings) {
            throw "Incomplete or failed automation. See $folder/report$suffix/index.json"
        }
    }
}
foreach ($subject in $Subjects) {
    $base = if ($Packaged) { "$root/Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows" } else { "$root/Saved/Screenshots/WindowsEditor" }
    $frames = "$base/Cast/$($takes[$subject])"
    $rate = Select-String -Path "$logs/$name.txt" -Pattern "CastRate $subject ([1-9]\d*)\b" | Select-Object -First 1
    if (!$rate) { throw "Missing $subject frame rate in $name" }
    $fps = [int]$rate.Matches[0].Groups[1].Value
    $records = @(Select-String -Path "$logs/$name.txt" -Pattern "CastFrame $subject (\d{4}) ")
    if ($speakerExchange -and $records.Count -ne 16 * $fps) { throw "Short $subject exchange" }
    if ($subject -eq 'Flicker' -and $records.Count -ne 21 * $fps) { throw 'Short firelight review' }
    if ($records.Count -lt $fps) { throw "Missing $subject capture in $name" }
    for ($index = 0; $index -lt $records.Count; $index++) {
        $id = '{0:D4}' -f $index
        if ($records[$index].Matches[0].Groups[1].Value -ne $id -or !(Test-Path "$frames/$id.png")) {
            throw "Incomplete take at frame $id in $frames"
        }
    }
    Invoke-Step "Encode$subject" $FFmpeg @('-nostdin', '-y', '-v', 'error', '-xerror', '-framerate', $fps,
        '-i', "$frames/%04d.png", '-c:v', 'libx264', '-preset', 'slow', '-crf', '23', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/$subject.mp4") 15
    Write-Output "$($records.Count) frames at $fps fps in $frames and $logs/$subject.mp4"
}
