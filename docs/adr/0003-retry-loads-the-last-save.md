# 3. Retry loads the last save

**Accepted · 24 December 2026** · [#459](https://github.com/barnabyg/fierceRPG/issues/459)

## Decision

Defeat returns the player to the most recent autosave, with no other penalty. Retry and loading from disk use the same snapshot and the same restore code.

## Why

Two mechanisms would drift apart, and faults in the one used less often would go unnoticed. Retry now exercises the save format in ordinary play.

## Alternatives

- **Permanent death.** Too harsh for fights that teach by failure.
- **A loss of marks or XP.** Punishes the players who most need them.
- **A separate in-memory checkpoint.** This was the original design. It would leave retry and loading with different answers after a village visit.

## Consequences

Entering Hollowmere saves, so a player who falls before reaching another checkpoint returns to the village. Reaching a dungeon checkpoint again after leaving makes it the return point again.
