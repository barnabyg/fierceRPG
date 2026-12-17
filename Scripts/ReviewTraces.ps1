#requires -Version 7.2
param(
    [ValidateSet('All', 'A', 'B')] [string]$Group = 'All',
    [string[]]$Take,
    [string]$FFmpeg = 'ffmpeg.exe',
    [switch]$ValidateOnly
)
$groups = [ordered]@{
    A = 'Runner RunnerBack Bedroll BedrollBack Smithy SmithyBack ForgeBody ForgeBodyBack Soot CeilingSoot SootBack FlueSoot Seep SeepBack Runoff'
    B = 'WallRoots StairRoots RootsBack Fracture FractureBack Gap GapBack Wear WearBack DeskWear FlagsWear Scale ScaleBack LockScale HullScale'
}
& "$PSScriptRoot/ReviewShots.ps1" -Route Traces -Groups $groups -Group $Group -Take $Take -FFmpeg $FFmpeg -ValidateOnly:$ValidateOnly
