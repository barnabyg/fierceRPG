# Hollowmere from the road

Use the [Windows prerequisites](../../README.md#play-on-windows), including Unreal Engine 5.9 and PowerShell 7. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

After both routes finish, look for the projecting canopy on the left, the forge stack beyond the well and the sun medallions on the cottages. Walk towards **Provisions** and look up from beside the lantern. Check that both braces meet the canopy, the lettering stays clear and the grain follows the braces. Open the door with **E**, step inside, check the offers at the counter and return. Walk around the well, pass under the anvil sign and use the stations for Bryn’s lesson. Expect clear prompts, a free door swing and room to move past the raised post bases. Turn at the sun arch to check the return view.

## Packaged comparison

These Windows Development views use `d441c47` with #119 applied and the [journey settings](../journey-review/README.md) at 2560 × 1440, Epic. The earlier views come from [planting](../planting/README.md) and [glazing](../frontage-materials.md). The camera positions match, though the surrounding vegetation and paving also changed between those builds.

| View | Earlier | Revised |
| --- | --- | --- |
| Road | [#118](../planting/Road.jpg) | [Shop and forge](Road.jpg) |
| Across the square | [#115](../frontage-materials/Glazing.jpg) | [Canopy](Shop.jpg) |
| Under the sign | [#115](../frontage-materials/Anvil.jpg) | [Smithy](Smithy.jpg) |
| Looking back | [#118](../planting/Home.jpg) | [Return](Home.jpg) |

At thumbnail size the canopy projects over the lettering and the finial breaks the skyline opposite the plain cottage gables. The chimney rises behind the well on the centreline, where the fire and projecting sign help identify the smithy. Turning back from the sun arch separates the two buildings more clearly. At full size the sky gap above the shop plaster has closed. The grain follows the braces into the posts, with rounded edges at the joints. The repeated nail texture still shows up close.

Both packaged routes, Shop, TradeBuy, Smithy, AnvilLesson and LeatherBench passed. The Camp preview captured 18 views, including all 16 original poses. Use the [combined journey review](../journey-review/README.md) for motion and the separate warmed timing runs. This preview does not measure frame cost.

## Rebuild

Use the [shop and smithy scratch rebuilds](../frontage-materials.md#rebuild-the-trial) with the existing frontage materials. Keep only `Content/Puzzle/Provisions.uasset` and `Content/Village/Smithy/Smithy.uasset`. No other meshes, materials or sounds need replacing.

[Shop](../../Scripts/Village/shop.py) projects the canopy about 1.6 m on two wall brackets. The sign stays in place below the new slates. A timber lining closes the space between the sloping bargeboards and the plaster. [Smithy](../../Scripts/Village/smithy.py) centres the flue on the existing smoke, steps the fireback out over the coals and raises the stone shoes to 80 cm within the existing 34 cm footprint. Keep the iron caps on the exposed rafter tails. Both buildings use the [beam grain mapping](../../Scripts/Village/joinery.py) on bevelled braces. The neighbouring cottages keep their shorter eaves and sun reliefs.
