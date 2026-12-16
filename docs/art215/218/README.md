# SHOP-20 · Turned feet

[#218](https://github.com/barnabyg/fierceRPG/issues/218) · [Register](../../asset-register.md#provisions) · Codex · 16 December 2026, 19:53 UTC

Extend [both trios](../../art192/195/README.md) at I4, provisional Q3 P3 (4), target Q4. In RightAngle on main 55d4deb the light streaks radiate down the bevel. Look for continuous grain across a darker stained foot with a narrow shadow at the board, keeping the post visible in the cheek opening. Use the existing [shelf study](../../art192/193/README.md#target) for the helmet hierarchy. Adapt project Heartwood locally at zero cost. Preserve the turnings, shelf, original crests, lighting and stock. Reject floating edges, lost profiles, new flashes, unrelated mapping changes or loss of focus on the trade pan. Check LeftExit, counter, aisle, front and nearest oblique. Reserve RightExit for review. Inherit the [#215](https://github.com/barnabyg/fierceRPG/issues/215) frame budget and combined checks.

## Manual check

From the repository root on [Windows with Unreal 5.9 and build tools](../../../README.md#play-on-windows), use PowerShell 7.

```powershell
pwsh -File Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions by the well. At the pan, turn quickly both ways. Approach each helmet bay, lower your gaze and sidestep along the board. Expect six separate dark stained feet resting on the board, visible posts and no bright stripes crossing the cheek openings. Return to Halvar, leave dialogue, return and buy a Rowan tonic for 8 of 10 marks. From the door look back to each side. The cheek rims and crests should stand out above the feet.

## Repeat the finish

In a clean checkout follow the [two-pass build and import](../../art192/193/README.md#reproduce-one-piece), keeping only Provisions.uasset. In [sallet.py](../../../Scripts/Village/sallet.py) keep the existing 40-sided turning. Use Heartwood directly to avoid the beam projection in [joinery.py](../../../Scripts/Village/joinery.py). Project the grain across the broad bevels in XY and along steeper faces in XZ or YZ on a 115 cm repeat. Use room coordinates to vary all six cuts. Tint with 724326, reducing RGB to 38% at board level and returning to full colour 11 mm above it. The dark edge is fixed vertex shading. It relies on the stand staying on its shelf.

An initial per-vertex XY/XZ split produced a degenerate tangent warning on import. Rejected before packaging. Selecting the projection per face keeps vertical and horizontal surfaces from collapsing to lines in UV space. Both subsequent Unreal imports passed. [check_grain.py](../../../Scripts/Village/check_grain.py) matched 275,227 Provisions triangles, three other meshes and ten texture files between Blender 5.2.2 LTS runs. Against a fresh 55d4deb export, material and position matched on every Provisions triangle. All 7,176 changed mappings were Heartwood, 1,196 per stand, at X −70, −22 and 26 cm and Y ±395 cm. Each starts at Z 130.5 cm on the [7 cm board centred at 127](../../../Scripts/Village/shop.py) and ends at 154. This comparison excludes vertex colours.

## Packaged Market

| View | 55d4deb | Stands only |
| --- | --- | --- |
| Counter | [Left](Before/LeftCounter.jpg) · [Right](Before/RightCounter.jpg) | [Left](After/LeftCounter.jpg) · [Right](After/RightCounter.jpg) |
| Aisle | [Left](Before/LeftAisle.jpg) · [Right](Before/RightAisle.jpg) | [Left](After/LeftAisle.jpg) · [Right](After/RightAisle.jpg) |
| Front | [Left](Before/LeftFront.jpg) · [Right](Before/RightFront.jpg) | [Left](After/LeftFront.jpg) · [Right](After/RightFront.jpg) |
| Angle | [Left](Before/LeftAngle.jpg) · [Right](Before/RightAngle.jpg) | [Left](After/LeftAngle.jpg) · [Right](After/RightAngle.jpg) |
| Exit | [Left](Before/LeftExit.jpg) · [Right](Before/RightExit.jpg) | [Left](After/LeftExit.jpg) · [Right](After/RightExit.jpg) |
| Turn and walk | [Shelves](Before/Shelves.mp4) | [Shelves](After/Shelves.mp4) |

Both Windows Development builds passed Market. Epic at 100%, HUD on, 90° FOV, fixed 60 Hz. Control recorded before edits at 19:18 UTC. All 15 Shelves still poses and 684 film poses matched. Stills rendered at 2560 × 1440 and shown 1520 px wide. The 30 fps films use a downscaled 1440p control and a native 720p trial for capture speed. Use stills for grain and contact. For a full-resolution replay use [the Shelves protocol](../../art192/193/README.md#reproduce-one-piece).

**Keep for combined review.** RightAisle and RightFront show the clearest gain. The light strips beneath the cheeks give way to narrower catches on dark wood. The right window still picks out the post. Across both front and oblique pairs all six feet touch the shelf with a dark lower edge and no visible gap or buried bevel. At close range grain direction still changes at the collar. At the counter and left exit the difference is slight. At the reserved right exit the bases no longer make a bright row under the rims. Both cabinets, neighbouring pots and lit pan remain distinct. The leftward sweep from the pan shows no obvious new flash in downscaled frames 40–79. Frame strips cannot establish real-time motion.

Keep provisional Q3. The walk looks down at the feet from standing height. Check a lower viewpoint, free turns both ways, Visit, trade, performance and independent grading in the combined review. No conclusion on reuse beyond this placement.

| Work | Estimated active agent minutes | Overlapping machine time or wait |
| --- | ---: | --- |
| Brief and baseline | 1 | 15 s fresh FBX, shared controls counted in #215 |
| Rejected projection | 1 | 40 s export and import |
| Corrected finish, both bays and mapping checks | 2 | 90 s two imports and comparisons |
| Notes and preparation | 1 | 3 min package and 9 min GPU queue |
| Capture and review | 1 | 3 min recording and conversion |

£0 spent. Existing project materials, no purchases, subscriptions or outside assets added. No human time measured, service costs unknown. Combined work accounted separately.
