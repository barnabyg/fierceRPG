# Reusable RPG asset library

**Direction agreed · 17 December 2026.** Our highest priority is to build high-quality asset families that can serve future games and expansions. The Hollow Vault is the first customer and a place to test the art in play. We still protect its visual identity, performance and gameplay.

The private [fierceAssets catalogue](https://github.com/barnabyg/fierceAssets/tree/main/catalogue) tracks the [Containers trial and architecture decision](pilot302/README.md). The game vendors the trio plus the [independently pinned loose pail](trial320/decision334.md) and needs no library checkout. [Migration programme #351](https://github.com/barnabyg/fierceRPG/issues/351) authorises proactive private migration. It leaves game adoption and visual redesign separate.

Give the library its own specifications, issues, production standards and automated checks. Keep consumption tasks here and link the two issues when a change spans both repositories. Record the family release consumed by each game so an expansion can adopt a newer version deliberately.

## Choosing the next investment

Prioritise visible quality and flexibility across named uses. Record production time, delivery size and runtime cost as separate reasons to invest. The [pail comparison](trial320/decision334.md) found a storage benefit and no demonstrated production saving. Keep the existing finishes available. Before expanding on efficiency grounds, [compare methods on fixed geometry](material-comparison.md) and check that the savings survive rework, integration and maintenance.

Start with the next useful capability. Name likely uses in different settings, what varies between them and the smallest example that would prove the idea. Prefer families that can reach a high standard, support many future designs and save repeated work. Weigh the cost of extraction, rights, maintenance and adaptation. Use a current game problem to choose a realistic trial.

For example, a dark corner in the Root Chapel can be urgent for this game. A convincing wood finish shared by barrels, doors and furniture may be the more valuable investment across games. Keep the two judgements separate.

Look for reuse at five levels.

| Level | Examples | What should transfer |
|---|---|---|
| Materials | Oak, iron, wool, stone | Physical scale, surface maps and adjustable finish |
| Components | Hinges, hoops, handles, bindings | Dimensions, attachment points and finish choices |
| Objects | Containers, trees, swords, lanterns | Complete forms, variants, pivots and collision |
| Modular kits | Timber buildings, vault walls, shop interiors | Matching interfaces, corners, transitions and assembly rules |
| Systems | Vegetation, water, character generation, equipment fitting | Tools or runtime behaviour with documented inputs and dependencies |

Candidates include shared surfaces, trees and vegetation, modular stone and timber construction, human bodies and animation, weapons and shields, clothing and armour, furniture and storage, lights and fire, and water and weathering. The Containers results cover static objects in Unreal. Revisit budgets and acceptance tests for other uses.

## Ownership and migration

| Library owns once extracted | The Hollow Vault owns |
|---|---|
| Editable sources, generators, reusable materials and tested variants | Level layouts, placement, dressing, lighting and local overrides |
| Generic bodies, rigs, animations and fitting rules | Bryn’s identity, dialogue and lesson |
| Sword geometry, grips, sockets and visual variants | Damage, equipment rules, rewards and encounter balance |
| Cabinet construction, dimensions and finish controls | Halvar’s arrangement, stock and interactions |
| Family tests, showroom, catalogue and releases | The selected version, integration tests, game credits and player-facing review |

Build approved reusable work in the library. Inventory and migrate all eligible designs, including satisfactory assets. Preserve game inputs as compatibility snapshots and flag divergence. Record authoritative sources and exclusions in the private migration register. Split generic construction from game-specific content where that saves work. A sun motif, a named relic or a bespoke room can stay here. Avoid maintaining two editable copies of the same design.

Keep editable Blender files where used, procedural generators, seeds, original texture maps, material descriptions and practical interchange exports. Record units, axes, pivots, dependency versions and regeneration steps. Keep Unreal imports and engine-specific materials identifiable as derived work. Unreal is the first target. Support for another engine is a future option.

Check the provenance of every input before extraction. Record the permitted uses, commercial reuse, source sharing, distribution terms, attribution and any restrictions separately. A credit in the [game audit](../README.md#assets-and-rights) alone does not establish permission to move source files. Keep restricted inputs out of releases unless their terms permit that use. Seek approval before spending. Prefer broadly useful licensed textures or tools over one-off props. Keep generated studies, prompts and selection notes separate from shipping inputs unless deliberately adopted and documented.

### Standing authority for #351

The owner authorises autonomous delivery of all 54 tickets and newly discovered eligible migrations. Work in dependency order, prove the sword family first after inventory and run independent families concurrently where practical. Coordinate expensive Unreal builds and serialise GPU checks. Use reviewable PRs and record an acceptance checkpoint per batch. Continue without waiting for routine owner sign-off. After independent review and green technical checks on the proposed revision, mark ready and merge programme PRs automatically, preserving history.

Record the lower supported grade on disagreement. Below-Q4 work, pre-existing minor visual flaws, missing matched references, unavailable human play or incomplete independent playback may be deferred without asking again. Attempt the reviews, record actual evidence and gaps, keep unsupported grades provisional and put improvements in the quality backlog. These deferrals never grant certification or waive technical acceptance.

Fix technical failures. If unresolved, stop only the affected transfer, assign an owner, action and review trigger, and continue other work. Keep a private, resumable record in fierceAssets of completed, active, available and blocked work, revisions, coverage, grades, gaps, decisions, cumulative effort and costs, and next actions. Reconcile it at each checkpoint and on resumption.

Group exceptional decisions where possible. Obtain owner approval for expenditure or new licence obligations, public disclosure of private work, game adoption, material changes to appearance, behaviour or compatibility, fundamental architecture changes, other exceptions outside this delegation and final disposition of residual blockers. Keep blocked or waived work outside completed totals.

## Maintained records

The **library catalogue** guides development across games. The **[game register](asset-register.md)** tracks what the player sees here. Start proposals in the [asset record](asset-record.md) attached to the issue. Link each adopted family and exact variant in both directions. Several game rows can use one family, and one object can use several library materials.

| Record | Maintain with each change |
|---|---|
| Private migration register | Design IDs, sources, rights, dispositions, dependencies, ownership, progress, blockers, evidence, coverage and next actions. Reconcile with both repositories at each checkpoint. |
| Library family | Name and ID, owner, purpose, expected consumers, reuse potential with reasons, supported variants and limits, development history, quality evidence, readiness and next decision |
| Library release | Version, previews, editable inputs and rights, dependencies, supported engine and tool versions, installation, rebuild and upgrade instructions, performance evidence and known limitations |
| Game register and linked record | Game ID, importance, grade, goal, priority, pass history, placements, source family and installed version where applicable, gameplay evidence and deferrals |

Track development history separately from quality. Distinguish **no dedicated pass**, **one pass**, **multiple passes** and **unknown history** using linked issues or revisions. A placement change or family-wide review alone does not count as a dedicated pass. Record completion against a named use and version. Keep unknowns explicit until audited. Neither a game Keep decision nor an approved deferral certifies a library asset.

## Library acceptance

Aim for at least [Q4](asset-register.md#reading-the-register) for a finished visual family. Record the supported scale, distances and use cases before judging it. Track candidate, in trial and accepted releases separately. If a check is missing, keep the relevant claim unverified. A useful trial can remain in the game under its own verdict.

Use a single selection record across the following checks. Include the variant ID, immutable revision, manifest hash and full dependency list. Run them again where the winning selection differs from the tested one. In the pail trial the two alternatives had the same object path and different material bindings.

1. **Inspect in a showroom.** Use a neutral studio, dimension grid and human scale reference. Compare variants side by side in neutral light, daylight, interior firelight and shade. Orbit, approach, inspect backs, undersides and joins, and check motion and distant views. Automate repeatable captures for the catalogue. Check geometry, texture resolution, memory and frame time at realistic instance counts against the declared budget.
2. **Prove flexibility.** A second maker rebuilds from tracked inputs and documentation, then creates a useful variant without editing a particular level. Check scale, contact, UVs, materials, collision, sockets where relevant, and unchanged siblings. Record time for the first example and each variation separately.
3. **Prove independence.** Install the selected family and declared dependencies into a clean Unreal project without the game checkout or local caches. Package and launch it. Check for missing references, unexpected content and assumptions about paths, lighting, game code or configuration.
4. **Prove it in play.** Use the [production review](environment-art.md#production-sequence) in the game. Compare normal, near, moving and withheld views against agreed targets and comparable professional gameplay. Grade independently before blind comparisons. Record manual play, timings and regressions in every affected placement.
5. **Prove an upgrade.** Keep one consumer pinned to the first release. Upgrade a second explicitly, repeat packaging and placement checks, then roll back. Confirm the pinned project still reproduces its original result. Publish evidence, costs and limits alongside the version.
