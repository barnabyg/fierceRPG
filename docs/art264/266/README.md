# VIL-10A · Handcart frame · [#266](https://github.com/barnabyg/fierceRPG/issues/266)

Codex · 17 December 2026 · Hollowmere road · Wagon and LogCart · [Register](../../asset-register.md) · [Originals](../265/Originals.md) · [Controls, shared costs and rebuild](../265/README.md)

## Construction trial

The original is provisionally Q3. The casks catch my eye first in WagonRun, the high log stack in LogsRun. LogsRun is the weakest view for the frame. Two square poles disappear beneath the front skirt with little indication of what bears the bed. In both near views the side boards read as a nearly solid panel between identical dark straps.

Keep Q3 only with visible gains at walking distance. Look for the narrowing grip, the joint beneath the slat ends and a clear path from rail to post to bearer. Follow the [Aberdeen cart bracket study and Road comparison](../265/References.md). Leave the museum suspension aside. Adapt the shared procedural frame so both loads, axle, wheel clearance, lighting and route can stay in place. A purchased replacement would need refitting and new material matching. Original modelling with repository finishes under their existing terms, no external artwork, new licences or purchases.

| Attempt | Change and predicted result | Evidence and decision |
| --- | --- | --- |
| 1 · both carts | Carry the octagonal grip into a broad shaft with a level seat at 57.5 cm. Tie the slatted floor to crossbeams, add pinned diagonal braces, cap rails and iron collars. Open the gaps between boards to separate their edges against cargo. | Construction candidate only. Two isolated Blender 5.2.2 exports matched by position, material and UV on 11,540 Wagon and 11,772 LogCart faces. No wear pass. |

## Verification and decision

Edit [wagon](../../../Scripts/Village/joinery.py) in cm. Keep the seed, pivot and transforms. Extra cuts follow the cargo and the existing UV boundary remains. Rebuild and import both carts together using the [village rebuild and manual launch command](../265/README.md#repeat-the-controls) from the repository root. Walk past the shafts in both directions, turn sharply at the front, look through the wheel and aim along each side. Expect seated slats, bolts aligned with braces, no protruding fasteners catching the player and unchanged access and prompts.

Ruff format and lint, mypy and diff checks passed. Local intermediate FBX files and logs are in Saved/Frame and Saved/Repeat. The isolated export skips the village sequence and cannot verify full-build grain placement. [Road integration](https://github.com/barnabyg/fierceRPG/issues/271) still needs to check siblings, triangle contact, cargo and wheel fit, play, matched motion, independent reserved views and performance against the shared 16.67 ms p95 budget. No revised grade or human play result yet.

Estimated active agent time 4 min including 0.5 min type-check rework. Shared import, review and timing excluded. £0 asset spend.
