#requires -Version 7.2
# Run after packaging. Send makers only the relevant files from Maker.
param(
    [ValidateSet('All', 'Road', 'Market', 'Camp')] [string]$Group = 'All',
    [string]$FFmpeg = 'ffmpeg.exe',
    [switch]$ValidateOnly
)
$groups = [ordered]@{
    Road   = 'WagonRun WagonWheel WagonBack LogsRun LogsWheel LogsBack Seat SeatBack'
    Market = 'Rim Windlass WellBack Wares WaresLamp WaresBack Greens GreensLamp GreensBack'
    Camp   = 'SquareRing SquareBack LoosePail BenchLight WaresLight GreensLight GateNorth GateSouth Landing StepsLight Bank Ring RingBack Stores StoresBack CrateLight EntryLight ExitLight Moss MossBack Edge FarEdge TollLight ArmouryLight'
}
& "$PSScriptRoot/ReviewShots.ps1" -Route Wayside -Groups $groups -Group $Group -FFmpeg $FFmpeg -ValidateOnly:$ValidateOnly
