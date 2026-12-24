# Persistence

The decisions are in the ADRs on [saving the world with the character](adr/0002-save-the-world-with-the-character.md) and [one continuous world](adr/0004-one-continuous-world.md).

## Snapshots

`FVaultSnapshot` in [VaultSnapshot.h](../Source/HollowVault/VaultSnapshot.h) holds one moment of the game: the character record, the checkpoint, the return point and the world state. It contains plain values keyed by stable ID, never actors. A checkpoint takes one and retry restores it.

- `AVaultCharacter::LastSnapshot` returns the latest checkpoint.
- `AVaultCharacter::RestoreSnapshot` puts the character and the world back and makes that moment the latest checkpoint. It gives the same result in the running world and in a newly built one. Call it once play has begun, because enemies record their posts then.
- `VaultSnapshot::CaptureWorld` and `RestoreWorld` handle the world alone.

### What is not stored

Anything that follows from other saved facts is worked out again on restore.

| Object | Follows from |
| --- | --- |
| Bell, toll rope and ferry stone | The burial rite discovery |
| Wall switch | Whether its door is locked |
| Root shrine | The shrine award |
| Water, sluice wheels and towpath gate | The flood level |
| Enemy phase, collision and visibility | Health |

A door's lock message is not stored either, only whether the door is locked. The hound is the one enemy with a saved resting place, because retry leaves its body where it fell. The others vanish or lie at their posts.

### Caught in motion

Doors and lifts continue from where they were. A stone settles on the mark it was leaving. Water settles at its new level. The bell stops ringing and hangs still.

### Changes between versions

- An object in the world but not in the snapshot keeps its opening state. An uncollected pickup is not listed, so a new pickup starts uncollected.
- An ID in the snapshot but not in the world is ignored.
- Goods that a merchant has started to stock since the save appear at their opening quantity.
- A door that no longer has a lock stays unlocked, whatever the save says.

A merchant numbers the pack instances they sell, and the count is saved with their stock. If a merchant's counter is ever replaced under a new ID, give its purchases a new name too. Otherwise its numbers start again and match items already in the pack.

### Adding state for a new kind of object

1. Give the object a stable ID, as described below.
2. Check that the state cannot be worked out from something already saved. If it can, restore it from that at the end of `RestoreWorld`.
3. Otherwise add a plain struct or value to `FVaultWorldState`, in a map keyed by stable ID. Store what happened, such as a level or a mark. Leave out timers, sounds and display text. Add it to the comparison.
4. Give the actor a `Snapshot` and a `Restore`. `Restore` must set everything the state implies, including collision, ticking, visibility and pose, and clear anything left from later play. It must not grant awards or start one-off effects.
5. Decide what happens to an object caught in motion. It must end up somewhere usable.
6. Add the object to `CaptureWorld` and `RestoreWorld`, and leave it alone if its ID is missing from the snapshot.
7. Extend [SnapshotTest.cpp](../Source/HollowVault/SnapshotTest.cpp) so the state differs from its opening value at the checkpoint.

New enemies need only a `UVaultVitality` and a handler for its `OnCheckpointRestore`. Enum values in `VaultSnapshot.h` are stored as numbers, so never renumber them.

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Snapshot
```

The scenario plays to the Bell Cistern with doors, lift, sluice and bell in motion, then restores that checkpoint into the running world and into a reloaded map. It compares the state and what the player can see in both. It also restores a snapshot with missing and unknown IDs.

## Stable IDs

Every world object whose state a checkpoint captures has a stable ID. That covers pickups, doors and gates, enemies, merchants' counters, the flooded lock and the registry lift. Engine actor names and spawn order change between versions, so nothing saved may depend on them.

Assign the ID where the actor is spawned, and read it from any actor with `Of`:

```cpp
UVaultStableId::Assign(*Hound, TEXT("Barrow.Cistern.Hound"));
const FName Id = UVaultStableId::Of(*Hound);
```

`Of` returns `NAME_None` for an actor without an ID.

### Choosing an ID

- Write `Place.Area.Object`, such as `Barrow.Cistern.Hound` or `Hollowmere.Shop.Door`. The place is `Hollowmere` or the name of the dungeon.
- Name what the object is. Leave out its position, item statistics and anything else that may change.
- Write the whole name in the source. Do not build it from a counter, an actor name or a position.
- IDs ignore case, so `Barrow.Camp.Door` and `barrow.camp.door` are the same.
- Objects that only appear in a practice room or behind a review switch use the place `Practice`. They never appear in a normal world.

### Never rename or reuse

An ID is permanent once a build that writes saves has shipped. Keep it when the object moves, changes its look or gets a new label. If the object is removed, retire the ID and give any replacement a new one. An old save would otherwise apply the old object's state to the new object.

Pack items have their own instance names, such as `Camp.Flask`, and enemies have XP award names, such as `Cistern.Hound`. Both are recorded with the character and are just as permanent. They are separate from stable IDs because one names what the character holds or has earned, and the other names an object in the world.

### Adding an object

1. Assign its ID beside the spawn.
2. Add the ID to the list in [StableIdTest.cpp](../Source/HollowVault/StableIdTest.cpp).
3. If it is a new kind of stateful object, add its class to `IsStateful` in the same file.

Then run

```powershell
pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.StableIds
```

The test builds the normal world. It names any stateful object without an ID, any duplicate, and any ID that is not on the list or has gone from the world.

### Retired IDs

None.
