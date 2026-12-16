# Ferry timber study · 15 December 2026

[Assessment history](../../asset-register.md#assessment-history)

Codex · [#168](https://github.com/barnabyg/fierceRPG/issues/168) · [register](../../asset-register.md) · started 17:46 UTC.

VLT-09 (importance 4, Q2 → Q4 goal, P1) and SHOP-04 (5, Q3 → Q4 goal, P2). Protect SCN-05 and SCN-03. In the previous packaged [Stern](../../deep-vault/Stern.jpg), the path reads as a pale striped ramp. Rib grain runs across the uprights. The [roll](../../deep-vault/Play-FerryRoll.jpg) must remain easy to pick out at the bow. The [current packaged e7c97ec control](Control.jpg) confirms both issues. Reserve Ferry from the bank for independent review.

Aim for a darker hull, grey wet edges and an amber worn track broken by short lighter repairs over ribs. Keep Tor visible at 9 m and the roll clear at arm's length. Prove the centre run first. Reuse the original [Heartwood finish](../../shop02/grain/README.md) at 185 cm per tile with local tint and roughness. No outside art, new materials, purchases or concept needed. Preserve all collision volumes, light, loot, route and progress. [Parent budget](https://github.com/barnabyg/fierceRPG/issues/165) applies to Deep and Market. Compare three separate uncapped 1440p Epic runs per walk with p95 ≤ 16.67 ms per segment.

## First placement

The trial spans x = 2236–2263 cm, y = −3630 to −2585, z = −65 to −57. Two joints over ribs 3 and 4 carry a honey-coloured replacement between them. Test the grain in the foreground and its value against pale boards either side. The collision stays a single 27 × 1045 × 8 cm box. Retain both bronze nail and seat under the roll at z = 0. Keep the [earlier moss lines](../../../Scripts/CarveDeep.py), mooring line, sail and lock intact.

| Attempt | Evidence and decision |
| --- | --- |
| First export · 17:47–17:50 | No dedicated grained deck existed. Two Blender processes produced identical positions, assignments and UVs on all 180 trial deck faces, 6756 hull faces and 20172 windlass faces. Six long edges across three top surfaces held U fixed and varied V by length / 185 cm. Continue to packaged review. |
| Centre only · 18:08–18:11 | [Trial](Trial.jpg) replaces the stripes with longitudinal fibres. The new plank is brighter than expected. Two seams divide out the repair. Keep it as the worn track. Use progressively darker flanks to frame it. [At the roll](RollControl.jpg) the upper hull cuts through the seat. Lower the last upper ends under the seat. |
| Adaptation · 18:11–18:13 | Staggered joins on the cross timbers, eight tilted pairs of broken ribs, cross-grained seat and damp lower hull. Grain follows each strake chord. First rivet positions could fall into seams. Reimported with 3.5–5 cm offsets on either side. Hardware stays out of collision. |

## Reproduction

Trial and complete versions each passed TestGrain. The final pair matched all 4,800 deck faces, 6,756 hull faces and 20,172 windlass faces on material, position and UV. The comparison reopened the FBXs in separate Blender runs. Comparing the trial export against the adaptation retained all 180 original centre faces, all 1,920 Hide faces and the windlass exactly. Other strake projections changed intentionally, as did the end above the seat. No vertex colour comparison in this check.

The unchanged Provisions exports also matched all 236,951 faces. All three Heartwood maps matched byte for byte. This verifies the exports alone. Packaged cabinet and shop grades remain with the [shop review](../167/README.md). Reproduction by a second maker and clean reimport of the final meshes remain open.

## Recipe

From the repository root on Windows with [game prerequisites](../../../README.md#play-on-windows) and Blender 5.2.2 on PATH, run these in PowerShell 7.

```powershell
pwsh -File ./Scripts/TestGrain.ps1
pwsh -File ./Scripts/BuildFerry.ps1
```

[Export](../../../Scripts/CarveCrab.py) uses [Ferry.py](../../../Scripts/Ferry.py). The deck resets the grain seed to 168. Coordinates are in cm, +Y to bow. VaultCuts mirrors Y in Blender. Pivot at (2250, −3100, −67). Enter joint numbers from 1–7 in ascending order. Dampness 0–1 darkens vertex colour and reduces roughness to 48% at saturation. Only painted meshes carry this mask. The existing /Game/Puzzle/M_Heartwood and all Provisions packages remain unchanged.

[Import](../../../Scripts/ImportCrab.py) uses a fresh UE 5.9 project per build. Only WreckDeck and WreckStrakes under Content/Crab are installed. Intermediates, sounds, the windlass and logs stay in the disposable Saved/Ferry-* stage. Never deploy the stage.

## Capture and play

Control, trial and final Stern use ReviewDeep.ps1 Views, Epic 2560 × 1440 at 100%, fixed 60 Hz, DX12. The nearest pair uses the packaged Ferry automation with -CaptureCrab at the same settings via [Invoke-Walk](../../../Scripts/ReviewVault.ps1). The nearest control is from the trial, with only the central run changed. It shows the unmodified bow seat. Unlike the survey, the play capture includes hands and HUD.


From the same directory run

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Ferry -Launch
```

At the flooded lock shut the intake and open the outfall. Cross to Tor and ask where to look. Follow the ribs to the bow. Check the roll and fitting prompts and collect both. Read the passenger list, turn towards Tor and retrace the path. Expect a continuous walk, the repairs visible without distracting from Tor and no change to the freight hatch route. Automated traversal and manual play are separate checks.

## Verdict

Keep the local adaptation for this wreck. At [Stern](Stern.jpg), fasteners and staggered repairs separate the deck from the hull. The wetter lower courses frame the way back to Tor. The two high ends beside him remain too bright and evenly cut. The coordinating reviewer also gave provisional Q3. That reviewer had seen the centre trial, so this is not a blind comparison. Reserve the [bank view](Ferry.jpg) for the next assessment. Independent matched professional gameplay, motion and blind review remain open. Hold SHOP-04, SCN-05 and SCN-03 at Q3. No Q4 claim.

The [bow seat](Roll.jpg) carries an unobstructed roll and prompt. The light parchment still reads, though the seat is lighter than planned. The packaged Ferry test passed on the trial and adaptation, including both pickups, reading the roll, hatch access, death, reset and another crossing. No manual play recorded. Combined Deep and Market timings are pending. The collision boxes are unchanged and hidden under the two render meshes. No new texture allocation beyond bringing the existing Heartwood maps into this room.

Estimated active agent effort in minutes, 17:46–18:19 UTC, was 2 for shared setup, 3 for the centre run and placement, 2 for adaptation including the fastener adjustment, 1 for reproduction checks and 3 for review and records. Waits overlapped work. First import and repeated grain checks took about 2 minutes together, first builds and packaging about 7, then 2 for the adaptation package and repeated checks. Allow roughly 3 minutes per rendered review and about 9 minutes of queue time. No human production time logged. No new purchases, licences or recurring commitments. Service charges unknown.
