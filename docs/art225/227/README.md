# VIL-16 · Chimney smoke · #227

Codex, 17 December 2026. First dedicated pass, [register](../../asset-register.md) I2 Q2 provisional → Q3, score 2 P4. Start 06:05 UTC with d424d5c. The [previous drift](../../art165/172/Drift.mp4) loses the second plume among the trees. Use the [Medieval Dynasty village comparison](../../art165/references.md) for daylight separation of roofs and foliage. No equivalent professional smoke sequence verified. Adapt the original project shader for £0. Keep its colour, time input and warm light. No external art, purchases, subscriptions or new licence obligations.

## Control and trial

In the fresh packaged #225 control (Windows Development, D3D12 Epic, 2560 × 1440 at 100%, TAA, fixed 60 Hz), Market HighRoof shows a thread just left of the ridge above Provisions. FarRoof is mostly trees and Loft cuts the tail off. Journey Square shows a faint haze above the hearth. Smithy crops the outlet. Judge the close chimney from the cart with the camera tilted up. Reserve the return pan for review.

[Placements](../../../Source/HollowVault/VaultVillageArt.cpp) keep two unlit, non-colliding cards at 23° and 113°. Each pair rises 465 cm at Cottage, Manor, ShutterHouse, SmokeHouse, HighCroft, RidgeHall and PottersHall, from the rotated chimney offset (−166, 117) cm. Check the same material at the smithy (276 cm) and square hearth (249 cm). No mesh, UV, pivot, collision, route, light or tree changes.

| Attempt | Prediction | Observed | Decision |
| --- | --- | --- | --- |
| 1 · shared projected drift | A denser narrow core should meet the pot. Project one wind direction across both cards, fading the edge-on card. Broader gusts should dissolve above the roof without a double plume. | DXC compiled the pixel function at SM6.0 with warnings as errors. Unreal imported only the smoke material. | Candidate pending matched packaged views. Check for clipped shoulders as cards turn, conspicuous synchrony, obscured firewood and landmarks. |

## Rebuild

PowerShell 7.4 and Unreal 5.9 from the repository root. This extracts the existing setup and material block from [the village importer](../../../Scripts/Village/import_village.py) in Saved. No Blender run or neighbouring exports. The [shader](../../../Scripts/Village/Smoke.ush) uses normalised UVs, no seed, 0.11 heights per second and a gust period near eight seconds. Keep only Content/Village/M_Smoke.uasset (/Game/Village/M_Smoke).

```powershell
$ErrorActionPreference = 'Stop'
. ./Scripts/Scenery.ps1
$stageDir = "$PWD/Saved/SmokeRecipe"
New-Item -ItemType Directory "$stageDir/Village" -Force | Out-Null
Copy-Item Scripts/VaultFinishes.py,Scripts/VaultFbx.py $stageDir
Copy-Item Scripts/Village/Smoke.ush "$stageDir/Village"
$source = Get-Content Scripts/Village/import_village.py -Raw
$setup = $source.Substring(0, $source.IndexOf('for label, source, brightness'))
$smoke = $source.Substring($source.IndexOf('mat = materials["Smoke"]'))
$script = "$stageDir/Village/ImportSmoke.py"
($setup + $smoke.Substring(0, $smoke.IndexOf('for label in ("Moss"'))) | Set-Content $script
Invoke-SceneryBuild -Name Smoke -Packages Village/M_Smoke.uasset -ImportScript $script -Minutes 15
```

The first import had a CRLF terminator. Normalised to LF and repeated twice in fresh staging projects. Both 8,339-byte packages contained the exact LF source. The 191 differing bytes cluster in the package hash and identifier fields (20-byte header, two 32-character strings, seven 16-byte blocks). Consistent with Unreal regenerating GUIDs. No claim of binary identity, independent reproduction or rendered equivalence.

## Play and decision

With the [Windows prerequisites](../../../README.md), run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.SunArch -Launch
```

Stand by the log cart. Look up at Manor for ten seconds, sweep right past the firs to SmokeHouse, then turn back. Approach the closest visible chimney and watch for a detached base or sudden line. Return past the fire and smithy. Expect gradual drift against sky and trees, readable roofs, open paths and clear prompts.

For automation use the [existing Market capture](../../art165/172/README.md#reproduce-the-visit) with `-Chimneys` and a new CastSmoke GUID. [The extended take](../../../Source/HollowVault/MarketTest.cpp) holds ten seconds, pans each way for four seconds, then settles. The old four-second take misses a full rise. Ordinary Market and its measured segments stay unchanged.

Q2 provisional held pending #225 integration. Packaged candidate, blind grading, manual play, combined Hearth regression and three runs at p95 ≤ 16.67 ms per segment remain unverified here. No human play by the maker. Estimated agent effort in minutes from 06:05 UTC, review 1, capture support 2, shader and validation 1.5, import correction 0.5, documentation 1. Machine import time roughly 30 seconds. Shared packaging, review and timings tracked separately. Service charges unknown.
