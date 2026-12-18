# Chestnut underside correction · 17 December 2026

[Game #316](https://github.com/barnabyg/fierceRPG/issues/316) · [VIL-10C](../../asset-register.md) · [Previous rehearsal](../315/README.md)

The underside of the short wagon barrel developed a bright reflection
in v0.2.1. Restore the v0.2.0 grain coordinates, keeping the warmer timber.
The barrel remains static dry cargo. Retain the [wagon fit](../313/README.md)
and [camp layout](../314/README.md). The library owns the family for reuse
in future cargo or stores. Game placements, movement and lighting stay local.
Only Chestnut changes among the game assets. Coffer keeps the darker lid.
Game and library grades remain subject to separate review.

## Check the change

Use Windows, PowerShell 7 and the [build prerequisites](../../../README.md)
with Unreal 5.9. From the game checkout root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Wagon -Launch
```

Approach the first wagon. Look at the shorter cask on the right from
the wheel and on the return walk. Expect warmer wood than Oak, dark
hoops, no bright stripe and no snag or prompt at the rail. At camp
check that the lamp sits on the low crate and the aisle stays clear.
The wagon masks the underside. Use the private showroom B view for
direct inspection of that surface.

## Upgrade and rollback

The game carries the complete selected plugin. For an intentional swap
with the editor closed, use the matching authorised library tag in a
separate checkout and Python 3.12.10. From that checkout run

```powershell
python install.py 0.2.2 chestnut oak coffer C:/Stage
```

Use a fresh stage and version 0.2.1 from its tag for rollback. Back up
the plugin, verify the staged pin and replace the whole plugin together
with its expected SHA-256 in [CheckAssets](../../../Scripts/CheckAssets.ps1).
Run that check and repackage. No placement or import work is required.
The previous rehearsal lists the earlier pin and matching commit.

The v0.2.2 tag resolves to `9b10e3a8f05990d77ebd77333a8fdfdd1647bf94`.
The Chestnut, Oak and Coffer pin SHA-256 is
`B0ADAC9EE2D8FD1725915D9E8854DDBD07E8B1B9BCC6F1E81DD0F32EF2818172`.
See [pin rights](../../../Plugins/FierceAssets/pin.json) for the owner's
limited permission to include these derived files in this public game.
No wider licence is implied. A staging check refused missing version
0.2.3, an incompatible 5.8 project and an occupied destination.

## Results

Win64 Development, Unreal 5.9.0 CL 61469031. The original v0.2.1 game
and rollback each matched the [previous inventory](../315/Cooked.csv)
and rollback restored a clean plugin and checker diff. The upgrade and
reapply matched the [final inventory](Cooked.csv) across all 24 entries.
Only Chestnut differs from v0.2.1. Against [v0.2.0](../314/Cooked.csv),
Coffer also differs. These totals omit shared shaders and alignment.
All four runs passed packaged Wagon and Stores.

| Stage | Stored bytes including pin | Cooked bytes | Stage and check | BuildCookRun |
|---|---:|---:|---:|---:|
| Pinned | 21,802,365 | 23,685,626 | Already installed | 25.69 s |
| Upgrade | 21,800,061 | 23,681,786 | 0.36 s | 19.75 s |
| Rollback | 21,802,365 | 23,685,626 | 0.29 s | 18.69 s |
| Reapply | 21,800,061 | 23,681,786 | 0.31 s | 20.94 s |

Staging includes replacement from an extracted tag. BuildCookRun excludes
C++ compilation, tests and the separate camera run.

## Matched views

Only the final build repeated the six camera walks. All 360 logged poses
matched both earlier captures. The rendered frames varied. In the same
[frame 59 regions](../315/README.md#matched-views), mean 8-bit RGB for
Chestnut changed from 94.7, 75.3, 54.1 in v0.2.0 and 94.6, 63.3, 44.6
in v0.2.1 to 92.4, 61.4, 42.5. It stays redder than adjacent Oak
(87.7, 72.8, 54.9). The lit lid stayed close to v0.2.1 at 205.3, 129.8, 66.9.

![Final wagon approach showing Oak and Chestnut](WagonRunNear.jpg)

About 16 elapsed agent minutes across both checkouts including builds
and coordination. No purchases or measured human time. Service costs
unknown. Free play and performance remain unverified.
