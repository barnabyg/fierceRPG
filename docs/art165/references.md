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
