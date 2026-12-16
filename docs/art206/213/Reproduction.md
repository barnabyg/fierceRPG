# Rebuilding the retained assets

[Combined decision](README.md) · 16 December 2026

Started from a clean branch-backed checkout of fcecd24454ae2cfe915f38a51f0f0bc6285c43fb. No copied Content, Saved or build products from the maker worktrees. Shared host tools and caches. Blender 5.2.2 LTS on PATH, UE 5.9, clang-format and the [Windows build tools](../../../README.md#play-on-windows). Use PowerShell 7.4+ at the repository root in a disposable clean checkout. The rebuild writes generated packages. Restore only the regenerated hand dependencies before packaging, as in [#211](../211/README.md).

~~~powershell
$ErrorActionPreference = 'Stop'
. ./Scripts/Scenery.ps1
$dir = (Resolve-Path ./Scripts/Village).Path
foreach ($name in 'First','Again') {
    Invoke-SceneryBuild -Name $name -Dependencies Vault,Camp -Packages 'Village/Fir.uasset','Village/FirMantle.uasset','Village/FirSpire.uasset' -ExportScript "$dir/village.py" -ImportScript "$dir/import_village.py"
    & ./Scripts/Humans/Rebuild.ps1 Bryn Hands
}
$a = (Get-Item Saved/First-*/Saved).FullName
$b = (Get-Item Saved/Again-*/Saved).FullName
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Village/check_grain.py -- $a $b
$hands = (Get-Item Saved/Bryn-*/Saved).FullName
foreach ($folder in $hands) {
    Copy-Item "$folder/Hands/*.png" $folder
    Get-FileHash "$folder/materials.json"
}
Blender -b --factory-startup --python-exit-code 1 -P Scripts/Village/check_grain.py -- $hands
git restore -- Content/Bryn/Hands ':!Content/Bryn/Hands/Hands.uasset'
git status --short
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route
~~~

The two independent build sequences ran concurrently here. Each used two fresh staging projects. All four Unreal imports reported zero errors and warnings. [Surface comparison](../../../Scripts/Village/check_grain.py) matched face multiplicity including material, world corner positions and UVs in 21 village FBXs plus Hands. Needles and all ten generated hand textures matched by bytes. Both hand material manifests gave SHA-256 A956954D6064D9522FB258D7B2AD20605FE46E11D4273E67CC9F9A92CE966424.

| Repeated mesh | Mapped faces | Both imported bounding boxes in cm, min → max |
| --- | ---: | --- |
| Fir | 4,835 | (−253.36, −245.64, −46) → (262.01, 207.54, 1048) |
| FirMantle | 4,823 | (−287.60, −307.63, −46) → (239.05, 300.34, 1048) |
| FirSpire | 4,535 | (−167.62, −202.14, −46) → (176.82, 198.48, 1048) |
| Hands | 5,744 | Skeletal mesh. Check pose in game. |

Only these four tracked packages differed from the checkout at cook. The second imports replace the integrated binaries for this separate test only. The new light comes from [source](../../../Source/HollowVault/VaultVillageArt.cpp). No collision or placement changes. This comparison does not check FBX winding or weights, independently reload Unreal material slots or require identical binary packages. See the [maker weight check](../211/README.md) and [variation checks](../209/README.md).

## Regenerated package

Both packaged routes passed, then Market in the alley and through the shop plus Smithy passed. Compare against the coordinator’s integrated package with the same [walk helper](../../../Scripts/ReviewVault.ps1), Epic settings and fixed 60 Hz. Add -JourneyViews for each, -FirBase on the first Market pass, -BrynViews and -nosound on Smithy. On the other Market pass request the RowPan, FairPan, RidgePan and LoftPan takes with fresh IDs. Keep all HUD and clean stills.

All 53 pose records matched in order. Files for repeated Smithy names retain the last capture. Compare the 76 resulting PNGs at native resolution with FFmpeg’s SSIM filter. 15 Market files matched by bytes. Of those differing, the lowest whole-image scores were 0.9961 for the alley (clean Eaves), 0.9915 at the smithy (Bryn) and 0.9999 for Market (clean Stack). Scores measure similarity, not a pass threshold or proof of exact shading.

Side-by-side checks at Shutters, FirBase and Eaves preserved the taper behind the cottage, vertical bark into the roots, rock bounce and bright edge on the lower needle sheet. The front, side, first dialogue and anvil poses preserved wrist height, thumb separation, the tree beyond the wall, brickwork and tool placement. No obvious drift at those views. No claim for every background site, dynamic fire, every fingertip in motion or exact pixels.
