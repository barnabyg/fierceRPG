# VIL-17 · Hollowmere bank light · 16 December 2026

[#198](https://github.com/barnabyg/fierceRPG/issues/198) · [register](../../asset-register.md) · I5 Q2 P1 to Q4. Codex began at 09:44 local on 0aa6e50, then fast-forwarded to f220d7b for the [#197 trunks](../197/README.md). Since aa0287a the local bank fill follows the same [recipe](../../art165/170/README.md) while the firs, shop and Bryn have changed. Use the fresh packaged #197 family as control. The same tree packages, terrain, [Market path](../../../Source/HollowVault/MarketTest.cpp) and outdoor light carry over. The combined branch adds the helmet prototype and changes to Bryn. Treat those two comparisons as regression checks only.

Recover shaded stone beyond the positive Y fir and define contact between its feet and the bank. Preserve façade contrast, distant haze, bright square and gate, trade and smithy readability. Check Shutters, Eaves and FirBase, Road and Square and reserve Home for the return. Keep the established paths and interaction volumes. Budget from #192, three serial 2560 × 1440 Epic runs at 100%, p95 ≤16.67 ms in every segment.

## Test and target

On the [prior Shutters](../196/ForkShutters.jpg) the positive Y trunk merges into black stone from 9.8 m. At [1.47 m](../196/ForkFirBase.jpg) the roots sit on bright, even turf beside a black wedge. Look for a change of tone beneath the roots and continuous stone detail at the back without losing the wall braces. Use the [Medieval Dynasty comparison](../../art165/references.md) for legible foreground bark in shade, ignoring its dirt road and brighter sky.

Adapt [existing sky bounce](../../../Source/HollowVault/VaultVillageArt.cpp) with the same blue and reduced specular response. Keep the existing sun, atmospheric haze, exposure and road lights. FirSpire at (−3330, 1530, 290) cm remains between Manor and ShutterHouse. Ground at 301 cm, collision bank at Y 1780 cm. Keep seed 731, the same 107 trees and all placements. No new geometry, support, UVs, material, rights, imports, generated study or paid source needed.

From the repository root in PowerShell 7 with the [Windows Unreal 5.9 prerequisites](../../../README.md), build and launch with one command.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Look for the sun gate and Provisions on approach. Pass right towards the cart and walk between the houses, strafe around the trunk and inspect the stone beyond. Look up past the blue shutter before returning. Expect shaded roots, a continuous bank and lit but distinct roof supports. Greet Bryn, enter the shop, turn towards each shelf from Halvar, buy an item, return outside and look back from the gate. Check for clear eyes and prompts, depth behind the stock, no abrupt exposure change and layered peaks above the signs.

## Lighting trial

In the [#197 approach](../197/Shutters.jpg) the trunk blends with the rock. At the [feet](../197/FirBase.jpg) a stark edge cuts across the bank, a sliver of sun gets through under the stone and the fine root fan barely casts a shadow. The [façade](../197/Eaves.jpg) keeps its shutter but falls to black just beyond the trunk. At 09:49 split the alley light by direction. Keep a dim bounce under the overhang and let the opening towards the road cast shadows across the roots. Expect the dark area to break up into readable surfaces. Watch for clipped plaster and an implausible second shadow.

### Rebuild and camera positions

Use the manual build above without -Launch for unattended work. There is no asset export step. The [lighting code](../../../Source/HollowVault/VaultVillageArt.cpp) places one movable spotlight at (−3460, 1080, 532) cm, pitch −15°, yaw 74°, source radius 54 cm, 24° to 64° cone, intensity 40 and 10.5 m reach. It shares the soft falloff and sky colour of the existing point lights. The cone points away from the road. At 10.5 m radius it cannot reach Bryn or the shop door. It adds one shadow-casting local light, so review cost from the alley and as the lane first comes into view.

Use [#197 capture steps](../197/README.md#play-and-capture). Run on Windows Development, Epic D3D12, 2560 × 1440 at 100%, fixed step 60 Hz. With the same helper add -ProvisionsVisit and -CastVisit with a fresh GUID to Market for both crossings. Record the Equipment daylight turn with -EquipmentTurn and -CastDayTurn, fixed 60 Hz without sound. Retain 1600 × 900 HUD stills and 1280 × 720 video at 30 fps. Listed outdoor frames use horizontal FOV 90°, roll zero, one second settle. BrynGreeting uses 67°. Positions in cm, angles in degrees.

| Pose | X | Y | Z | Pitch | Yaw |
| --- | ---: | ---: | ---: | ---: | ---: |
| Shutters | −3456.595 | 557.405 | 455.150 | 5.566465 | 54.503698 |
| FirBase | −3456.595 | 1455.477 | 455.150 | −37.359571 | 30.484115 |
| Eaves | −3456.595 | 1455.477 | 455.150 | 13.594552 | −0.775607 |

### Attempts

1. Replace the old point fill at (−3410, 1240, 541), radius 740 and intensity 20, with the spotlight above and a smaller bounce at (−3260, 1550, 377), radius 580 and intensity 7. [Pilot Shutters](PilotShutters.jpg) separates the trunk and wall. [At the base](PilotFirBase.jpg) the dark wedge breaks into a long cast shadow and a dim back wall. [Eaves](PilotEaves.jpg) gains a shadow over the plaster. The manor at the right edge of [the approach](PilotAlley.mp4) loses much of its rafter detail. Revise.
2. Spread the bounce towards the road to keep detail under both roofs. Use (−3300, 1310, 417), radius 840, intensity 10. Keep the same casting light. Share sky response settings between both light types. Recheck the four other sky fills in Journey and Market.

## Packaged comparison

Both lighting trials use f220d7b and the [#193 prototype](../193/README.md). The subsequent [left](../194/README.md) and [right](../195/README.md) stock entered integration after packaging. The new Market switch -ShelfVisit is off. The same default route and -FirBase path apply as in #197.

| Control | Trial 2 | Observation |
| --- | --- | --- |
| [Shutters](../197/Shutters.jpg) | [Approach](Shutters.jpg) | The trunk reads below the last skirt against shaded ground. The frame on the right regains the horizontal beam missing in the pilot. Black patches persist under the overhang. |
| [Feet](../197/FirBase.jpg) | [Near](FirBase.jpg) | A continuous shadow leads from the dark side of the roots towards the bank. Ridges now read on the right. Flat ground and the bright seam under the bank persist. |
| [Eaves](../197/Eaves.jpg) | [Looking up](Eaves.jpg) | The lower spray casts across the plaster, with readable side braces and strong contrast beneath the leaves. Blue shutter stays bright. |
| [Alley](../197/Alley.mp4) | [In motion](Alley.mp4) | At 0, 1, 2 and 3 s the bark separates earlier, then darkens under the skirt. The lowest spray still catches strong light near the shutter. |
| [Road](../197/Road.jpg) · [Square](../197/Square.jpg) | [Road](Road.jpg) · [Square](Square.jpg) | SCN-01 retains the haze layers, broad warm paving, readable sign on approach and open sun emblem. The cart hides much of the new pool and the well still blocks the forge. |
| [Reserved](../197/Home.jpg) | [Return](Home.jpg) | Pitched roofs and distant peaks remain separate above both signs. The forge is dark below its eaves. The new light cannot reach the smith. |
| [Bryn](../197/BrynGreeting.jpg) | [Greeting](BrynGreeting.jpg) | SCN-02 keeps both eyes visible above the dialogue choices. The pose and gaze changed independently of #198. |

Both packages passed RouteChapel and RouteDirect. The pilot and second trial passed Market with -FirBase at the same three logged poses and produced 120 frames each. Camp with Journey passed on the latter. Reuse [the Journey poses](Journey.poses) with the same walk in integration. Judge the road and return separately from the close views because other houses face different directions.

Market passed all [19 poses](Market.poses). [Jetty](Jetty.jpg) preserves window frames against the lit manor with the shaded trunk at left. [RowBack](RowBack.jpg) still has an open aisle from the [earlier angle](../197/RowBack.jpg). The right stall wall remains very dark. SCN-03 keeps a dim [doorway](Doorway.jpg) with a legible prompt. At [Goods](Goods.jpg) the cabinet interiors still recede behind the counter as in [#197](../197/Goods.jpg). [Scale](Scale.jpg) retains the bronze rim and trade prompt. Equipment passed, with six samples across the [150-frame turn](DayTurn.mp4) showing the blade and hands against the bright road, under the well and towards the shaded shop.

[Visit](Visit.mp4) passed both crossings and the checks for conversation, restored view and trade focus. In 12 samples at two-second intervals from the [approach](Approach.jpg), the counter emerges from shadow by 6 s and the right shelves keep readable outlines through the turn at 16 s. The exit at 18 s is very bright against the dark lintel. The road regains texture by 20 s. Check the speed of adaptation manually, especially on exit. This review predates the final [crown correction](../196/README.md), so repeat the alley in the integrated build.

## Decision

Keep the light for the one gap. The integration reviewer provisionally graded the near result Q3 for the root shadow and visible trunk, with heavy eaves and a remaining black recess at the back. This reviewer knew the old result. VIL-17, VIL-02 and SCN-01 remain Q2 P1. VIL-05 and SCN-02 hold Q3 P2, SCN-03 Q3 P3. See [assessment history](../../asset-register.md#assessment-history).

The gain is local. Inspect the overhang and remaining side walls before copying this treatment. Manual strafe, purchase, sustained motion judgement, a fresh independent grade against professional gameplay before blind comparison, clean combined rebuild and three serial performance runs remain open under [#192](https://github.com/barnabyg/fierceRPG/issues/192). The samples cannot establish absence of flashes between frames or responsiveness. Check the added shadow cost before accepting. No separate performance claim.

### Effort

About 72 min elapsed from 09:44, estimated agent minutes 2 brief and control, 1 setup, 1 first light, 1 revision and 5 review, coordination and documentation. About 7 min machine time for two packages, 12 min capture and encoding, 43 min remaining for shared editor and GPU queues after overlap. No manual intervention, purchase, quote or commitment. Service charges unknown. Count the shared controls, profiling and final review once at the parent.
