# Rebuild and inspect the Deep landmarks

Use a disposable checkout on Windows with [the game build tools](../../../README.md#play-on-windows), Blender 5.2.2 on PATH, Unreal 5.9 with Python and Editor Scripting Utilities, and FFmpeg on PATH. Run in PowerShell 7.2 or later from the checkout root.

```powershell
pwsh -File ./Scripts/RebuildLandmarks.ps1
```

The command replaces the ten named packages in Content. Pass `-Name BladeRest` to replace just the stand, for example. The [builder](../../../Scripts/RebuildLandmarks.ps1) lists the available names. Each selected family exports into an empty staging project and imports against the tracked finishes. The original order of cuts matters for material mapping. A single selection still runs its family recipe and copies only the requested output back. Check the printed stage logs for errors or warnings. Check the changed paths before packaging.

| Import | Meshes returned by the complete build |
| --- | --- |
| Cistern | BladeRest, Crossing |
| Supplies | SunSeat |
| Deep | SluiceRing, Flue, CountingDesk, Mooring, TollingFloor, EclipseFacing, ProcessionalWay |

For a comparison, run the following once with the tracked assets and again in the rebuilt checkout. Keep the output folders separate.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.RouteDirect
pwsh -File ./Scripts/ReviewSupplies.ps1 -Landmarks
```

Inspect `Saved/Checks/Landmarks/Details` for 23 2560 × 1440 stills and `Saved/Checks/Landmarks/Film` for 23 1280 × 720 tracking shots. Twenty views match the original build. Fourth, Rim and Hood add checks of the integrated crossing, drain and flue. The stills and films use the same start positions. The latter contain 60 frames each at 30 fps. Use `-Part World` for just the stills or `-Part Film` for motion. Keep the normal Deep timing route separate from these fixed-step captures.
