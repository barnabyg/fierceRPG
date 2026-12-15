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
