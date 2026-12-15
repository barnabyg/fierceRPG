# Environment art production guide

**Living guide · 14 December 2026 · [First Provisions trial reviewed](halvar-pilot/economics.md). Cross-location reuse remains untested.**

Our goal is a place that looks convincing from the player’s route and gets easier to build as our library grows. Preserve Hollow Vault’s first-person scale, sun motifs, warm firelight and cooler daylight. Use ordinary gameplay from an unmodified 2011-era RPG such as Skyrim as a quality reference for construction, material response and detail at comparable distances. Design original places and objects for this world.

Use this guide for production decisions. Keep the brief, measurements, exceptions and verdict for each location in its own review. The [previous graphics programme](graphics-quality-plan.md) records earlier experiments.

## 1. Establish what the player should see

Walk the location in the game before editing. Write a brief that fits on one screen. Name the occupants, recent activity, construction, palette, light sources, first focal point and areas that should stay quiet. Mark the entrance, route, destination, interaction distances, door swings and clearances. Decide what must remain unchanged.

Keep three kinds of evidence together.

| Evidence | Purpose |
| --- | --- |
| Baseline and current gameplay | Show exactly what changed in the player's view. |
| Selected concept | Describe the intended design and the decisions that matter. |
| Three to five comparable gameplay references | Set an independent standard for quality. Record sources, distances and any known mods or presentation differences. |

Capture the approach, entrance, interaction and reverse views. Hold one additional angle out of iteration. Record revision and local changes, build type, map, camera poses and FOV, resolution, quality, exposure, weather, time of day and settling time. Capture clean and HUD views where possible. Record motion and comparable frame times separately. Keep raw evidence under `Saved/Checks` and publish selected, redistributable comparisons following the [market review](market/README.md).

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

## 4. Prove one asset in Unreal

Take one representative piece through source, export, import, placement, capture and reimport before producing a batch. Keep editable sources and generation settings separate from intermediate exports. Follow the project's convention of checking in required game assets. Confirm a rebuild preserves intended edits.

| Check | Acceptance evidence |
| --- | --- |
| Shape | Correct dimensions, orientation and origin. Silhouette and bevels hold up at the nearest intended view. |
| Surface | Normals, UV seams, texel density, grain direction and material slots checked. No obvious stretching or repeated landmarks. Roughness reads under two light angles. |
| Placement | Stable grounding, plausible joints, clearance and collision. Prompts still select the intended object. |
| Runtime | Inspect transitions, flicker and shadows in motion. Record material, mesh and texture costs if they affect the budget. |
| Reuse | A second placement or variant works from documented inputs. Reimport preserves scale, assignments and interactions. |

When a repeating mark crosses unrelated objects, inspect the material slots and each source map before adjusting geometry. Test a plain replacement beside an untreated neighbour. On walkable meshes compare the player poses after a surface change. A few millimetres of relief can affect the camera when the render mesh carries collision.

Maintain a catalogue entry for each accepted family with owner or source URL, licence and attribution, modifications, editable path, Unreal path, rebuild command, units, material controls, variation limits, intended viewing distance and a gameplay example. Link shared dependencies once. Keep rejected trials in the experiment record.

## 5. Improve the room in visible increments

Choose the order from the diagnosis. Test the smallest useful change, capture it and decide whether to keep it before expanding.

- **Structure and composition.** Establish depth, negative space and a clear route. Try a recessed opening before adding clutter to a flat wall.
- **Material and construction.** Check joints, edges, end grain, floor repetition and contact shadows. Place wear where hands, boots or weather cause it.
- **Dressing.** Read the large masses first, then functional groups, then close details. Give a group a purpose, such as an interrupted sale. Remove distractions around prompts.
- **Lighting.** Give dominant light a plausible source. Check the turn away from the brightest interaction target after each lighting change. Compare the outlines of side stock in motion before accepting a still. If a shelf goes dark, test a short-range light with the main light fixed. Recheck first focus and the exterior at the original poses. Check the darkest traversable corner, window glare and adaptation in both directions. Inspect supported quality settings.

After two unsuccessful tests of the same defect, reconsider the cause or change method. Roll back ineffective work safely, preserving unrelated changes. Record unresolved gaps and the evidence needed to revisit them.

## 6. Review and learn

Give a fresh reviewer the brief, gameplay references and matched, randomly ordered A/B pairs. Withhold the implementation history, concept and time spent until the first assessment. Label self-review explicitly if independent review is unavailable.

> For each view, choose A, B or tie. Point to visible evidence. Where does the eye go first? Which construction and surfaces are more convincing? What became worse? Name the three biggest distractions and their locations. Separately, would the stronger view look out of place among the gameplay references? Explain why.

Reveal the reserved view and walk the route again. Check interactions, navigation, movement, exposure and performance. Lead the review with matched images including the weakest view. Link evidence, build settings and reproduction steps. Rate visual quality, playability, performance and repeatability separately as met, partially met, unmet or unverified. Report effort and spend alongside them.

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
