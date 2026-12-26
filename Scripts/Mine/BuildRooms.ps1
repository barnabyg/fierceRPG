#requires -Version 7.2
# Builds the drawn rooms of the mine and their sound. Name some rooms to build only those.
param([string[]]$Rooms = @('entrance', 'drift', 'winding_hall', 'count_house', 'stope', 'ox_road', 'old_workings', 'fall', 'deep_heading', 'fittings', 'sounds'))
. "$PSScriptRoot/../Scenery.ps1"
# From another shell, a list arrives as one piece of text.
$Rooms = $Rooms -split ','
# The rooms borrow every texture, so the build adds none. Each has its own Blender, and they run side by side.
$export = {
    param($stage)
    $jobs = foreach ($room in $Rooms) {
        $log = "$stage/$room.log"
        $arguments = '-b', '--factory-startup', '--python-exit-code', '1', '-P', "`"$PSScriptRoot/$room.py`"", '--', "`"$stage`""
        $process = Start-Process (Get-Command blender).Source $arguments -NoNewWindow -PassThru -RedirectStandardOutput $log -RedirectStandardError "$stage/$room-errors.log"
        # Keep the handle, or the exit code is lost.
        $null = $process.Handle
        [pscustomobject]@{ Room = $room; Process = $process }
    }
    try {
        foreach ($job in $jobs) {
            if (!$job.Process.WaitForExit(20 * 60000)) { throw "$($job.Room) took more than 20 minutes" }
            if ($job.Process.ExitCode) { throw "$($job.Room) failed. See $stage/$($job.Room).log and $($job.Room)-errors.log" }
        }
    }
    finally {
        $jobs.Process | Where-Object { !$_.HasExited } | Stop-Process
    }
}
Invoke-SceneryBuild -Name Rooms -Dependencies 'Vault', 'Camp', 'Puzzle', 'Mine/Gear' -Packages 'Mine/Rooms/*.uasset' `
    -Prepare $export -ImportScript "$PSScriptRoot/import_rooms.py"
