#requires -Version 7.2
param(
    [ValidateSet('Play', 'Test', 'Package', 'Verify')] [string]$Action = 'Play',
    [string]$UE = (& "$PSScriptRoot/Get-UnrealRoot.ps1"),
    # One or more prefixes, separated by commas.
    [string[]]$Tests = 'HollowVault',
    # Scenarios to run at once. Captures always run one at a time.
    [ValidateRange(1, 32)] [int]$Workers = 6,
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
    [switch]$Mine,
    [switch]$FromForge,
    [switch]$House,
    [switch]$FromShop,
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
if (($Mine -or $FromForge -or $House -or $FromShop) -and $Action -ne 'Play') {
    throw 'Use -Mine, -FromForge, -House and -FromShop with Play.'
}
if ($ReviewJourney) {
    $FFmpeg = (Get-Command $FFmpeg -CommandType Application | Select-Object -First 1).Source
}
# pwsh -File passes a list as one string.
$Tests = @($Tests -split ',' | ForEach-Object Trim | Where-Object { $_ })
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
    elseif ($CaptureCast -in 'Speakers', 'Speakers1440') { 'Bryn', 'Runa' }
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
Get-PlayOption -NewGame:$NewGame -Trial:$Trial -Mine:$Mine -FromForge:$FromForge -House:$House -FromShop:$FromShop | Out-Null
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
        Start-Process "$editor.exe" -WorkingDirectory $root -ArgumentList """$project"" -game -windowed $(Get-PlayOption $room -NewGame:$NewGame -Trial:$Trial -Mine:$Mine -FromForge:$FromForge -House:$House -FromShop:$FromShop)"
    }
    # Long marks the slowest, which start first. Alone keeps the others from running beside it.
    # Verify repeats those marked Editor in the editor. It runs every scenario in the packaged game.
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
        # Halvar's food, drink and mail, bought and used.
        ShopGoods    = @{  }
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
        ResumeTrade  = @{ Long = $true; Launches = 5 }
        ResumeFerry  = @{ Long = $true; Launches = 7 }
        ResumeRelic  = @{ Long = $true; Launches = 5 }
        ResumeFiles  = @{ Long = $true; Launches = 6 }
        SaveFiles    = @{ Editor = $true; Fixture = "-SaveSamples=$root/Tests/Saves" }
        # It times how long a busy save folder holds up the list.
        Characters   = @{ Alone = $true }
        SunArch      = @{  }
        Wagon        = @{}
        Market       = @{  }
        # The west gate shut and open, then the road to the mine and back along both edges.
        WestRoad     = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        # The Sealers' Mine. Most start with a character who is ready for it. MineShut is the ordinary launch.
        MineShut     = @{  }
        MineRoutes   = @{ Long = $true; Fixture = '-Mine' }
        MineFalls    = @{ Long = $true; Fixture = '-Mine' }
        MineStory    = @{ Fixture = '-Mine' }
        MineFight    = @{ Fixture = '-Mine' }
        Delver       = @{ Long = $true; Fixture = '-Mine'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        PitOx        = @{ Long = $true; Fixture = '-Mine'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Hakon        = @{ Long = $true; Fixture = '-Mine'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        MineRelaunch = @{ Fixture = '-Mine'; Launches = 3 }
        MineDoorway  = @{ Fixture = '-Mine -MineStart=Doors'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        MineForge    = @{ Fixture = '-Mine -MineStart=Forge' }
        MineRewards  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        # Orm's House. Most start with a character who has finished the mine.
        HouseDoorway = @{ Fixture = '-House -HouseStart=Door'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        HouseShop    = @{ Fixture = '-House -HouseStart=Shop' }
        HouseRoutes  = @{ Long = $true; Fixture = '-House' }
        HouseStory   = @{ Fixture = '-House' }
        HouseLight   = @{ Fixture = '-House'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        HouseFight   = @{ Long = $true; Fixture = '-House' }
        HouseReturn  = @{ Fixture = '-House'; Launches = 3 }
        # One new character through the Barrow, Hollowmere and the mine, with a launch in each.
        JourneyRead  = @{ Long = $true; FromTitle = $true; Launches = 6 }
        JourneyBurn  = @{ Long = $true; FromTitle = $true; Launches = 6 }
        Cabinets     = @{  }
        Equipment    = @{  }
        Shop         = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        AnvilTrade   = @{  }
        LeatherGuard = @{ Long = $true }
        LeatherRetry = @{ Long = $true }
        LeatherBench = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        AnvilLesson  = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Smithy       = @{ Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Progression  = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Puzzle       = @{ Capture = if ($CapturePuzzle) { '-CapturePuzzle' } }
        Chapel       = @{ Fixture = '-ChapelRoom'; Capture = if ($CaptureChapel) { '-CaptureChapel' } }
        RouteChapel  = @{ Long = $true; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        GuardCues    = @{ Long = $true }
        Belfry       = @{ Long = $true }
        RelicBelfry  = @{ Long = $true; Capture = if ($CaptureBelfry) { '-CaptureBelfry' } }
        Registry     = @{ Long = $true; Capture = if ($CaptureRegistry) { '-CaptureRegistry' } }
        Tollhouse    = @{  }
        TradeIron    = @{  }
        TradeReserve = @{  }
        TradeBuy     = @{  }
        TradeSale    = @{ Long = $true }
        TradeRetry   = @{ Long = $true }
        TradeCycles  = @{  }
        Crab         = @{ Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        Ferry        = @{ Long = $true; Capture = if ($CaptureCrab) { '-CaptureCrab' } }
        RouteDirect  = @{ Long = $true; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        RouteFerry   = @{ Fixture = '-HoundRoom'; Capture = if ($CaptureRoutes) { '-CaptureRoutes' } }
        Adventure    = @{ Long = $true }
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
        BalanceRoute = @{ Long = $true; Fixture = if ($SurveyBuilds) { '-SurveyBuilds' } }
        SkillRules   = @{ Fixture = "-CombatGuide=$root/docs/combat.md" }
        SkillFight   = @{  }
        SkillStrikes = @{  }
        CreateName   = @{ FromTitle = $true; Fixture = '-NewGame' }
        CreateWalk   = @{ FromTitle = $true; Fixture = '-NewGame'; Capture = if ($CaptureCreation) { '-CaptureCreation' } }
        # Characters with different gloves, loaded in the same launch and the next.
        CreateGloves = @{ FromTitle = $true; Launches = 2 }
        CreateRoute  = @{ Editor = $true; FromTitle = $true; Capture = if ($CaptureCreation) { '-CaptureCreation' } }
        FighterStart = @{ Launches = 2 }
        FighterRoom  = @{ Fixture = '-ResourceRoom' }
        Checkpoints  = @{ Long = $true }
        Hound        = @{ Fixture = '-HoundRoom'; Capture = if ($CaptureHound) { '-CaptureHound' } }
        Guardian     = @{ Long = $true; Capture = if ($CaptureGuardian) { '-CaptureGuardian' } }
        Keeper       = @{ Long = $true; Fixture = '-FrostKeeper' }
        Combat       = @{ Fixture = '-CombatRoom'; Capture = if ($CaptureCombat) { '-CaptureCombat' } }
        Timing       = @{ Fixture = '-CombatRoom' }
        GuardEdges   = @{ Fixture = '-CombatRoom' }
        Resource     = @{ Fixture = '-ResourceRoom'; Capture = if ($CaptureResource) { '-CaptureResource' } }
        Inventory    = @{ Fixture = '-SampleBook'; Capture = if ($CaptureInventory) { '-CaptureInventory' } }
        Gloves       = @{ Capture = if ($CaptureInventory) { '-CaptureInventory' } }
        PackArt      = @{}
        # The mouse works on what the HUD has drawn, so this always renders. It also photographs every page.
        Menus        = @{ Alone = $true; Capture = '-CaptureMenus' }
        Dialogue     = @{ Fixture = '-DialogueRoom'; Capture = if ($CaptureDialogue) { '-CaptureDialogue' } }
        Voice        = @{ Editor = $true; Fixture = '-DialogueRoom'; Capture = if ($CaptureVoice) { '-CaptureVoice' } }
        Explorer     = @{ Capture = if ($CaptureRunaMotion) { '-CaptureRunaMotion' } elseif ($CaptureDialogue) { '-CaptureDialogue' } }
        Stores       = @{  }
        Camp         = @{ Editor = $true; Capture = if ($CaptureCamp) { '-CaptureCamp' } elseif ($CaptureDialogue) { '-ReviewViews' } }
        WellChoice   = @{ Fixture = '-TreasuryRoom'; Capture = if ($CaptureTreasury) { '-CaptureTreasury' } }
        Treasury     = @{ Fixture = '-TreasuryRoom'; Capture = if ($CaptureTreasury) { '-CaptureTreasury' } }
    }
    # Blind readers use this long walk. Its rooms and lines are already covered by the shorter scenarios.
    if ($CaptureStory) { $cases.Story = @{ Capture = '-CaptureStory' } }
    foreach ($prefix in $Tests) {
        if (!($cases.Keys | Where-Object { "HollowVault.$_" -like "$prefix*" })) { throw "Unknown automation filter $prefix" }
    }
    $scenarios = $cases.Keys | Where-Object { $name = "HollowVault.$_"; $Tests | Where-Object { $name -like "$_*" } }
    # Captures share the graphics card and the screenshot folder.
    if ($PSBoundParameters.Keys -like 'Capture*') { $Workers = 1 }
    function Get-ScenarioJob([string[]]$Names, [switch]$Packaged) {
        foreach ($scenario in $Names) {
            $case = $cases[$scenario]
            @{
                Name     = $Packaged ? "Packaged$scenario" : "Tests$scenario"
                Long     = $case.Long
                Alone    = $case.Alone
                Settings = @{
                    Scenario    = $scenario
                    Case        = $case
                    Exe         = $Packaged ? "$root/Saved/Package/Windows/HollowVault/Binaries/Win64/HollowVault.exe" : "$editor-Cmd.exe"
                    Prefix      = $Packaged ? @() : @($project)
                    Packaged    = $Packaged
                    CaptureCast = $CaptureCast
                    Subjects    = $subjects
                    FFmpeg      = $FFmpeg
                    Large       = '1440' -in $CaptureTitle, $CaptureCreation, $CaptureSheet
                }
            }
        }
    }
    if ($Action -eq 'Verify') {
        & "$PSScriptRoot/TestChecks.ps1"
        & "$PSScriptRoot/Scan.ps1"
    }
    $jobs = @()
    if ($Action -ne 'Play') {
        # Keep Zen alive between short-lived editor, cook and staging processes. Editors that start together share it.
        Invoke-Step ZenLaunch "$engine/Binaries/Win64/ZenLaunch.exe" @($project, "-SponsorProcessID=$PID")
    }
    if ($Action -eq 'Test') { $jobs += @(Get-ScenarioJob $scenarios) }
    if ($Action -eq 'Verify') { $jobs += @(Get-ScenarioJob ($scenarios | Where-Object { $cases[$_].Editor })) }
    if ($Action -in 'Package', 'Verify') {
        # UAT puts -UbtArgs inside a target, where the process-wide UBT mutex ignores -WaitMutex.
        Invoke-Step BuildGame "$batch/Build.bat" @('HollowVault', 'Win64', 'Development', $project, '-WaitMutex')
        Invoke-Step Package "$batch/RunUAT.bat" @('BuildCookRun', '-WaitForUATMutex', "-project=$project", '-noP4', '-platform=Win64',
            '-clientconfig=Development', '-skipbuild', '-cook', '-stage', '-pak', '-archive', "-archivedirectory=$root/Saved/Package",
            '-unattended', '-utf8output') 180
        if (!(Test-Path 'Saved/Package/Windows/HollowVault.exe')) { throw 'Windows executable missing' }
        $jobs += @(Get-ScenarioJob $scenarios -Packaged)
    }
    if ($jobs) { Invoke-ScenarioSuite -Jobs $jobs -Script "$PSScriptRoot/Scenario.ps1" -Workers $Workers }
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
