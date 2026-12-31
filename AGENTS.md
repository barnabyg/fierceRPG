## Agent skills

### Issue tracker

Track issues and specifications in GitHub Issues.
See `docs/agents/issue-tracker.md`.

### Triage labels

Use the default Matt Pocock triage labels.
See `docs/agents/triage-labels.md`.

### Domain docs

Use a single project-wide glossary and architecture decision records.
See `docs/agents/domain.md`.

### Adventure design

Before changing quests, dialogue, encounter placement, rewards, prices or endings, use the `adventure-review` skill from [adventure-quality-review](https://github.com/barnabyg/adventure-quality-review) and read the [current review](docs/adventure-review.md). Keep its finding IDs and protected strengths. When a change addresses a finding, run its retest and update its status in the same PR. Changes to art, code structure or tests alone do not need a review.

### Game art

Apply [capture retention](docs/environment-art.md#capture-retention) automatically at each batch handoff and after merge. Include the cleanup result in the handoff, even when the batch is paused or the user merged it.

Start with the [asset library strategy](docs/asset-library.md). For #351 follow the [standing authority](docs/asset-library.md#standing-authority-for-351) and resume from the private programme record in fierceAssets. Prioritise reusable families for future games and expansions. Keep the game self-contained. Follow the [Containers trial decision](docs/pilot302/README.md) for selective upgrades and private source restrictions. Distinguish game acceptance from library readiness. Record proposed reuse, history and ownership in the asset record, then link the library family and pinned release when available.

For visual changes, use the [asset register](docs/asset-register.md). Register new designs at proposal time. Update affected rows, linked evidence and dated history in the same PR, including other placements of shared assets. Mark unverified ratings for review.

For new environment assets, improvements and variants, follow [the production guide](docs/environment-art.md). Start or update an [asset record](docs/asset-record.md) in the task issue or location review. Link existing family evidence where it applies.
