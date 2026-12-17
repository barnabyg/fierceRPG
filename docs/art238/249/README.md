# Five pack portraits and five vault designs

17 December 2026 · [Spec #238](https://github.com/barnabyg/fierceRPG/issues/238) · [Register](../../asset-register.md) · [Recognition](Recognition.md) · [Comparisons](Comparisons.md) · [Timing](Timing.md) · [Reproduction](Reproduction.md) · [Effort](Effort.md) · [Player checks](Play.md)

**Keep all ten candidates at provisional Q3.** The portraits, table, book and roll reach the requested grade. The clerk’s shelves and belfry collars still need a Q4 pass. Two independent readers identified all five objects at both actual pack sizes. Two further judges preferred the revisions in all 48 blind decisions. Each comparison used a separate vote per view, so the four belfry views contribute more decisions than the two views of the book.

![The five new pack illustrations in gameplay](Pack.png)

## Decisions

The starting grades describe individual components. The earlier VLT-15 family grade was Q3. Both reviewers independently gave every candidate Q3 from reference notes and gameplay, and held those grades after viewing the frame sequences. The design and retained columns link to the asset record and revised play view. Each named gap is a reason to revisit a design, even where its target was met.

| Design | Baseline | Goal | Retained | First focus, purpose and remaining gap |
| --- | --- | --- | --- | --- |
| [UI-04 · Ingot](../239/README.md) | Q0 | Q3 | [Q3](After/IronIngotNormal.png) | Bright edge and stamp indicate forging stock. Keep the label because the alloy could be silver or steel. |
| [UI-05 · Leather](../240/README.md) | Q0 | Q3 | [Q3](After/LeatherNormal.png) | Fold and lighter underside suggest loose hide. Soften the brushed highlights if enlarged. |
| [UI-06 · Armour](../241/README.md) | Q0 | Q3 | [Q3](After/LeatherArmourCompact.png) | Open neck, buckles and overlaps suggest a wearable torso. Vary the regular lower seams. |
| [UI-07 · Fitting](../242/README.md) | Q0 | Q3 | [Q3](After/FerryFittingCompact.png) | Both horns and rivets survive. The smooth casting could also be read as a handle. |
| [UI-08 · Roll](../243/README.md) | Q0 | Q3 | [Q3](After/PassengerRollCompact.png) | Bound parchment reads as a document. Inspect the faint lap in the compact view. |
| [VLT-18 · Trestle](../244/README.md) | Q2 | Q3 | [Q3](After/Boards.jpg) | Fire draws the eye first, then the work surface. End cleats and pegs read well. The stretcher merges with the rug. |
| [KIT-07 · Book](../245/README.md) | Q2 | Q3 | [Q3](After/Binding.jpg) | The tonic wins attention. The inset and diamond bring the book out of shadow. The clasp and ruby go dark. |
| [KIT-07 · Roll](../246/README.md) | Q2 | Q3 | [Q3](After/Rod.jpg) | Pale paper and ties separate from the cleat. Winding and spindle detail disappear on approach. |
| [VLT-15 · Clerk’s shelves](../247/README.md) | Q2 | Q4 | [Q3](After/Slots.jpg) | Lantern first, then the filing case. Thin the block-like paper edges and break the repeated polygonal coils. |
| [VLT-15 · Pier collars](../248/README.md) | Q2 | Q4 | [Q3](After/Bands.jpg) | Doorway and Warden stay prominent. Control the white stripe at the returns and lift the shaded plaques. |

## Shared views

- **SCN-02 and UI-02.** The original smithy material displays, prices and recipe steps stay in place. The regular and reduced pack views cover the new equipment, materials, writings and salvage alongside the nine existing designs. Keep the existing scene and panel grades.
- **SCN-04.** The field journal and sample ledger share the revised book and its regenerated portrait under UI-03. Ordinary camp keeps one book. The trestle also carries a shield on one practice table and a blade and dagger on the other. The shared Heartwood finish stays unchanged. The fire and tonic still take attention from the journal. The review does not resolve Runa’s earlier occlusion.
- **SCN-05.** Keep the earlier KIT-09 cleat shape in the cistern and on the wreck. The new portrait uses the same model. Check readability beside the roll, particularly looking back towards the bow. In the Tollhouse, a handle briefly overlaps the left edge of the shelves. Check all four belfry piers during free combat. The filmed views establish only the angles shown.

## Evidence limits

The maker of the roll inspected earlier gameplay before modelling. The fresh matched control and the closer pier views arrived during development. The portrait used the revised roll directly, skipping a separate framing trial on the original mesh. Some construction and professional comparisons used descriptions or other locations. The reviewers assessed stills and consecutive reduced frames. Matched professional footage, real-time independent playback and human free play remain open. The original shared compass, observed in the five populated rows, is the Q0 control for dedicated illustrations.

## Owner decision

On 17 December 2026 the owner approved deferring the remaining visual and review gaps for #238 and marking PR #250 ready after the technical checks pass. The clerk’s shelves and pier collars retain Q4 goals. All ten grades remain provisional Q3. The decision covers the limitations above, including incomplete pre-edit views, indirect references, consecutive frames in place of independent playback and the missing human walk. It does not waive technical failures.

## Technical verification

On Windows, `pwsh -File ./Scripts/Game.ps1 Verify` passed on the source in 04b0d48, including static analysis, 50 editor tests, packaging and 50 headless packaged scenarios. The [rendered comparisons](Comparisons.md) and [timings](Timing.md) cover appearance and frame delivery separately. The [clean rebuild](Reproduction.md) checks the imported content and explains the differences in file bytes and gameplay pixels. See the [player checks](Play.md) for the manual route and the missing portrait fixture.
