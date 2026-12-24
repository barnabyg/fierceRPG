# SHOP-19 · 15 December 2026 · #157

[Combined decision and timing](../combined/README.md) · 15 December 2026. The trial record below preserves the evidence available before integration.

Codex, 13:26 London. [Both displays](../README.md) in Provisions at aabd1a8, same art as the [control](../Halvar.jpg). Importance 4, ungraded, target Q4. The green pair in particular reads short and heavy, the tips and gold disappear and both painted discs look flat. Test the [study](../target.md) against the left bay first at the pan and in conversation. Require a slimmer, longer silhouette, compact grip, visible grain and a legible sun while Halvar holds attention. Preserve the shelf opening from 130.5 to 226.5 cm, supports, stock, route and light. Reserve Turn for both. Use existing project finishes, no purchases. [Acceptance](https://github.com/barnabyg/fierceRPG/issues/154) includes independent preference, motion and 16.67 ms p95 per segment.

## Reproduction

From the repository root follow the [grain check](../../shop02/grain/README.md) and [shop recipe](../../shop02/right/README.md#repeat-this-build). Run `pwsh -File ./Scripts/RebuildShop.ps1` on a clean tree. Preserve the generated Saved/Shop-* folder for comparison. Keep only Content/Puzzle/Provisions.uasset after checking the neighbouring packages. Repeat from clean tracked inputs. The [display source](../../../Scripts/Village/shop.py) uses the existing local origin, +X facing the square and centimetres. The two placements share the original green and red pigments. The 56 old solids per bay consumed two seeded grain draws each. Restore that sequence after generating each replacement so adding detail cannot move grain on neighbouring surfaces.

With the [prerequisites](../../../README.md) launch from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Shop -Launch
```

[Make a character](../../routes.md#make-a-character) first.

Visit Halvar before spending marks. Move from the door to the pan and look across both displays. Expect long outlines, green left and red right, steady highlights and no shelf overlap. Press E to talk and open trade. Expect the face to hold attention and the menu to remain legible. Turn past the cabinets on departure. Manual results remain open.

## First placement and transfer

At [the pan](GreenHalvar.jpg) the new green pair shows two slender pale bands with a dark centre right down to the tips. Compare the wide grey rectangles in [the original](../Halvar.jpg). The short coloured wraps now sit above a diamond, echoing [lesson iron](../lesson/README.md). The sun keeps its alternating long and short rays. Splitting the faces into two tones gives the rays depth and the seven boards break up the flat paint. Halvar fills the middle of [the greeting](GreenHalvarGreeting.jpg) and only part of the left display stays visible. The dark bronze ends and outer rim still lose contrast under the shelf. Carry this into SHOP-01. Leave the light alone here.

The silhouette, broad bands of colour and one large badge work at this distance. Fine ornament from the hand view would be difficult to read. Keep the paired treatment decorative. Neither the iron nor Sunbrand is for sale here. Apply the same geometry to the second bay with its existing russet tint. Verify the brighter side separately at [the pan](BothHalvar.jpg) and recheck [the greeting](BothHalvarGreeting.jpg).

## Forecast after the two trials

The [lesson](../lesson/README.md) took roughly nine active agent minutes including shared tooling and evidence. The shop uses one generator and has no portraits or animation to coordinate. Allow the following estimated active minutes for the independent reviews, excluding shared runs, human review and machine waits.

| Order | Review | Minutes | Why |
| --- | --- | ---: | --- |
| 1 | KIT-03 | 5–9 | Compare the compact silhouette directly with lesson iron. Check whether copper survives pool light, trade and the pack. |
| 2 | KIT-04 and KIT-05 | 8–14 | Reuse the held and pack checks together, allowing extra time for the reverse and daylight return. |
| 3 | FOE-03 | 4–8 | Check separation at the forge and reuse the practice angle. Preserve the Q3 figure when already clear. |
| 4 | FOE-07 | 4–8 | Assess the peal in motion before spending time on small details behind the casing. |

Total 21–39 active minutes. Short end assumes evidence supports retaining existing designs. Long end allows one focused revision and repeat comparison per family. No new surface purchase proposed.

## Packaged checks and verdict

Both packaged HollowVault.Shop runs and both `pwsh -File ./Scripts/ReviewEquipment.ps1 Shop` walks passed on the [control setup](../README.md#reproduce). An independent viewer of shuffled pairs slightly preferred green alone for depth despite uneven visual weight. With both changed, Halvar drew attention first, then the right sun. The viewer preferred the longer silver silhouettes, room around them, board grain, layered gold and warmer russet over the original pink. The shapes read clearly as one-handed swords. No obvious clipping, scale or interface issue. The green loses some teal in shadow and bright silver draws more attention. Provisional Q3, P3 for these bays only. Reserve final acceptance for the combined Market walk, held-back Turn and timing check. No Q4 claim.

Blender 5.2.2, UE 5.9, two separate final exports and imports into separate empty projects. Retained the first final import. As in the [lesson comparison](../lesson/README.md), matched unordered faces by material and sorted world corners with UV and vertex colour. The original, green and both exports had 213,439, 222,343 and 231,247 faces respectively. Each step removed 2,820 faces and added 11,724, all within the intended bay. All nine PNGs matched byte for byte. All four Blender exports matched across final builds. Reloaded both projects and compared slot paths and re-exported FBXs including vertex colour. TradePan, CottageFrame and CottageLeaf matched exactly, as did all twelve Provisions material assignments.

Two of 355,435 Unreal Provisions triangles differed. Inspection isolated one shared corner of a neighbouring FrontagePaint book at local x −288.5, y 287.5, z 132.5 cm. U was 0.07305908 versus 0.07299805, one half-precision step, equivalent to 0.0625 texel at 1024. Positions, colours and V matched. The discrepancy appears only after import and re-export, consistent with rounding during vertex welding. No change to the source grain or visible displacement at the counter. Exact Unreal UV repeatability remains unverified. **Independent reproduction unverified.** The two runs test repeatability. No second maker has followed the record from tracked inputs. Avoid changing unrelated books or project import precision for this trial.

## Cost

15 December, London. Estimated active agent minutes from 13:24 to 13:33 were 1 for setup and control review, 1 for the first bay, 0.5 to adapt the second, 1 for packaged placement review, 2 for reproduction including the UV inspection and 2 for forecasting and records. Machine work overlapped. Initial build, export, import and green captures took about 4 minutes, both bays about 2 minutes and the second build with comparison about 2 minutes. No recorded human production time. No purchases, commitments or external art. Service charges unknown.
