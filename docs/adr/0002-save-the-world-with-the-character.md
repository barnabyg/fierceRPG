# 2. Save the world with the character

**Accepted · 24 December 2026** · [#459](https://github.com/barnabyg/fierceRPG/issues/459)

## Decision

A save holds the character record and the state of the world it belongs to, written together. World state covers pickups, doors, enemies, merchants' stock, sluices, lifts and puzzles. Each is stored under a stable ID chosen by the author. Finished dungeons do not reset.

## Why

The game builds its world in code at launch. With only the character saved, every relaunch would put collected items back, so gear and salvage could be taken and sold again.

## Alternatives

- **Save only the character and reset dungeons.** Simple, but needs limits on XP, loot and trade to prevent repetition, and finished stories would undo themselves.
- **Save every actor automatically.** Engine names depend on spawn order, so any change to a room could break older saves.

## Consequences

Stable IDs are part of the save format. Never rename or reuse one that has shipped. Anything new that the player can change needs an ID and a place in the snapshot. Starting afresh means a new character.
