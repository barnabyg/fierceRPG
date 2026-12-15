# First combined review · 96d61dc

[Acceptance](README.md) · [Family decisions](Families.md) · [Timing](Timing.md) · [Play](Play.md)

## Automation · first integrated package

Between 21:14 and 22:01 UTC on 15 December 2026 the coordinator ran the Windows Development package from 96d61dc. All entries below passed their automation assertions. The [Shop spikes](Timing.md) remain a separate performance finding. The JPEGs on this page are 1440 × 810 derivatives. The earlier ticket records retain their own package revisions and fixtures.

| Check | Observed coverage |
| --- | --- |
| [Route](../../routes.md) and [smithy](../../smithy.md) | RouteChapel and RouteDirect completed. Packaged Smithy passed. These do not establish first-time recognition or gaze timing. |
| [Journey](../../../Scripts/ReviewJourney.ps1) | Two passes, recorded turns and three profiles. Pass A matches the Art165Base A pose list exactly. Includes approach, greeting, descent, clue, chamber and climb. |
| [Market](../../../Scripts/ReviewMarket.ps1) | Nineteen poses, three profiles and separate Visit. At 6.17 s both rims show, left darker. At 13.17 s the prompt is clear. At 15.5 s the right recess behind the crate reads. [Reserved](Reserved.jpg) clears the sacks and books. |
| [Vault](../../../Scripts/ReviewVault.ps1) | Nine views including [Hearth](Hearth.jpg). Single supplementary Camp and Gate diagnostics had p95 11.27 and 11.71 ms, p99 11.93 and 12.28 ms, worst 26.60 and 19.06 ms and three and one over budget respectively. No corresponding memory series or three-run comparison for these diagnostics. |
| [Deep](../../../Scripts/ReviewDeep.ps1) | Twenty-seven poses, three timed camera surveys and a separate [motion pass](Deep.mp4). |
| [Equipment](../../../Scripts/ReviewEquipment.ps1) | Turn, Overlap and Shop passed via Equipment, Sentinel and Shop. [Trade](Trade.jpg) shows the prompt clear between hands and pan. Separate [portrait checks](../188/README.md) cover the remaining menus. |

## Independent absolute review

The independent Journey reviewer saw the candidate A pass before any baseline. They could not reach the professional links. Their Q3 assessments cover the [road](Road.jpg), [workplace](Smithy.jpg), [camp](Arrival.jpg), [Runa](Runa.jpg), [chamber](Chamber.jpg), underground shadows and play cues. Road and market were judged separately. Use the weaker market view for SCN-01. It says little about the close produce itself. All four disagreements below lower the previous Q3 assessment to provisional Q2, score 10 P1. A new assessment of a persistent weakness does not prove a regression.

| Family or scene | Reason to retain the lower assessment |
| --- | --- |
| VIL-02 | Separating open crowns helped against sky. Tiered sprays repeat by the market and behind Bryn. |
| VIL-17 | Local fill recovered one side lane. Dark facades and weak root contact persist along the wider walk. |
| NPC-01 | Softer eyes won all three earlier pairs. The wider pose exposes rigid shoulders, splayed fingers and a fixed gaze. |
| SCN-01 | [Road](Road.jpg) alone reads at Q3. At [Square](Square.jpg) the gate dominates a staged-looking market and the well masks the first target. Recheck the sightline before asking for more stalls. |

See the [greeting](BrynGreeting.jpg), [first view of the workplace](Smithy.jpg) and [return](Home.jpg). The assessment editor also saw the bright forge through the obstruction at Square. Once past the well the gold anvil clearly identifies the workplace. At Arrival the table and side wall conceal Runa until the approach. Her eyes and wrapped arm stand out in conversation and all three symbols read from the aisle.

The coordinator, independent of the maker but already familiar with the controls, judged SCN-03, SHOP-01 and VIL-09 Q3. The [far right](Goods.jpg) stays dark. Left jars show, bottles are dim. The [teal stall](Fruit.jpg) has varied silhouettes in cool shade but the fir interrupts the outline. Foliage still hides much of the stock from RowBack.

The independent reviewer of integrated Deep previews rated SCN-05 Q3. The pale basin edge below the grate and bright end boards framing Tor remain prominent. The chapel steps clearly lead to the lit door. Keep VLT-09 and VLT-15 at Q3 for the stern and belfry respectively. Bell, Warden and return are distinct despite a faint glint. VLT-14 stays Q2 for the pale posts and stripes across the beam.

### [Deep motion · 54 s](Deep.mp4)

[ReviewDeep](../../../Scripts/ReviewDeep.ps1) used the pose order below. Each tracking shot lasts two seconds. Recorded at 1280 × 720, fixed 60 Hz simulation, 30 fps output, no audio. All 1,620 encoded frames present. The survey [holds AI at rest](../../../Source/HollowVault/DeepReviewTest.cpp). It cannot establish interaction response or uncapped frame cost.

| Start times in seconds | Shots in order |
| --- | --- |
| 0, 2, 4 | Cistern, Seal, Basin |
| 6, 8, 10, 12, 14 | Armoury, Forge, Chapel, Roots, Shrine |
| 16, 18, 20, 22 | Bridge, Names, Ravine, Overlook |
| 24, 26, 28, 30 | Keeper, Biers, Treasury, Gate |
| 32, 34, 36, 38, 40 | Fare, Clerk, Registry, Niches, Lift |
| 42, 44, 46 | Lock, Ferry, Stern |
| 48, 50, 52 | Belfry, Rope, Return |

## Integrated Journey pairs

The [Art165Base control](ControlBryn.jpg) and Journey A pose lists matched exactly. After the separate absolute pass, blind review of 11 matched still pairs favoured the integrated version eight times, with two ties and one loss. Source frames were 2560 × 1440 with some JPEG previews. The linked copies here are 1440 × 810. The letter identifies the integrated image.

| Result | View | Observation |
| --- | --- | --- |
| Win | [Road](Road.jpg) A, [Paving](Paving.jpg) A, [Square](Square.jpg) A | More convincing path edges and depth. Still a weak initial sightline to the smith. |
| Win | [Climb](Climb.jpg) B, [Home](Home.jpg) B | Better silhouettes against the ridge. Near branch structure remains weak. |
| Win | [Smithy](Smithy.jpg) A | Fruit and awning stand apart. |
| Loss | [BrynGreeting](BrynGreeting.jpg) B | The bright branch behind Bryn draws attention. The [old window](ControlBryn.jpg) has more depth. Earlier face-only wins do not resolve this loss. See the [local correction](../174/fir/BrynGreeting.jpg) and [reverse stall](../174/fir/RowBack.jpg). |
| Tie | [Arrival](Arrival.jpg) B, [Sill](Sill.jpg) B | Runa is easy to miss. Stone intrudes into the floor in both Sill views. |
| Win | [Runa](Runa.jpg) A, [Chamber](Chamber.jpg) A | Clearer eyes and aged edges. |

## Integrated Deep pairs

After absolute review, a separate blind comparison used reduced stills from the same named Deep poses on 96d61dc and e7c97ec. Eight favoured 96d61dc. The [basin](Basin.jpg) B, [bell](Belfry.jpg) B and [chapel](Chapel.jpg) B read more clearly. The reviewer preferred grain at Ferry A and [Stern](Stern.jpg) B, fasteners at [Lock](Lock.jpg) A, the sign at [Return](Return.jpg) B and reduced glare at [Rope](Rope.jpg) B. The [keeper](Keeper.jpg) A tied for the eclipse silhouette. These comparisons do not assess motion or override Q2 for the rails and water.

## Scene outcomes on 96d61dc

These are observations from the combined package and linked ticket evidence. The register grades stay provisional. First-time navigation, movement and the closest reachable angles remain open.

| Scene | Assessment |
| --- | --- |
| SCN-01 | [Shutters](Shutters.jpg) shows a distinct tree in front of the dark bank. [Fruit](Fruit.jpg) resolves uneven clusters beneath the teal canopy. At [Fair](Fair.jpg) the mechanism blocks part of the station and the pail is hard to separate from stone. The whole approach scores below the produce alone. |
| SCN-02 | [Smithy](Smithy.jpg) brings sign, orange opening and anvil into sequence. The foreground post and bloom compete with the stations. The [greeting](BrynGreeting.jpg) loses its blind pair. Test the transition from the face to both stations in the lesson. |
| SCN-03 | [Goods](Goods.jpg) shows the shelf clear of firs, both cabinets and the counter. [Merchant](Merchant.jpg) keeps Halvar central. [Scale](Scale.jpg) preserves the prompt with the price panel closed. The right shelf remains dark. No obvious loss at these landmarks. Investigate the [turn cost](Timing.md). |
| SCN-04 | [Arrival](Arrival.jpg) keeps the fire dominant at the expense of the first view of Runa. [Face](Runa.jpg) and [mural](Chamber.jpg) read at their respective stops. Test the full greeting, clue, lifting slab and reverse without a camera cut. |
| SCN-05 | [Wet steps](Basin.jpg), [dry bridge](Bridge.jpg), [chapel stair](Chapel.jpg), [eclipse](Keeper.jpg) and [treasury](Treasury.jpg) retain distinct landmarks. [Lock](Lock.jpg) and [Stern](Stern.jpg) have strong highlights on rails and high ends. [Bell](Belfry.jpg), [grip](Rope.jpg) and [return](Return.jpg) remain legible, with the exit itself in darkness. No gross loss of route identity in these stills. Review the dark return and keeper hand separation at speed. |

## Reproduction and placement limits

The [coordinator log](../references.md) distinguishes second-maker rebuilds from author checks. Each revision predates the combined package. Review evidence in chronological order.

| Clean checkout | Reproduced | Remaining risk |
| --- | --- | --- |
| [8d17886](../references.md#independent-rebuild--8d17886) | Two grain runs matched ten textures plus position, assignment and UV checks for firs, Meadow, smithy, Provisions, ferry and windlass. Packaged Ferry passed. [Deck adaptation](../168/README.md) preserves all 180 centre faces, including UVs, across a wider run. | No vertex tint test. Predates sacks and fir clearance. Shop textures and windlass are controls for reuse. The trial establishes a second maker can run the recipe after expansion. The first piece was already repeated. |
| [d51fcaf](../references.md#second-blind-still-review) | Village export and import rewrote Manor alone. The [maker comparison](../172/README.md) protected 20 neighbours. | **Knots moved** against the pre-stable-grain package on box and sill. Current source repeats, old package cannot be regenerated exactly. The first import changes the old placement. Two unchanged current exports matched 32,620 Manor triangles, neighbours and textures. This is a historical source mismatch, distinct from repeat stability. |
| [a40c0fc](../references.md#reproduction-at-a40c0fc) | Fair, shop and head rebuilt. Market passed, including 19 preview poses. Check second stall at [Apples](../173/README.md) and sack trio at [Goods](../176/README.md). Author matched ten shop textures and 238,775 Provisions faces across two exports. | 46 packages rewritten. Confirm Bryn’s eyes and neighbouring surfaces after second import. Earlier [fir fix](../166/README.md#provisions-clearance) must also hold from Reserved. |
| [e5c7339, 906b3c9 and 98eb909](../references.md#rebuilds-in-the-vault) | Puzzle, chapel and basin cooked together. Puzzle passed. Keeper reimported. Mara header matched byte for byte. Corrected stand and staged bell recooked and Belfry passed. | Verify keeper from the side, new stand bevel and hollow mouth in the regenerated package. Check unmodified neighbours, including lock water, with the same lighting. |

The [gantry](../183/README.md) reuses meshes through code. Its maker fixed overlap before the final render. No second-maker refit demonstrated. Light, pose and prompt placement depend on the existing scenes. Reusing their settings elsewhere has no approval. The separate clean runs establish specific reproducible steps. No evidence of an all-assets double import at 96d61dc with matched rendered geometry, tint and neighbour comparisons throughout. Use the per-family evidence for repeatability. The first package does not establish whole-build binary identity.

Author repeats supplement the clean rebuilds. [Fir](../166/README.md) neighbours, [station](../169/README.md) timber, [road](../171/README.md) corner mapping, [chapel](../182/README.md) material and UV pairs and [keeper](../184/README.md) topology and tint survived repeated exports. [Bryn](../174/README.md) texture files matched across two exports. [Bell](../185/README.md) mesh digests matched and repeat staging preserved the existing wave shader. The [puzzle restoration](../181/README.md#close-view-correction) matched all reconstructed stand and drum faces. Neither follow-up at 9b2e5b1 changed generated content.
