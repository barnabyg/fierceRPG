# T01 · Provisions counter

## Packaged Market acceptance check

At Goods, look for Halvar before the counter diamonds and check that the green and gold still read. At Scale, follow the front edge across the pan. Look for a continuous rounded edge with a patch of lighter, smoother wood concentrated near the pan and recognisable boards behind it. Reject abrupt strip ends, repeated knots across the exchange area, floating stock, obstructed hands or a lost trade prompt. Check the walk back out at ExitShop.

**Control failed** at [Goods](baseline/Clean-Goods.jpg) and [Scale](baseline/Clean-Scale.jpg). Solid pale badges dominate the front. Repeating black knots cross the area beneath the pan. Bright blue-green strips stop abruptly at a short row of pale blocks.

## Direct adaptation

Use the difference between a worn oak top and its darker stained base on [Doe & Hope’s antique counter](https://www.doeandhope.com/products/a-late-victorian-stained-pine-oak-shop-counter-c-1890-1900). Take the panel rhythm beneath natural wood from [Johnny Masset’s surviving shop fitting](https://www.antiq.com/johnny-masset-antiquites-30/shop-counter-late-19th-century-7094396). Both are references for wear and construction only. Concentrating the wear near the pan is an inference about use in this shop. No separate counter concept or external artwork.

Keep the counter top at 88 cm. Fit the last board with a rounded wooden nose that carries grain around the curve. Project the existing timber at a wider scale across each board. Use the lower relief and roughness of FrontagePaint on the nose, grading the stain towards exposed honey wood under the pan. Short rails, pegs and small, inset green centres replace solid gold badges. All 46 solid cuts in the counter still consume the same number of random UV offsets. The new edge uses explicit UVs. No changes to shared finishes or lights.

[Estimated effort](counter.csv) includes one failed Blender export. The edge originally requested FrontagePaint before the frontage pass registered it. Build the edge immediately after that pass. Blender 5.2.2 and Unreal reimport succeeded on the second attempt. Retain only Provisions from the generated Puzzle assets. Reproduce from this revision with the [shop rebuild](../shop.md) followed by the [control package and preview](control.md).

Existing maps cost £0 extra with no new subscriptions. The nose is smoother along its whole length. Local variation in the rubbed area comes from colour and the existing texture, without a dedicated hand-wear roughness mask. If close-ups eventually need a separate highlight there, try a locally masked roughness blend with these same maps first. No paid surface proposed or tested.

## Packaged result · retain one counter

Windows Development at 21:45 UTC on 14 December, control 031d43d plus T01 only. HollowVault.Market passed. All 19 [poses](counter/Poses.txt) matched the control exactly under the unchanged camera and lighting settings. Full-resolution JPEG copies below, original PNGs and log in Saved/Checks/HalvarPilot/T01/Market in the trial worktree.

| View | Control | T01 | Assessment |
| --- | --- | --- | --- |
| Goods | [Before](baseline/Clean-Goods.jpg) | [After](counter/Clean-Goods.jpg) | The diamonds read as small outlines in green panels. Halvar is easier to pick out above them. The wall banner and lanterns still draw attention. |
| Scale | [Before](baseline/Clean-Scale.jpg) | [After](counter/Clean-Scale.jpg) | The pale wear peaks just beside the centre of the pan and fades into the brown ends without a sharp break. Fewer dark marks cross the boards. The rounded edge is still unusually smooth against the deeply cut grain behind it. |

The [pan prompt](counter/Scale.jpg) reads “Trade with Halvar”. The [conversation](counter/Merchant.jpg) leaves both hands clear. The scripted walk reached the [open doorway](counter/ExitShop.jpg) without a blockage. Manual steering, timing and the blind comparison remain for the combined room review. For a manual check from the repository root run `pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Market -Launch`. Enter Provisions from the well, talk, dismiss, aim at the pan and walk out. Expect the prompt above and a clear route in both directions.
