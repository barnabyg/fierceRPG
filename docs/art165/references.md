# Art review · visual comparisons

## Hollowmere and the wreck · 15 December 2026

The coordinator inspected these gameplay frames alongside the first trials for [#165](https://github.com/barnabyg/fierceRPG/issues/165). Each comparison answers a specific question. The different cameras and light limit the conclusions. The frames remain with their publishers. No external art was imported or purchased.

| Player view | What the reference shows | What to check in The Hollow Vault |
| --- | --- | --- |
| [Road](166/Road.jpg), [Shutters](166/Shutters.jpg) and [verge](171/Verge.jpg) | [Medieval Dynasty · village approach](https://media.gamatomic.com/reviews/MedievalDynasty/MedievalDynasty_13.jpg) shows separated crowns over roofs, fine twigs against the sky and readable bark even in deep foreground shade. Gravel gives way to small patches of cover at different distances from the track. | The revised crowns separate at roof height. Some upper branches still turn edge-on. At Shutters the trunk on the right disappears into black below the last bough. Recheck under #170 daylight. Keep a broken road edge visible on the return. The reference has a brighter sky and a dirt road. |
| [Anvil](169/Anvil.jpg) | [Kingdom Come Deliverance II · workplace](https://image.thenerdstash.com/2025/01/Kingdom-Come-Deliverance-2-Smithing.jpg) shows low-gloss dark metal against uneven timber and stone. The brightest area is tightly contained. | The mottled top now separates from the base in the forge light. The highlight behind the tool is still strong. Compare the transition into shade on approach. Our camera looks across several stations, while the reference looks directly down. |
| [Goods](167/Goods.jpg) and [merchant](167/Merchant.jpg) | [Skyrim · Riverwood Trader](https://1.bp.blogspot.com/-vgDLNhDy3Mc/ULKyv3BStKI/AAAAAAAACec/jObNyeMv_S8/s1600/Riverwood%2BTrader%2BLucan%2B%25282%2529.jpg) retains stone and shelf texture in the dim corners. Small silhouettes separate against shelf backs even where the top shelf is dark. The speaker’s eyes are heavily shaded. | Preserve Halvar’s clear expression. The lower rim and jar shoulders catch light in Goods. The outer recess behind the crate is still black. Check it on the turn before promoting SHOP-01. |
| [Stern](168/Stern.jpg) | [The Witcher 3 · wreck](https://img1.gamersky.com/image2023/12/20231226_hxb_417_6/1979.jpg) uses a broken hull outline and irregular, darkened planks at the water’s edge. This third-person bank view is useful for silhouette only. | The fasteners, stagger and grain now read from the deck. Both high ends by Tor look nearly new. Compare the repairs from the bank as well. A matching first-person interior reference remains open. |

These are observations by a reviewer who knew which build was which. Keep the independent absolute grades, blinded preferences and full-speed play checks separate. None of these stills establishes Q4.

## First blind still review

On 15 December a separate reviewer received eleven pairs under neutral scene names. Each pair had its own random A/B order. Neither the filenames nor the instructions named the newer version. This measures preference only. The reviewer did not grade against external references. No result applies to a later change without another check.

| Pair | Candidate | Pick | Observation |
| --- | --- | --- | --- |
| [Sky](166/Road.jpg) | A | A | Taper and open branches separate the skyline. |
| [Cart](166/Shutters.jpg) | A | A | Visible trunks help. The closest low boughs still look flat. |
| [Display](176/Counter.jpg) | A | A | Left pottery and lower ornament read. The older upper rim caught more light. |
| [Counter](176/Pan.jpg) | B | B | Softer folds and clearer stock, distracting diagonal counter shadow. |
| [Turn](176/Turn.jpg) | B | B | More separation in warm light, far right still dark. |
| [Deck](168/Stern.jpg) | B | B | Joints, grain and fasteners replace a corrugated appearance. |
| [Station](169/Anvil.jpg) | A | A | Worn metal and barrel fit the forge. The tool highlight is too bright. |
| [Hide](169/LeatherBench.jpg) | B | B | Leather reads better. The roll ends lose definition. |
| [Track](171/Verge.jpg) | A | B | Older worn soil joins paving to planting better. Thin rectangular stones stand out in both. Revisit the shoulder. |
| [Camp](179/Arrival.jpg) | A | B | Darker threshold framed the figure and fire better. Recover some contrast. |
| [Arches](179/Return.jpg) | B | Tie | Slightly lighter distant doorway. |

The three shop pairs use Visit frames 185, 395 and 465 from the #164 control and #176 before the [tree correction](166/README.md#provisions-clearance). They mix lighting and sack changes. Do not attribute preference to either alone. Other controls are the respective ticket records’ Old, Before or Control frames.

## Independent rebuild · 8d17886

The coordinator used a fresh Git worktree without the makers’ intermediate outputs. In PowerShell 7 at its root, the [grain check](../../Scripts/TestGrain.ps1) matched ten texture files byte for byte in two independent runs. Mapped face comparisons passed for all three firs, Meadow, Provisions, the smithy stations, WreckDeck (4,800 faces), WreckStrakes (6,756) and the unchanged windlass (20,172), among other neighbours. These compare positions, material assignments and UVs, leaving vertex tint outside the check.

Following the [ferry](168/README.md), [smithy](169/README.md), [fir](166/README.md) and [road](171/README.md) recipes produced a working package and a passing HollowVault.Ferry run with the regenerated meshes. Unreal rewrote packages including the shelter. No binary identity or rendered pixel match claimed. This predates the new sacks and shop clearance adjustment. Shared elapsed time about thirteen minutes including queueing, about two minutes active, no purchases.

## Second blind still review

A fresh reviewer saw fourteen pairs with random ordering and no key. Eleven favoured the trial, two favoured the control and one tied. These interim results test relative preference only. Later changes need their own checks.

| Pair | Trial | Pick | Observation |
| --- | --- | --- | --- |
| Verge | A | A | Smaller fragments blend into the soil. |
| Daylight | B | B | Shaded passage and side wall remain readable. |
| Trunk | A | A | Ground and wall emerge from black. Soften root contact. |
| Plaster | A | Tie | Timber differences barely register from here. |
| Stall | B | B | Fabric and fruit silhouettes read immediately. |
| Well | A | A | Rim contains water. Surface still flat. |
| Pier | B | A | Bright diagonal competes with the figure and bell. |
| Return | B | A | Diamond suggests an interaction. Doorway hard to find in both. |
| Pool | B | B | Ripples preserve paving and stair silhouettes. |
| Wade | A | A | Dispersed highlight no longer looks collectible in this frame. |
| Glance | B | B slightly | Steady eye contact directs the nod. Timing unverified. |
| Turn | A | A | Lantern remains dominant over better separated goods. |
| Reserved | A | A | Intruding branch gone behind sacks. |
| Goods | B | B | Corner visible, shelf edges clear of stray foliage. |

The last three frames check Provisions after #166. The two Belfry losses prompted another pass on #177. The [outdoor conversation reference](https://cdn.mos.cms.futurecdn.net/cBDKoHMm4Muojpu7EuUFJ9.jpg) from Skyrim shows the worker's hands against the shaded bench and visible eye direction under strong backlighting. Compare expression and contact separately from the standing pose. Our speakers sit.

The coordinator also followed the #172 Village export and import instructions in the reproduction checkout at d51fcaf. Only the Manor package changed. This establishes that the recipe runs, with no claim of binary identity or visible improvement. No expenditure.

## Surface option for the tied Manor view

[Worn Plaster Wall by Dimitrios Savva](https://polyhaven.com/a/worn_plaster_wall) offers chipped edges and independent roughness and normal maps over a 1.8 m span. Listed free on 15 December 2026. [Poly Haven’s CC0 asset licence](https://polyhaven.com/license) permits modification and distribution with the game, including commercial use. Keep site previews out of the asset library. Possible users are the Manor, neighbouring houses and the shop recess.

The local tint follows the actual sill and adds no map. The scan could bring out grazing light on broad areas, but repeating exposed concrete beneath each narrow window would look out of place. Test a masked roughness patch on a broad wall before changing the shared material. Catalogue comparison only. Nothing downloaded, quoted price £0, paid £0.

## Characters and revised stair

Before seeing any controls, a separate reviewer graded Bryn low Q3 and Runa high Q3. These agree with the coordinator's Q3 still assessments. Bryn's coat and gaze read against the forge. Her wide eyes and splayed fingers feel stiff compared with the outdoor smithy reference above. Runa’s hood frames both eyes even in firelight. The supporting fingers cup the injury clearly compared with the dark hands and face in the Riverwood room reference. Her upper hand looks flat and the expression changes little. These are different poses. Keep both at Q3. The reviewer sampled video frames. Bryn’s approach barely reaches the portrait. Sustained idle and full-speed smoothness are open.

| Blinded pair | Trial | Pick | Observation |
| --- | --- | --- | --- |
| [First](174/NewBrynFirst.jpg) | B | B | Softer eyes look less startled. |
| [Greeting](174/NewBrynGreeting.jpg) | A | A | More natural gaze beneath the braid. |
| [Near](174/NewBrynNear.jpg) | B | B | Less glare in the eyes. |
| [Belfry](177/StoneBelfry.jpg) | A | B | Bright stone competes with the figure and dim bell. |
| [Return](177/StoneReturn.jpg) | A | A | Lit doorway marks the exit. |
| [Rope](177/StoneRope.jpg) | A | Tie | Figure and grip read equally well. |
| Runa approach | B | B | Face separates inside hood. |
| Greeting | A | A | Softer shadow keeps focus on expression. |
| Answer | A | A | Both eyes stay visible. |
| Leaving | B | B | Face clear in the wider frame. |
| [Hands](180/SeatCampHands.jpg) | A | A | Shaded cheek and supporting fingers read. |
| [Oblique](180/SeatCampOblique.jpg) | A | Tie | Equivalent at this distance. |
| [Motion samples](180/Seat.mp4) | A | A | Shaded eye clearer across light changes. |

## Chamber and chapel

The coordinator graded both Q3 before opening any control pairs. On [TurningStone](181/TurningStone.jpg) the broken stone lip reads against the smooth rim. The prompt overlaps the lower rays. [StoneSeal](181/StoneSeal.jpg) still shows the solution clearly but one entire face of the drum falls into black. Compare the shaded texture in the Riverwood reference. The chapel's [horizontal grain](182/Trial0026.jpg) stands apart from the vertical leaf, with a convincing shadow under the bar. The left shoe goes black and the seams nearly disappear, unlike the separated boards in the smithy reference. [Reverse](182/Trial0158.jpg) leads the eye through the door. The reference subjects differ. These checks establish neither matched professional parity nor full-speed behaviour.

## Reproduction at a40c0fc

In the independent reproduction worktree the coordinator followed the [Fair](173/README.md), [shop](176/README.md) and [head](174/README.md) recipes. Market passed in a Windows Development package containing the regenerated outputs, including neighbours rewritten by Unreal. All 19 Market preview poses completed. At Fruit the uneven bunches and striped valance remain separated. Fair shows the pail below the spindle. Goods shows three sacks against the dark wall and clear cabinet motifs. Bryn's texture exports and the close view of her eyes need separate comparison. Reimport rewrote 46 packages. No claim of binary identity. About 12 minutes elapsed for rebuild and package and 26 minutes for the preview including contention and a 20-minute queue timeout. Roughly 3 active minutes. No expenditure.

## Chamber, chapel and lock blind review

A separate reviewer saw only the randomised pairs. A clip verdict describes frame samples. No definite intersection was reported. Smoothness and momentary clipping remain open.

- Chamber tied against the original at room distance. The reviewer favoured the earlier [stand trial](181/TrialTurningStone.jpg) A over B for both the drum and the flank, citing the deeper recesses. These two pairs compare the first and second trials, so they cannot show a gain over the original. The prompt overlaps the sun in both.
- Chapel A won the [prompt](182/Trial0026.jpg), [lift](182/Trial0044.jpg) and [motion samples](182/Trial.mp4). The crosspiece stayed legible against the vertical grain. The [open view](182/Trial0158.jpg) tied.
- The [lock](183/README.md) retained Q2 from the coordinator's assessment before comparison. The approach and mid-drain view expose stripes across the beam and repeating post grain. The nearest plate is sharply rectangular. The blind reviewer preferred all nine revised pairs. Headgear, Intake, FerryLock and Towpath were A. Lock, High, Middle, Low and Drain were B. Braces made the frame convincing, collars clarified joints and the capped end post marked the opening. The outlet looked equivalent. Keep the attachment improvement. Revisit the timber projection and rail surface before promoting.

## Rebuilds in the Vault

The reproduction checkout began clean for each run. Export and import elapsed times include sharing the Unreal build queue.

- At e5c7339 follow the [puzzle](181/README.md), [chapel](182/README.md) and [basin](178/README.md) recipes. The seven regenerated packages cooked together. The editor control and packaged Puzzle passed. About 5 minutes elapsed.
- At 906b3c9 rebuild the [keeper](184/README.md) from source. Seventeen outfit packages were rewritten. The [Mara presentation](175/README.md) export matched the tracked header exactly, SHA-256 `2FE45B5A5C7E33F6A7ED8C9D556CC79A2A646A904DDC67FB5B223ADA6D11D648`. Together about 1 minute elapsed.
- At 98eb909 repeat the [corrected puzzle](181/README.md#close-view-correction) and [staged bell](185/README.md) recipes. The packaged Belfry passed with the five rewritten packages. About 8 minutes elapsed. Verify the bell interior and the stand bevel in the combined build.

About three active coordinator minutes together. No purchases. Passing a scenario does not establish pixel identity of reimports. The clean rebuilds were separate from the combined visual survey.

## Character and interface checks

Independent assessment before matched pairs. The coordinator saw the [keeper](184/Awake.jpg) silhouette clearly against the eclipse and the recoil pose read at a glance. Near thumbs still look tubular, with fingertips leaving the [frame](184/Guard.jpg). FOE-01 Q3. The [bell](185/README.md) and teal figure now draw the eye. The grip remains a simple cylinder. In the peal samples the interior opens into near black. The Warden's pulse reads as a hard line across the floor. VLT-15 Q3. Compare the firelit metal highlights in the workplace reference above. No comparable professional encounter footage was available in this review.

The [day and underground views](186/README.md) retain the approved outline and contact. The palm looks pale at the Vault entrance. In Sentinel the foreground crosses the helmet briefly but leaves the cue readable. Q3 held. The [lower prompt](187/README.md) clears all the sun rays and remains readable against the plinth. UI-01 Q3. At native 720p, [craft, reading and trade](188/README.md) keep the selected line and controls distinct. The offer price splits across two lines. UI-02 Q3. The nine assigned portraits separate at display size. The round red flask contrasts with the angular teal one. The silver rim of Namesake reads clearly. Decorative detail varies between equipment portraits. UI-03 Q3. The unassigned body portrait uses the existing star.

## Final encounter and interface pairs

Another reviewer received four sets without keys. They sampled six frames at 2 fps per video, so the preference only covers the early motion and selected stills.

| Set | Trial | Pick | Reason |
| --- | --- | --- | --- |
| Keeper Contact, Gesture and Withdrawal | B | B | Bent fingers read more naturally on approach and frame the head on retreat. |
| Keeper Halo | B | A | Earlier spread fingers separated better at a distance. The crown reads in both. |
| Belfry, BellPeal, Return and Rope | B | B | Bell stands out and the mouth reads in motion. Stair contrast improved slightly. The crown remains bright. |
| Warden | A | A | The figure stays clear against the bell. |
| Day, Below and Sentinel | B, A, A | All tied | Glove grain, pale fingers, trim and cuff stitching read equally well. |
| Sun prompt | B | B | The prompt clears the symbol. |
| Second approach | A | A | The entire visible symbol stays clear at the new height. |

Keep the character change with the distance trade-off recorded. The equipment pairs compare the same approved art under the two lighting setups. No design revision needed. See each ticket for camera differences and original evidence. Coordinator review and organising the second and later pairs together took about 12 active minutes, estimated separately from maker time. No human test time or new spend.
