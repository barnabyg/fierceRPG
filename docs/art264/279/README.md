# VLT-04B · Wooden lantern · #279

17 December 2026 · Codex · provisional Q3 aiming for Q4. See the [originals](../265/Originals.md), [references](../265/References.md) and [scan rebuild](../../camp.md). The project used Poly Haven's wooden_lantern_01 with its original licence. Additional detail is original. £0 purchased. About 4 active minutes including 1 minute of rework.

BenchLightNear showed an opaque orange board in daylight. CrateLightNear and TollLightNear drew attention to a nearly white rectangle with an indistinct wire. The lantern catalogue informed the panes, uprights and bail. New diamond guards on flanged pins use handle UVs. A raised waist clears the latch after the initial CPU preview. The wider wire tapers to the original eyes. Pane vertices soften the edges towards amber with a peak above the wick. No added wear.

Blender 5.2.2 export and reimport preserved the 245 × 260 × 587 mm bounds, UVs and slots. Red channel 0.159 to 1. The dedicated lantern material multiplies the original emission by pane colour. The later #277 correction reuses this material on a separate hanging lamp mesh. The two geometry source hashes matched. Use the [launch command and route](../265/README.md#repeat-the-controls). Check legibility, wire shimmer, contact and route cues on the bench, counters, arch, steps, in camp and in the Tollhouse and Armoury. See the combined review for the decision.

## Greengrocer correction

The owner approved moving this light with the lantern just enough to clear the hanging fruit. An overlap test on the two Unreal FBX exports from the clean reproduction found 325 intersecting triangle pairs at the old position, including the handle and hanging fruit. Test in centimetres with the lantern scaled by 1.2, yaw 34° relative to the world and the stall at −71°. In stall space the base moved from approximately (−68.08, 23.44, 95) to (−61.06, −2.24, 95). At the new position Blender's triangle trees with 0.05 cm tolerance found no overlapping pairs. The outer foot still projects a few centimetres over the serving edge.

[Lantern placement](../../../Source/HollowVault/VaultVillageArt.cpp) moves 22 cm along negative X and 15 cm along negative Y, about 27 cm in total. Height, orientation, scale, light offset, intensity, colour and radius stay fixed. No change to the hanging lamps, other lanterns, fruit or counter. Check Greens, GreensLamp, GreensBack and GreensLight for handle clearance and an unobstructed serving edge.
