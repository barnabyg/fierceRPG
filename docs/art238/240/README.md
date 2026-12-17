# Cut leather · UI-05

[Issue 240](https://github.com/barnabyg/fierceRPG/issues/240) · Codex · 17 December 2026 · [Register](../../asset-register.md)

## Before production

08:55 GMT. Importance 2, priority 6. Q0 for absent image, target Q3. Inspected the original packaged Batch238 Before Normal and Compact PackLeather.png at 1280 × 720. Both views show the compass above Curios for one piece at 3 marks. The 239 px version with the level strip offers even less room than the 263 px panel. Retain both sizes and inspect 1440p too. Reserve the two-piece stack to completed suit transition for integration.

Show the same raw material in every pack selection. Aim for the dark supple grain and contrasting buff underside described for [Weaver’s buffalo hide](https://www.weaverleathersupply.com/products/water-buffalo-leather-crazy-horse). Use the single scrap motif of [WoW Classic Light Leather](https://www.wowhead.com/classic/spell=2881/light-leather) as a compact crafting comparator (indexed icon identity only). Show one loose fold and an irregular lobed outline without seams. Match the [pack](../../art165/188/README.md) studio lighting, transparent edges and framing. No new world assets, layout or economy changes. Use original procedural geometry, no generated concepts or third-party assets.

## Trials and reproduction

The renderer initially attempted FieldBook.fbx with --leather. The first dedicated render was pale and crumpled. Reduced the exposure and surface waves, increased pore contrast and turned the view towards the fold. The second trial had a pinched lip. The retained third trial uses the same cut across both layers and a wider turn, so the shadow separates the grain from the suede at the opening.

The [model](../../../Scripts/PortraitLeather.py) runs along Y with Z up and origin at the middle of the turn at base height. The 58 cm long section has two lobes per side and a 9 mm exaggerated cut edge. Noise uses object coordinates and needs no external textures. From the repository root in PowerShell 7 with Blender 5.2.2 on PATH and [Windows prerequisites](../../../README.md#play-on-windows) including UE 5.9 run

```powershell
New-Item -ItemType Directory Saved -Force | Out-Null
$ErrorActionPreference='Stop'
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Leather (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--leather') 10
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Leather -Packages 'Supplies/PortraitLeather.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-LeatherAssets' -Prepare { param($logs) Copy-Item Saved/PortraitLeather.png $logs }
```

Two renders matched in decoded 512 × 512 BGRA (SHA-256 E9EAD92DBD261A871C0AA7E1978A69C9E49D74B60DE517AF05EC69C2FE06F12F). Two isolated imports from that image produced 212788-byte packages with identical data from offset 10729 onwards. Earlier bytes include the unique staging paths. Only the new PortraitLeather supply package changed. Ruff format, lint and mypy passed on all three Python files.

## Play check

With the same setup from the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.LeatherBench -Launch
```

Follow [Bryn’s lesson](../../smithy.md) and keep 8 marks. Buy one leather at Materials, then try the bench with E. Expect a shortfall of one piece. Tab should show one folded hide and 5 marks. Buy another, open the recipe and cancel with Esc. Check two pieces, the same image and 2 marks. Craft with E. Check the suit replaces the stack and the hide disappears.

Candidate only. Packaged review, recognition, motion and performance are shared work under #238. No human play or final grade claimed. Estimated 4.5 agent minutes including 1 minute rework and about 1 minute of machine rendering and import. Reused #239’s studio and isolated build. £0 purchases, no new licences, service costs unknown.
