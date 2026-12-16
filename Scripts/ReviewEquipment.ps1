#requires -Version 7.2
param(
    [ValidateSet('Lesson', 'Turn', 'Overlap', 'Dungeon', 'Armoury', 'Guard', 'Warden', 'Practice', 'Shop')][string]$Pass = 'Lesson',
    [string]$FFmpeg = 'ffmpeg.exe'
)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$logs = "$root/Saved/Checks/Equipment"
New-Item -ItemType Directory -Force $logs | Out-Null
. "$PSScriptRoot/Checks.ps1"
. "$PSScriptRoot/ReviewVault.ps1" -FunctionsOnly
$mode = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
$scenario = 'Equipment'
$armouryShots = @{Rack = 6; Pair = 4 }
$shots = switch ($Pass) {
    Shop { $scenario = 'Shop'; $mode += '-CaptureRoutes'; @{} }
    Guard {
        $scenario = 'Sentinel'
        $mode = @('-UseFixedTimeStep', '-FPS=60', '-AudioMixer', '-ArmouryRoom', '-CaptureArmoury')
        @{}
    }
    Lesson { @{Day = 4; Below = 4 } }
    Turn { $mode += '-EquipmentTurn'; @{DayTurn = 5; CampTurn = 5 } }
    Armoury { $mode += '-EquipmentDungeon', '-EquipmentReturn'; $armouryShots + @{Outside = 3 } }
    Dungeon { $mode += '-EquipmentDungeon'; @{Pool = 6; Watch = 4 } + $armouryShots }
    Warden { $scenario = 'RelicBelfry'; @{Warden = 16 } }
    Overlap { $scenario = 'Sentinel'; $mode += '-ArmouryRoom'; @{Overlap = 6 } }
    Practice { $scenario = 'Sentinel'; $mode += '-ArmouryRoom'; @{Sentinel = 5 } }
}
$folders = @{}
foreach ($name in $shots.Keys) {
    $id = [guid]::NewGuid()
    $mode += "-Cast$name=$id"
    $folders[$name] = "$game/Saved/Screenshots/Windows/Cast/$id"
}
$reservation = Enter-GpuReview
try {
    $start = [datetime]::UtcNow
    if ($Pass -ne 'Shop') {
        $display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
    }
    ($display -join ' '), $settings | Set-Content "$logs/$Pass-settings.txt"
    Invoke-Walk $Pass $scenario $mode
    if ($Pass -in 'Shop', 'Guard') {
        $stills = if ($Pass -eq 'Shop') {
            'Provisions', 'Halvar', 'HalvarGreeting', 'Trade', 'Offers'
        }
        else {
            'AxeReady', 'AxeOpening', 'RoundShieldGuard', 'RoundShieldRecoil', 'AxeComparison', 'RoundShieldPack'
        }
        foreach ($name in $stills) {
            $image = Get-Item "$game/Saved/Screenshots/Windows/$name.png"
            if ($image.LastWriteTimeUtc -lt $start) { throw "Stale $name" }
            Copy-Item $image.FullName $logs
        }
    }
    foreach ($name in $shots.Keys) {
        $folder = $folders[$name]
        $count = 30 * $shots[$name]
        $poses = @(Select-String -Path "$logs/$Pass.txt" -Pattern "CastFrame $name (.+)" | ForEach-Object { $_.Matches[0].Groups[1].Value })
        if ($poses.Count -ne $count) { throw "Expected $count poses for $name" }
        foreach ($i in 0..($count - 1)) {
            if (!(Test-Path ('{0}/{1:D4}.png' -f $folder, $i))) { throw "Missing $name frame $i" }
        }
        $poses | Set-Content "$logs/$name.poses"
        Invoke-Step "Encode$name" (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source @(
            '-nostdin', '-y', '-v', 'error', '-xerror', '-framerate', '30', '-i', "$folder/%04d.png",
            '-c:v', 'libx264', '-crf', '18', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', "$logs/$name.mp4") 15
    }
}
finally { $reservation.Dispose() }