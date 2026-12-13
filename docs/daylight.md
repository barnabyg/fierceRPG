# Hollowmere daylight

[Stage 0](journey-review/README.md) used evening lighting. Compare it with the [packaged daylight walk](journey-daylight/README.md) for #113 and #128. Use the clean views to isolate lighting from changes to the hints. The daylight experiment keeps the geometry, materials, renderer and cameras fixed.

## Check it on Windows

Install the [Windows development prerequisites](../README.md#play-on-windows), including Unreal Engine 5.9 and PowerShell 7. Run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Walk slowly from the road past the well and turn to the smithy. Find the orange fire through the posts, inspect the post feet and look across at the provisions sign. Open the shop, then finish Bryn’s lesson. Walk through the sun arch to Runa and return. Expect pale peaks behind darker trees, shaded timber distinct from iron, and a warm fire against cool shade. Check the gate and shaft of light from the camp entrance.

## Compare the treatments

* **Evening** — The dark sky and the distant slopes have similar values. Timber merges with iron under the anvil sign and the upper stair opening loses the village in glare.
* **First daylight pass** — The brighter sky and greater scattering separate the peaks from the trees. Lowering the two fill sources brings out the wood grain but also puts an obvious pool of light on the grass by the arch.
* **Light overcast** — The higher, slightly warm sun still casts shadows. Broad, cool fill falls off gradually across the road and avoids bright reflections and fog around the fill sources. Haze starts 25 m away so the close view of the forge stays clear. The outdoor exposure settings fade out before camp.

The packaged build uses light overcast. Both adventure routes passed in both previews. All 16 views matched the [evening poses](journey-review/PosesA.txt). At full size in greyscale, the front grain and narrower side of the nearest smithy post separate from the iron band. The post meets a distinct stone base. The band itself still reads almost black. From the road the well partly overlaps the forge, but the flame shows through the opening. On the return the red sign and fire sit left of the well. The camp entrance retains the light shaft, fire and onward gate.

Remaining issues include the white opening during the climb (#116), a horizontal strip of overhead geometry left of the arch in Road, and a gap in the distant scenery behind Bryn. A separate stair exposure volume did not clear the glare in the second preview, so it was dropped. Use the [combined walk](journey-daylight/README.md) to review the final transition, motion and separate frame timings.
