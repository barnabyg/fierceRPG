# Provisions · What the first room cost · 14 December 2026

| Packaged view | Control | Candidate |
| --- | --- | --- |
| Goods | ![Bright displays flanking Halvar](baseline/Clean-Goods.jpg) | ![Halvar stands out against plaster](final/Clean-Goods.jpg) |
| Scale | ![Repeated pots around the pan](baseline/Clean-Scale.jpg) | ![Three forms and a half-wrapped order](final/Clean-Scale.jpg) |
| Weakest turn, 15.5 s | ![Stock against the side wall](final/Turn-baseline.jpg) | ![Lost shelf detail](final/Turn-final.jpg) |

**Iterate here. Buy nothing.** In the first packaged comparison (`031d43d` control, `aa0a6a3` candidate), the new counter and pottery read better, but the turn away from the pan loses the upper stock. The [lighting follow-up](#shelf-light-follow-up) recovered the outlines. Defer Bryn’s smithy until quality, playability and performance all pass.

[Control walk](baseline/Visit.mp4) · [Candidate walk](final/Visit.mp4) · [Six blind pairs, HUD, timings and manual check](review.md) · [Rebuild](scene.md#reproduction) · [Capture](control.md#reproduce-the-comparison) · [Brief](../halvar-art-pilot.md)

| Gate | Verdict | Evidence and limit |
| --- | --- | --- |
| Visual quality | Partially met | One fresh agent preferred Goods, Scale, Merchant and the reserved diagonal. Two ties. The turn regressed. Mirrored displays and repetitive timber fall short. A direct comparison against verified unmodified [references](control.md#reference-board) remains open. |
| Playability | Partially met | Packaged Market and eight gameplay checks passed. After a launch timeout, manual steering reached only the road view. Finish the [two visits by hand](review.md#repeat-by-hand). |
| Performance | Met | All 15 segments per build passed 16.67 ms p95 on the test machine. The worst Shop frame rose from 21.11 to 23.16 ms. Other hardware unverified. |
| Within-family reuse | Met | Two additional forms survived import with earlier pieces intact. The crock needed judgement about thickness and facing but no recipe repair. Cross-location reuse unverified. |

## Shelf light follow-up

**14 December 2026.** [One local light](review.md#shelf-light-correction--14-december-2026) restored the upper jar bodies on the [turn](correction/Turn.jpg). A second blinded agent favoured the correction over the original control in Goods, Scale, Merchant, Turn and Reserved. Approach and ExitShop tied. [Shop p95](review.md#corrected-performance) stayed below 10 ms. Nine packaged scenarios passed. The visual and playability gates remain partial given repeated surfaces, an unverified reference comparison and the outstanding manual route. Reuse unchanged. Keep the light and iterate here.

[Separate correction intervals](correction/effort.csv) cover 5.72 estimated active minutes (4.95 correction agent, 0.77 blind agent) and 14.63 raw machine minutes (1.93 Setup and 12.70 S01). The blind times are approximate. The art check covered 15 min 38 s of a 15 min 55 s span. The separate montage regression check adds 7.15 Setup machine minutes for 21.78 raw waits in all. Including it gives 22 min 04 s of logged activity after merging overlaps within a 22 min 21 s span. No human intervention, purchases or new commitments. Metered services unknown. These follow-up figures exclude code review, tooling edits and report preparation. They do not enter the original totals or forecast below.

## Where the minutes went

Estimated active agent minutes through #144, including failures. A dash means no quantified minutes. The last column is raw job minutes for tracing individual costs only. Jobs overlap.

| ID | Research | Concept | Model | Materials | Import | Place | Review | Correct | Light | Active | Raw waits |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Setup | – | – | – | – | – | – | 9.97 | 2.35 | – | 12.32 | 38.11 |
| F01 | 0.72 | – | 0.20 | 0.52 | – | – | 1.41 | 0.37 | – | 3.22 | 0.38 |
| P01 | – | – | 0.15 | – | – | 0.75 | 2.36 | – | – | 3.26 | 7.56 |
| P02 | 0.37 | – | 0.28 | – | – | 0.08 | 0.57 | – | – | 1.30 | 0.55 |
| P03 | – | – | 0.28 | – | – | 0.08 | 0.45 | – | – | 0.81 | 0.54 |
| T01 | 1.27 | – | 0.33 | 0.38 | – | – | 2.31 | 1.07 | – | 5.36 | 6.18 |
| D01 | 0.97 | – | 0.22 | 0.10 | 0.17 | 0.37 | 2.47 | 0.62 | – | 4.92 | 7.09 |
| S01 | – | – | – | – | – | 0.80 | 13.50 | 0.33 | 0.29 | 14.92 | 17.12 |
| Total | 3.33 | – | 1.46 | 1.00 | 0.17 | 2.08 | 33.04 | 4.74 | 0.29 | 46.11 | 77.53 |

**Actor check.** Setup 12.32 + family 3.22 + direct designs 15.65 + scene 14.92 = **46.11 known agent minutes**. No human intervention logged. The coordinator was an agent. Reference research, generator activity and the first manual launch have unknown effort. The totals exclude those unknowns and unlogged coordination.

| Actor and attempt log | Active min | What the cost includes |
| --- | ---: | --- |
| [Baseline](control.csv) | 10.95 | Supplement the missing walk, then recover from jamb collision. Four machine review runs including the stalled visit. |
| [Jar](jar.csv) | 6.48 | [F01 and one P01](jar.md). Retry the stock trace with the shell present (0.15 active in placement). Close the knob and fix types in F01, then reimport P01. |
| [Variants](variants.csv) | 3.48 | [One P02 and one P03](variants.md), no repairs. Includes 1.37 Setup. Shared package and checks add 3.43 raw wait once to Setup. |
| [Counter](counter.csv) | 4.51 | [One T01](counter.md). First export failed before the material slot existed. Second passed. |
| [Parcel](d01.csv) | 4.92 | [One D01](d01.md). Correct collapsed UVs and paper contact, then a cord type error. |
| [Scene](scene.csv) | 7.86 | [Dress, Corrected, Grain, Light](scene.md). Fix quill contact and heraldry, then add edge grain after coordinator feedback. Of these 7.86 minutes, 0.85 is T01 finish rework. Its import and preview add 1.60 raw T01 wait. |
| [Review, blind, coordinator](review.csv) | 6.26 + 1.00 + 0.65 | S01 final capture, assessment and manual retry. Shared package and source checks in Setup. |

**Elapsed check.** Merge overlapping UTC intervals across all 150 rows of the seven linked logs, skipping the unknown end. The 21:10:00–22:42:23 UTC span covers 92 min 23 s. Logged activity covers 75 min 31 s, leaving 16 min 52 s outside those intervals. Some gaps contain integration. Of the covered time, **63 min 32 s** contains machine or generation waits (3,800 + 125 − 113 overlapping seconds). This includes concurrent agent work. Raw rounded waits are 75.46 machine + 2.07 generation, split across import 29.29, review 45.85, placement 0.32 and concept 2.07. Never add these to active minutes for a delivery estimate.

Separately, integration on `771221e` took 23.6 and 22.9 s for rebuilds, 9.9 s Portable, 70.1 s packaging and 69.9 s Preview. Baseline Verify ran about 22.5 min concurrently. Keep these coordinator timings and [report preparation](economics.csv) outside comparable production costs. No complete end-to-end labour or compute total is available.

## What to repeat

[Daylight](Daylight.png) resolved quiet flanks, grouped stock and a light backdrop. [Amber](Amber.png) competed at the ceiling and lanterns. The [pottery sheet](Pottery.png) settled the three silhouettes, stepped lid and glaze boundary. Discard invented openings and use actual clearance to size each piece. [Prompts and selection](control.md#entrance-concepts) cost 0.67 recorded review minutes plus 0.83, 0.86 and 0.38 raw generation waits respectively. Prompt preparation is unknown. T01 used wear references directly. These different jobs cannot establish time saved by generation.

- **First jar from scratch** took 6.48 active including all F01. Additional forms averaged 1.055 direct (0.545 raw wait). Including their shared setup, the pair took 3.48 active.
- **Family allocation** divides F01 by three accepted designs. [Allocated active / raw wait minutes](variants.md#costs) are P01 4.33 / 7.69, P02 2.37 / 0.68 and P03 1.88 / 0.67, rounded independently. Family total 8.59 active before common Setup. Only P01 includes its own package and preview. Keep room and common costs separate.
- **Placement** took 0.80 active for the scene batch including side displays. The [85 vessels](scene.md#placement-catalogue) comprise 27 jars, 25 bottles and 33 crocks including the originals. The 82 extra copies add no designs. Individual copy cost was never isolated.

**Another room, conditional forecast.** Allow roughly **39–47 known active agent minutes** for similar coverage and one comparable scene pass. Carry Setup 12.32, S01 14.92, one adaptation 5.36 and one bespoke prop 4.92. Low end adds two variants at 0.81 each using an existing family (39.14). High end adds a new family and first piece at 6.48 plus two variants at 1.30 each (46.60). Assumes the same tools, shared builds and review burden. Excludes waits, human review, integration, unknowns and further rounds to reach professional quality.

## Purchase register · 14 December 2026

| Category | Record |
| --- | --- |
| Existing | Project generators, materials, Blender and Unreal under existing terms. [Original inputs and rebuild dependencies](jar.md#workshop-recipe). No added seats or source redistribution requirements. |
| Paid | No orders or payments recorded in the trials. No receipts to reconcile. £0 upfront, £0 new renewals. |
| Services | Metered image and agent charges unknown. No labour rate agreed. |
| Proposed | Empty basket. No paid trial, quote or approval. No vendor terms to assess. |

Incremental asset outlay per distinct design is **£0** at five actual designs, five uses and twenty uses with the same inputs. The pottery family alone cost £0 extra across three designs. Existing tool costs and services are excluded.

The lighting correction required no purchase. Repeated wear remains. Next test a local roughness mask using [existing timber](counter.md). If wear still repeats, evaluate a reusable surface sample across boards before buying any prop. Apply the [purchasing test](../halvar-art-pilot.md#purchasing-test) to any named candidate, including dated price, tax, seats, renewals, modification, packaged and repository rights, rebuild and measured integration time. Require explicit approval before spending.
