# Graphics review and art plan for The Hollow Vault

This page preserves the earlier rollout and its original priorities. For current planning see the [asset library strategy](asset-library.md) and [production guide](environment-art.md).

**Rollout complete · 13 December 2026.** [PR #132](https://github.com/barnabyg/fierceRPG/pull/132) delivered the 20 graphics tickets covering village daylight, buildings and planting, vault interiors, character presentation and compact controls. The [combined review](journey-final/README.md) compares the original and updated views and reports frame times on an RTX 3090.

[PR #133](https://github.com/barnabyg/fierceRPG/pull/133) then updated the flower boxes, smithy stock, anvil and shop shelves. The editor and packaged walkthroughs passed. The combined review’s timings predate these props.

**Still to check.** Repeat the timed walk with the new props before using those figures to estimate remaining performance headroom. Lower-end hardware and the [uncoached first visit](last-crossing-review.md#first-visit-observation-sheet) remain untested.

## Original review and proposals

13 December 2026 · Source reviewed at `a3a8970`

**Start with the walk from the road to Bryn, then follow the player down to Runa.** The forge already looks convincing at its centre. A few metres away, the ground turns into a sharp patch of green stone, the sign looks freshly printed and the shelter falls into black. Fixing those relationships will improve more of the image than adding more fittings to the forge.

## What the references tell us

The supplied Skyrim street has three distinct distances. Low stonework and plants frame the foreground, a bending road and changes in height separate the buildings, and pale air pushes the distant roofs and mountains back. Even the shaded sides of the timbers have visible grain. The exterior shows an upscaler settings overlay, so use it for composition, light and surface quality. It cannot establish a stock rendering preset or performance target.

The interior is quieter. A row of overlapping arches recedes into haze. Light catches the projecting stones, while rugs, furniture, fabric and ironwork give the room a human scale. The bare floor between these groups matters as much as the objects. Preserve Hollow Vault's first-person view, sun motif, warm fire and cool shafts of light. Use the references to judge how a place fits together.

## Evidence and diagnosis

I reviewed saved Windows package frames from 13 December (`Smithy`, `Shop`, `BrynGreeting`, `Arrival`, `Chamber`) and the 12 December `Square` wide shot. The wide shot predates the latest village work. The saved frames are not tied to a verified build hash. These are still-image observations. Movement, exposure changes and performance need a fresh walk. The linked older examples below are useful for orientation.

| [Earlier approach](hollowmere-review.md) | [Earlier camp arrival](camp.md) |
| --- | --- |
| ![Road and village skyline](hollowmere-review/Approach.jpg) | ![Fire and gate from the passage](hollowmere-review/Arrival.jpg) |

| View | What works | What gives the construction away |
| --- | --- | --- |
| Square and smithy | The well, fire, anvil sign and sun arch give clear directions. The forge lights the surrounding brick. | Large uninterrupted paving, abrupt grass edges, evenly sized tufts, dark recesses and a flat wall across the view flatten the street. |
| Provisions | The central gable, flower boxes and sign make the shop easy to find. | Neighbouring roofs repeat its outline. Orange panes have nearly identical brightness. The painted board and angular flowers look much simpler than the timber around them. |
| Camp and puzzle chamber | The framed gate, overhead light and fire make this the stronger environment. Symbols are easy to read. | Repeated crisp arch profiles, clean courses and broad stretches of similar stone give little indication of how people use the space. Deep side shadows hide some relief. |
| Bryn and first-person foreground | The red coat, braid and stitching give Bryn an identity. | The broad shoulders, glossy braid and rigid-looking hand draw attention in close-up. Dark gloves lose finger separation against the chamber. Large help panels cover scenery during exploration. |

Two technical choices are worth testing first.

* [Village material generation](../Scripts/Village/import_village.py) uses rock face for slate, lime and peaks, mossy wall for grass, constant roughness of 0.81 across that material group and base colour fed into emission. Normal maps already exist for many surfaces. A larger version of the same texture will still respond much the same way to light.
* [Evening lighting](../Source/HollowVault/VaultVillageArt.cpp) combines a sun, sky atmosphere, local fill lights including two unshadowed lights, and a local exposure blend. [Ground generation](../Scripts/Village/valley.py) places rectangular paving over a grass base. These are good places to test the causes of the uneven shade and visible boundaries. Change one variable per comparison.

## Delivery order

### 0. Record the starting point

Capture both directions of the same walk at the same resolution, field of view, exposure settling time and quality settings. Include a low, oblique look along the road, the shop front, under the forge roof, Bryn in conversation, the stair in both directions, the camp entrance and a side view across two arches. Save the build revision, settings, stills and a slow pan. Keep the HUD on for playability checks and take matching unobstructed views where possible.

### 1. Make the square read as daylight

1. Keep the existing geometry. Compare the current evening with a brighter, lightly overcast treatment. Test a cooler sky contribution under eaves, warmer angled sunlight, a paler horizon and distance haze behind the roofs. Reduce the local fill lights as sky fill takes over. Check for light leaking into the barrow.
2. On one shop bay and one smithy post, reduce artificial surface emission in steps as lighting improves. Give limewash, timber, painted wood, iron and roof covering distinct roughness and normal detail at consistent physical scale. Retain intentional glow at the forge. Add age to signs with grain and worn borders while protecting lettering.
3. Recess the shop panes, vary reflection and transmitted light, and suggest curtains or interior shadow behind selected panes. Check that the exterior still agrees with the room when the door swings open.

**Pass when** the post has a lit face, a readable shaded face and a dark contact at its foot. The roof, plaster and timber remain distinguishable in greyscale. The fire still draws the eye. The stair retains detail after turning back towards daylight. Choose the preferred time of day before extending the palette.

### 2. Build one finished street edge

Work from the well to the smithy and shop. Keep the walk collision flush. Blend worn paving into fine dirt, gravel and actual soil using vertex masks or decals. Put darker splash marks and runoff near the well, tracked earth at the shop threshold and charcoal dust near the hearth. Break straight edges with embedded stones, interrupted kerbs and shallow drainage. Cluster several heights of grass, broad leaves, dry stems and a few flowers around shelter and moisture. Leave foot traffic clear.

In [joinery](../Scripts/Village/joinery.py), [shop](../Scripts/Village/shop.py) and [smithy](../Scripts/Village/smithy.py), vary the silhouette before adding small details. Give one frontage a deeper porch, another a stepped plinth and one roof a visible layered edge. Bevel near-camera corners and align grain with each beam. Vary the height of the banks behind the buildings and break the barrow wall's straight crown with rock and planting. Keep the sun visible.

**Pass when** a slow walk shows no hard rectangular turf seam, floating props, flickering overlays or obvious repeated plant rows. A player can pick out the smithy, shop and barrow from the road and reach each without snagging. Judge the skyline at thumbnail size and the ground at full size.

### 3. Give one vault bay a history

Use the [vault kit](architecture.md) at the first camp. Try a chipped arch variant with projecting individual stones and worn lower corners. Reserve damp joints and mineral streaks for the shaft side. Add a soot gradient above the fire and a short worn runner, patched bedding or a repair bench at Runa's side. Choose a small group that explains what she does here. Leave the path and interaction targets bare.

Use grazing light to catch the rib profile, a softer shadow beneath the furniture and restrained haze in the next bay. Compare the result with the original strong light shaft. Protect the puzzle symbols and avoid giving incidental decoration their gold contrast.

**Pass when** foreground, next arch and far gate separate clearly in a desaturated view. Runa and the onward route remain obvious. Check from the reverse direction and from beside a pier as well as the entrance.

### 4. Bring people and presentation up to the same standard

Use Bryn outdoors and Runa indoors as the [cast benchmarks](cast-review.md). Check shoulder and wrist proportions against the seated pose, add softer hair edges and uneven sheen, tune eye reflections and skin under both light sources, then review gaze, blinks and hand contact through a full reply. Check finger separation on the first-person gloves in shadow. Try a small ambient activity near the well once the sightlines work. Keep the walking path free.

Test collapsing the large control hints after first use, with a way to restore them. Preserve the objective, contextual prompts and dialogue legibility. Review at 1280 × 720 as well as 2560 × 1440.

**Pass when** the face stays readable against both backgrounds, hands stay in contact through motion and a first-time player can still find the controls and complete Bryn's lesson.

### 5. Expand only the successful work

Keep material recipes, placement rules and mesh variants in the existing generation scripts. Rebuild in a scratch project and verify the cooked result. Record source and licence for new texture sets. Reuse the proven parts in the remaining cottages, then one deeper room at a time. Give each location its own wear pattern and silhouette. Budget dedicated environment art and character art time separately. Estimate the remaining rooms from the actual time to finish one frontage and one bay.

## Review and performance gates

Use the [Windows prerequisites](../README.md#play-on-windows) and run from the repository root in PowerShell 7. For a fresh playable package use

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](routes.md#make-a-character) first.

Walk the road, circle the well, open the shop, complete Bryn's lesson, descend to Runa and turn back. Check that lighting changes smoothly, the signs remain readable and no new dressing blocks movement, prompts or the door swing.

For the [repeatable capture and timing review](camp.md#review-evidence) use

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Camp -ReviewVault -NoPlay
```

* Compare three warmed runs per version on the same machine, serially to avoid GPU contention. Use separate timing and screenshot passes. Record outdoor, descent, camp and climb p95 and p99 frame times, frames over 16.67 ms, worst hitches and peak graphics memory. Inspect thin grass and roof edges in motion.
* Proposed gate for the existing 1440p Epic reference machine is p95 at or below 16.67 ms in each segment. Investigate worse hitch counts even if p95 passes. The [older packaged review](hollowmere-review.md) recorded 9.06 ms outdoors and 10.82 ms at the campfire at p95 on an RTX 3090. Rebaseline before allocating any headroom. Lower-end hardware remains unqualified.
* The [prior renderer comparison](rendering.md) found modest fill for roughly 2.9 ms extra with Lumen diffuse lighting in camp. Nanite architecture with conventional shadows was particularly slow in that trial. Revisit those options only for a visible remaining problem, using the revised street and bay. Avoid changing every renderer setting at once.

**First decision point** — review the same shop and smithy frames after phase 1. If shade and surface separation improve but the scene still looks artificial, spend the next effort on street shape and planting. If the shaded side still disappears, resolve the lighting before producing more assets.
