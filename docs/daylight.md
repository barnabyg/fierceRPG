# Hollowmere daylight

[Stage 0](journey-review/README.md) used evening lighting. Compare it with the [packaged daylight walk](journey-daylight/README.md) for #113 and #128. Use the clean views to isolate lighting from changes to the hints. The daylight experiment keeps the geometry, materials, renderer and cameras fixed.

## Check it on Windows

Install the [Windows development prerequisites](../README.md#play-on-windows), including Unreal Engine 5.9 and PowerShell 7. Run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](routes.md#make-a-character) first.

Walk slowly from the road past the well and turn to the smithy. Find the orange fire through the posts, inspect the post feet and look across at the provisions sign. Open the shop, then finish Bryn’s lesson. Walk through the sun arch to Runa and return. Expect pale peaks behind darker trees, shaded timber distinct from iron, and a warm fire against cool shade. Check the gate and shaft of light from the camp entrance.

## Compare the treatments

* **Evening** — The dark sky and the distant slopes have similar values. Timber merges with iron under the anvil sign and the upper stair opening loses the village in glare.
* **First daylight pass** — The brighter sky and greater scattering separate the peaks from the trees. Lowering the two fill sources brings out the wood grain but also puts an obvious pool of light on the grass by the arch.
* **Light overcast** — The higher, slightly warm sun still casts shadows. Broad, cool fill falls off gradually across the road and avoids bright reflections and fog around the fill sources. Haze starts 25 m away so the close view of the forge stays clear. The stairs use a separate blend that fades away before camp.

The packaged build uses light overcast. Both adventure routes passed in both previews. All 16 views matched the [evening poses](journey-review/PosesA.txt). At full size in greyscale, the front grain and narrower side of the nearest smithy post separate from the iron band. The post meets a distinct stone base. The band itself still reads almost black. From the road the well partly overlaps the forge, but the flame shows through the opening. On the return the red sign and fire sit left of the well. The camp entrance retains the light shaft, fire and onward gate.

The [daylight walk](journey-daylight/README.md) still shows the white opening on the climb, a horizontal strip of overhead geometry left of the arch in Road, and a gap in the distant scenery behind Bryn. Changing exposure bias, highlight contrast and bloom on the stairs left the opening white.

## Check the stairs (#116)

The original outdoor volume and first stair trial used boxes without physics bodies. UE 5.9 could not measure the distance to them, so changing exposure settings had no effect. The replacement stair box ignores interaction and movement but keeps a physics body for distance checks. It blends local exposure over 4.7 m at each end, keeping the bright opening separate from the nearby stone. An initial strong correction recovered the sign but dimmed the lantern. The final setting restores some highlight contrast.

Use the launch command above. Walk down at normal speed. Check the tread edges and the lantern on the right, then the cool shaft, warm fire and gate as you enter camp. Walk back up. Repeat the descent, turn quickly halfway down and pause at the top facing the square. Expect the red anvil sign and trees to separate through the opening, then the well and houses to come into view as you rise. Watch for sudden changes of brightness, pulsing as you stand still and light shining through the walls.

The [packaged review](journey-review/README.md#reproduce-on-windows) now includes a nine-second stair take after the four pans in `Journey.mp4`. The camera turns 180° in one step and pauses for one second at the threshold. The take follows the matched stills in pass A and runs separately from the timed walks.
