# VIL-02 · Fir trunks at Hollowmere · 16 December 2026

Codex · [#197](https://github.com/barnabyg/fierceRPG/issues/197) · [Register](../../asset-register.md) I5 Q2 P1 to Q4. Started 09:07 local. Improve the existing fir family at all [107 placements](../196/README.md). Keep the palette, upper silhouette, terrain, collision, route and lighting. Reuse project bark and mesh tools. New trees or a purchase would require replacing the crown and would leave the projection issue unresolved. No new designs or materials.

The [#196 packaged bank](../196/ForkFirBase.jpg) fails at the front root. A hard line cuts across the bark where it meets the trunk, three equally broad tips dive into the turf and grain mirrors across the stem. Expect a single fluted trunk with a wrapped texture to carry the grain through the flare and taper the tips at soil level. Test first at FirBase in fixed daylight. Check Shutters and the approach in motion, both road directions, Bryn’s window, reverse stall and shop. Reserve Home for the end. Keep each Epic 1440p segment within 16.67 ms p95 on three serial runs under #192.

## Baseline and build

From f72df02 the game inputs match the [#196 fork](../196/README.md#packaged-comparisons). Use its three close poses and alley motion as controls, plus the earlier broad family for the wider context. The broad frames predate a change to two tiers on Spire. They cannot isolate root differences at long range. The project’s [pine bark](../../camp.md) stays in M_Bark. The existing [fir design](../../art165/166/README.md) supplies the species and scale. No generated study, extra dependencies or spend.

From the repository root with PowerShell 7, Blender 5.2.2 on PATH, Unreal 5.9 and the [Windows prerequisites](../../../README.md), use [Build and repeat](../../art165/166/README.md#build-and-repeat). Use Village/FirSpire.uasset as the sole package for the pilot, then Village/Fir*.uasset. Retain only these three assets. The staging project regenerates the village. Keep the neighbours and materials there.

The [generator](../../../Scripts/Village/valley.py) uses cm, Z up and a ground pivot with Y mirrored by VaultCuts. Follow the existing lean from −46 to 1030 cm. The six old height draws (70–108 cm) now shape one trunk. Seed + 2 controls reach, twist and breadth. Twist fades to zero at the valley between neighbouring roots. A first numerical check of the Spire seed exposed reversed angular order across one valley without this fade (−0.049 rad at ground level). Discard that version before packaging. The pilot has two repeats around the trunk, one every 98 cm down the surface. The narrower crown stem compresses the pattern. Colour darkens over the last 50 cm.

## Play and capture

From the root with the same prerequisites except Blender, prepare and launch with

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Follow the road past the cart. Enter the alley on the right, approach the trunk and look down. Strafe along the bank. Expect bark furrows to continue into the turf and no sudden step or snag at the roots. Check the stall path, Bryn’s window and the shelves inside Provisions. Return along the road from the arch and look for branches obscuring signs or flashing in motion.

Capture with the [review helper](../../../Scripts/ReviewVault.ps1) using the [same settings as #196](../196/README.md#control-and-test). Use Invoke-Walk with -JourneyViews -UseFixedTimeStep -FPS=60 on Market, adding -FirBase and -CastAlley with a fresh GUID for the close pass. Use Camp with -Journey for the return. Run serially under Enter-GpuReview. Frames are reduced to 1600 × 900 and motion to 1280 × 720 at 30 fps.

## Trials

1. The [pilot on Spire](Pilot.jpg) replaces seven overlapping solids with one continuous surface. Against [the fork](../196/ForkFirBase.jpg), the abrupt patch across the near root and mirror line up the trunk disappear. The bark is finer. The two front ridges run out at almost identical distances, giving a star shape. Revise the spacing of the tips.
2. Allow narrower roots to fall away faster. Vary the extra reach from 19 to 61 cm and swing by up to 0.21 rad within each sector. Transfer to Fir and FirMantle with their existing seeds. This leaves the trunk above 110 cm and the crown identical to the pilot for a given profile.

### Surface check

Compare two fresh Blender exports with [check_grain.py](../../../Scripts/Village/check_grain.py). All 21 meshes matched by material, corner location and UV including duplicates. Needles.png matched byte for byte. Against an export before editing all 618,020 mapped faces of the other 18 meshes matched. Subtract the two fir surface multisets per profile. Exactly 508 old Bark faces disappear (52 trunk and six times 76 root faces) and 1,244 appear. Compare the UV pairs at shared positions on those new faces, excluding the planar end caps. All 624 points per tree agree in V and either agree in U or differ by exactly two tiles at the wrap. This tests source continuity, not texture filtering. The initial scratch check undercounted the old triangles by 48. Corrected the count to include every triangulated cap and repeated the comparison.

| Profile | Sites | Before | Repeated mapped faces |
| --- | ---: | ---: | ---: |
| Fir | 27 | 3,667 | 4,403 |
| FirMantle | 35 | 4,531 | 5,267 |
| FirSpire | 45 | 4,561 | 5,297 |

No new slot, map or lighting cost. At full detail this adds up to 78,752 triangles across the valley before culling. The lower cap is now horizontal at −46 cm. Width stays below the [crown envelopes](../196/README.md#trials-and-reproduction) with the largest root radius at most 92 cm. Runtime scale, yaw, seven collision banks and all [placements](../../../Source/HollowVault/VaultVillageArt.cpp) are unchanged. Collision uses independent proxies. Surface contact in distant, obscured placements remains unverified.
## Packaged results

Windows Development. Both Route tests passed with the pilot and family. The family passed Camp with Journey (24 poses), Market (19) and the FirBase alley (3). The pilot and family use the same three close poses. FirBase is 1.47 m horizontally from the pivot at 90° FOV, pitch −37.36°. Compare the controls under [#196](../196/README.md#packaged-comparisons).

| Control | Family | Observation |
| --- | --- | --- |
| [Near](../196/ForkFirBase.jpg) | [Near](FirBase.jpg) | The grain continues past the crosshair into the roots. The right toe reaches further than the [pilot](Pilot.jpg). Tips still form a regular fan. No open gap at the soil. |
| [Shutters](../196/ForkShutters.jpg) · [Alley](../196/ForkAlley.mp4) | [Shutters](Shutters.jpg) · [Alley](Alley.mp4) | At half-second then one-second intervals the base emerges late from shade. No detachment seen. The dark bank behind the trunk remains hard to read. |
| [Eaves](../196/ForkEaves.jpg) | [Eaves](Eaves.jpg) | Finer bark below the fork, exposed branch stub still angular. |
| [Road](../196/Road.jpg) · [Square](../196/Square.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | Open road and sun emblem. The change at ground level gets lost behind the stalls and plants. |
| [Reserved return](../196/Home.jpg) | [Home](Home.jpg) | Smithy and Provisions signs read in the opposite direction. |
| [Reverse](../196/RowBack.jpg) · [Smith](../196/BrynGreeting.jpg) | [Reverse](RowBack.jpg) · [Smith](BrynGreeting.jpg) | Path open beside the skirt. No branches across the smith or behind the prompt. |
| [Shop](../196/Goods.jpg) · [Exterior](../196/BackRoof.jpg) | [Shop](Goods.jpg) · [Exterior](BackRoof.jpg) | Rear tree clear of interior shelves. |

### Decision

The integration reviewer rated the near roots provisional Q3 for continuous grain down each foot, citing sparse ground cover and lost shadow detail at Shutters. Keep the continuous trunk provisionally for these placements. Improvement partial at the near bank, unproven in deep shade. VIL-02 and SCN-01 hold Q2 P1. VIL-09, SCN-02 and SCN-03 hold Q3 at P3, P2 and P3 respectively. [Register history](../../asset-register.md#keeping-it-current). The automated routes passed. Manual strafe, contact at every placement, independent reproduction and the combined poses after other #192 changes remain unverified. Use the [parent review](https://github.com/barnabyg/fierceRPG/issues/192) for independent grade against gameplay before blind preference, performance and final disposition. No standalone timing claim.

About 38 min elapsed from 09:07. Estimated agent time 1.5 min setup and control, 1 min first model, 1 min correction and transfer, 2.5 min review and documentation. Machine and queue time about 32 min after overlap, including an expired 18 min GPU wait, roughly 1 min additional GPU queue, and about 5.5 min of captures. Reused the package after the queue expired. No human interventions, purchases or commitments. Count combined review and profiling once at the parent.

## Root spread · 16 December 2026

Started 10:52 local. The independent comparison favoured the fine bark at [Eaves](Eaves.jpg) but preferred [the heavier feet](../196/ForkFirBase.jpg) and [their approach](../196/ForkAlley.mp4). The new control at 3c79689 keeps the mixed crowns. At [the base](../196/Mixed/FirBase.jpg) the lit front root stops noticeably sooner and the two toes bunch under the trunk. Test whether longer ridges with fuller shoulders hold their weight on [the approach](../196/Mixed/Alley.mp4) without bringing back the join. Keep the earlier budget, placements, materials, collision and mixed crowns.

Use the build and play steps above. For the [first spread](Spread.jpg) replace the old range with 52–76 cm of extra reach, taper vertically with exponent 3.25 and vary the cross section independently with exponents 4–7. This targets roughly 62–82 cm from the axis at the alley soil line. The tip narrows while the upper shoulder stays broad. Copy only the three fir packages.

The first packaged pass restored reach against Mixed but the two near roots were almost equal and pointed. Both packaged Route tests and Market passed. Revise the contact patch. Alternate shorter ridges (45–60 cm extra) with longer ones (66–82 cm), allow 0.24 rad of bend and round the top of each ridge by easing its profile (exponents 5–8). Integration added the #198 daylight before this second pass. Use [its base](../198/FirBase.jpg) and [motion](../198/Alley.mp4) to distinguish lighting changes from the roots. That control predates the mixed crowns.

Two Blender 5.2.2 village exports matched on all 21 meshes and Needles.png using check_grain.py. Against a separate 3c79689 export, every changed face including UVs lay at or below 1.10 m. Fir, Mantle and Spire retained 3,515, 3,103 and 3,265 identical faces respectively. Portable passed.

### Revised feet

Both packaged Route tests passed on the second trial with 62d5ed4. Market passed at [Shutters](Reach/Shutters.jpg), [the foot](Reach/FirBase.jpg) and [Eaves](Reach/Eaves.jpg). The lit left root extends across the turf again and the shorter toe has a broader end. The [older fork](../196/ForkFirBase.jpg) still has a thicker front tip. The grain now follows the longer shoulders without a join. Fine bark remains visible under the branch at Eaves. In the [four-second approach](Reach/Alley.mp4) sampled every half second from 120 frames, the two shoulders separate as the player passes the shutters. No gap or abrupt jump seen. The bank still has a bright sliver behind the trunk.

Keep for combined review. Hold all grades above pending independent comparison and the full route. Manual contact at all sites and performance remain unverified. About 16 minutes elapsed since 10:52 including roughly 4 minutes of active work and 12 minutes of build, inspection and capture waits after overlap. GPU queue about 2 minutes. The editor briefly locked a package during the first import. Copied all three staged meshes after the editor test finished. No outside intervention or spend.

## Rejection · 16 December 2026

Both blind reviewers preferred the [shorter roots](../198/FirBase.jpg) and [their approach](../198/Alley.mp4) over [Reach](Reach/FirBase.jpg) and [its approach](Reach/Alley.mp4). The other comparisons tied. The control also differs above the trunk. Restore the three fir meshes and generator from the parent of e14040d, keeping the mixed crowns and continuous bark with the shorter feet. Check that combination in the integrated package. The [spread trial](#root-spread--16-december-2026) remains here for comparison only.
