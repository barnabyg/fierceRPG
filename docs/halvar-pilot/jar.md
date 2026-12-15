# A fitted provisions jar · #139

[Target sheet](Pottery.png) · [Control and poses](control.md) · [Effort intervals](jar.csv)

## Workshop recipe · F01

Use [pottery.py](../../Scripts/Village/pottery.py) in Blender 5.2.2. The [shop generator](../../Scripts/Village/shop.py) calls `prepare()` once before placing any form. The [importer](../../Scripts/ImportShop.py) binds only the Pottery slot in Provisions. Kiln is sRGB colour, KilnNormal is tangent-space DirectX and KilnRough supplies linear red. Keep M_Pottery and these three packages in Content/Puzzle alongside Provisions. Inputs are original procedural designs based on the project's generated study, with no third-party meshes, textures or bundled tools. No new licences, payments, seats, or recurring fees. Reuse and modify with the project under its existing terms. No rights to redistribute the tools are implied.

1. Write a profile of (height, radius, station) triples in centimetres with a dimensionless texture station. Call `pottery.turn(x, y, z, profile, facing)` in shop coordinates, with the origin on the support and facing in radians from +X towards +Y. Use white vertex tint by default or a six-digit sRGB multiplier for darker firings. The mark faces the specified direction. The UV seam falls directly behind. Allow 1% radial clearance for the three- and five-lobed wobble.
2. Trace 56-sided rings from the low foot up the outside, over the lip and down any inner wall. Keep radii positive and consecutive points distinct. The generator closes the underside and final ring automatically. End at a small nonzero radius near the centre for a turned top or interior floor. Keep texture stations increasing along the outside.
3. Put the foot at stations 10–44, body at 50–365 and widest point near the mark at 282. Align the paired slip lines at 377 and 400, pine shoulder at 410–536 and rolled lip at 540–560. Avoid stations 570–620 except for a lid joint. P01 alone uses the lid rings at 634, 690 and 749. For an open vessel roll the mouth inwards at 560 then reverse stations back down to 420 over the throat and interior, keeping it lined in glaze. End above the first slip band to avoid a second mark. The shorter UV range stretches the wheel lines inside. Keep the last ring small because its cap uses dark clay.
4. Try the 34 cm bottle first with a broad belly, narrow shoulder into a long glazed neck and rounded mouth. Then make a separate 26 cm crock with a wide opening and visible return. Scale heights and radii against the actual shelf clearance. Align slip to the upper belly by varying stations along the profile. Vary facing and placement before changing the finish. Seed 139 fixes the 1024 × 512 atlas. Its clay target is RGB 201/135/73 and pine 43/68/45. Roughness falls from 0.51 to about 0.26 under the glaze. Normal relief carries the wheel marks. There is no painted specular highlight.
5. Rebuild from the root under the [shop prerequisites](../shop.md). Run `pwsh -File ./Scripts/RebuildShop.ps1` and inspect the generated changes. Keep unrelated frame, leaf, casement, pan and audio packages at their original revision. Repeat the [control package and preview](control.md) in a new run folder. Confirm existing pieces survive, inspect the side nearest the player for seams, check the foot, then confirm both prompts.

## First piece · P01

At the counter the blue jar was centred at (−169, +73, 88) cm after the shop shell had advanced the generator. The player sees this on the left. Keep that origin, the stock draws and the eight old solids' UV draws. The new belly is 24 cm across and the top is 28 cm above the boards, down from 26 × 35 cm. The low foot, pooled shoulder, inset lid with three steps and dark knob follow the concept. A continuous recessed joint suits a fixed prop. Omit separate moving pieces and simplify the brushwork to a single sun mark. The first export left a tiny opening in the knob. The second capped both ends and reproduced all three texture PNGs with identical SHA-256 hashes.

| Left light | Right light |
| --- | --- |
| ![Glaze under side light](jar/LightA.png) | ![Same jar under the other light](jar/LightB.png) |

These are isolated Blender Cycles checks, separate from gameplay. Blender 5.2.2 CPU, 12 samples, 94 mm camera at (78, 46, 41) cm, jar at the origin facing −0.52 rad. A 32 cm square 12 W area source moves from (62, −31, 66) to (−5, 69, 66) cm. Camera and lights aim at (0, 0, 14) cm. Use the three Kiln textures on Principled BSDF with normal green inverted for Blender. The specular streak follows the light over the thrown lines and breaks up at the glaze boundary. The foot rests flush and the slip stays continuous over the visible curve. The rear seam is outside this view. The study has finer mottling and a softer lid joint.

## Packaged result · accept one placement

| View | Control | First piece | With HUD |
| --- | --- | --- | --- |
| Goods | [Before](baseline/Clean-Goods.jpg) | [After](jar/Clean-Goods.jpg) | [HUD](jar/Goods.jpg) |
| Scale | [Before](baseline/Clean-Scale.jpg) | [After](jar/Clean-Scale.jpg) | [HUD](jar/Scale.jpg) |
| Merchant | [Before](baseline/Clean-Merchant.jpg) | [After](jar/Clean-Merchant.jpg) | [HUD](jar/Merchant.jpg) |

Self-review on 14 December 2026 against control 031d43d with only the jar and its dependencies changed. [All 19 preview poses](jar/Poses.txt) matched. The 2560 × 1440 PNG pairs and logs are retained in Saved/Checks/HalvarPilot/01-jar in the trial worktree. No light, camera or exposure adjustments. Agent active minutes and stage splits are estimates. Machine intervals include command overhead and may overlap active work.

- At Goods the smaller ochre silhouette, dark knob and two visible lid steps separate from the blue stock behind. The mark is too small to inspect here. The neighbouring flat yellow pot now looks conspicuously different.
- At Scale a thin highlight crosses the pine shoulder. The irregular glaze boundary, slip rings, wheel marks and sun are readable. The foot meets the board in shadow without a visible gap, though its edge is dark against the grain. No visible UV split. The pan remains clear.
- At Merchant only a cropped section is visible below the dialogue panel, well clear of both hands. The earlier repetitive shelf treatment is still visible above the panel. Advance to the two variants.

Packaged HollowVault.Market passed, including the separate talk and trade prompt checks. For manual verification with the [Windows prerequisites](../../README.md#play-on-windows) run from the repository root.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch
```

Enter Provisions from the well. Check the single lidded pot immediately left of the pan, talk to Halvar, dismiss the conversation and lower aim to see the trade prompt. Hand steering, timing and blind comparison remain for the whole-room review.
