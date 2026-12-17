# Registry tablet niches · VLT-13 · #233

2026-12-17. Codex. Started 06:19 host time. Family I3 Q3 → Q4 P3. Improve wear and seating on the four existing niches. Reserve a close lateral view from beside the first tablet for review.

## Trial 1 · stone seats and worn joints

[Register](../../asset-register.md) and [#225](https://github.com/barnabyg/fierceRPG/issues/225). Selection revision d424d5c. Local source started at 61e933c with no Registry changes. In the fresh packaged Deep frame `Before/Deep/Niches.png` the foreground tablet appears suspended above the sill. Identical corners and arch joints repeat along the wall. This return view shows the near slab and receding arches but adjacent piers occlude some edges. Match the [Deep poses](../../../Source/HollowVault/DeepReviewTest.cpp) with the coordinator’s baseline settings. Registry is the forward approach. Reserve the additional close lateral angle.

Fit a projecting stone socket across the 7.5 cm gap. Recess the mortar beds between eleven wedges and clip three inner corners per arch plus one upper corner per tablet. At 2–6 m look for seated weight and different wear within one rhythm. The existing piers and the chancel masonry in the [earlier room survey](../../deep-vault/Niches.jpg) guide scale and finish. Adapt existing project meshes and finishes with original cuts. No purchased or generated study. Independent real construction and professional gameplay comparison pending.

[West wall](../../../Source/HollowVault/VaultRegistry.cpp) origins in cm at X 4050, Z 28, Y −2480, −2770, −3060 and −3350. X faces into the room, Z up. Preserve both columns of nine bronze strips, ivory studs, controls, missing entry, lighting and encounter. No collision. Width 208 cm, projection 27.5 cm, height about 284.07 cm.

## Rebuild

From the repository root with Blender 5.2.2 on PATH, PowerShell 7.2+ and UE 5.9 run

```powershell
pwsh -File ./Scripts/RebuildNiches.ps1
```

[CarveInkMoth](../../../Scripts/CarveInkMoth.py) uses seeds 233–236, slab cuts 4–10 cm and joint offsets 0.006–0.014 radians. [ImportInkMoth](../../../Scripts/ImportInkMoth.py) uses existing Vault and Puzzle finishes. Keep Content/Registry/TabletNiche.uasset and numbered variants 1–3 in wall order. FBX and logs stay in Saved/TabletNiche-*/Saved. Staged rebuild omits the sheave and wingbeat. No sibling packages changed. Full combined export untested.

Two isolated Blender and null-RHI Unreal builds matched bounds. Ordered reopened FBX position SHA-256 prefixes were 80759d42fe, b4412d5fe0, a6a91de6db and e90dc7f496. Faces, UVs and material indices matched in order for 1–3. The first mesh had different ordering but sorting oriented triangles by material and cyclically normalised vertex and UV tuples gave identical dd3727a8c3f2. All four Unreal package hashes changed between fresh temporary projects. Binary drift beyond generated metadata and in-game equivalence remain unverified.

## Play and decision

With the [Windows prerequisites](../../../README.md#play-on-windows) run from the repository root

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

Visit the Registry, pass all four arches in both directions, approach each seat, fight the moth and read the ruled blank entry. Only the end wall should suggest missing names. Locate the brake and ride the lift. Check turns for flicker and unwanted contact. Require all final Epic 2560 × 1440 segment p95 results ≤ 16.67 ms.

Keep for packaged review only. Component grade pending. No family upgrade. Combined review owns capture settings and revision confirmation, motion, holdout, blind votes, manual play, gameplay tests, timing, independent replication and register update. Estimated agent effort 4 min including setup, placement, lint fixes and repeat checks. About 1 min overlapping machine time. No visual rework or human play here. Shared packaging and review separate. £0 spend, no new commitments, service charges unknown.
