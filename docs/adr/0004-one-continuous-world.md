# 4. One continuous world

**Accepted · 24 December 2026** · [#459](https://github.com/barnabyg/fierceRPG/issues/459)

## Decision

Hollowmere and both dungeons share one Unreal world, built at launch, with no loading screens between them. Hollowmere is the centre. The Barrow lies to the east and the second dungeon to the west.

## Why

Walking from the well to the campfire and back is one of the game's strengths, and the existing journeys depend on it. One world also means one snapshot.

## Alternatives

- **One level per dungeon.** Lowers memory use, but adds loading screens, travel state and separate lighting for each level.
- **Level streaming.** Keeps the continuity, but the rooms are spawned from code and not authored as levels.

## Consequences

Room code cannot assume that it is the only dungeon. IDs and checkpoints belong to a named place. Reconsider this when planning a third dungeon.
