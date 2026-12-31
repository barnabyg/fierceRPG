# Environment art production guide

**Living guide · 18 December 2026.** Follow the [asset library strategy](asset-library.md) when choosing new work. The [Containers trial](trial320/decision334.md) demonstrated transfer to a clean Unreal consumer. The family remains provisional Q3.

Our first goal is to develop flexible, high-quality assets for future games and expansions. Use The Hollow Vault to prove how they work in play. Preserve its first-person scale, sun motifs, warm firelight and cooler daylight in the game. Keep distinctive motifs and local lighting choices separable from reusable construction. Use ordinary gameplay from an unmodified 2011-era RPG such as Skyrim as a quality reference for construction, material response and detail at comparable distances. Design original places and objects.

Use this guide for production decisions. Keep the brief, measurements, exceptions and verdict for each location in its own review. The [previous graphics programme](graphics-quality-plan.md) records earlier experiments.

## Capture retention

For joint work with fierceAssets on this PC, keep private library evidence under `D:/FierceAssets/Archive/fa<number>/`, using the parent specification number. Keep temporary worktrees and builds separate from the archive. Do not create numbered folders at the drive root or publish private evidence in the game repository. Game captures still use the locations below.

The batch coordinator owns cleanup. At the start, record the revision, task-owned paths and free bytes on each affected volume. Keep each run's raw captures in `Saved/Checks` or its temporary packaged game's screenshot folder until review finishes. Give each take a unique ID and record its command, frame count, rate and output path.

1. **At handoff**, stop task-owned processes and inventory ignored and untracked files. Retain the original control, final and held-out views, named stills, reviewed clips, failed or disputed cases, poses, settings, logs, timings, rights, costs and decisions. Keep exact files referenced by hashes, receipts or open investigations. Keep the current playable build, user saves, local settings, source assets and pins. Only approved evidence goes into Git.
2. **After merge**, check the merged revision and the retained evidence. Match each temporary numbered `Cast` sequence to its log by take ID and fully decode its reviewed movie. Check frame count, order and intended rate. For joined clips check segment boundaries. Only discard intermediate frames after those checks succeed and when no raw frame is required. If the match is uncertain, keep the raw take or archive losslessly with frame count, dimensions, rate and a matching decoded pixel hash. Keep exact original files where file hashes matter.
3. Remove only the completed task's redundant staging, cooked copies, build intermediates and obsolete test binaries. Resolve paths first, reject links outside the task and check tracked files and other worktrees. Never clear all of `Saved`, shared caches or a drive by age or size. Leave active, paused and uncertain work intact.
4. Keep a local inventory mapping removed takes to retained evidence and checksums. Reopen the retained outputs and report free-space changes per volume, exceptions and their next review trigger. Keep final evidence for the life of the decision. Review exceptions at the next handoff. A pause permits inventory only.

## Start here for each asset

First decide what can transfer and what belongs to the location. For a reusable design, name a second use, choose the controls it needs and plan the [library checks](asset-library.md#library-acceptance) alongside the sequence below. For a game-only change, explain the local need. Keep the existing build working during extraction.

Find or create each affected game design in the [asset register](asset-register.md). Agree its importance, current quality and target. Use the same game ID throughout the issue, record and review. Link the library family and release separately when available.

Copy the [asset record](asset-record.md) into the task issue or the location’s review folder. Give each distinct design a stable ID even if several share one Unreal mesh. The person making the change owns the record. Link the room’s existing brief, references, tests and costs wherever they still apply. A placement or recolour can be a row in the family record.

| Task | Start with | First decision |
| --- | --- | --- |
| New design | A gameplay frame of the intended space, with a simple proxy if needed | Does the silhouette fit, read at play distance and leave the route clear? Select or generate a target before detailing. |
| Improve an existing asset | The current packaged asset in its weakest view | Name one visible defect. Predict what a single change will improve and what must stay unchanged. |
| Variant or reuse | The accepted family recipe and a frame of the new placement | Can the documented controls produce it? Record missing steps and treat changes to the shared recipe as a separate trial. |

### Production sequence

| Step | Work | Evidence needed to proceed |
| --- | --- | --- |
| 1. Brief | Start the effort log. Capture the baseline and choose the main view, nearest view and regression checks. | A specific player-visible goal, fixed constraints and a measurable performance budget inherited from the location or agreed for this trial. |
| 2. Target | Choose the design and relevant quality references. Mark what to adopt and ignore. Verify [private reference access](asset-library.md#private-review-checklist) before authoring. | A silhouette, scale, construction and material description another maker can follow, with both reviewers' access checks recorded privately. |
| 3. Source | Compare reuse, adaptation, making and buying. Inspect a likely finish on one representative section at the intended scale. | Chosen method, rights, cost and editable source. Check repeated copies if planned. Get approval before spending. |
| 4. Build one | Check proportions in place, then construction, surfaces and wear. Export, import, place and reimport. | One playable example survives a rebuild. Inspect the generated diff for unrelated changes. |
| 5. Compare | Capture the same views and motion. Change one cause per attempt and log the result. | Keep a visible gain, revise a specific defect or revert a failed change. Reconsider the cause after two misses. |
| 6. Decide | Check gameplay and timings. Record the verdict, costs, rebuild steps and next action. Update the [register and history](asset-register.md#keeping-it-current) in the same PR. | A stated scope of acceptance, evidence links and a reproducible recipe or a reason to stop. |

For one ordinary prop, compare it in context at the intended and closest distances. Check any affected collision, interaction, lighting or performance. For a new family, shared finish or room pass, also check other users of the change, a held-back angle, motion and independent review. Reuse a valid room benchmark for unchanged costs and explain why it applies. Remeasure changes to geometry, draw calls, shading, texture memory, lighting or placement density that could affect the budget.

Before showing the previous build, give an independent reviewer the candidate in normal play, the agreed study and comparable professional gameplay. Record a provisional grade, the first thing they notice and specific gaps in shape, materials, lighting and motion. Flag missing or unmatched references. Lock that assessment before a randomised comparison with the baseline. Keep the absolute grade and the preference separate. A player rejection reopens the grade even after a unanimous comparison.

When generated art becomes a texture source, save the exact image and prompt with the project. Record the projection and inspect steep sides, reverse faces, painted highlights and lower mip levels. Verify both the in-game asset and any inventory portrait after reimport. See the [display and armoury example](equipment/refinement/README.md).

For new work, follow the [jar recipe](halvar-pilot/jar.md) and its [two variants](halvar-pilot/variants.md). For an improvement, see the example below.

### Worked example · Provisions runner

This short record reconstructs the [runner trials](halvar-refinement/README.md#material-trials) from the published evidence. It shows how to link shared details without duplicating a room report.

| Field | SHOP-06 · Runner · improvement · 15 December 2026 |
| --- | --- |
| Goal | At [Goods](halvar-refinement/Control.jpg), notice Halvar before the rug. Keep the approach clear and preserve the eye height at trade. Use the quiet centre and woven border from [Daylight](halvar-pilot/Daylight.png). |
| Trial | Replace the painted motifs with [plain cloth](halvar-refinement/plain.jpg). The marks disappear but the trade camera drops 9.56 mm. Reject the flat surface. |
| Revision | Project the pattern across the [restored pile](halvar-refinement/pile.jpg). Trade eye height returns. The [final diagonal](halvar-refinement/Reserved.jpg) remains 0.4 mm higher. |
| Recipe | [Linen atlas](../Scripts/Village/finishes.py), [runner geometry](../Scripts/Village/drapery.py), [shared rebuild and capture steps](halvar-refinement/README.md#reproduce-and-play) and [manual visit](halvar-second-pass.md#manual-visit). |
| Decision | Keep in Provisions. The [blind reviewer](halvar-refinement/README.md#blind-review) saw Halvar first in the combined room. The rug’s individual contribution was not isolated in that vote. [Performance passed](halvar-refinement/README.md#performance-and-gameplay). Manual play and independent reproduction remain unverified. |
| Cost | [Estimated direct work](halvar-refinement/README.md#effort-and-buying-decision) was 1.28 agent minutes including corrections. Shared Linen setup was 0.60 minutes. No new asset spend. |

## 1. Establish what the player should see

Walk the location in the game before editing. Write a brief that fits on one screen. Name the occupants, recent activity, construction, palette, light sources, first focal point and areas that should stay quiet. Mark the entrance, route, destination, interaction distances, door swings and clearances. Decide what must remain unchanged.

Keep three kinds of evidence together.

| Evidence | Purpose |
| --- | --- |
| Baseline and current gameplay | Show exactly what changed in the player's view. |
| Selected concept | Describe the intended design and the decisions that matter. |
| Three to five comparable gameplay references | Set an independent standard for quality. Record sources, distances and any known mods or presentation differences. |

Capture the approach, entrance, interaction and reverse views. Hold one additional angle out of iteration. Record revision and local changes, build type, map, camera poses and FOV, resolution, quality, exposure, weather, time of day and settling time. Capture clean and HUD views where possible. Record motion and comparable frame times separately. Keep raw evidence under `Saved/Checks` and publish selected, redistributable comparisons following the [market review](market/README.md).

Check that the camera actually faces the edited surface. If identification uses up a reserved view, name a replacement before tuning. For example, [Roots faces the later dressing](art225/232/README.md). Shrine identified the original fan, so Apse became the reserved sidestep. Let a moving effect complete a cycle before turning away.

If capture fails, repair the capture path or use clearly identified editor evidence for iteration. Mark missing checks unverified. A Blender render can diagnose a surface. Only the game can show whether the surface works in context.

## 2. Design before producing

At thumbnail size, check silhouettes, light and where the eye goes first. At play size, look for scale, repetition, contact, surface response and signs of use. Walk past the subject to find defects hidden by a still. Rank the three most distracting differences from the references. For each, record **view → symptom → likely cause → cheapest test → expected visible result**.

Use image generation when there is a design decision to make.

1. For a location, start from a clean gameplay frame where permitted. Lock the camera, openings, character position and interaction space. Ask for two distinct interpretations of the brief under plausible game lighting.
2. For a family of objects, generate a coordinated sheet at a common scale. For a distinctive object, select a silhouette first, then request the views and surface details needed to model it. Reuse an approved family sheet for routine variants.
3. Check invented geometry, inconsistent views, impossible illumination and missing gameplay features. Set real dimensions independently. Annotate what to keep, change and ignore. Save the chosen image, prompt, source, tool/version and settings or seed where available.
4. Compare the model with the design from matching angles. Judge the finished scene against gameplay references. A generated target can be attractive yet unsuitable for play.

Skip generation when an existing design answers the question. Record the time and revisions it costs and which decisions it resolves. Do not upload project material to external services without authorisation.

## 3. Choose the production method

Inspect existing assets, generators and licences first. Prioritise visible benefit at the intended distance, likely reuse and total integration effort.

| Need | Starting method | First check |
| --- | --- | --- |
| Walls, stairs, openings and timber | Modular Blender parts with shared dimensions, pivots and snapping | Depth, support and silhouette from the route |
| Pottery and furniture | Authored profiles or detailed components with controlled variants | Distinct forms and believable construction |
| Stone, wood, soil and cloth surfaces | Existing or scanned PBR sets and Unreal material instances | Real scale, grain, roughness and tiling |
| Terrain, rocks and planting | Compatible scans or specialist collections | Ground contact, transitions and cost in motion |
| Unique ornament or drapery | Sculpting, simulation or concept-assisted 3D followed by cleanup | Shape, topology, folds and shading up close |
| Wear, damp and grime | Masks, vertex paint or decals | A credible cause at each location |

**Buy resources with broad use.** Prefer versatile textures, material libraries and tools. Consider specialist collections where they save substantial work. Make ordinary individual props by default. An exception needs a clear advantage over making or adapting the item. Check free and already licensed options first.

Before proposing a purchase, show the defect it addresses, alternatives, dated price, currency, taxes, seats, renewals, integration time and realistic reuse. Check rights for modification, game distribution and the actual source repository separately. Keep restricted source files out of Git. Explain how another developer can rebuild and play from a clean checkout. Reject incompatible dependencies. Obtain explicit approval before spending.

### Fit a surface before committing to it

Start with the closest library example. Inspect a representative section in the weakest light, then rotate several copies if the design will repeat. Check grain scale, end cuts, hardware, highlight width and visible seams. Use existing evidence where it matches. If the controls solve the problem, record the settings and continue. If they cannot, keep a local finish or propose a specific library improvement. The [pail trial](trial320/decision334.md) shows why a custom finish can be the right choice even when sharing saves storage.

For ordinary work, make one design and record geometry, mapping, finish, integration and rework separately. Count a design once across its placements. When a decision to expand depends on claimed savings, use the [controlled material comparison](material-comparison.md) before either maker starts. Keep the geometry identical within each comparison and rotate makers across methods.

## 4. Prove one asset in Unreal

Take one representative piece through source, export, import, placement, capture and reimport before producing a batch. Keep editable sources and generation settings separate from intermediate exports. Follow the project's convention of checking in required game assets. Confirm a rebuild preserves intended edits.

When a prop moves from the player view to a shop display, check its outline and colour blocks at counter distance before copying small relief. Compare each bay under its own lighting, then check the greeting and turn away. In the [equipment trial](equipment/combined/README.md), broad grain and diamonds carried across both bays. The left paint stayed dark and the greeting hid the right bay.

For generated meshes, compare geometry and material assignments separately from texture coordinates. Match faces by material and corner positions, preserving duplicates, then include the UV at each corner. In [Provisions](shop02/review/README.md#what-transferred) unchanged geometry and seed still allowed grain to move on nearby furniture. Name the packages expected to refresh and the smaller set to retain. Check the diff against a clean starting point before restoring any generated neighbours.

When adapting Heartwood, align the grain with each board and check the result on both sides under the local lighting. In a curved hull, follow the chord of each plank. Compare wet edges and dry highlights against adjacent boards. On moving joinery, check contact and seam visibility both at the prompt and after passage.

For changes to the shared village joinery or texture placement, run `pwsh -File ./Scripts/TestGrain.ps1` from the repository root with Blender 5.2 on PATH. It exports the shop, smithy and village twice into fresh folders and compares every mapped face and generated PNG. See the [grain check](shop02/grain/README.md) for interpretation. When changing a design, also compare unaffected neighbours against the previous revision. Two identical runs cannot detect a consistent but unwanted change from an earlier design.

| Check | Acceptance evidence |
| --- | --- |
| Shape | Correct dimensions, orientation and origin. Silhouette and bevels hold up at the nearest intended view. |
| Surface | Normals, UV seams, texel density, grain direction and material slots checked. No obvious stretching or repeated landmarks. Roughness reads under two light angles. |
| Placement | Stable grounding, plausible joints, clearance and collision. Prompts still select the intended object. |
| Runtime | Inspect transitions, flicker and shadows in motion. Record material, mesh and texture costs if they affect the budget. |
| Reuse | A second placement or variant works from documented inputs. Reimport preserves scale, assignments and interactions. |

When a repeating mark crosses unrelated objects, inspect the material slots and each source map before adjusting geometry. Test a plain replacement beside an untreated neighbour. On walkable meshes compare the player poses after a surface change. A few millimetres of relief can affect the camera when the render mesh carries collision.

Maintain the family record with owner or source URL, licence and attribution, modifications, editable path, Unreal path, rebuild command, units, material controls, variation limits, intended viewing distance and a gameplay example. Link the private catalogue from the [asset record](asset-record.md) and record shared dependencies once. Keep rejected trials in the experiment record.

After selection, reconcile the winning revision, manifest digest, mesh, material bindings and dependency hashes across the showroom, clean consumer and packaged game. Two recipes can share an Unreal path. If the winner changes, repeat the affected rebuild, variation, install, upgrade and recovery checks on that winner. Document any differences between a source rebuild and the pinned bytes.

When adapting a display, compare the first piece again from the opposite bay. Check both groups from the counter and reserve an exit look for each. In [Provisions](art192/194/README.md#independent-reproduction), comparing mapped faces by location tested for changes outside the intended bay separately from changes to the profile. A match leaves normals, tint and visual contact to check in play. Keep the shared bounce fixed through the adaptation.

## 5. Improve the room in visible increments

Choose the order from the diagnosis. Test the smallest useful change, capture it and decide whether to keep it before expanding.

- **Structure and composition.** Establish depth, negative space and a clear route. Try a recessed opening before adding clutter to a flat wall.
- **Material and construction.** Check joints, edges, end grain, floor repetition and contact shadows. Place wear where hands, boots or weather cause it.
- **Dressing.** Read the large masses first, then functional groups, then close details. Give a group a purpose, such as an interrupted sale. Remove distractions around prompts.
- **Lighting.** Give dominant light a plausible source. Check the turn away from the brightest interaction target after each lighting change. Compare the outlines of side stock in motion before accepting a still. If a shelf goes dark, test a short-range light with the main light fixed. Recheck first focus and the exterior at the original poses. Check the darkest traversable corner, window glare and adaptation in both directions. Inspect supported quality settings.

After two unsuccessful tests of the same defect, reconsider the cause or change method. Roll back ineffective work safely, preserving unrelated changes. Record unresolved gaps and the evidence needed to revisit them.

## 6. Review and learn

Include the reserved view in the final comparison. Give a fresh reviewer matched A/B pairs, randomising each pair independently. Keep the key separate. Ask for first focus and inferred purpose before sharing the brief. Withhold the implementation history, concept and time spent until the first assessment. Label self-review explicitly if independent review is unavailable.

> For each view, choose A, B or tie. Point to visible evidence. Where does the eye go first? What is happening here? Which construction and surfaces are more convincing? What became worse?

Then reveal the brief and target. Rate each agreed goal against the target, citing the weakest view. Compare separately with directly inspected gameplay references and note any limits on provenance. A preference for the revision does not establish that it meets the target.

Walk the route again. Check interactions, navigation, movement, exposure and performance. Lead the review with matched images including the weakest view. Link evidence, build settings and reproduction steps. Rate visual quality, playability, performance and repeatability separately as met, partially met, unmet or unverified. Report effort and spend alongside them.

Pair overlapping changes twice. Compare each with its own control, then compare the combination with the stronger single change. [Fir roots](art192/204/Comparisons.md#fir-trade-off) won against the old tree but lost twice against a newer lighting control. Keep the crown fixed for a root test. For moving surfaces, match time as well as pose. Use a [stationary observation](art192/203/README.md#fixed-observations) to separate camera motion from a changing waterline, then repeat the crossing with the real controls. Record any occluded mark before moving the camera.

Film the return through a narrow crossing on both builds. On the [Hollowmere return](art206/213/AlleyReturn.mp4), a low branch cuts across the camera around 1.5 s. Record the time and direction so reviewers can replay the obstruction. Hold still before stepping forward to distinguish persistent occlusion from a brief pass. [Check the same frames after repair](art206/213/README.md#clearance-review). Keep [split votes](art206/213/Comparisons.md#preferences) visible by view. When reviewers prefer opposite versions, retain the lower provisional grade and identify what needs another look.

### What the verdict permits

- **Revise, revert or defer** if the intended gain is invisible, a required check fails or evidence is missing. Name the next test or the reason to stop. Preserve the last working version.
- **Keep for this placement** when the intended improvement is visible and the affected checks pass without material regression. State any remaining room-level gaps. A local improvement can stay while the wider quality review remains open.
- **Accept for named uses in this game** only after reproducing the result from the recorded source and trying a second placement or variant. Record what transferred, any repairs and whether earlier users still work. Limit the claim to the cases tested.
- **Check [library readiness](asset-library.md#library-acceptance)** for the exact version and use. Migrated allows evaluation, Production-ready requires Q3 or better throughout ordinary use and Premium retains full Q4 certification. Verify all applicable evidence privately. Game adoption needs separate approval and placement review.

To test independent reproduction, have the next maker start from the record and tracked inputs without the original chat or ignored build outputs. Capture the first placement again before adapting the next. Compare each side against its own earlier view when lighting differs. Check that the near camera actually shows the edited surface before counting it as detail evidence. If they need an undocumented setting, repair the recipe and repeat that step. Until a second maker has tried it, label independent reproduction unverified.

For a second location with a different purpose, repeat the review at comparable scope. Track setup, direct work, failed attempts, review cycles, human interventions and purchases using the [pilot accounting method](halvar-art-pilot.md#record-effort-as-work-happens). Claim a gain only if comparable quality takes less intervention. Explain differences in scope.

### How this guide changes

After each trial, update the relevant section and append a dated entry below with the evidence, decision and limits. Keep one-off art choices in the scene brief. Promote a method to a shared default or Codex skill once it works across cases. Retire steps whose cost exceeds their demonstrated benefit.

| Date | Evidence | Decision and limits |
| --- | --- | --- |
| 2026-12-14 | [Existing review tooling](market/README.md) and [pilot design](halvar-art-pilot.md) | Start with the existing capture pipeline. Concept generation, effort estimates and reuse gains remain untested. |
| 2026-12-14 | [Jar to crock](halvar-pilot/variants.md) and [costs](halvar-pilot/economics.md) | Keep the first-piece reimport and one shared family study. Drop separate concepts for routine variants. Two forms reused the recipe with no repair. No causal time saving established. |
| 2026-12-14 | [Blind review and turn](halvar-pilot/review.md#the-visit) | Keep matched pairs and the reserved angle. Move the motion check into lighting iteration. Goods and Scale won but the turn lost stock detail. Defer a second location. |
| 2026-12-14 | [Shelf light correction](halvar-pilot/review.md#shelf-light-correction--14-december-2026) | A matched turn exposed a loss that the front views missed. Keep the local light in Provisions. The new comparison favoured the turn and both key stills. Surface repetition and manual play remain open. |
| 2026-12-15 | [Provisions material trials](halvar-refinement/README.md#material-trials) | Inspect all texture channels before adding geometry. Preserve collision heights when replacing applied decoration with woven patterns. Confirmed in this room only. |
| 2026-12-15 | [Blind and target reviews](halvar-refinement/README.md#blind-review) | Six preferred views still left four target dimensions partial. Record relative improvement and target attainment separately. Trial the [asset record](asset-record.md) on the next design. |
| 2026-12-15 | [Two cabinet fronts](shop02/review/README.md) | Separate geometry from UV checks. Reproduce the first placement before adapting the second. Scale covered trade only. Construction transferred within one room. Time savings and wider reuse remain open. |
| 2026-12-15 | [Stable grain](shop02/grain/README.md) | Use an order-independent texture origin. Check independent exports before investigating small differences in rendered frames. |
| 2026-12-15 | [Equipment #154](equipment/combined/README.md) and [shop imports](equipment/shop/README.md) | Keep the longer silhouettes in both bays. Check neighbours after import. One book corner shifted by 0.0625 texel at 1024 without visible displacement. Fine relief, wider reuse and independent reproduction remain unverified. |
| 2026-12-15 | [Ferry #168](art165/168/README.md) and [chapel #182](art165/182/README.md) | Reuse the Heartwood projection along each board. Tune tint, roughness and hardware locally. Bright hull ends and dark chapel shoes still need review. These two placements establish neither a universal finish nor a time saving. |
| 2026-12-16 | [Six families](art192/204/README.md) | Test the exit from each side, isolate overlapping revisions and retain the obscured gauge view alongside its correction. Helmet profiles transferred within Provisions. Sampled films leave continuous motion open. |
| 2026-12-16 | [Hollowmere #206](art206/213/README.md#scenes) | Keep reverse crossings and a stationary pause. Lifting low tips cleared the return but flattened the distant edge. Four views split despite gains elsewhere. Sampled frames show the obstruction but leave continuous motion unverified. |
| 2026-12-16 | [Provisions and Flooded Lock #215](art215/223/README.md) | Rebuild the merged room after independent crest and stand trials. Choose grain projection per face on turned feet and verify contacts in the package. At the lock compare both banks at the same phase with each change alone and together. Lower iron reveals the last band but also exposes more high-water glare. Distinguish submerged brass from a cleared mark. These trials establish transfer between models on two shelves in one room and use at one lock only. |
| 2026-12-17 | [Shrine fan](art225/232/README.md) and [roof smoke](art225/227/README.md) | Verify which mesh fills the view before reserving an angle. The Roots view missed the fan and four seconds missed the plume’s full rise. Reserve a separate sidestep and include a full drift cycle before the return pan. |
| 2026-12-17 | [Fifteen designs in three groups · #264](art264/284/README.md) | Freeze every control before modelling. Walk each reverse camera through solid scenery to catch obstruction before reserving it. Ask for separate judgements of props that share a shot. A better lantern can conceal a weaker seat. Keep a construction view before adding surface wear. Retest both supports and lighting after changing a shared finish. Compare source exports against the base recipe as well as old packages before attributing drift. |
| 2026-12-17 | [Camp, forge and Deep · #286](art286/300/README.md) | For projected marks capture bare stone, then show the candidate opacity in a contrasting colour. In UE 5.9 deferred decals read local Z as U and Y as V. Check a stair tread at its actual height, where a single row of noisy colour can stretch into stripes. Keep joint shadows and clues readable. Grade a shared treatment separately at each scale. Retake neighbouring features after changing a shared export. |
| 2026-12-18 | [Containers #302](pilot302/README.md) and [loose pail #320](trial320/decision334.md) | Check rotated groups as well as single props. The fresh pail won in play. The shared design saved storage. Neither result isolates material production time. Hold geometry fixed, rotate makers and verify the exact winner in each consumer. |
| 2026-12-25 | [Western road #486](west-road/README.md) | Preview new meshes in Blender with the existing terrain before the first import. Most shape and height faults show there in seconds. When hiding scenery, compare the old views for lost shadows as well as lost objects. |
