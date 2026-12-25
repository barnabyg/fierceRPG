#requires -Version 7.2
param(
    [ValidateSet('Play', 'Test', 'Package', 'Verify')] [string]$Action = 'Play',
    [string]$UE = (& "$PSScriptRoot/Get-UnrealRoot.ps1"),
    [string]$Tests = 'HollowVault',
    [string]$CaptureCast,
    [string]$FFmpeg = 'ffmpeg.exe',
    [switch]$CaptureHound,
    [switch]$CaptureRegistry,
    [switch]$CaptureBelfry,
    [switch]$CaptureCrab,
    [switch]$CaptureCistern,
    [switch]$HoundRoom,
    [switch]$CombatRoom,
    [switch]$ArmouryRoom,
    [switch]$ChapelRoom,
    [switch]$CaptureChapel,
    [switch]$CaptureArmoury,
    [switch]$CaptureCombat,
    [switch]$TreasuryRoom,
    [switch]$CaptureTreasury,
    [switch]$ResourceRoom,
    [switch]$CaptureResource,
    [switch]$DialogueRoom,
    [switch]$CaptureDialogue,
    [switch]$CaptureRunaMotion,
    [switch]$CaptureVoice,
    [switch]$TraversalRoom,
    [switch]$OpenVault,
    [switch]$CaptureGuardian,
    [switch]$FrostKeeper,
    [switch]$SurveyBuilds,
    [switch]$CapturePuzzle,
    [switch]$CaptureRoutes,
    [switch]$CaptureCamp,
    [switch]$CaptureInventory,
    [switch]$SampleBook,
    [switch]$CaptureArchitecture,
    [switch]$InteractionRoom,
    [switch]$CaptureInteractions,
    [switch]$ReviewJourney,
    [switch]$JourneyPreview,
    [switch]$ReviewVault,
    [switch]$ReviewAdventure,
    [switch]$Launch,
    [switch]$NewGame,
    [switch]$Trial,
    [switch]$RoughMine,
    [switch]$FromForge,
    [switch]$NoPlay,
    [switch]$CaptureTraversal,
    [switch]$CaptureStory,
    [ValidateSet('720', '1440')] [string]$CaptureTitle,
    [ValidateSet('720', '1440')] [string]$CaptureCreation,
    [ValidateSet('720', '1440')] [string]$CaptureSheet
)
$ErrorActionPreference = 'Stop'
if (@($JourneyPreview, $ReviewJourney, $ReviewVault, $ReviewAdventure, $Launch | Where-Object { $_ }).Count -gt 1) {
    throw 'Choose one of -JourneyPreview, -ReviewJourney, -ReviewVault, -ReviewAdventure or -Launch'
}
if (($JourneyPreview -or $ReviewJourney -or $ReviewVault -or $ReviewAdventure -or $Launch) -and $Action -ne 'Package') {
    throw 'Use review and launch switches with Package'
}
if (($NewGame -or $Trial) -and $Action -ne 'Play') {
    throw 'Use -NewGame and -Trial with Play. Package -Launch always starts a new game.'
}
if (($RoughMine -or $FromForge) -and $Action -ne 'Play') { throw 'Use -RoughMine and -FromForge with Play.' }
if ($ReviewJourney) {
    $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
}
$speakerExchange = $CaptureCast -in 'Speakers', 'Speakers1440'
$subjects = @()
if ($CaptureCast) {
    if ($Action -notin 'Test', 'Package' -or $PSBoundParameters.ContainsKey('Tests')) {
        throw 'Use -CaptureCast with Test or Package. It selects its own scenario.'
    }
    $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
    $cast = @{
        Mara = 'Tollhouse'; Edda = 'Registry'; Tor = 'Ferry'; Oak = 'Gate'; Shop = 'Shop'; Treasury = 'Treasury'
        Seal = 'Puzzle'; Hearth = 'Camp'; Flicker = 'Camp'; Speakers = 'Camp'; Speakers1440 = 'Camp'
        Hound = 'Hound'; Sentinel = 'Sentinel'; Warden = 'RelicBelfry'; Keeper = 'Guardian'
        GuardCues = 'GuardCues'
        Stops = 'SkillStrikes'
        Portcullis = 'Sentinel'
        Crab = 'Crab'; Moth = 'Registry'; Wisp = 'Chapel'; Bar = 'Chapel'; Crossing = 'RelicBelfry'
    }
    if (!$cast.ContainsKey($CaptureCast)) { throw "Choose a cast member from $($cast.Keys -join ', ')" }
    $Tests = "HollowVault.$($cast[$CaptureCast])"
    $subjects = if ($CaptureCast -eq 'Crossing') { 'Keeper', 'Moth', 'Edda', 'Crab', 'Tor', 'Warden' }
    elseif ($CaptureCast -eq 'GuardCues') { 'Snap', 'Dive', 'Pulse' }
    elseif ($CaptureCast -eq 'Stops') {
        'ForcedShield', 'ForcedShieldLate', 'StoppedHound', 'StoppedKeeper', 'StoppedKeeperLate', 'StoppedCrab', 'StoppedCrabLate'
    }
    elseif ($speakerExchange) { 'Bryn', 'Runa' }
    else { $CaptureCast }
}
& "$PSScriptRoot/CheckAssets.ps1"
$root = Split-Path $PSScriptRoot
$project = "$root/HollowVault.uproject"
$engine = "$UE/Engine"
$editor = "$engine/Binaries/Win64/UnrealEditor"
$batch = "$engine/Build/BatchFiles"
$logs = "$root/Saved/Checks"
New-Item -ItemType Directory -Force $logs | Out-Null

. "$PSScriptRoot/Checks.ps1"
# Refuse options that do not go together before anything is built.
Get-PlayOption -NewGame:$NewGame -Trial:$Trial -RoughMine:$RoughMine -FromForge:$FromForge | Out-Null
$reservation = $null
Push-Location $root
try {
    if ($JourneyPreview -or $ReviewJourney -or $ReviewVault -or $ReviewAdventure -or ($PSBoundParameters.Keys -like 'Capture*')) {
        $reservation = Enter-GpuReview
    }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/Portable.ps1" -SourceOnly
    }
    Invoke-Step Build "$batch/Build.bat" @('HollowVaultEditor', 'Win64', 'Development', $project, '-WaitMutex', '-NoHotReloadFromIDE')
    if ($Action -eq 'Verify') {
        Invoke-Step Analysis "$batch/Build.bat" @('HollowVaultEditor', 'Win64', 'Development', $project,
            '-WaitMutex', '-StaticAnalyzer=Default', '-StaticAnalyzerProjectOnly')
    }
    if (@($HoundRoom, $ArmouryRoom, $ChapelRoom, $CombatRoom, $TreasuryRoom, $ResourceRoom, $TraversalRoom, $InteractionRoom, $OpenVault, $DialogueRoom | Where-Object { $_ }).Count -gt 1) { throw "Choose one room" }
    $room = if ($HoundRoom) { '-HoundRoom' } elseif ($ArmouryRoom) { '-ArmouryRoom' } elseif ($ChapelRoom) { '-ChapelRoom' } elseif ($CombatRoom) { '-CombatRoom' } elseif ($TreasuryRoom) { '-TreasuryRoom' } elseif ($ResourceRoom) { '-ResourceRoom' } elseif ($DialogueRoom) { '-DialogueRoom' } elseif ($InteractionRoom) { '-InteractionRoom' } elseif ($TraversalRoom) { '-TraversalRoom' } elseif ($OpenVault) { '-OpenVault' }
    if ($Action -eq 'Play') {
        if ($FrostKeeper) { $room += " -FrostKeeper" }
        if ($SampleBook) { $room += " -SampleBook" }
        Start-Process "$editor.exe" -WorkingDirectory $root -ArgumentList """$project"" -game -windowed $(Get-PlayOption $room -NewGame:$NewGame -Trial:$Trial -RoughMine:$RoughMine -FromForge:$FromForge)"
    }
    # FromTitle = $true opens the title screen, as a player's launch does. The others start in the world.
    $cases = [ordered]@{
        Sentinel     = @{ Fixture = '-ArmouryRoom'; Capture = if ($CaptureArmoury) { '-CaptureArmoury' } }
        Traversal    = @{ Fixture = '-TraversalRoom'; Capture = if ($CaptureTraversal) { '-CaptureTraversal' } }
        Interaction  = @{ Fixture = '-InteractionRoom'; Capture = if ($CaptureInteractions) { '-CaptureInteractions' } }
        Architecture = @{ Fixture = '-OpenVault'; Capture = if ($CaptureArchitecture) { '-CaptureArchitecture' } }
        Gate         = @{  }
        StableIds    = @{  }
        # Each reload must build an untouched world.
        Snapshot     = @{ Fixture = '-NewGame' }
        # The Namesake from its opening status to completion, and an adventure that follows it.
        Objectives   = @{  }
        # Return the Namesake and play on, with a new save and an old one.
        Homecoming   = @{ Fixture = "-SaveSamples=$root/Tests/Saves" }
        # What everyone says after either ending, and the lead west.
        Aftermath    = @{  }
        # Finishing an adventure fills the shelves once, whatever is reloaded.
        Restock      = @{  }
        Autosave     = @{  }
        # The Barrow and a second dungeon in the west.
        Dungeons     = @{  }
        # Quit and start again with the same saves. The scenario reads -Visit= to know which launch it is.
        Relaunch     = @{ Launches = 3; Quits = $true }
        TitleStart   = @{ FromTitle = $true }
        TitleLoad    = @{ FromTitle = $true; Capture = if ($CaptureTitle) { '-CaptureTitle' } }
        TitlePlayed  = @{ FromTitle = $true }
        TitleDelete  = @{ FromTitle = $true }
        TitleSwitch  = @{ FromTitle = $true; Fixture = '-NewGame' }
        ResumeTrade  = @{ Launches = 5 }
        ResumeFerry  = @{ Launches = 7 }
        ResumeRelic  = @{ Launches = 5 }
        ResumeFiles  = @{ Launches = 6 }
        SaveFiles    = @{ Fixture = "-SaveSamples=$root/Tests/Saves" }
        Characters   = @{  }
        SunArch      = @{  }
        Wagon        = @{}
        Market       = @{  }
        # The west gate shut and open, then the road to the mine and back along both edges.
        WestRoad     = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        # The rough layout of the Sealers' Mine. MineShut is the ordinary launch, without it.
        MineShut     = @{  }
        MineRoutes   = @{ Fixture = '-RoughMine' }
        MineFalls    = @{ Fixture = '-RoughMine' }
        MineStory    = @{ Fixture = '-RoughMine' }
        MineFight    = @{ Fixture = '-RoughMine' }
        MineRelaunch = @{ Fixture = '-RoughMine'; Launches = 3 }
        MineDoorway  = @{ Fixture = '-RoughMine -RoughStart=Doors'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        MineForge    = @{ Fixture = '-RoughMine -RoughStart=Forge' }
        Cabinets     = @{  }
        Equipment    = @{  }
        Shop         = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        AnvilTrade   = @{  }
        LeatherGuard = @{  }
        LeatherRetry = @{  }
        LeatherBench = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        AnvilLesson  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Smithy       = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Progression  = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Puzzle       = @{ Capture = if ($CapturePuzzle) { '-CapturePuzzle' } }
        Chapel       = @{ Fixture = '-ChapelRoom'; Capture = if ($CaptureChapel) { '-CaptureChapel' } }
        RouteChapel  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        GuardCues    = @{  }
        Belfry       = @{  }
        RelicBelfry  = @{ Capture = if ($CaptureBelfry) { '-CaptureBelfry' } }
        Registry     = @{ Capture = if ($CaptureRegistry) { '-CaptureRegistry' } }
        Tollhouse    = @{  }
        TradeIron    = @{  }
        TradeReserve = @{  }
        TradeBuy     = @{  }
        TradeSale    = @{  }
        TradeRetry   = @{  }
        TradeCycles  = @{  }
        Crab         = @{ Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        Ferry        = @{ Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        RouteDirect  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        RouteFerry   = @{ Fixture = '-HoundRoom'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Adventure    = @{  }
        Cistern      = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureCistern) { '-CaptureCistern' } }
        Record       = @{  }
        Levels       = @{  }
        Attributes   = @{ Fixture = "-CombatGuide=$root/docs/combat.md" }
        SheetSpend   = @{ Capture = if ($CaptureSheet) { '-CaptureSheet' } }
        SheetLearn   = @{ Capture = if ($CaptureSheet) { '-CaptureSheet' } }
        SheetSix     = @{ Capture = if ($CaptureSheet) { '-CaptureSheet' } }
        SheetKeys    = @{  }
        SheetFight   = @{  }
        BalanceTable = @{ Fixture = "-CombatGuide=$root/docs/combat.md" }
        BalanceRoute = @{ Fixture = if ($SurveyBuilds) { '-SurveyBuilds' } }
        SkillRules   = @{ Fixture = "-CombatGuide=$root/docs/combat.md" }
        SkillFight   = @{  }
        SkillStrikes = @{  }
        CreateName   = @{ FromTitle = $true; Fixture = '-NewGame' }
        CreateWalk   = @{ FromTitle = $true; Fixture = '-NewGame'; Capture = if ($CaptureCreation) { '-CaptureCreation' } }
        # Characters with different gloves, loaded in the same launch and the next.
        CreateGloves = @{ FromTitle = $true; Launches = 2 }
        CreateRoute  = @{ FromTitle = $true; Capture = if ($CaptureCreation) { '-CaptureCreation' } }
        FighterStart = @{ Launches = 2 }
        FighterRoom  = @{ Fixture = '-ResourceRoom' }
        Checkpoints  = @{  }
        Retry        = @{ Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Hound        = @{ Fixture = '-HoundRoom'; Capture = if ($CaptureHound) { '-CaptureHound' } }
        Guardian     = @{ Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Keeper       = @{ Fixture = '-FrostKeeper' }
        Combat       = @{ Fixture = '-CombatRoom'; Capture = if ($CaptureCombat) { '-CaptureCombat' } }
        Timing       = @{ Fixture = '-CombatRoom' }
        GuardEdges   = @{ Fixture = '-CombatRoom' }
        Resource     = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureResource) { '-CaptureResource' } }
        Inventory    = @{ Fixture = '-SampleBook'; Capture = if ($CaptureInventory) { '-CaptureInventory' } }
        Gloves       = @{ Capture = if ($CaptureInventory) { '-CaptureInventory' } }
        PackArt      = @{}
        Dialogue     = @{ Fixture = '-DialogueRoom'; Capture = if ($CaptureDialogue) { '-CaptureDialogue' } }
        Voice        = @{ Fixture = '-DialogueRoom'; Capture = if ($CaptureVoice) { '-CaptureVoice' } }
        Explorer     = @{ Capture = if ($CaptureRunaMotion) { '-CaptureRunaMotion' } elseif ($CaptureDialogue) { '-CaptureDialogue' } }
        Stores       = @{  }
        Camp         = @{ Capture = if ($CaptureCamp) { '-CaptureCamp' } elseif ($CaptureDialogue) { '-ReviewViews' } }
        WellChoice   = @{ Fixture = '-TreasuryRoom'; Capture = if ($CaptureTreasury) { '-CaptureTreasury' } }
        Treasury     = @{ Fixture = '-TreasuryRoom'; Capture = if ($CaptureTreasury) { '-CaptureTreasury' } }
    }
    # Blind readers use this long walk. Its rooms and lines are already covered by the shorter scenarios.
    if ($CaptureStory) { $cases.Story = @{ Capture = '-CaptureStory' } }
    function Test-Game($exe, $prefix, $scenario, $packaged) {
        $name = if ($packaged) { "Packaged$scenario" } else { "Tests$scenario" }
        $filter = "HollowVault.$scenario"
        $options = @(Get-ScenarioOption $cases[$scenario])
        $capture = $cases[$scenario].Capture
        $report = "$logs/$([guid]::NewGuid())"
        $render = if ($CaptureCast) {
            $takes = @{}
            foreach ($subject in $subjects) {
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
            $size = if ($scenario -in 'Inventory', 'Gloves', 'Cistern', 'Hound' -or '1440' -in $CaptureTitle, $CaptureCreation, $CaptureSheet) { '-ForceRes', '-ResX=2560', '-ResY=1440' } else { '-ResX=1280', '-ResY=720' }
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
        $launches = $cases[$scenario].Launches ?? 1
        foreach ($launch in 1..$launches) {
            $suffix = if ($launches -gt 1) { "-$launch" } else { '' }
            $log = "$name$suffix"
            $visit = if ($launches -gt 1) { @("-Visit=$launch") } else { @() }
            # -TestExit ends the process before the world closes. These scenarios quit by themselves instead.
            $exit = if (!$cases[$scenario].Quits) { @('-TestExit=Automation Test Queue Empty') } else { @() }
            # Cooked builds omit the editor HTML report template. Require the named success event there.
            $export = if (!$packaged) { @("-ReportExportPath=$report$suffix") }
            Invoke-Step $log $exe ($prefix + $export + "-SaveDir=$report-saves" + $visit + $render + $options + $timing + @('-game', '-unattended', '-nosplash',
                    '-stdout', '-FullStdOutLogOutput', "-ExecCmds=${quality}Automation SetFilter Product;RunTests $filter") + $exit) 30
            if ($packaged) {
                if (!(Select-String -Quiet -Path "$logs/$log.txt" -SimpleMatch "Result={Success} Name={$scenario} Path={$filter}")) {
                    throw "Packaged $scenario did not pass. See $logs/$log.txt"
                }
            }
            else {
                $result = Get-Content "$report$suffix/index.json" -Raw | ConvertFrom-Json
                if (!$result.succeeded -or $result.failed -or $result.notRun -or $result.succeededWithWarnings) {
                    throw "Incomplete or failed automation. See $report$suffix/index.json"
                }
                Write-Output "$($result.succeeded) tests passed"
            }
        }
        foreach ($subject in $subjects) {
            $base = if ($packaged) { "$root/Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows" } else { "$root/Saved/Screenshots/WindowsEditor" }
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
    }
    $scenarios = $cases.Keys | Where-Object { "HollowVault.$_".StartsWith($Tests, [StringComparison]::OrdinalIgnoreCase) }
    if (!$scenarios) { throw "Unknown automation filter $Tests" }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/TestChecks.ps1"
    }
    if ($Action -in 'Package', 'Verify') {
        # Keep Zen alive between short-lived editor, cook and staging processes.
        Invoke-Step ZenLaunch "$engine/Binaries/Win64/ZenLaunch.exe" @($project, "-SponsorProcessID=$PID")
    }
    if ($Action -in 'Test', 'Verify') {
        Invoke-ScenarioSuite -Names $scenarios -Run { param($scenario) Test-Game -Exe "$editor-Cmd.exe" -Prefix @($project) -Scenario $scenario -Packaged $false }
    }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/Scan.ps1"
    }
    if ($Action -in 'Package', 'Verify') {
        # UAT puts -UbtArgs inside a target, where the process-wide UBT mutex ignores -WaitMutex.
        Invoke-Step BuildGame "$batch/Build.bat" @('HollowVault', 'Win64', 'Development', $project, '-WaitMutex')
        Invoke-Step Package "$batch/RunUAT.bat" @('BuildCookRun', '-WaitForUATMutex', "-project=$project", '-noP4', '-platform=Win64',
            '-clientconfig=Development', '-skipbuild', '-cook', '-stage', '-pak', '-archive', "-archivedirectory=$root/Saved/Package",
            '-unattended', '-utf8output') 180
        if (!(Test-Path 'Saved/Package/Windows/HollowVault.exe')) { throw 'Windows executable missing' }
        Invoke-ScenarioSuite -Names $scenarios -Run {
            param($scenario)
            Test-Game -Exe "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe" -Prefix @() -Scenario $scenario -Packaged $true
        }
    }
    if ($Launch) {
        Start-Process "$root/Saved/Package/Windows/HollowVault.exe" -WorkingDirectory $root -ArgumentList "-windowed -ResX=1280 -ResY=720 $(Get-PlayOption $room -NewGame)"
    }
    if ($JourneyPreview -or $ReviewJourney -or $ReviewVault -or $ReviewAdventure) {
        & "$PSScriptRoot/ReviewVault.ps1" -NoPlay:$NoPlay
    }
}
finally {
    if ($reservation) { $reservation.Dispose() }
    Pop-Location
}
