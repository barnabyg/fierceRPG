# Halvar’s provisions shop · Environment art pilot

**First trial reviewed · 14 December 2026.** See the [results, costs and recommendation](halvar-pilot/economics.md) and [living production guide](environment-art.md). Hold expansion pending visual corrections and manual verification. No purchases. The original protocol follows.

The decision at the end is which parts of the process to adopt, revise or drop before tackling another location. Deliver a playable shop, the evidence for that decision, a production time breakdown and a purchasing recommendation. A failed experiment still needs a cost record.

## Questions and decision criteria

| Question | Evidence required |
| --- | --- |
| Does the process produce a convincing room? | Blind comparison favours the revision in the entrance and interaction views, with no material regression elsewhere. Record the separate judgement against professional references, including the weakest view. |
| Does visual design help production? | Name design decisions taken from the concept, discarded details, time spent and rework. Compare one concept-led piece and one direct adaptation descriptively. Different objects cannot establish a causal time saving. |
| How much work does each asset take? | Every attempted asset has an ID, outcome, direct time by stage and linked shared costs. Show first piece, variants and repeated placements separately. |
| What should we buy? | Show the best result using existing or free resources, the remaining gap and the incremental price and expected benefit of each proposed purchase. Zero purchases is a valid result. |
| Can we repeat it? | Rebuild the family and produce another usable variant from the recorded inputs. Reserve a cross-location verdict for a subsequent trial. |

## Brief and boundaries

Halvar sells provisions to travellers heading into the mountains. Daylight from the casement falls across a counter polished by daily use. A half-wrapped order beside the ledger suggests a sale in progress. Reserve the clearest silhouette for Halvar and keep the bronze trade pan easy to find. Group stock by use, with quiet timber and plaster between groups. Retain the green and gold identity of Provisions.

Work inside the existing shop. Preserve the approach, doorway and swing, runner, conversation framing, sightlines, interaction volumes, stock for sale, prices and lighting outside. Keep Halvar’s model, animation and dialogue fixed. Avoid changing shared materials globally. Record character limitations separately if they affect the verdict. Bryn’s smithy is a possible follow-up, outside this trial.

## 1. Freeze the control

Use the [Windows prerequisites](../README.md#play-on-windows), PowerShell 7 and FFmpeg for the full review. Record the revision, local differences, hardware, graphics settings, active build and time. The [old shop comparison](market/Shop.jpg) predates [later shelf changes](graphics-quality-plan.md). Start with fresh evidence.

From the repository root, build and capture the baseline, then repeat for the final candidate.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market
pwsh -File ./Scripts/ReviewMarket.ps1
```

Check that each command succeeds before continuing. Immediately preserve each run from `Saved/Checks/Market` under a distinct directory such as `Saved/Checks/HalvarPilot/00-baseline` or `01-jar`. The next run reuses filenames. Keep poses, clean and HUD frames, logs, film and timing CSV together. Use `-Preview` on ReviewMarket for stills after packaging interim changes. It does not rebuild the game.

| View | Check |
| --- | --- |
| Approach from the well, captured manually | Sign, door, exposure transition and access |
| Goods | First impression, route, shelf rhythm and focus on Halvar |
| Merchant | Pottery at dialogue distance, background and hand clearance |
| Scale | Pan, prompt, counter finish and contact shadows |
| ExitShop | Return path, outside brightness and door clearance |
| Reserved manual view | Stand just inside the door against the left jamb and look diagonally along the counter. Save pose and FOV with the baseline. Repeat only at final review. |

Compare poses with the actual baseline. Record the map, light and exposure settings, resolution, FOV and settling period for manual shots too. Supplement the Market film with a continuous entrance-to-exit walk to check exposure, motion and occlusion. If a pose cannot be matched, flag it.

## 2. Set the target before building

Collect three to five comparable real gameplay views of shop interiors, including a counter close-up. Record sources and distances. Rank three visible problems in the current build. Provisional suspects are repetitive stock, competing highlights and uniform wear. Replace these hypotheses if the captures disagree.

Generate two interpretations of the clean Goods view within the brief and one related pottery sheet. Select a direction, annotate the three features worth reproducing and note implausible details. Keep the generated target distinct from the gameplay reference set. If image generation is unavailable, proceed from references and mark that part unverified.

## 3. Run a small production trial

Inspect [shop.py](../Scripts/Village/shop.py) first. It already has `pot`, `stoneware`, `stock`, `dry_goods` and `accounts`. The shop exports multiple objects together as `Provisions`, with `TradePan` separate. Track distinct designs even when they share an Unreal package. Freeze the work list after diagnosis and log any substitutions with reasons.

| ID | Proposed work | What it measures |
| --- | --- | --- |
| F01 | Shared pottery profiles, clay and glaze controls, family sheet | One-off investment for the family |
| P01 | One lidded jar at the counter, designed from the sheet | First complete piece including import and corrections |
| P02 | Narrow-neck bottle using F01 | First additional form |
| P03 | Broad storage crock using the recorded recipe | Repeat effort and missing instructions |
| T01 | Adapt the existing counter lip and finish directly from observed wear references | Cost of improving an existing asset without a separate concept |
| D01 | One folded wrapping sheet beside the existing ledger | Small bespoke prop outside the pottery family |
| S01 | Stock arrangement, lighting and room review | Scene work and placement cost, counted separately |

1. **First piece.** Place P01 in one existing position. Keep the camera, surroundings and light fixed. Compare silhouette first, then surface response. Check the nearest view and entrance. Stop expansion if the improvement is invisible and reassess the priority.
2. **Reuse.** Build P02 and P03 separately. For P03 follow the recorded instructions and log every repair or undocumented choice. Reimport and check that the earlier pieces survive. Count recolours and copies as placements unless they require a distinct authored finish.
3. **Different work.** Test T01 and D01 separately. Keep the pan unobstructed. If a paid surface looks promising, apply the purchasing test below before committing to it.
4. **Room.** Arrange accepted stock into functional groups. Capture the result before changing light. Then try one lighting adjustment if needed. Review at gameplay speed. Keep only visible gains. After two failed attempts on one defect, change method or record the gap.

For changes to the existing shop generator, use Blender 5.2, Python 3.12 and Unreal editor scripting as described in the [shop rebuild notes](shop.md). Run `pwsh -File ./Scripts/RebuildShop.ps1` before repackaging. Check generated differences for unrelated changes. Record any additional material or dependency rebuilds.

## Record effort as work happens

Start the log before collecting references. Keep a row per work interval, including failed experiments. Use UTC timestamps and minutes. At each stop, record the output and why another pass was needed. Include review and user interventions. A suggested log header follows.

```csv
id,attempt,stage,actor,start_utc,end_utc,active_min,wait_min,intervention,output,outcome,rework_reason
```

- Use stages for research, concept, modelling, materials, import, placement, review and corrections. Identify human, agent and unattended machine work separately. Record unavailable measures as unknown and label estimates. Agent elapsed time does not measure human labour or billable compute.
- Charge unique work directly to the asset. Put reusable family work in F01, room work in S01 and common capture or tooling setup in a separate setup row. Charge a shared build once. Record failed attempts against the item that caused them.
- Report active minutes by actor, build/render waits, elapsed start-to-finish time excluding pauses, review rounds and human interventions. Never add overlapping waits to active effort to derive elapsed time.
- For each asset show direct minutes, rework included in those minutes, family dependency, accepted placement count and verdict. Report P02 and P03 individually and their mean. Allocate F01 across accepted distinct forms only for a second, fully allocated view. Keep unallocated costs visible if none pass.
- Reconcile total effort by actor to setup + family + direct attempts + scene work. Never add allocated figures back into that total. Report the next-room estimate as a range using observed variant times, with assumptions for new families and scene work explicit.

## Purchasing test

Start with **zero incremental spend**. Check existing materials and suitable free sources first. Investigate paid options only for a named deficiency. Prioritise generic textures and reusable tools over individual props. Obtain approval before any purchase. Use a licensed trial or sample where available. An untested option remains a forecast.

| Record for each candidate | Required detail |
| --- | --- |
| Identity and rights | Resource, vendor URL, quote date, licence, seats, source redistribution, packaged use and rebuild implications |
| Money | Original currency, tax, one-off price, renewal terms, exchange rate/date if converted, actual payment and receipt reference |
| Benefit | Defect, free alternative, comparison evidence, integration minutes, affected asset IDs and plausible future uses |
| Decision | Reuse, make, buy, defer or reject, with approval status and reason |

Report the **actual pilot outlay** once per purchase, with already owned resources and optional proposals separate. List metered generation or service charges separately from asset purchases where known. Show both upfront spend and recurring obligations. Do not treat a missing quote as zero.

For each reusable purchase show cost per distinct design at actual use and at 5 and 20 uses. For example, a hypothetical £30 texture set used on three designs costs £10 per design today, £6 at five and £1.50 at twenty. The cash outlay stays £30. Report savings in minutes unless a labour rate is agreed. Compare integration and cleanup time with making the equivalent finish. Recommend the smallest worthwhile basket and show the consequence of buying nothing.

## 4. Verify and decide

For a manual playtest, run this single command from the repository root after regenerating changed art.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](routes.md#make-a-character) first.

From the well, enter Provisions. Talk to Halvar, close the conversation and aim at the pan. Open Buy, confirm three items and the untouched 10 marks, then back out. Check Sell, leave without spending, close the door and return. Expect distinct prompts, unobstructed movement, readable stock and a second greeting. Follow the [shop checks](shop.md#repeat-the-walk) for automated interaction and trade regressions.

Use the [blind review](environment-art.md#6-review-and-learn) before revealing the design history. Compare all three warmed Market runs on the same hardware and settings. Report Shop p95, p99, worst frame and frames above budget, plus regressions elsewhere. The [review script](../Scripts/ReviewMarket.ps1) requires every segment’s p95 to stay at or below 16.67 ms. Keep timing separate from recording. Leave other hardware unverified.

Publish matched before/after pairs, the selected concept where permitted, the weakest view, motion evidence and reproduction steps. Include the effort breakdown and purchase register even if the result falls short. Give separate verdicts for quality, playability, performance and reuse. Distinguish within-family reuse from untested cross-location repeatability.

Finish by updating the living guide with evidence for each retained or dropped step. Recommend another iteration, a targeted acquisition or a second-location trial. Advance to Bryn’s smithy only after the shop meets the visual standard and gameplay and performance checks pass.
