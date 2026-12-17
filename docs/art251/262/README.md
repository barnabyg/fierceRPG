# Deep landmarks · review of #251

17 December 2026 · [Register](../../asset-register.md) · [Comparisons and films](Comparisons.md) · [Player checks](Play.md) · [Rebuild](Rebuild.md) · [Independent reproduction](Reproduction.md) · [Timing](Timing.md) · [Effort](Effort.md)

**Keep ten provisional Q3 designs.** Five meet the target. The dagger stand, crossing, counting desk, arch and Sun Seat keep their Q4 goals. The two independent AI graders agreed on each final grade. Fresh judges chose the revised side 38 times in 40 decisions, with one tie and one vote for the original.

## Decisions

Starting grades are provisional component assessments from packaged originals. The register retains the wider family grades separately. Each row links to the maker’s brief and the retained view.

| Design | Start | Goal | Keep | Focus, function and next check |
| --- | --- | --- | --- | --- |
| [VLT-07A · Bell Cistern dagger stand](../252/README.md) | Q2 | Q4 | [Q3](After/Cap.jpg) | The blade sits on the dark bed and the underside meets the supports. The bright fitting competes with the tip. Check both items separately at the empty stand. |
| [VLT-07B · Cistern crossing seal](../253/README.md) | Q3 | Q4 | [Q3](After/Spokes.jpg) | The hound leads the eye. The inlay reads as a crossing instead of a switch. Increase separation between the rays and paving cracks on the Tollhouse return. |
| [VLT-07C · Cistern ring drain](../254/README.md) | Q2 | Q3 | [Q3](After/Lip.jpg) | The water leads to continuous iron bars with clear bearings. Tone down the central repair on the nearest grate if players mistake it for a switch. |
| [VLT-10A · Armoury flue surround](../255/README.md) | Q2 | Q3 | [Q3](After/Straps.jpg) | The coals and shield remain prominent. The new bounce reveals the braces up to the upper band. The timber still hides the left brace and glare conceals some bolts. |
| [VLT-17A · Tollhouse counting desk](../256/README.md) | Q2 | Q4 | [Q3](After/Tally.jpg) | Mara and the lantern lead to a supported desk. The binding distinguishes the ledger but its grain still matches the worktop. Inspect the apparent loose roll near the door in Tally. |
| [VLT-09A · Ferry Grave mooring line](../257/README.md) | Q2 | Q3 | [Q3](After/Coil.jpg) | The hull leads the eye to the loose mooring line. Uneven winding and frayed tails help close up. Check for chain-like highlights and a dark tail against the wet stone. |
| [VLT-15A · Mourning Belfry paving](../258/README.md) | Q2 | Q3 | [Q3](After/Bed.jpg) | The Warden remains the focal point. Fitted joints distinguish the bell approach. Vary the repeated reddish patches in adjacent flags and recheck the pulse. |
| [VLT-17B · Burial hall eclipse arch facing](../259/README.md) | Q2 | Q4 | [Q3](After/Reveal.jpg) | The keeper and eclipse stay central. The bands wrap the jamb clearly near the gate. The shoulders hide most of the detail from afar. Inspect the empty doorway after combat. |
| [VLT-16A · Treasury processional aisle](../260/README.md) | Q2 | Q3 | [Q3](After/Border.jpg) | The gate remains the focus and continuous edging guides the walk. Break up the new-looking bronze against the worn stone. Check reflected highlights from the gate. |
| [VLT-16B · Treasury Sun Seat](../261/README.md) | Q2 | Q4 | [Q3](After/Crown.jpg) | The gate and banners dominate at distance. The supported crown frames a distinct white diamond up close. Check whether players spot the Namesake from the aisle without its prompt. |

## Shared placements

- **SCN-05 and VLT-07.** Check the dagger alongside KIT-03 and the KIT-09 fitting. The runtime places a causeway at every third bay of twelve. The revised crossing joins all four, including the return from the Tollhouse. The bell support remains unchanged. Lip is a diagnostic view over the ledge. Use [Rim](After/Rim.jpg) for a dry approach.
- **VLT-10 and FOE-03.** Keep the sentinel’s readiness and the grille visible. The light change affects the armoury around the existing forge. The separate Hollowmere forge retains its existing lighting and geometry.
- **VLT-15 and VLT-17.** Mara’s desk shares a view with the shelves from #238. The new paving meets the existing pier profiles. Check both the Warden and the pulse through the turn.
- **VLT-09 and FX-02.** Inspect the rope alongside the ferry strakes. The roll and fitting remain distinct pickups. No water or interaction changes.
- **VLT-01, VLT-16 and FOE-01.** Check the arch with the keeper and gate, then the edging and seat in the adventure and focused treasury. Keep KIT-08 unchanged. Preserve the sightline from the standards to the outer gate.

## Owner decision

On 17 December the owner accepted local contact changes at the stand, crossing and Sun Seat if the gameplay checks pass. Those meshes use their visible triangles for collision. Supporting the pickups, bedding the joints and shortening the rays change the exact contact shapes. Their transforms, blocking profiles and interaction rules remain intact.

The owner also approved deferring the five missed Q4 targets and the recorded review gaps, with readiness conditional on passing technical checks. The stand maker inspected the original motion after starting the carve. The aisle’s first import combined shape and wear. A later clean geometry trial checked the joint independently. Some references were indirect. Reviewers inspected consecutive reduced frames. Matched professional footage, independent uninterrupted playback and human free play remain outstanding. These decisions apply to this batch only.

## Technical review

On 17 December 2026 the Windows command `pwsh -File ./Scripts/Game.ps1 Verify` passed against the source committed through 995ee15. The checks included formatting, lint, type checks, static analysis, 50 editor tests, packaging and 50 headless packaged scenarios. No new warning exceptions. The [rendered scenarios](Comparisons.md#gameplay-input) separately exercise sightlines, interactions and combat. These results meet the gameplay condition above. Human clearance checks still belong in the player review.

Standards review found repeated texture mapping logic. The shared helper now restores the stream according to the original piece count. Spec review identified the collision differences, combined construction and wear trial, and missing second placement of the aisle. The [aisle record](../260/README.md) includes the additional clean geometry comparison and both locations.
