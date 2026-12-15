# Pickup review

[Assessment history](../../asset-register.md#assessment-history)

[#189](https://github.com/barnabyg/fierceRPG/issues/189) · 15 December 2026 · maker Codex. Packaged Windows, starting from 98eb909. Existing designs, £0. Preserve placement, interaction reach, exposure and progress. Budget 16.67 ms p95 per segment under #165.

At camp, separate both books and the tonic at arm’s length. Compare the bottle profile to the two shrine draughts. On the wreck, distinguish the roll from salvage before either prompt. In the treasury, preserve the silhouette and engraving across approach, pickup and pack. Reserve the return from the closed gate. Check small item contrast against [Riverwood Trader](../references.md) and gold against the smithy. The controls lack continuous pickup footage. Use the existing Inventory, Chapel, Ferry and Treasury inputs and the take recorder without changing step timing.

## Reproduction and play

From the repository root in PowerShell 7 with the [Windows prerequisites](../../../README.md#play-on-windows), run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Treasury -Launch
```

Complete Bryn’s lesson and descend. Look left before Runa’s fire. Take the journal with E, then take the red bottle. Use Tab, arrows and Enter to read the journal clue. A full health bar should prevent wasting the tonic. The ledger and an extra blade belong to the sample fixture. The Inventory walk below reads the ledger’s three entries. Check the two phials at the root shrine, sprint and use one dose. On the wreck look down near the bow seat, take both objects and read the final name. At the treasury, try the exit first, turn to the small sun on its stand, take it and inspect the pack. Expect one quest item and an open route through the double gate.

After closing the game, reproduce the four takes with the same package. Output folders are under `Saved/Package/Windows/HollowVault/Saved/Screenshots/Windows/Cast`. Use a new GUID per take and play the numbered PNGs at 30 fps. Use separate runs for stills and timing.

```powershell
$root = $PWD.Path
$logs = "$root/Saved/Checks"
. ./Scripts/Checks.ps1
. ./Scripts/ReviewVault.ps1 -FunctionsOnly
$display = @('-windowed', '-ForceRes', '-ResX=1280', '-ResY=720', '-d3d12', '-NoVSync')
$fixed = @('-UseFixedTimeStep', '-FPS=60', '-nosound')
$gpu = Enter-GpuReview
try {
    Invoke-Walk Namesake Treasury ($fixed + @('-TreasuryRoom', "-CastNamesake=$([guid]::NewGuid())"))
    Invoke-Walk Supplies Inventory ($fixed + @('-SampleBook', "-CastSupplies=$([guid]::NewGuid())"))
    Invoke-Walk Phials Chapel ($fixed + @('-ChapelRoom', "-CastPhials=$([guid]::NewGuid())"))
    Invoke-Walk Roll Ferry ($fixed + "-CastRoll=$([guid]::NewGuid())")
}
finally { $gpu.Dispose() }
```

## KIT-08 · Namesake

[Approach and pickup](Namesake.mp4), [selected item](../188/RelicPack.png). In the first 7.4 m view, the large crown to the left of the exit points the way. Its much brighter rim competes with the smaller prize at 2.3 s. After the gate refuses passage, the reserved turn at 5.4 s frames the reward about 1.5 m from the eye. Its silver ticks, open spokes and blue diamond remain recognisable in the pack. The interaction prompt overlaps the stepped foot. Around 6.4 s the small item disappears and the large ring remains. The engraved names are suggested by repeated marks. Their meaning comes from the pack description.

The coordinator independently rated the take and pack at low Q3. The crown echoes the same pattern so closely that it could be mistaken for the reward. Maker Q3 too. I4 × one grade to Q4 = 4 P3. Preserve [the design](../../../Scripts/CarveTreasury.py). Later try dimming only the crown inserts, keeping the gate legible from the aisle. Compare the fraction of surface in glare with the [smithy reference](../references.md), which concentrates the brightest metal in a smaller area under different light. SCN-05 stays Q3 P3.

Treasury tests one quest item at 60 marks after repeated E, the mother’s handwriting, gate traversal and ending. The clip omits the ending. The separate [panel review](../188/README.md) supplies the longer look at the open pack. No claim for the restored inscription from this fixture.

## KIT-06 · consumables

[Camp](Supplies.mp4) at 3.5 s and [chapel](Phials.mp4) at 2.2 s. At about 1.3 to 1.5 m the round red flask stands out on cool boards. Its shoulders catch a hard faceted reflection. The taller shrine pair have the weakest colour separation. Their metal cages carry the outline against a shelf in shadow, while the blue-green glaze almost disappears. Compare how the [Riverwood Trader](../references.md) jars hold their outlines in the recesses. The [tonic](../188/TonicPack.png) retains its belt and button. The [draught](../188/DraughtPack.png) reads much brighter in the pack but retains the long facets and silver bars.

Inventory checks the prompt and stack. The headless packaged Cistern walk tries a tonic at full health, wounds the player and checks consumption. Chapel picks up two draughts, checks both remain at full stamina, then sprints and drinks one. Preserve the [profiles](../../../Scripts/CarveSupplies.py) and check the silver edges during a slower turn in the shrine shadow.

The coordinator and maker grade both Q3. I2, Q3 goal, score 0 Keep.

## KIT-07 · writings and salvage

[Camp](Supplies.mp4) from the approach to both books. At 3.5 s the cream page blocks and central diamonds read, but the journal’s front cover almost vanishes. Both [definitions](../../../Config/DefaultGame.ini) reuse FieldBook and its portrait. Identical covers make the right ledger indistinguishable without prompts. The [journal](../188/Journal.png) and [ledger](../188/Ledger.png) have distinct text. Inventory checks the mural order, page navigation and selection after filtering. The second book only appears in the [sample fixture](../../../Source/HollowVault/VaultGameMode.cpp). Keep the ordinary camp unchanged. SCN-04 holds Q3 P2. The coordinator and maker both grade the books Q2. Try a contrasting binding if the two ever share the table in normal play.

[On the wreck](Roll.mp4) at 3.4 s, from about 1.55 m, the two ties contrast with the paper even against pale wood. Compare the [older bow view](../../deep-vault/Play-FerryRoll.jpg). At 4.3 s the small bronze fitting has a flat brown top. The gap beneath the horns helps distinguish it from the adjacent peg, but the prompt carries most of its meaning. The coordinator and maker agree on Q3 roll and Q2 fitting. Retain Q2 across KIT-07, I3 × one grade to Q3 = 3 P3. Ferry checks both pickups and the final name Ivar. Cistern checks the [other placement](../../../Source/HollowVault/VaultGameMode.cpp) and appraisal at ten marks. It does not establish visibility there. Neither object has a dedicated portrait.

## Decision and limits

No confirmed P1 or P2 pickup gaps. Keep the shortlist. The [carvings](../../../Scripts/CarveSupplies.py), [pack renders](../../../Scripts/PackPortraits.py), materials, collision and progression remain unchanged. No new designs, concept studies, purchases or generated assets. Reimport and blind change comparisons do not apply to unchanged art. No independent rebuild claimed.

Packaged Windows Development, 1280 × 720 Epic, 100%, HUD on. Clips are fixed 60 Hz, sampled every two ticks without audio. Treasury, Inventory, Chapel and Ferry passed with rendered captures. Cistern passed headless. Phials ends with the recorded step sequence at 214 frames. The other takes contain 240, 330 and 270 frames respectively for Namesake, Supplies and Roll. The clips predate #188’s extra still step in Chapel, which can shift later timestamps. Separate pack captures come from #188. After integrating 1282b47, Portable -SourceOnly and all four affected editor tests passed. Reviewers used sampled frames. Abrupt aim changes and menu visits limit assessment of movement. The approach and pickup ranges are scripted. Closest possible contact, free turns, human play, full-speed independent motion comparison with professional gameplay and combined frame cost remain open under [#165](https://github.com/barnabyg/fierceRPG/issues/165).

Approximate agent minutes including records. Shared setup 2, KIT-08 investigation 1 and review 1, KIT-06 investigation 0.5 and review 0.5, KIT-07 investigation 1 and review 1. About 0.5 minute of shared rework to remove redundant capture triggers. Each additional take used the same recipe with less than a minute of setup included above. Machine elapsed time overlapped work, roughly 3 minutes for packaging, 1 minute of GPU queueing, 4.5 minutes of capture and encoding and 2 minutes of follow-up checks. Coordinator reviews and #188 pack images counted separately. £0 new spend or recurring commitments. Service costs unknown. No human intervention recorded here.
