# The Hollow Vault · combined art review

[Assessment history](../../asset-register.md#assessment-history)

[#190](https://github.com/barnabyg/fierceRPG/issues/190) under [#165](https://github.com/barnabyg/fierceRPG/issues/165) · 15 December 2026 · Windows Development · **Visual and review gaps deferred**

[Owner walk and launch command](Play.md) · [39 family decisions](Families.md) · [Five scenes and rebuilds](Review.md) · [Final measurements](Retest.md) · [Effort and spend](Effort.md) · [Register](../../asset-register.md)

The approach to Bryn is still the weakest part of the route. More varied crowns and a broken road edge won the skyline and path comparisons. The sun gate and well still dominate the first sightline. At close range the seated pose and nearby tiered branches look stiff. The shop shelves, worn ferry planks and bell read more clearly. No Q4 awarded. [Recorded work](Effort.md) totals roughly 330 active agent minutes and £0 new spend.

## Remaining priorities

The original 23 families and 16 unknowns now have provisional grades. Three unknowns qualified during review. The [family ledger](Families.md) preserves their original cohort and remaining checks.

| Priority | Count | Next work |
| --- | ---: | --- |
| P1 | 3 | VIL-02, VIL-17 and NPC-01 each score 10. Test near branches, ground contact and the seated pose one change at a time. Judge from the road as well as beside Bryn. |
| P2 | 17 | Start with FX-02 and VLT-14 at 6. Check the square glint and striped gantry under movement. Fifteen more families score 5, including both newly assessed stations and speaker behaviour. |
| P3 | 13 | Keep the remaining shop, wreck, bell and interface checks visible. Earlier P1 and P2 membership still counts for acceptance. |
| P4 | 3 | Petals, smoke drift and shelf pieces need another near review. |
| Keep | 3 | Preserve the roadside bench, consumables and assigned portraits. These meet their Q3 goal provisionally. |

SCN-01 is separately Q2 P1. SCN-02 and SCN-04 hold Q3 P2. SCN-03 and SCN-05 hold Q3 P3. The [independent review and blind comparisons](Review.md) separate a relative preference from the absolute grade. Some results changed after the first review.

## First integration and corrections

The [96d61dc review](Review.md) covers all six automated checks in one package. [All 57 segment p95 measurements](Timing.md) passed. Every Shop walk nevertheless acquired an extra hitch near 9.51 s compared with both historical and fresh controls. Bryn’s greeting lost its integrated blind comparison. The two findings required separate corrections.

* [Smithy fir](../174/README.md#fir-behind-the-smithy--15-december-2026) · 528a30f narrows one crown. The [window](../174/fir/BrynGreeting.jpg) and [reverse stall](../174/fir/RowBack.jpg) reappear. Check collision clearance by the trunk. The underlying branch repetition, contact and pose concerns remain.
* [Shop transition](../167/README.md#shop-timing-correction--15-december-2026) · b9e3b83 removes shadows from the shelf bounce and reduces its range. The trial removed the new spike in all three walks, back to 15 over-budget Shop frames in total against 15 in the fresh control. The older 14.2 s cluster remains a separate concern. The [recess](../167/bounce/Turn.jpg) is flatter despite clearer stock.

## Corrected package · 9b2e5b1

[All 57 p95 measurements passed](Retest.md), including the Shop correction. Check the remaining tail risks separately. Journey A and B, Market and Deep pose files matched their 96d61dc counterparts byte for byte. These are direct retest observations, separate from the [blind review](Review.md).

| Scene | Result |
| --- | --- |
| SCN-01 | [Reverse stall](FinalRowBack.jpg) now clears the trunk. [Teal fruit](FinalFruit.jpg) still overlaps foliage. [Square](FinalSquare.jpg) directs attention to the gate, and [Home](FinalHome.jpg) exposes dark facades. |
| SCN-02 | [Greeting](FinalBrynGreeting.jpg) restores the background window. [The sign](FinalSmithy.jpg) still stands out beyond the well. The pose remains stiff. |
| SCN-03 | [Goods](FinalGoods.jpg) retains shelf and cabinet separation. [Halvar](FinalMerchant.jpg) and the [pan prompt](FinalScale.jpg) read clearly. |
| SCN-04 | The [fire](FinalArrival.jpg) still leads the eye before Runa comes into view. All three [mural symbols](FinalChamber.jpg) stand apart. |
| SCN-05 | No new obstruction in the [basin](FinalBasin.jpg), [wreck](FinalStern.jpg), [bell](FinalBelfry.jpg) or [lock](FinalLock.jpg). The lock frame matches the first PNG byte for byte. The survey cannot exclude interaction defects. |

### Automated coverage

In the same packaged build, 22:25–23:12 UTC, RouteDirect and RouteChapel passed. Journey, Market including Visit, Vault, Deep including motion, Equipment Turn, Overlap, [Shop](FinalTrade.jpg) and Smithy passed. [Vault views](FinalHearth.jpg) and the supplementary Camp and Gate profiles remain separate from the three benchmark walks. One Camp diagnostic measured p95 11.30 ms, p99 12.18 ms, worst 26.68 ms with five frames above budget. Gate measured 11.69, 12.30 and 18.09 ms respectively with one over budget. These one-off diagnostics have no corresponding memory series.

### Matched retest

A fresh blind comparison with 96d61dc favoured the corrected package in four pairs. Five tied. All 663 Visit poses matched. Letters identify 9b2e5b1 in each pair.

* [Greeting](FinalBrynGreeting.jpg) B and [reverse stall](FinalRowBack.jpg) B won for the open window and clear path. [Shelf at frame 435](Visit3.jpg) A and [turn at 465](Visit4.jpg) A won for separate pots and a wall with less black. The reviewer still perceived depth. The maker found the [recess flatter](../167/README.md#shop-timing-correction--15-december-2026). Retain Q3 and check this turn in motion.
* [ExitShop](FinalExitShop.jpg) A tied with a washed-out exterior in both. [Goods](FinalGoods.jpg) B, [Scale](FinalScale.jpg) A, [counter at 185](Visit1.jpg) B and [pan at 395](Visit2.jpg) B tied. Halvar and the cue remain clear. The [reserved angle](FinalReserved.jpg) still clears the sacks.

### Current-source repeatability

The second maker reran [TestGrain](../../../Scripts/TestGrain.ps1) from a clean 9b2e5b1 checkout with Blender 5.2.2. [All ten textures and 32 mapped meshes matched](Grain.txt), including 32,620 Manor faces, the three firs, both stalls, the well, the shop, both wreck meshes and the unchanged windlass. This confirms repeatability from current inputs. The first import of [old Manor](../172/README.md) moved knots because that package predated stable mapping. The earlier positions cannot be recovered exactly from the old recipe. [Reimport records and their limits](Review.md#reproduction-and-placement-limits) remain applicable. The two corrections change runtime placement and lighting only.

## Owner decision · 15 December 2026

> Accept the documented visual and review gaps as deferred and make the PR ready if technical checks pass

The decision covers 36 below-goal families, including firs, outdoor shadows, Bryn’s pose, lock materials and reflections. It also covers missing professional footage, independent full-speed review and human play. All 39 have provisional grades. The decision preserves those grades and follow-ups. Technical checks, regressions, cost and reproducibility remain subject to verification.

### Deferred checks

1. **Human play.** [Complete the route](Play.md), including interruption, trade, crafting, shield overlap, free turns, contact and the return. Check shimmer, label timing and the actual collision limit. No human result recorded.
2. **Quality by family.** The [family ledger](Families.md) names each residual defect. Manor runoff tied and both arrival light trials were rejected. Equipment was deliberately preserved. Basin wetness lacks an isolated preference test. Early shop comparisons mix lighting with stock. The revised pier and keeper gain in some views and lose in others. Resolve conflicting views before wider reuse.
3. **Independent comparisons.** Obtain comparable professional footage for normal, near and full-speed views, particularly first-person wreck, lock and encounter examples. Grade before revealing controls. Repeat missing matched pairs at the same interaction state, including held-back angles. [Earlier references](../references.md) compare specific attributes. Frame samples cannot establish continuous motion.
