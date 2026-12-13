# Planting along the Hollowmere road

## Walk the verges

Use the [Windows prerequisites](../../README.md#play-on-windows), including UE 5.9 and PowerShell 7. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Click the game after the two route checks. Walk from the bench to the well. Look down at the damp side of the road by Provisions, enter the shop and come back out. Circle the well, approach the smithy and turn at the sun arch. Expect clear paths, an unobstructed view of the signs and the usual interaction prompts. Pan slowly both ways to check that plant roots stay attached, leaves remain steady and clusters come into view gradually.

## Matched packaged views

The [road trial](../road/README.md) provides the earlier views. The new Windows Development capture uses `1fd5e92` with #118 applied, including the [revised skyline](../../Scripts/Village/valley.py) from #120. All 16 camera records match the [journey poses](../journey-review/PosesA.txt). Both sets use 2560 × 1440, Epic, DX12, 100% screen percentage and a one-second settling period.

| View | Before | After | What to look for |
| --- | --- | --- | --- |
| Towards the well | [Road](../road/AfterRoad.jpg) | [Road](Road.jpg) | Irregular openings between grass clumps, with taller seed heads near the wagon and shrubs at the shop corners. |
| Shop approach | [Paving](../road/AfterPaving.jpg) | [Paving](Paving.jpg) | Broad leaves and pale flowers break up the exposed green patch. Some rock fissures remain visible beside the kerb. |
| From the sun arch | [Home](../road/AfterHome.jpg) | [Home](Home.jpg) | Shorter shoots meet the road, leaving the fire and the crossing to the smithy clear. |

Both packaged adventure routes and Camp, Shop, LeatherBench, Smithy and AnvilLesson passed. These stills come from `-JourneyPreview`. The [full walk](../journey-review/README.md) measures the stage together, including both pans and the separate frame-time runs.

## Rebuild the art

With Blender 5.2 and Python 3.12 on PATH run `pwsh -File ./Scripts/Village/Build.ps1` from the root. This regenerates the village. Keep only `Content/Village/Turf.uasset` for planting.

[Planting](../../Scripts/Village/planting.py) samples the [road](../../Scripts/Village/road.py) for ground height and distance from worn areas. Growth thins and shortens towards the paths. The southern runnel and ground behind the well favour broad leaves. Taller shrubs follow sheltered corners. One static mesh uses two-sided vertex paint with collision and shadow casting disabled. The larger mesh replaces repeated turf squares and shares a single visibility bound across the meadow.
