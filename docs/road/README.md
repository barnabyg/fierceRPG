# A travelled road across Hollowmere

## Walk the route

Use the [Windows prerequisites](../../README.md#play-on-windows), including PowerShell 7 and Unreal Engine 5.9. Run from the repository root and click the game window after the two route checks.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../routes.md#make-a-character) first.

Look down the two wheel tracks towards the well. Circle it, open Provisions and walk over the sill in both directions. At the smithy, approach the leather bench, Bryn, materials counter and anvil. Expect continuous walking and the usual prompts, including **Teach me** in Bryn’s dialogue. Turn back from the sun arch. Check that stones sit in the ground and the verges stay still as you move.

## Packaged comparison

These are 2560 × 1440 Windows Development views from the [stage 1 daylight capture](../journey-daylight/README.md) at `9438419` and the road trial on `fb2b64a`. The trial also includes the [shop and smithy finishes](../frontage-materials.md). The 16 camera records matched. Both used the [same Epic settings and one-second settling period](../journey-review/README.md).

| View | Before | After | Observation |
| --- | --- | --- | --- |
| Approach | [Road](BeforeRoad.jpg) | [Road](AfterRoad.jpg) | A pair of earth tracks leads into the square between gaps in the edging. Tall grass still ends in sharp clumps. |
| Towards the shop | [Paving](BeforePaving.jpg) | [Paving](AfterPaving.jpg) | A shallow dark runnel follows the near verge. Smaller stones and soil interrupt the flags before the grass. |
| Back from the arch | [Home](BeforeHome.jpg) | [Home](AfterHome.jpg) | The smithy apron blends into the road where green masonry used to meet a rectangular patch of paving. |

The two packaged adventure routes passed. Camp checked the circuit behind the well and the interaction prompt. Shop, LeatherBench, Smithy and AnvilLesson also passed. The green strip by the shop still shows repeating rock cracks at close range. Motion and frame timing use the combined stage review, separate from this capture.

## Rebuild

With Blender 5.2 and Python 3.12 on PATH, run `pwsh -File ./Scripts/Village/Build.ps1` from the root to rebuild the village in scratch. Keep `Meadow`, `M_Road` and `M_Grass` for this change. The village command also regenerates unrelated scenery.

[road.py](../../Scripts/Village/road.py) samples a 10 cm grid. Wheel paths are 1.18 m apart and the southern gutter drops by up to 1.8 cm. Vertex alpha blends the [existing Poly Haven maps](../architecture.md) for flags and fractured rock across colour, relief and roughness. The fine rock repeats at about 73 cm with irregular coordinates. The green hill material also uses rock in place of masonry. The mesh, kerbs and scattered chips have no collision. The existing flat walking surface stays at 3.01 m.
