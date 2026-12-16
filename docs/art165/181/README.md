# The edges of the seal

[Assessment history](../../asset-register.md#assessment-history)

VLT-06 Q3 P2 I5 → Q4 goal · SCN-04 Q3 P2 · #181 · Codex · 15 December 2026, 19:55 UTC

[Packaged Chamber control](Before.jpg) from Art165Base. Three identical unbroken cap and foot profiles, pristine corners on turning blocks and even courses around the ferry. Trial missing flakes along one stand profile first. Keep all arrow tips, symbol discs, central ferry and boot clearance intact. Judge from the aisle, then TurningStone at arm’s length. Reserve the lifting view. Check the return to camp and the 16.67 ms segment p95 budget under #165. Existing carving determines the design. Use original geometry and materials only. No new art spend.

## What to compare

[Skyrim · Bleak Falls Barrow, pillar alcoves](https://assetsio.reedpopcdn.com/skyrim-golden-claw-door-puzzle-solution-bleak-falls-barrow-147791559311.png?auto=webp&fit=bounds&format=jpg&height=1920&quality=80&width=1920) is a comparison lead for carved relief against weathered stone. The search description places three symbols in recessed arches. In this chamber they need to stand free and match the triptych overhead. Check how strongly the stone silhouette differs from the glowing insert. The source pixels, mods and exact camera distance remain unverified. No reference art imported.

## Play and rebuild

From the repository root in PowerShell 7 with the [Windows prerequisites](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Puzzle -Launch
```

Follow the [camp route](../../camp.md#hollowmere-and-the-barrow). Open the gate beyond Runa and read the mural before approaching. Face the symbols, use E once on the left and three times in the centre. The slab should stay shut. Turn the right once to finish Pine, Sun, Waves. Watch the pointers and ferry while the seal rises. Walk through, turn and return to Runa. The solved stones should remain fixed and the passage clear.

To regenerate the geometry from tracked inputs on a fresh checkout, build the editor module first with `pwsh -File ./Scripts/Game.ps1 Test -Tests HollowVault.Puzzle`. Follow the [puzzle export](../../puzzle.md) using Blender 5.2.2 and UE 5.9. Substitute `-PuzzleMeshes` for `-MuralSeal` and enable `-EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities`. On a full rebuild expect four meshes in Content/Puzzle. For the close-view correction retain only the regenerated Stand and use Drum from a40c0fc alongside Mural and Seal from 53538e2. Neither sounds nor materials need regeneration. The original -MuralSeal still refreshes just the portal and slab.

## Trial and reproduction

1. [Stand only](TrialChamber.jpg) on 1f7ecb9. At [interaction distance](TrialTurningStone.jpg) the lower lip of the cap has lost a chunk, with a distinct shadow in the recess. The Sun reads against the dark glaze and remains directly beneath the pointer. The same cut repeats on the next stand and the deep split looks intentional. [Across the row](TrialStoneSeal.jpg) the unbroken metal rims look smooth beside the cut stone.
2. Reduce the notch depth on the top cap, mirror selected breaks and vary depth by course. Apply the treatment to the 76 cm turning block, triptych caps and sills, and eight outer blocks per side of the lifting ferry. Keep the full sill underfoot, fixed runners and 248 cm moving slab width. This changes complex collision along the fractures. No changed materials, lights, prompts, pivot locations or timing.

[Source](../../../Scripts/CarvePuzzle.py) in cm uses a single profile per block. Keep shift between −4 and 4, width at least 61 and height at least 12. VaultCuts mirrors Y and takes one seeded UV offset per solid as before. Two separate exports matched every corner position, material and UV via [check_grain.compare](../../../Scripts/Village/check_grain.py) for Stand 1,652 faces, Drum 14,928, Mural 45,532 and Seal 54,652. Unreal reimport reported stand height 207 cm, drum span 92 cm including the relief, mural width 531 cm and seal height 288 cm. Tested in this chamber only. The four meshes share no new dependencies. Independent remake and pixel stability across reimports remain open.

## Packaged check · a40c0fc plus #181

[Chamber](Chamber.jpg) against [Journey control](Before.jpg) and the [stand trial](TrialChamber.jpg). Windows Development D3D12 Epic at 2560 × 1440, 100%, fixed 60 Hz, reduced to 1280 for publication. Puzzle captures share the approach with Journey but omit its one-second settle. The dedicated [Puzzle route](../../../Source/HollowVault/PuzzleTest.cpp) uses the existing ReviewVault Invoke-Walk helper with Stones, Puzzle and flags -CapturePuzzle -UseFixedTimeStep -FPS=60. For the take use the [packaged Seal command](../../puzzle.md).

- [At the pointer](TurningStone.jpg) the fractured lip has a shallower bite. The Sun and name remain distinct. The HUD still covers some rays and the two caps have the same silhouette. This is interaction distance, not a collision-limit survey.
- [From the flank](StoneSeal.jpg) the lower edges under the mural break in different places. The seal course damage is subtle at this distance. In the reserved [lift](Lifting.jpg) dust and the level notice obscure parts of the ferry and mural. The opening is clear by [passage](Passage.jpg).
- [Full-speed clip](Seal.mp4) at 1280 × 720, 242 frames at 30 fps. Sampled frames show Waves coming round, a very dark side panel and a clear gap as the dust falls. No claim about shimmer or frame pacing from samples.
- [From camp](FromCamp.jpg) the hearth still leads. The opening behind the drums looks very bright. [Gate](Gate.jpg) masks the room before opening. [Reverse](SealReturn.jpg) frames three legible rear faces. These differ from the solution as expected. Runa is partly hidden beside the pillar.

Packaged HollowVault.Puzzle passed headless, with HUD captures and with the moving take. Verified wrong combination blocks, turns and prompts, lift clearance, crossing, journal on return and single level award after recrossing. Portable -SourceOnly passed. Manual play, direct professional comparison, independent absolute grade then blind preference, continuous playback and the integrated three-run budget remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165). Keep for local review at Q3 P2 for both VLT-06 and SCN-04. Before Q4 address repeated stand silhouettes and smooth metal rims, then reassess the dark side in motion.

Estimated agent minutes including overlap with waits. Brief and setup 1, first piece 1, revision and additional placements 0.75, capture changes 0.5, review and records 2.5. A failed import before compiling the editor took about 0.3 machine minutes, correction about 0.2 active. Trial package and capture about 4 machine minutes. Final export, import and package about 9 including 4.25 waiting for the build mutex. GPU queue 4, rendered checks 2.25, repeat export and source gates about 0.3 combined. No human play, purchases or recurring commitments. £0 asset spend, service charges unknown.

## Close-view correction

15 December 2026 · [#181](https://github.com/barnabyg/fierceRPG/issues/181) · e5c7339 plus this correction. The [coordinator’s absolute grade](../references.md#chamber-and-chapel) was Q3. In the subsequent blind comparison the [first stand](TrialTurningStone.jpg) and [earlier drum corners](TrialStoneSeal.jpg) won both close pairs against the [revision](TurningStone.jpg) and its [side view](StoneSeal.jpg). The [wide revision](Chamber.jpg) tied the [original](Before.jpg). These were stills. The vote does not isolate any one contributor.

Restore the 5 cm deep unmirrored chips on the three granite courses of each stand and the original 5 cm bevel on each rotating block. Keep the worn mural edges and lifting slab. The archived Saved/First FBXs date to the second pass. Using check_grain.compare, 45,532 mural faces and 54,652 seal faces match that archive, including material, position and UV. Only Granite differs on the other two meshes. To reconstruct the first trial, start with CarvePuzzle at a40c0fc and apply only the stand profile from this correction. All 1,640 stand faces and 14,648 drum faces match this reconstruction. The drum package is identical to a40c0fc.

[Chamber](RestoredChamber.jpg) retains the three amber pointers. [TurningStone](RestoredTurningStone.jpg) again shows the deep shadow beneath the chipped lip and a broad bevel at the near corner. [StoneSeal](RestoredStoneSeal.jpg) keeps the ferry visible beyond the marker. The side face still falls into black. [SealReturn](RestoredSealReturn.jpg) shows all three rear symbols. Keep Q3 P2 for VLT-06 and SCN-04. The cut still repeats across three stands. The earlier motion clip predates this correction. Independent review of the combined result, manual play and integrated cost remain open.

Portable -SourceOnly passed after normalising line endings. Packaged HollowVault.Puzzle passed headless and with the HUD using the same settings above. Estimated additional active agent time 0.5 minute restoring the trial, 0.5 checking the reconstruction and 0.75 reviewing and recording. Machine times about 2.5 minutes export through test, 1 minute waiting for the GPU and 1.1 minutes capture. A further 0.6 minutes of comparisons and checks overlapped those waits. No human play or spend.
