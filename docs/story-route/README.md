# The route through the ferry rooms

23 December 2026 · Claude for the owner · [guides](../routes.md) · [adventure review](../adventure-review.md#agy-00101--the-exit-was-closer-than-the-story)

The owner played the game and walked past the ferry story to the exit. The old stair to the Bridge of Names has now collapsed, so the way on runs through the Tollhouse, the Registry, Edda's landing and the Belfry. Nothing is locked. Each speaker stands beside the way forward and can be passed without a word.

| From the cistern | Beside Edda |
| --- | --- |
| ![Fallen masonry fills the arch and the bridge shows through the gap](Collapse.jpg) | ![Edda stands to the left of the Mourning Belfry doorway](Edda.jpg) |

| Watch post | Belfry stair |
| --- | --- |
| ![The round shield on a stone rest, with the watch orders behind it](Shield.jpg) | ![Stone steps with a bronze rail climb to Edda's doorway](Stair.jpg) |

![From the bridge landing, the cistern shows below the broken beam](LookBack.jpg)

## Asset record

- **Designs** — VLT-08B collapsed stair, VLT-07D watch post, VLT-15B Belfry stair. All are new. No earlier dedicated pass.
- **Ownership** — game-specific. Each is cut to fixed openings, so none is proposed for the library.
- **Player goal** — from the cistern walkway, about 4 m from the heap, see that the stair is impassable and that the bridge continues beyond it. At the watch post, find the shield within reach of the main path. In the Shaft, see that the doorway beside Edda is a way on.
- **Fixed constraints** — heap between x 4838 and 5058 cm, low enough to see the bridge guard. Belfry stair of fifteen 20 cm risers from z 300 to the bell floor, clear of the Warden's piers. Collision comes from separate boxes in [VaultRoutes](../../Source/HollowVault/VaultRoutes.cpp) and [VaultBelfry](../../Source/HollowVault/VaultBelfry.cpp).
- **Method and rights** — original procedural geometry using the existing vault finishes. No external assets, purchases or new attribution.
- **Editable input** — `fallen_stair`, `watch_post` and `bell_stair` in [CarveDeep](../../Scripts/CarveDeep.py). They run last, so the earlier pieces keep their random streams. `LedgerStone` was also rebuilt without the blocks that crossed Edda's doorway.
- **Rebuild** — use [RebuildDeep](../../Scripts/RebuildDeep.ps1) with the [standard import](../../Scripts/ImportDeep.py). The packages are `Content/Deep/FallenStair`, `WatchPost`, `BellStair` and `LedgerStone`.
- **Play** — `pwsh -File ./Scripts/Game.ps1 Play -HoundRoom` starts at the cistern. `HollowVault.RouteFerry` walks the route.

| Check | Result | Evidence and weakest point |
| --- | --- | --- |
| Visible improvement | Met against the plain blocks of the first version | Matched editor views. The snapped beam still shows repeated ridges. |
| Design target and independent references | Unverified | No reference study or second reviewer. |
| Playability | Met in the controller walks. The owner approved the route in its rough form. | The finished art has not been played by hand. |
| Performance | Unmeasured | The owner has set frame-rate checks aside. |
| Rebuild and reuse | Rebuilt once from source in this checkout | A second maker has not repeated it. |

**Verdict.** Provisional Q3 for all three, for these placements only. An independent grade is outstanding.

## Haze in long views

Surfaces more than about 32 m away turned white in the deep vault. Beyond the range of the volumetric fog, the remaining height fog picked up light from the open sky. [VaultCamp](../../Source/HollowVault/VaultCamp.cpp) now removes that sky contribution once the player is below ground. The village keeps it.
