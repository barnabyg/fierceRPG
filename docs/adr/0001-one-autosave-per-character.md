# 1. One autosave per character

**Accepted · 24 December 2026** · [#459](https://github.com/barnabyg/fierceRPG/issues/459)

## Decision

Each character has one save, written automatically at checkpoints, on entering or leaving Hollowmere and on finishing an adventure. The player cannot save by hand or keep several saves of one character. The previous good save is kept as a backup against damage, and is never offered as a choice.

## Why

Choices such as returning the Namesake should stand. One save also means one answer to "where was I?", and no menu to manage it.

## Alternatives

- **Manual saves.** Familiar, but they invite reloading before every fight and need slot management.
- **A save on quitting only.** A crash would lose the whole session.
- **Several automatic saves.** Useful for recovery, but they let a player step back past a choice.

## Consequences

Progress since the last autosave is lost on quitting. The quit prompt says when the game last saved. Every autosave point must leave the character somewhere they can continue from.
