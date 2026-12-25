function Enter-GpuReview($Name = 'Global\HollowVaultGpuReview') {
    # The named handle exists only while a review is open, even if its process is killed.
    $created = $false
    $handle = [Threading.Mutex]::new($false, $Name, [ref]$created)
    if (!$created) {
        $handle.Dispose()
        throw 'GPU review already running. Retry when the other capture or benchmark has finished.'
    }
    return $handle
}
# Where the game keeps a player's own saves. See VaultSave::Directory.
$ownSaves = Join-Path ([Environment]::GetFolderPath('LocalApplicationData')) 'HollowVault'
# Options for opening the game to play by hand. Only a plain Play carries on with the player's own character.
# The quotes let the path hold spaces, because Start-Process passes its arguments on as one string.
function Get-PlayOption($Room, [switch]$NewGame, [switch]$Trial, [switch]$RoughMine, [switch]$FromForge) {
    # The other two choose a character of their own, who starts somewhere else.
    if ($FromForge -and (!$RoughMine -or $NewGame -or $Trial)) {
        throw 'Use -FromForge with -RoughMine, and without -NewGame or -Trial.'
    }
    @(
        if ($Room -or $NewGame -or $Trial -or $RoughMine) { "-SaveDir=""$root/Saved/Trial""" }
        if ($Room) { $Room }
        if ($NewGame) { '-NewGame' }
        if ($RoughMine) { '-RoughMine' }
        # A ready character, unless this carries on with one from before or makes a new one.
        if ($RoughMine -and !$NewGame -and !$Trial) { "-RoughStart=$($FromForge ? 'Forge' : 'Doors')" }
    ) -join ' '
}
# Options for one of the scenarios in Game.ps1. They start in the world as the standard fighter. A scenario that
# tests the title screen or character creation sets FromTitle to start as a player does.
function Get-ScenarioOption($Case) {
    if (!$Case.FromTitle) { '-StandardFighter' }
    if ($Case.Fixture) { $Case.Fixture }
}
function Get-PlayerState($Folder) {
    # A recursive listing of a missing folder would search its parent instead.
    if (!(Test-Path -LiteralPath $Folder)) { return '' }
    # Names, sizes and times are enough to notice a write, and leave the contents private.
    $files = @(Get-Item -LiteralPath $Folder -Force) + @(Get-ChildItem -LiteralPath $Folder -Recurse -Force)
    @($files | ForEach-Object {
            $size = if ($_.PSIsContainer) { 'folder' } else { $_.Length }
            "$($_.FullName) $size $($_.LastWriteTimeUtc.Ticks)"
        } | Sort-Object) -join [Environment]::NewLine
}
function Invoke-ScenarioSuite([string[]]$Names, [scriptblock]$Run, [switch]$FailFast = [bool]$env:CI, $PlayerFolder = $ownSaves) {
    $failures = foreach ($scenarioName in $Names) {
        try {
            $before = Get-PlayerState $PlayerFolder
            & $Run $scenarioName | Out-Host
            if ((Get-PlayerState $PlayerFolder) -cne $before) {
                throw "Files changed in $PlayerFolder. Tests must use their own save folder. Close the game if you were playing it, then try again."
            }
        }
        catch {
            if ($FailFast) { throw }
            "$scenarioName failed. $($_.Exception.Message)"
        }
    }
    if ($failures) { throw ($failures -join [Environment]::NewLine) }
}

function Invoke-Step($name, $exe, [string[]]$arguments, [double]$minutes = 90, [switch]$ArtImport, $LogDirectory = $logs) {
    $start = [Diagnostics.ProcessStartInfo]::new($exe)
    $start.WorkingDirectory = $root
    $start.UseShellExecute = $false
    $start.CreateNoWindow = $true
    foreach ($arg in $arguments) { $start.ArgumentList.Add($arg) }
    $start.RedirectStandardOutput = $true
    $start.RedirectStandardError = $true
    Write-Information -InformationAction Continue -MessageData "Running $name"
    $log = "$LogDirectory/$name.txt"
    $errorLog = "$LogDirectory/$name.stderr.txt"
    $stdout = [IO.File]::Create($log)
    $stderr = $null
    $p = $null
    try {
        $stderr = [IO.File]::Create($errorLog)
        $p = [Diagnostics.Process]::Start($start)
        $outCopy = $p.StandardOutput.BaseStream.CopyToAsync($stdout)
        $errCopy = $p.StandardError.BaseStream.CopyToAsync($stderr)
        $timedOut = !$p.WaitForExit([int]($minutes * 60000))
        if ($timedOut) {
            $p.Kill($true)
            if (!$p.WaitForExit(30000)) { throw "Could not stop $name. See $log and $errorLog" }
        }
        if (![Threading.Tasks.Task]::WaitAll([Threading.Tasks.Task[]]@($outCopy, $errCopy), 30000)) {
            throw "Output pipes did not close. See $log and $errorLog"
        }
        $exitCode = $p.ExitCode
    }
    finally {
        $stdout.Dispose()
        if ($stderr) { $stderr.Dispose() }
        if ($p) { $p.Dispose() }
    }
    [IO.File]::AppendAllText($log, [Environment]::NewLine + [IO.File]::ReadAllText($errorLog))
    if ($timedOut) { throw "$name timed out after $minutes minutes. See $log" }
    if ($exitCode) { throw "$name failed ($exitCode). See $log" }
    # Optional Blender/FBX rebuilds use their native exit status and retain full diagnostics.
    if ($ArtImport) { return }
    $output = [IO.File]::ReadAllText($log)
    # Engine-only exceptions and their review conditions are documented in README.md.
    $warnings = $output -split '\r?\n' | Where-Object {
        $_ -match '\b(?:warning|error)(?:\s+[A-Z]+\d+)?:' -and
        $_ -notmatch "^\s*Warning: Another instance of UAT at '[^']+' is running, and the -WaitForUATMutex parameter has been used\. Waiting for other UAT to finish\.\.\.\s*$" -and
        $_ -notmatch "LogEditorDataStorageUI: Warning: Unable to register widget factory '\w+' as purpose '0' isn't registered\."
    }
    if ($warnings) { throw "Unexpected diagnostics in $log$([Environment]::NewLine)$(@($warnings)[0])" }
}
