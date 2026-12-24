# Work around the square

Start from the repository root with PowerShell 7 and the [Windows prerequisites](../../README.md#play-on-windows), including Unreal Engine 5.9.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

After the route checks, walk clockwise around the well and look down on the smithy side. Follow the damp line from the pail to the wheel rut. Approach Provisions and open the door with **E**. The fruit box should sit to the left of the opening. Walk over the muddy tracks, trade at Halvar’s counter and come back out. Turn towards the forge, look down beside the anvil and choose **Teach me** with Bryn. Expect clear prompts and room to move between stations. Check the same ground on the way back for gaps and flicker.

## Packaged comparison

Windows Development, 2560 × 1440, Epic, [journey settings](../journey-review/README.md). The first package uses `d93685b` with the three new inspection views. The second uses `efa262a` with this change, including the separate camp lighting update. Both passes used the [same poses](Poses.txt). Inspection turns run only for captures and leave the timed walk unchanged.

| Area | Earlier | Revised |
| --- | --- | --- |
| Well | [Pail](BeforeRunoff.jpg) | [Runoff](AfterRunoff.jpg) |
| Provisions | [Open door](BeforeSill.jpg) | [Tracked earth](AfterSill.jpg) |
| Smithy | [Anvil](BeforeCharcoal.jpg) | [Charcoal](AfterCharcoal.jpg) |

The 21 poses matched. At full size, the coil rests beside the pail and the dark wet streak extends beyond the shadow. The splash is harder to distinguish in the shade. The fruit looks faceted close up. The slats sit clear of the door and the scatter stays between the anvil and leather bench. The forge remains the brightest point. Both directions still show open paving between destinations.

Packaged Camp, Shop, TradeBuy, Smithy, AnvilLesson, LeatherBench, RouteDirect and RouteChapel passed, including the well handover. The fixed captures used `-JourneyPreview`. Use the combined stage review for motion and separate warmed timing. These frames alone cannot establish flicker or frame cost.

## Rebuild

With Blender 5.2 and Python 3.12 on PATH, run `pwsh -File ./Scripts/Village/Build.ps1` in a scratch checkout. Keep only `Content/Village/Meadow.uasset`. [road.py](../../Scripts/Village/road.py) colours the existing 10 cm road grid and changes the flagstone blend under the footprints. The rope, crate and coals share the non-colliding road mesh and use existing village materials. No additional textures or overlapping ground planes are required.
