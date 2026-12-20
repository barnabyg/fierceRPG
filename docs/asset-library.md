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

Choose a level for an exact version, variant and use before making the asset. Keep release status, [visual grade](asset-register.md#reading-the-register), readiness and game adoption separate. Aim for Premium for prominent close-ups. Keep artwork, trial packages, costs, measurements, review records and evidence in the private library.

1. **Migrated** means available for evaluation. Verify transfer or library-native intake with a stable ID, owner, reproducible build, tracked editable inputs, dependencies, provenance and permitted reuse for each input. Native intake needs no game ID and adds no transfer. Exclude incomplete or rights-blocked entries.
2. **Production-ready** permits private reuse within the tested limits. Require Migrated, all technical checks below, two independent non-makers each grading every mandatory condition Q3 or better and no open defect compromising that use. Q3 means credible in ordinary play with limited weaknesses.
3. **Premium** adds the applicable [#407](https://github.com/barnabyg/fierceRPG/issues/407) and [#419](https://github.com/barnabyg/fierceRPG/issues/419) requirements. Require matched professional stills and footage, independent Q4 or better from both reviewers across normal, close, moving and withheld views, uninterrupted playback, explicit human review, applicable comparisons, combined family checks and all technical gates. Only Premium counts as accepted Q4. Missing Premium evidence leaves a proven Production-ready result intact.

### Private review checklist

- Lock intended uses, distances, views, lighting, failure examples, references, reviewers, renderer, hardware, budgets and rebuild tolerances. Pin the variant ID, revision, manifest hash, package and dependency hashes. Two finishes can share an object path.
- **Before making art, prove reference access.** Assemble a versioned private pack of originals cleared for storage and sharing with both reviewers. Record creator, source, licence, permission limits, retrieval date, checksum and what each example tests. Keep it outside production inputs and public game files. Generated targets cannot replace independent references.
- Have both reviewers independently open every file in their review environment and record the pack identity and one visible detail per example before viewing candidates. Stop if either cannot inspect a reference. Resolve rights or access, or document and approve a replacement before work proceeds. Repeat for new reviewers or changed packs. Keep previous records and repeat affected judgements. Preserve all additional Premium requirements.
- Inspect the packaged showroom with neutral scale references. Check joins, backs, motion, collision, approach and realistic groups in the specified lighting. Measure geometry, resident textures, cooked size and frame time against matched controls and budgets.
- Have a second maker rebuild and package from tracked inputs and demonstrate a useful variation. Check dimensions, contact, mapping, bindings, collision, applicable sockets and unchanged siblings. Assess variations separately.
- Install only selected dependencies and objects in clean Unreal consumers without game or maker caches. Package and cold-launch. Check references, reject bad pins and missing inputs safely. Keep one consumer pinned while upgrading and rolling back another. Verify identities, placement and renders at each step.
- Have each reviewer independently seal observations, defects, grades, coverage and limitations per condition against references, unlabelled packaged stills and a recorded approach. Document any frame sampling for ordinary review. Use the lower grade. Preserve the first complete control. For visible revisions repeat absolute grading before randomised blind comparisons. Keep ties and losses and investigate regressions.
- Offer an optional owner walkthrough for ordinary review. Record explicit feedback separately. Exit, automation or silence gives no approval. Reopen credible findings. Log each gap with an owner, remedy and retest trigger. Deferral leaves the check open.

For example, if all technical checks pass after intake, no blockers remain and the weakest ordinary view earns Q4 and Q3, record Production-ready at provisional Q3. If either reviewer gives that view Q2, retain Migrated even after a preference win. Correct the weakness and repeat affected checks.

In the private library root run `python -m certification.catalogue` with Python 3.12. Filter by exact `--design` and `--use`. Inspect version, grade, weakest conditions, date, limits and next action. Count each eligible design once at its highest supported level for the chosen use. Use `--history` to inspect other pins and failed attempts. Reopen affected decisions on changes to inputs, dependencies, rights, selection, renderer, use or evidence. Preserve valid older pins and unaffected siblings. Each new version needs its own proof.

### Game adoption

Obtain separate owner approval. Follow [selective plugin installation](pilot302/README.md) under ADR 001. Vendor only the approved FierceAssets plugin selection and required dependencies from the exact release tag and commit. Preserve mount and object paths, verify hashes and keep normal clones self-contained. Repeat [production review](environment-art.md#production-sequence) in every affected game placement, including manual play, timing, upgrade and regression checks. Record game results and pins in the game register. An existing trial can stay under its own verdict.
