# Leather armour · UI-06

[Issue 241](https://github.com/barnabyg/fierceRPG/issues/241) · [Register](../../asset-register.md) · 17 December 2026 · Codex

## Before editing

08:55 GMT, worktree 1d6af13. Inspected the batch original PackLeatherArmour.png in Before/Normal and Before/Compact. At 1280 × 720 both nearest views (263 and 239 px) show the gold compass over Equipment with Body empty, Wear and 6 marks each. Missing design Q0, importance 2, priority 6, target Q3.

Give the hide a rigid torso silhouette with neck and arm openings. Follow [Merc construction](https://epicarmoury.com/en-us/products/1270-torso-armour-merc) for the shoulder connections and chest wrapping under the arms. Take the darker worn armholes described in [Baldur’s Gate 3’s leather armour entry](https://bg3.wiki/wiki/Leather_Armour) as a contrast cue. Text references only. Original procedural model, no generated concepts or borrowed assets. Reuse the transparent studio. No world mesh or collision.

Inspect overlap and stitch contrast against raw leather at both sizes and check the full 1440p panel. Reserve the equipped to removed transition for integration. Require two independent identifications per size, no displaced text or stale art, unchanged protection and hand slots, and p95 ≤ 16.67 ms.

## Trials and rebuild

The initial --armour probe fell through to FieldBook.fbx. The first generated version looked like a bag from above. Raised the back and chest, lowered the camera, darkened alternate bands, refined the grain and added a small brass lozenge. The second exposed strap ends inside the back and left little room below the hem. Shortened the rear straps and joined meshes for framing. The third retained the shoulder buckles and flax seams and cleared all four edges.

[Pattern](../../../Scripts/PortraitArmour.py) in centimetres, Z up, origin at the middle of the hem plane. The [studio](../../../Scripts/PackPortraits.py) views the front from negative Y. Object coordinates drive the grain. From the repository root with PowerShell 7, Blender 5.2.2 on PATH and [UE 5.9](../../../README.md#play-on-windows) installed, run

```powershell
$ErrorActionPreference='Stop'
New-Item -ItemType Directory Saved -Force | Out-Null
$root=$PWD.Path
$logs="$root/Saved"
. ./Scripts/Checks.ps1
Invoke-Step Armour (Get-Command blender).Source @('-b','--factory-startup','--python-exit-code','1','-P','Scripts/PackPortraits.py','--','--armour') 10
. ./Scripts/Scenery.ps1
Invoke-SceneryBuild -Name Armour -Packages 'Supplies/PortraitLeatherArmour.uasset' -ImportScript "$PWD/Scripts/ImportPackPortraits.py" -ImportArguments '-ArmourAssets' -Prepare { param($logs) Copy-Item Saved/PortraitLeatherArmour.png $logs }
```

Only the [item](../../../Config/DefaultGame.ini) and its new supply texture change in game. Two fresh 512 px renders before the numeric type annotation fix matched decoded BGRA SHA-256 067B0D3730D3E2C7E17CB4949127B686BAF543E7640D8DE99CE631180D7ED2EF. Both isolated imports produced 306407 bytes. The header differs between temporary projects, including import paths. All bytes from offset 10848 match. No sibling package changed. Ruff format check, Ruff lint and mypy passed on the three Python files.

## Play and decision

From the same root with those Windows prerequisites, run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.LeatherBench -Launch
```

[Finish Bryn’s lesson](../../smithy.md#optional-leather-armour) with Teach me, one ingot and the sword. Buy two leather for 6 marks. Use E at the leather bench, confirm the suit, open Tab and use Left or Right for Equipment. Select Leather armour with Up or Down. Look for the stitched cuirass and 2 marks remaining. Press E twice. Body should fill and clear while the selection and both hands stay fixed. Expect two less damage per unblocked hit while worn, minimum one.

Provisional candidate. Packaged checks, independent grading and performance belong to the batch review. No human play claimed. Estimated 4 active agent minutes including 1 minute rework, plus about 1 minute rendering and importing. Shared studio reused, no additional licences, £0 purchases. Service charges unknown.
