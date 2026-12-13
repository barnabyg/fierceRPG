# Runa’s travelling kit

Use the [Windows prerequisites](../../README.md#play-on-windows), including PowerShell 7.2+, UE 5.9 with Windows support and a DX12 graphics card. From the repository root run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Complete [Bryn’s lesson](../camp.md#hollowmere-and-the-barrow), pass the sun arch and descend the stairs. Stand level with the fire. Look left under the trestle, then up at the smoke stain and across to the streaks on the shaft side. Walk onto the runner. Expect no step at the fringe, a rolled blanket resting on the lower rail and all four table feet planted. Aim at the journal and tonic in turn and press **E** to take each one. Talk to Runa, ask for her clue and walk through the oak gate. Look back along the clear centre aisle.

## Matched Windows views

Both packages use `efa262a` with three extra inspection turns in the [journey capture](../../Source/HollowVault/CampTest.cpp). The second adds the furnishings and weathering. Compare the clean views at 2560 × 1440, Epic, 100% resolution after a one-second hold. The [camera records](Poses.txt) match across the two runs. Flame shape, particles and firelight can vary.

| View | Before | After |
| --- | --- | --- |
| Table and hearth | [Bare stone](BeforeRunner.jpg) | [Runner and roll](AfterRunner.jpg) |
| Above the fire | [Clean rib](BeforeSoot.jpg) | [Soot](AfterSoot.jpg) |
| Across the aisle | [Dry pier](BeforeSeep.jpg) | [Seepage](AfterSeep.jpg) |
| From the opposite pier | [Aisle](BeforeArches.jpg) | [Aisle](AfterArches.jpg) |

The runner stays outside the central border. The hearth lights its fringe and the right-hand buckle, while the other end of the roll is hard to see in the table shadow. The blue shaft picks out streaks on the upper wall. Looking towards the gate, the dark patch stops at the fire bay and leaves the sun relief clear.

The packaged RouteDirect, RouteChapel and Inventory (with its SampleBook fixture) scenarios passed. The Camp preview reached the prompt to talk to Runa, the open gate, the Waves prompt and the village on return. These fixed-step views establish framing only. Motion and frame times belong to the combined pilot review.

## Art rebuild

With Blender 5.2 on PATH, run `pwsh -File ./Scripts/RebuildLodgings.ps1` from the repository root. The script imports into a scratch project under Saved and copies back only Content/Lodgings. [WeaveCamp.py](../../Scripts/WeaveCamp.py) generates the stepped wool pattern, woven normal map, travel kit geometry and translucent decal textures. The buckles and bands reuse the vault kit’s bronze and iron. All new art is procedural and original.

Keep the textile origin at the trestle. Its crossbar top is 22.5 cm above the floor. The runner ends short of the bronze strip and the blanket stays between the legs. Both share a visual mesh without collision. The soot projects separately onto the floor and overhead masonry with the fire as its origin. The wet streaks follow the daylight side, using shallower projections to keep the marks off the aisle.
