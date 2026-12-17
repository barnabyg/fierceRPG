# Reproducing the ten trials · #236

[Decisions](README.md) · [Matched views](Comparisons.md) · [Performance](Timing.md)

Use clean Windows checkouts with [Unreal 5.9 and the project tools](../../../README.md#play-on-windows), PowerShell 7.4 and Blender 5.2.2 on PATH. Run each maker’s PowerShell block from the repository root in a fresh session. Follow the linked record for unit conventions, seeds, staging paths, bounds and comparison hashes. Preserve outputs outside the next staging directory before repeating.

| Recipe | Keep under Content | Control on related output |
| --- | --- | --- |
| [Steps](../226/README.md#rebuild) | Village/Steps | 20 village siblings matched base positions and UVs |
| [Smoke](../227/README.md#rebuild) | Village/M_Smoke | Material alone, exact LF shader in both imports |
| [Billet](../228/README.md#reproduction) | Camp/Billet, Camp/M_pine_bark | Isolated, existing textures |
| [Bell](../229/README.md#rebuild) | Cistern/FoundersBell | Isolated, full recipe preserves UV sequence |
| [Memorials](../230/README.md#reproduce) | Supplies/NamesBridge | 66,546 faces outside the revised cap bands matched including UVs |
| [Grille](../231/README.md#rebuild) | Armoury/RackGrille | Guides matched by position and faces with UVs, two WAVs byte-identical |
| [Shrine](../232/README.md#rebuild) | Supplies/ApseRoots | Isolated, audio skipped |
| [Niches](../233/README.md#rebuild) | Registry/TabletNiche and suffixes 1–3 | Sheave and wingbeat omitted |
| [Cleat](../234/README.md#rebuild) | Supplies/FerryFitting | Five supply meshes and dagger geometries matched available attributes, colours unverified |
| [Repairs](../235/README.md#rebuild) | Supplies/StandardClasp | Isolated, original standard untouched |

## Combined check

Compare the 14 retained packages with `git diff --name-only d424d5c -- Content`. In a separate checkout substitute only alternate imports at the same paths. From each repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route
```

The alternate Win64 Development cook used 3ac8e81 plus 14 isolated repeat imports. Both routes passed. These were second outputs from the makers on the same host. Independent regeneration of all sources and complete sibling exports remains unverified. Candidate 3a08046 corrects bridge generator typing and the Blender math import after that cook.

The makers observed package hash changes even when geometry repeated. Temporary FBX paths change and triangle order can vary. Compare by material and triangle corners with corresponding UVs, preserving winding when rotating indices. The smoke packages differed in 191 bytes concentrated in header and identifier fields, consistent with regenerated IDs. These checks do not explain every changed byte. Compare rendered controls as well as source geometry.

## Rendered comparison

The first alternate package repeated Journey, Market, Vault and Deep. Of [138 matched stills](Parity.csv), 28 matched byte for byte. The minimum FFmpeg PSNR was 50.919 dB at Stern. All 1,590 logged camera poses matched across [17 takes](Motion.csv). Mean PSNR by clip on raw RGBA frames ranged from 38.335 to 76.371 dB. The lowest individual value was 33.77 dB at CampWood frame 20. The flame differs slightly there. The logs stay in place. The fitting also showed no visible shift in the compared views. Pixel differences remain partly unexplained. Whole-frame scores can hide a local change.

## Revised package

The retained package was cooked from 837bbc2. The five review commits through a7c1766 leave Source and Content identical. They include an explicit niche-only import and a shared finish binder. A stale audio file was deliberately present during the partial import test. The partial path produced four meshes and the full path produced those plus the sheave and sound. Bell and clasp reimports kept their finish assignments and bounds.

For the second cook substitute the second makers’ imports of Steps, NamesBridge and all four TabletNiche meshes in the alternate checkout above. The other eight alternate packages remain in place. Both packages passed RouteDirect and RouteChapel. We repeated Journey, Market, Vault, Deep and the 17 clips on the retained package. The duplicate cook repeated the 27 Deep and 15 detail stills. [Five of the 42 PNGs](Revision.csv) were identical including both stair details. Lowest PSNR was 55.47 dB by the cistern fitting. The two plaque angles and near tablet exceeded 76 dB. No material or geometry shift was apparent. These tests do not establish byte-for-byte reproducibility across hosts.

All logged poses in Deep, the detail views, Market and the 1,590 clip frames matched the original. Six Journey poses had small differences after walking on the new stairs. The largest eye height difference was 3.58 mm at Climb. Maximum pitch difference was under 0.02°. Treat those views as near matches. The two fixed stair cameras bypass player movement and match exactly. The same exposure settings were used throughout. The ordinary Vault review lacks equivalent pose logs.

## Capture controls

Use unchanged d424d5c art and the combined candidate with matched packaged Journey, Market, Vault and Deep views. Supplement the control with the [15 fixed-step Deep detail views](../../../Source/HollowVault/DeepReviewTest.cpp) from e1960d3, which includes the [extended Market chimney take](../../../Source/HollowVault/MarketTest.cpp) from ee87bd3 (#227). Use `-DeepDetails` and `-Chimneys` on their respective review runs. Keep capture off during [timing](Timing.md).

To repeat the extra views after packaging, use the following in each checkout. Save the PNGs from `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows` and the matching log set before another take. The normal [Deep survey](../../../Scripts/ReviewDeep.ps1) expects 27 views, so run the 15 separately. The camera moves while the player remains at the start. Check live triggers independently.

```powershell
$ErrorActionPreference = 'Stop'
$root = $PWD.Path
$logs = "$root/Saved/Checks/Details-$([guid]::NewGuid())"
New-Item -ItemType Directory $logs -Force | Out-Null
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$reservation = Enter-GpuReview
try {
    $fixed = @('-UseFixedTimeStep', '-FPS=60')
    Invoke-Walk Details DeepReview ($fixed + @('-nosound', '-DeepDetails', '-DeepStills'))
    $poses = @(Select-String -Path "$logs/Details.txt" -Pattern 'DeepPose (\w+)' |
        ForEach-Object { $_.Matches[0].Groups[1].Value })
    if ($poses.Count -ne 15) { throw 'Incomplete details' }
    $takes = foreach ($pose in $poses) { "-Cast$pose=$([guid]::NewGuid())" }
    Invoke-Walk DetailsMotion DeepReview ($fixed + @('-nosound', '-DeepDetails') + $takes)
    Invoke-Walk Chimneys Market ($fixed + @('-JourneyViews', '-Chimneys', "-CastSmoke=$([guid]::NewGuid())"))
}
finally { $reservation.Dispose() }
```
