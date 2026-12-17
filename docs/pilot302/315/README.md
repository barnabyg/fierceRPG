# Pinned game rehearsal · 17 December 2026

Codex · [#315](https://github.com/barnabyg/fierceRPG/issues/315) · [Register](../../asset-register.md) · [Library release](https://github.com/barnabyg/fierceAssets/releases/tag/v0.2.1)

VIL-10C and VLT-04C each had two dedicated game passes before this finish update.
Keep [wagon](../313/README.md) and [camp](../314/README.md) fit, lighting,
blocking and ownership. Aim for distinct redder Chestnut against adjacent Oak
on approach and less pale repeated grain under the camp lamp. The library
owns the [barrel](https://github.com/barnabyg/fierceAssets/blob/v0.2.1/source/Barrel.py)
and [crate](https://github.com/barnabyg/fierceAssets/blob/v0.2.1/source/Crate.py)
recipes, usable for future dry stores and cargo. [Input rights and controls](../303/README.md)
still apply. No new source art, shared finish edits or placement changes.
Provisional Q3 and Q2 respectively await review against game Q3 and library Q4.
Reverse views held back for independent review. Performance belongs to #317.

The Chestnut preset varies the tint, start and direction of stave grain.
Coffer draws its three lid courses from distinct darker cuts. Blender 5.2.2
reimports matched winding, exact positions, material assignments and corner
normals to four decimal places across 15,552 Chestnut and 8,588 Coffer
polygons. Grain checks caught cuts outside the allowed range on the first
attempt. Both corrected exports passed. Unreal 5.9.0 CL 61469031 imported
without warnings. Only two mesh packages and the descriptor changed in
the library payload.

## Reproduce either version

The game checkout is self-contained. To rehearse the swap use an authorised
private library checkout of the matching tag, Python 3.12.10 and a fresh staging
directory. Close the editor. Confirm the tag commit with Git.

| Trial | Library commit | SHA-256 of the game selection pin |
|---|---|---|
| v0.2.0 | c460529bfd3e6bf3f7b6517be80e9a8753df8250 | 081C8E15AC2D247BD18CE9B35750ACA9A1E210EDECE268324DC224714D325726 |
| v0.2.1 | 3eb3c58b381dca43cbfd1be491ede3bd0f109998 | BD9BBD2644F9DDA667E396F1CFD0F1D88CD4A6556C3820940AA752DF34DD94C6 |

From that library root, substitute the empty directory and select 0.2.0 for
rollback or 0.2.1 for upgrade.

```powershell
python install.py 0.2.1 chestnut oak coffer C:/Stage
```

Check the staged pin against the table. Keep a backup of the existing plugin.
Replace the entire game Plugins/FierceAssets directory with the staged copy,
including pin.json. Set the literal SHA-256 in [CheckAssets](../../../Scripts/CheckAssets.ps1)
to the corresponding value and run that check from the game root. Repackage
before playing. A clean game checkout of 12b6e3c also supplies the original
selection and checker. No Blender, reimport, code migration or placement repair.

The installer refused missing 0.2.2, an Unreal 5.8 project and a direct install
over the pinned game. The incompatible stage had no plugin. The original game
passed its digest guard with a clean Git diff.

## Manual play

Use [Windows build prerequisites](../../../README.md), Unreal 5.9 and PowerShell 7
at the game root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Approach the first wagon, turn at the wheel and walk back. Compare both loads
and check movement, rail clearance and no false prompt. [Reach the camp](../../camp.md#hollowmere-and-the-barrow).
Walk past the bucket, check the lit crate lid and lamp seating, then talk to
Runa, read the journal and take the tonic. Expect a clear aisle to the door.
Free play and independent art approval remain unverified.

## Two independent consumers

At c460529 the [cold example](https://github.com/barnabyg/fierceAssets/blob/v0.2.0/example/Depot.png)
and [three-object game](../314/README.md) both worked. At the new library
tree the clean Beacon and Depot packages showed the warmer cask. Repeating
`python trial.py --expanded --cold --capture` from the published tag reproduced
the Depot PNG byte for byte. The example contains Chestnut, Coffer and
Freight. The game selects Chestnut, **Oak** and Coffer. No library checkout
or shared cache is required by game installations.

The game remained clean on 12b6e3c through the pinned run. After publication
the tagged installer staged the new selection, the old one from v0.2.0 and
the new one again. Each checked stage replaced the local plugin and checker
hash as a unit. Rollback left a clean Git diff before the cook. The stored
game selection grew from 21,800,861 to 21,802,365 bytes.

[Cooked inventory](Cooked.csv) from UnrealPak lists the 24 plugin mesh,
material, texture and bulk entries per run. This excludes alignment, shared
shaders and all unrelated game content. Compare with the [original](../314/Cooked.csv).
Only Chestnut and Coffer change in V2, from a combined game plugin payload
of 23,680,467 to 23,685,626 bytes. All four packages use Win64 Development.
The packaged HollowVault.Wagon and HollowVault.Stores tests cover the same
movement, interaction and trace boundaries as [the wagon](../313/README.md)
and [the crate](../314/README.md).

## Matched views

Read each column of frames from top to bottom as pinned, upgrade,
rollback and final. Same 1280 × 720, 90° FOV, fixed 60 Hz and
[control settings](../303/README.md) throughout. The shorter cask on
the right gains a warm tint against Oak. The lamp still dominates.
The paler strip across the lid softens slightly and bands remain visible.

![Wagon approach, frame 59](WagonRunNear.jpg)
![Camp lamp, frame 59](CrateLightNear.jpg)

For a check independent of image compression, compare mean 8-bit RGB in
the original PNGs at frame 0059. Crop coordinates are x, y, width, height
from the top left at native size. WagonRun samples Oak (320, 36, 240, 100)
and Chestnut (732, 125, 240, 63). CrateLight samples the exposed lid
(475, 411, 94, 68). Whole game frames vary between renders, so compare the
same surfaces alongside the exact cooked bytes and logged camera poses.

| Pass | Oak | Chestnut | Lid |
|---|---|---|---|
| #314 | 87.6, 72.7, 54.8 | 94.7, 75.3, 54.1 | 208.0, 135.8, 73.5 |
| Pinned | 87.6, 72.7, 54.8 | 94.7, 75.3, 54.1 | 207.9, 135.7, 73.5 |
| Upgrade | 87.6, 72.8, 54.8 | 94.6, 63.3, 44.6 | 205.4, 129.8, 67.0 |
| Rollback | 87.6, 72.7, 54.8 | 94.7, 75.3, 54.1 | 208.0, 135.8, 73.5 |
| Final | 87.6, 72.8, 54.8 | 94.6, 63.3, 44.6 | 205.4, 129.8, 67.0 |

All four packaged runs passed Wagon, Stores and DeepReview. Each reproduced
all 360 logged poses from #314. Each pair on the same pin reproduced its
full cooked inventory. Reverse views remain separate for independent review.

## Effort

About 21 agent minutes elapsed for both repositories, including art work,
packaging, review and coordination. No human setup timing. Starting with
extracted tags, staging, checking and replacing the three-ID selection and
checker took 0.66 s for upgrade, 0.30 s for rollback and 0.32 s for reapply.
BuildCookRun took 30.11, 19.95, 18.78 and 18.67 s in pass order, excluding
C++ compilation and the separate walks. Each camera run took roughly
90 seconds. A showroom build conflicted with UnrealBuildTool and passed
after serialization. A separate pre-launch Zen sponsor raced shutdown
before rollback. Zen restarted and the game checks passed. Waiting between
sponsors avoided recurrence. No warning exemptions added. No purchases,
new subscriptions or measured human time. Service charges unknown.
