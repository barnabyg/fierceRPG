# Keep three Containers on trial · 17 December 2026

[Decision #318](https://github.com/barnabyg/fierceRPG/issues/318) · [Owner decision on #302](https://github.com/barnabyg/fierceRPG/issues/302#issuecomment-7823647092) · [Game review #319](https://github.com/barnabyg/fierceRPG/pull/319) · Private [library #1](https://github.com/barnabyg/fierceAssets/issues/1) and [review #2](https://github.com/barnabyg/fierceAssets/pull/2)

**Retain the [v0.2.2 selection](../../Plugins/FierceAssets/pin.json) for The Hollow Vault.**
The [clean game checks](317/README.md) met the owner's technical condition.
Hosted checks passed for the trial releases. The paired PR heads still require their own checks. No automatic expansion.
All five library designs remain provisional Q3. No Q4 certification or proven
financial return. The [register](../asset-register.md) tracks game priorities separately.

## What to keep

[Independent review and game footage](316/README.md) covers all five designs.
The private [catalogue](https://github.com/barnabyg/fierceAssets/tree/7715410ea065591349a0bab7e06cef228b379712/catalogue)
holds studio previews. Use the [release manifest](https://github.com/barnabyg/fierceAssets/blob/v0.2.2/release/manifest.json)
at 9b10e3a8f05990d77ebd77333a8fdfdd1647bf94 and
[technical results](https://github.com/barnabyg/fierceAssets/blob/116da6b/Verification.md)
for bounds, bindings, collision and packaging.

| v0.2.2 design | Consumer and game decision | Next check |
| --- | --- | --- |
| Chestnut | [VIL-10C](313/README.md) Keep, Beacon and Depot. Q3/Q4 split after [base correction](316-fix/README.md) | Soft grain and wagon contact on return |
| Oak | VIL-10C Keep, taller load unchanged since v0.2.0 | Lower bands in shadow and hidden deck contact |
| Open | Showroom only, no game installation | Floor visibility with actual goods |
| Coffer | [VLT-04C](314/README.md) Keep, Q2 to Q3, Depot. [Lid revision](315/README.md) retained | End grip and shadow under the lamp |
| Freight | Depot only outside showroom | Distinguish similar ends when braces turn away |

Owner approved deferring these visual limits, matched professional motion,
independent uninterrupted playback and human free play. Repeat the
[game walk](317/README.md#repeat-the-player-check) and [studio review](316/README.md)
before raising grades. Evidence covers static presets on UE 5.9 Win64.

## Architecture decision

Vendor the selected content-only plugin with stable object paths and its full
dependency set. Copying into /Game risks reference rewrites. A submodule
requires private access and a separate checkout. Release archives need
additional distribution and retention. Selective vendoring keeps normal
builds independent but duplicates bytes and requires deliberate maintenance.
See private [ADR 001](https://github.com/barnabyg/fierceAssets/blob/7715410ea065591349a0bab7e06cef228b379712/DECISION.md).

barnabyg maintains editable designs in fierceAssets. Keep layout, guards,
interaction and lighting here. Migrate one design when revision or another
use warrants it. Review rights and compatibility, verify the release and tag
an immutable revision. Stage the same IDs from that trusted tag with the editor
closed. Replace the whole plugin and checker digest together, review the pin,
cook inventory and placements, then commit together. Follow the [tested recovery](316-fix/README.md#upgrade-and-rollback)
to restore the previous tag or revert the adoption commit. The [first rehearsal](315/README.md)
covered v0.2.0 to v0.2.1 before the underside regression required v0.2.2.

The [later independent pail decision](../trial320/decision334.md) adds a separate pin and permission. The original public exception covers only the selected derived Chestnut, Oak and
Coffer packages, required materials and maps, descriptor, pin and game
review media for this game including pilot history. Keep other selections,
editable inputs and library previews private. Unreal terms apply.
[CC0 inputs](303/README.md#input-rights-and-transfer) include Rob Tuytel's
Medieval Wood and Dario Barresi and Rico Cilliers' Rock Face 03 across the
family, plus James Ray Cock's Wooden Crate 01 scan and maps for the cases.

## Evidence and cost

The independent Beacon and Depot cooks took 26.96 and 29.41 s. Mixed
showroom p95 reached 7.518 ms at 64 instances. Game package growth was
20,737,275 bytes. All 42 game samples met p95 ≤ 16.67 ms. A 45.68 ms
Descent hitch did not repeat. Shop graphics memory rose 48.38 MiB on the
extra comparison. Trace residency before attributing it to duplicated maps.
[Game measurements](317/README.md) also document small cooked normal differences.

From 19:41 to 23:49 UTC, 4 h 08 elapsed through the decision draft,
excluding final integration and CI. Estimates below overlap across agents
and builds. Active allocations are approximate where recorded. Elapsed
task times include waiting and cannot establish total active labour.

| Work | Agent estimate in minutes | Machine work and rework |
| --- | --- | --- |
| [Controls](303/README.md) | 5 shared active, 1 per placement | About 24 min profiling and capture |
| [Cask extraction](305/README.md) and [Chestnut transfer](https://github.com/barnabyg/fierceAssets/blob/116da6b/catalogue/chestnut.md) | 8 and 10 including rework | Exports 68 and 56 s, sibling check 26 s |
| [Barrels](https://github.com/barnabyg/fierceAssets/blob/116da6b/catalogue/barrels.md) | About 4 active for construction and Chestnut, 1 for Oak and Open together, 10 shared including waits | 112 s package, about 2 min timing |
| [Cases](https://github.com/barnabyg/fierceAssets/blob/116da6b/catalogue/coffer.md) | 18 elapsed including about 2 active extraction, 2 Coffer, under 1 Freight and 1 revising both | 101 and 137 s builds plus two captures |
| [Second maker](https://github.com/barnabyg/fierceAssets/blob/116da6b/catalogue/maker.md) and [clean consumer](https://github.com/barnabyg/fierceAssets/blob/116da6b/README.md#packaged-evidence-for-v020-17-december-2026) | 8 and 10 elapsed shared | Oak and Freight experiments about 15 s each after setup. Abandoned cache cook about 3 min |
| [Wagon](313/README.md) and [camp](314/README.md) adoption | 9 and 18 including waits | Cooks about 20 s each, board depth and mesh binding rechecks |
| [Upgrade](315/README.md) and [repair](316-fix/README.md) | 21 elapsed shared for Chestnut and Coffer, 16 for Chestnut correction and retest | First swap 0.66 s, rollback 0.30 s, reapply 0.32 s before rebuilds. Serialised conflicting builds |
| [Final checks](317/README.md) | About 60 game and 7 library elapsed | Game Verify 21 min 28 s plus walks, library smoke 61.86 s and mixed 69.22 s |

Owner approval recorded. Human review duration, unallocated coordination,
independent grading effort and future maintenance rates unknown. No measured
human play. £0 purchases, no new subscriptions, service charges unknown.
Sharing avoided six texture imports and two material builds. Incremental
variants were cheap, but no timed independent replacement establishes net savings.

**Next investment if approved.** First profile Shop and test timber and iron
on another prop against a timed fresh build. Both transfer across cargo and
furniture with adjustable finishes, but repetition and grain need review.
Second, modular construction offers reuse across settlements at higher seam
and collision cost. Third, vegetation spans outdoor settings but needs wind,
overdraw and distance testing. Resolve the existing review gaps before scaling.
