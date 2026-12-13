# Runa’s camp bay

Use the [Windows prerequisites](../../README.md#play-on-windows), including PowerShell 7 and Unreal Engine 5.9. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Complete Bryn’s lesson, open the sun arch and follow the stairs to the fire. Turn towards the right pier as you enter. Look down at the broken corners and up at the projecting keystones. Walk behind each pier and talk to Runa. Open the gate, then look back towards the stairs. Expect both aisles to remain clear, the sun relief to stand out beyond the arch stones and no daylight through the joints.

## Packaged comparison

[Journey settings](../journey-review/README.md) on Windows, Epic at 2560 × 1440 with the same 1 s hold. The original bay is from `a162ade` with two inspection views added. The new ribs are on `1fd5e92`, which also includes the outdoor road. The fire and particles vary.

| View | Original | Revised |
| --- | --- | --- |
| From the passage | [Entrance](BeforeArrival.jpg) | [Entrance](AfterArrival.jpg) |
| Towards the gate | [Aisle](BeforeArches.jpg) | [Aisle](AfterArches.jpg) |
| At the first pier | [Pier](BeforePier.jpg) | [Pier](AfterPier.jpg) |
| Back towards the stairs | [Return](BeforeReturn.jpg) | [Return](AfterReturn.jpg) |

The passage, aisle and close pier pairs have matching camera records. The first reverse capture turned away before gate use and stalled the subsequent walk. Its camera sits 13 cm to one side of the revised return shot, which now follows gate use. Use this pair for composition only. The revised walk reproduces all sixteen original poses and adds Pier and Return only to the capture pass.

In greyscale, the bright arch shoulders and recessed joints separate from the continuous curve at the far gate. On the return, staggered blocks interrupt the shaft of light in two distinct arcs. The chipped base reads most clearly under the bronze band. The outer face of the near pier remains dark. No open joints were visible in these views.

Packaged Architecture, RouteDirect, RouteChapel and the Camp preview passed. Architecture covers the side aisles. The preview also checks Runa’s greeting, passage through the gate and the Waves prompt. Motion and timing use the combined stage review.

## Rebuild the two arches

With Blender 5.2 on PATH and the checked-in Vault finishes, run `pwsh -File ./Scripts/RebuildCampRibs.ps1` from the project root. The script imports into a scratch project under Saved and copies back only the two new meshes. [CarveCampRibs.py](../../Scripts/CarveCampRibs.py) seeds the corner wear, varies courses on opposite sides of the fire and cuts seventeen radial stones per span. Keep the small bevels narrower than the corner cuts so the faces retain their area.

The original [kit](../architecture.md) supplies the granite, bronze and iron and still handles collision and interaction traces at x = 550 and 900 cm. Only the visible meshes change. The third rib, gate and other rooms retain their existing geometry.
