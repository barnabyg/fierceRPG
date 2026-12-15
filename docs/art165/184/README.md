# The keeper’s hands at the bridge

[Issue #184](https://github.com/barnabyg/fierceRPG/issues/184) · 15 December 2026 · [Register](../../asset-register.md#assessment-history)

## Target

FOE-01, importance 5, Q3 → Q4, score 5 P2. In the packaged [control](BeforeAwake.jpg) the crown and eclipse remain distinct even at the far end of the aisle. At the [second block](BeforeGuard.jpg), the weakest view, both thumbs turn through sharp corners. The long fingers look like identical tubes threaded through beads. The [earlier view](../../gloves/Guard1440.jpg) shows the same problem. Keep the fan and glowing palms visible against the mask and robe. Look for a gradual thumb bend and a shorter, more closed outer finger when the hand turns over. Preserve the attachment to both cuffs, health and stamina displays, sweep timing and gate.

## Build

Use the [project prerequisites](../../../README.md#play-on-windows), Blender 5.2.2 on PATH and the [existing rebuild](../../../Scripts/Keeper/Rebuild.ps1). From the repository root in PowerShell 7 run `pwsh -File ./Scripts/Keeper/Rebuild.ps1`. The [generator](../../../Scripts/Keeper/Keeper.py) keeps the wrist pivot in centimetres. It lofts each digit through cross-sections normal to the finger’s path. Narrower, darker sections define joints. Bend increases towards the little finger. Keep only `Content/Keeper/Raiment/Hand.uasset`. The importer regenerates the whole outfit and keeps its previous files under `Saved/Keeper-<id>/Previous`. Use those for the untouched parts. The two hands mirror one mesh under the [keeper’s cuffs](../../../Source/HollowVault/VaultKeeper.cpp). This pose fits the original keeper and Frost variant. It does not provide moving finger joints or reusable player grips.

Two fresh exports and isolated imports from tracked inputs produced the same hand on reloading the FBX files in Blender. Both had 2,080 vertices, 4,072 faces and identical positions, topology, material assignments, UVs and vertex colours. File hashes differed. No new maps, light, collision, gameplay, save, audio or camera changes. The existing design fixes the material and silhouette. No concept generation, external assets, purchases or new licence terms.

## Play

From the repository root with PowerShell 7 and the Windows prerequisites run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Guardian -Launch
```

Follow [Bryn’s lesson](../../camp.md#hollowmere-and-the-barrow) and the [bridge route](../../guardian.md#try-the-encounter). Step into the burial aisle with the iron sword drawn. Watch the hands rise, block on the downswing and land a power hit. Expect Blocked and then 45 health on the keeper. Retreat across the threshold, return and repeat. Look for continuous wrist contact, separate fingers, a clean fall and a gate that stays open. Check the hands from one side during the call.

## Packaged review

[Guardian](../../../Source/HollowVault/PuzzleTest.cpp) uses the real route from town. Development Win64, Epic, D3D12, 100% scale and fixed 60 Hz. Capture stills with `-CaptureGuardian` at 2560 × 1440. Guard and Recoil retain native size. The others are reduced to 1280 × 720. Use `pwsh -File ./Scripts/Game.ps1 Package -CaptureCast Keeper` with FFmpeg for the continuous 720p take at 30 fps. The old recording stopped after nine seconds. The revised test allows up to 30 seconds without adding waits or changing inputs.

The control at a40c0fc and the trial on dad9d62 share the keeper’s light and camera. Intervening camp, puzzle and chapel work did not change the burial hall. The test reached both blocks, damage, retreat, return, the level notice and repeated gate crossings. Packaged Guardian passed on both builds with and without rendering. Packaged Keeper also passed for Frost with rendering disabled. No Frost image comparison.

| View | Assessment |
| --- | --- |
| [Awake](Awake.jpg) against [control](BeforeAwake.jpg) | The curled hands shorten the fan but remain clear of the shroud. The antlers leave the same open centre beneath the ring. |
| [Warning](Warning.jpg) against [control](BeforeWarning.jpg) | The little finger tucks back. The player’s raised hand still obscures part of one palm. |
| [Guard](Guard.jpg) against [control](BeforeGuard.jpg) | Smoother thumb bends frame the message. The different finger lengths read at the closest scripted block, with the keeper stopping at roughly 1.4 m. The dark undersides of the folded outer tips can look like separate pieces. |
| [Recoil](Recoil.jpg) against [control](BeforeRecoil.jpg) | The backs of the raised hands show a tighter curl and finger gaps around the mask. The wrists stay under the cuffs. |
| [Released](Released.jpg) against [control](BeforeReleased.jpg) | Same open gate and level notice. |

Keep the trial at provisional Q3 P2 for FOE-01 and hold SCN-05 at Q3 P3. Fingertips are still rigid and the pose is mirrored. The scripted camera stays on axis. Reserve an oblique view beside the left effigies and check the absolute nearest distance in manual play. No human play or continuous playback review here. The coordinator independently graded the stills Q3 before seeing the pairs. The eclipse and recoil read well. The thumbs still looked tubular, the hands overlapped and some fingertips fell below the frame at Guard. Contact in motion, blind preference and a professional gameplay comparison remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). Check p95 ≤ 16.67 ms in every segment on three serial integrated 1440p Epic runs along with tails, spikes and peak graphics memory. Fixed-rate captures cannot establish frame cost.

Compare [before](BeforeKeeper.mp4) with the [full encounter](Keeper.mp4). All 270 camera records match across the shared nine seconds. The new take contains 900 frames. Samples every 38 frames show the hands lifting on each approach, separate silhouettes around the mask, a retreat at 45 health, the level notice and passage through the raised gate. A grid cannot establish contact between samples. Capture excludes audio.

Estimated effort for this family on 15 December 2026 was 10 active minutes including 2 setup, 3 modelling and capture extension, 3 inspection and 2 recording. No rejected Unreal trial or paid intervention. Reworked the shaft profile before export. Two isolated imports including a cold editor took roughly 1.5 minutes together. Repeat export and import took about 20 seconds. The cold and incremental packages took about 3 and 1.5 minutes respectively. Rendered walks took about 4 and 5.5 minutes plus roughly 9 minutes waiting for the shared GPU. Machine waits overlap active work. No repeat modelling for the mirrored side. New spend £0.
