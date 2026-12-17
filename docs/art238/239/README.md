# Iron ingot · UI-04

[Issue 239](https://github.com/barnabyg/fierceRPG/issues/239) · Codex · 17 December 2026 · [register](../../asset-register.md)

## Before editing

New portrait for the lesson purchase and every pack selection of IronIngot. Importance 2, priority 6, Q0 for the missing dedicated image, target Q3. Start from dc42075 and [the previous pack review](../../art165/188/README.md). The player needs to recognise heavy iron stock before forging the sword. Keep Bryn’s clipped corners, flared foot and polished rim. Hold back the transition to the finished sword for integration.

At 1280 × 720 inspect the compass at 263 and 239 px, the nearest permitted views. Check both again with the bar, then the full panel at 2560 × 1440. Require independent recognition, no clipped edges or stale art, unchanged value, quantity, guidance, layout and sibling assets and p95 ≤ 16.67 ms. No world placement, collision or mesh assignment. Use the existing 512 px transparent pipeline, original procedural art and no purchases.

## Effort

08:47 GMT · Record opened, baseline and source inspection started.

[Prior packaged compass](../../art165/188/LeatherPack.png) inspected as a proxy. The gold radial lines fill the panel but convey no material or ownership. Use [Koodak’s tapered mould](https://koodak.com.au/products/ingot-mold-open) for the release slope and [Bryn’s stock](../../../Scripts/Village/smithy.py) for proportions. Use the [Skyrim smelter screen](https://store.donanimhaber.com/8e/19/9e/8e199ecba6af8abb82bdfa13faf3c529.png) for separation of a single metal ingredient from a dark ground beside weight and value. Only the indexed image description was available for that comparison. No third-party files or generated concepts.
08:50 GMT · Inspected the packaged Before/Normal and Before/Compact PackIronIngot.png at 1280 × 720. Both display the same gold compass above Curios, 2 marks each. Level 2 shrinks the panel for the level-up strip. The capture fixture supplies one ingot among 14 items.

## Source trials

1. The original renderer fell through to FieldBook with `--ingot`. Added an optional model builder and used the existing studio. The clipped corners and punched star read well. Broad mottling made the sides cloudy.
2. Finer scale and stronger relief separated the planes but the crown looked pitted.
3. Reduced the bump distance from 1.9 to 0.85 mm and turned the end towards camera. Retained this trial for the wider end, bright narrow bevel and softer crown.

## Rebuild

PowerShell 7 at the repository root with Blender 5.2.2 on PATH and UE 5.9 installed as in the [Windows setup](../../../README.md#play-on-windows). The [model](../../../Scripts/PortraitIngot.py) uses metres, origin under the centre, X along the bar and Z up. The foot spans 47 × 15.6 cm and the top sits 11 cm above it. Noise uses object coordinates and needs no UVs or random seed. The [renderer](../../../Scripts/PackPortraits.py) controls the view and roll. Existing FBX portraits keep their original path.

```powershell
$ErrorActionPreference = 'Stop'
New-Item -ItemType Directory Saved -Force | Out-Null
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Ingot (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--ingot') 10
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Ingot -Packages 'Supplies/PortraitIronIngot.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-IngotAssets' -Prepare { param($logs) Copy-Item Saved/PortraitIronIngot.png $logs }
```

Keep only the imported `Content/Supplies/PortraitIronIngot.uasset` with its [item assignment](../../../Config/DefaultGame.ini). The intermediate PNG and isolated import projects stay in Saved. Codex repeated the render and import. Two 512 × 512 renders differed only in date and render timing metadata. Decoded BGRA SHA-256 was `785695E84A3D99E6DF3D621DA8BE68317101411236A4D1E2A704FD5EB330BDC2`. Two fresh stages with the same PNG produced 184729-byte packages. Differences included stage paths and identifiers in the header, with all bytes from offset 10757 identical. No other supply package changed. Ruff formatting, lint and mypy passed on the three Python sources.

## Play and disposition

From the same root with the Windows prerequisites, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Smithy -Launch
```

At the [smithy](../../smithy.md), press E at Bryn, choose **Teach me** and buy one ingot at **Materials** for 2 marks. Tab should show 8 marks and one heavy iron bar. Cancel the recipe at the anvil and confirm the bar remains. Forge the sword with E. Reopen Tab and expect the equipped sword, no ingot and no lingering bar image.

Candidate only. The batch review covers packaged comparisons, blind identification, motion and performance. No human play or final grade claimed here. Estimated 6 agent minutes through handoff including 1 minute of surface rework and 1 minute of shared renderer setup. Roughly 35 seconds of machine rendering and import included. £0 purchases, no new licences. Service charges unknown.
