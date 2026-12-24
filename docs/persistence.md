# Persistence

The decisions are in the ADRs on [saving the world with the character](adr/0002-save-the-world-with-the-character.md) and [one continuous world](adr/0004-one-continuous-world.md).

## Stable IDs

Every world object whose state a checkpoint captures has a stable ID, and so does the mural puzzle. That covers pickups, doors and gates, enemies, merchants' counters, the flooded lock and the registry lift. Engine actor names and spawn order change between versions, so nothing saved may depend on them.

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
