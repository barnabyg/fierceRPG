#requires -Version 7.2
# Builds Orm's House, its dead and their sounds. Name some parts to build only those.
param([string[]]$Parts = @('hall', 'dining', 'kitchen', 'stair', 'eira', 'study', 'cellar', 'front', 'figures', 'sounds'))
. "$PSScriptRoot/../Scenery.ps1"
# From another shell, a list arrives as one piece of text.
$Parts = $Parts -split ','
# The parts borrow every texture, so the build adds none. Each has its own Blender, and they run side by side.
$export = {
    param($stage)
    $jobs = foreach ($part in $Parts) {
        $own = Test-Path "$PSScriptRoot/$part.py"
        $script = $own ? $part : 'rooms'
        $arguments = '-b', '--factory-startup', '--python-exit-code', '1', '-P', "`"$PSScriptRoot/$script.py`"", '--', "`"$stage`""
        if (!$own) { $arguments += $part }
        $process = Start-Process (Get-Command blender).Source $arguments -NoNewWindow -PassThru -RedirectStandardOutput "$stage/$part.log" -RedirectStandardError "$stage/$part-errors.log"
        # Keep the handle, or the exit code is lost.
        $null = $process.Handle
        [pscustomobject]@{ Part = $part; Process = $process }
    }
    try {
        foreach ($job in $jobs) {
            if (!$job.Process.WaitForExit(20 * 60000)) { throw "$($job.Part) took more than 20 minutes" }
            if ($job.Process.ExitCode) { throw "$($job.Part) failed. See $stage/$($job.Part).log and $($job.Part)-errors.log" }
        }
    }
    finally {
        $jobs.Process | Where-Object { !$_.HasExited } | Stop-Process
    }
}
Invoke-SceneryBuild -Name House -Dependencies 'Vault', 'Mine/Gear', 'Mine/Rooms', 'Camp', 'Puzzle' -Packages 'OrmsHouse/*/*.uasset' `
    -Prepare $export -ImportScript "$PSScriptRoot/import_house.py"
