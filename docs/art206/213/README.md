# Hollowmere · combined check · 16 December 2026

[#206](https://github.com/barnabyg/fierceRPG/issues/206) · [#213](https://github.com/barnabyg/fierceRPG/issues/213) · [Register](../../asset-register.md) · [Free play](Play.md) · [Independent votes](Comparisons.md) · [Frame cost](Timing.md) · [Rebuild](Reproduction.md) · [Effort](Effort.md)

Three partial gains. All three families remain **provisional Q2**, goal Q4, importance 5 and score 10 each. Preserve the lower judgement where reviewers differ. No new priority points for scene ratings.

## Decisions

| Family | Starting main 850fb3f | Combined fcecd24 | Next test |
| --- | --- | --- | --- |
| VIL-02 | Thin distant leader, layered skirts, continuous bark and shorter roots. | Keep the [fuller roadside leader](../207/README.md), [short hanging sprays](../208/README.md) and [variation across three meshes](../209/README.md) at 107 existing sites. Clearer forks and droop on turns. Sky gap shrinks at FarRoof. Eaves and RowBack still show broad triangles. | Try a second angle on one flat lower fan. Protect skyline spacing, shutter clearance and bark. Turn close to the tips against the sky and plaster. |
| VIL-17 | Attached root shadow but black bank below the rock. | Keep [one narrow bounce](../210/README.md). Rock, bark and turf separate locally at Q3. The upper notch and wall by the stall stay too dark. Pale paving on exit. | Check local occlusion under the ledge and the doorway transition separately. Preserve shadow contact and distant haze. |
| NPC-01 | Seated weight and early greeting work. Fingers lie straight and parallel. | Keep [relaxed fingers and cuff fit](../211/README.md) on Bryn only. Near and side contact locally Q3. Preserve [early attention and existing turn](../212/README.md). Obscured fingertips and fixed-looking gaze limit assessment. | Watch the eyes and hand contact around immediate Leave, re-entry and the turn to work at normal speed with the HUD. Check the lesson cue with a new player. |

The [three split still judgements and disputed Alley](Comparisons.md) give no consensus for a restoration. Retain the narrower gains visible beside shutters, on pans and at the base. The [wide light](../210/WideEaves.jpg), [first upper fans](../207/README.md) and [draft with seed drift](../209/README.md) stay rejected. No extra changes for tied neighbours.

## Scenes

**SCN-01 · Road and market · Q2 held.** Hazy peaks read behind separate rooflines. Paving leads to the cart, both awnings and shop sign. The well masks the forge, repeated pale ground cover catches the eye and the gap beside the stall remains black. An independent Q3 still judgement does not settle the disputed fir and shade views. [Before the light](../209/Eaves.jpg) and [after](../210/Eaves.jpg) show the protected skirt. Compare [the bank](../209/FirBase.jpg) with [the directed bounce](../210/FirBase.jpg). On the [return](AlleyReturn.mp4) a low spray cuts across the camera near 1.5 s. The cart and sign clear, followed by the street and shaded wall.

**SCN-02 · Bryn’s workplace · Q3 held.** The forward lean, uneven wrists and warm brick help separate Bryn from the tools. The hearth is black beside the bright hammer. Check the [tree behind the seated figure](../209/BrynGreeting.jpg), the [hand after acceptance](BrynAnvil.jpg) and both station prompts on the [manual route](Play.md). The closest hand view was inconclusive.

**Shared neighbours.** [Provisions](Visit.mp4) holds Q3 provisionally. The doorway darkens around 4.5 s and pale paving nearly washes out at 18.5 s before recovering by 20.5 s. No blind preference for either crossing. Halvar, cabinets and stock remain visible. The darkest helmet, angular teal crest and dark corners still need work. Leave SHOP-20, VLT-14 and FX-02 on the [shortlist](../../asset-register.md#what-to-work-on-first).

## Matched capture

Windows Development packages, D3D12, Epic, 2560 × 1440, 100% scale, TAA. Capture at fixed 60 Hz with 90° field of view and 1 s still settle. Use the linked component recipes and [Journey](../../../Scripts/ReviewJourney.ps1) and [Market](../../../Scripts/ReviewMarket.ps1) walks. Linked films are reduced to 768 × 432 at 30 fps. Review samples do not establish real-time stability.

Compared the logged filename, position, rotation, field of view and settle time in order. All 24 Journey, 19 Market, 3 Alley, 31 Smithy including repeats, 15 shelf and 2 Visit entries matched. Frame numbers and camera poses matched on all 120 frames each of LoftPan, RowPan, FairPan, RidgePan and Alley, plus all 663 of Visit.

The [interruption](Interruption.mp4) and [lesson](Lesson.mp4) use the HUD. All common dialogue camera records match starting main, including 81 greeting frames, 185 interruption, 111 lesson and 180 reminder. The scripted Smithy check passed through re-entry, reminder, iron purchase and the subsequent station prompt. Shelf inspection used stills at the 15 shelf positions. No combined shelf sweep comparison.

### Follow-up controls · 16 December 2026

Repackaged 850fb3f with only [MarketTest.cpp](../../../Source/HollowVault/MarketTest.cpp) and [SmithyTest.cpp](../../../Source/HollowVault/SmithyTest.cpp) from fcecd24 to run the same routes against the original art and light. Compared with the existing fcecd24 films at 1600 × 900 and 30 fps. Frame numbers, positions, rotations and fields of view matched in order throughout each take. The [259-frame lighting control](../210/BeforeAlleyReturn.mp4) belongs to the earlier experiment.

Self-review of selected frames, starting main on the left and combined on the right. No new [blind votes](Comparisons.md#preferences) or grade changes.

| Take | Matched frames | Observation |
| --- | ---: | --- |
| [StreetPan](StreetPanPair.jpg) | 120 | At 2 s the well still masks the forge and the gate stays visible to its left. Little difference in the distant crowns at this scale. |
| [AlleyReturn](AlleyReturnPair.jpg) | 270 | At 1.5 s the old foliage hugs the left wall. A narrow spray now cuts diagonally down from the upper right towards the cart. The cart and path remain visible. |
| [BrynSide](BrynSidePair.jpg) | 187 | The prompt covers the nearer wrist in both films. Bryn looks up at frame 105 and back towards the forge by frame 150 in both. |

**Local regression on exit.** The spray spans frames 44–68 inclusive (0.83 s). The camera holds still through frame 65. The spray shifts right as walking starts and clears by frame 69. This can persist if the player pauses. On the [inbound approach](AlleyPair.jpg), close tips briefly cross the rock at frame 100 without the same sustained diagonal over the path. Test both directions after changing the low fan.

## Owner decision · 16 December 2026

The owner explicitly deferred the three Q4 shortfalls for #206, including disputed close foliage, the dark recess and bright exit, fixed-looking gaze, missing matched professional footage, continuous independent playback and [human free play](Play.md). “Yes, record the deferrals and mark ready if green” makes readiness conditional on passing technical checks, including combined verification. No visual upgrade or waiver of technical failures.
