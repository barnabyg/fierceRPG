# Halvar and the armoury · 15 December 2026

The player accepted the held sword and rejected the shop display and both finds at ffef901. The [previous review](../combined/README.md) measured preference. Reset SHOP-19, KIT-04, KIT-05 and the rack presentation in VLT-10 to Q2 for that build. Leave the sword assets, shared Inlay material, sentinel and grille unchanged.

## Targets and source art

The four original PNGs are production inputs. Keep their framing and filenames stable. The built-in image generator used this common opening for the first three images, followed by one paragraph per image.

> Stylized-concept. Original AAA grounded fantasy RPG prop art, realistic tactile materials, restrained fine craftsmanship, no labels or people.

[Shop study](Shop.png)

> One horizontal walnut display niche. Two long slender vertical silver swords pointing down with short oxblood wrapped handles, graceful curved silver guards, antique brass medallion pommels, framing a circular dark oxblood painted wooden shield with a domed polished iron centre, aged riveted iron rim and delicate weathered gilded sunburst filigree. Warm light, frontal view.

[Axe study](Axe.png)

> Individual close up study, one fantasy bearded axe with elegant sweeping crescent, midnight blued iron with bright silver edges and flowing antique brass inlaid diamond tracery, honey dark ash, worn leather. Whole object on charcoal linen.

[Shield study](Shield.png)

> Individual close up study, one round shield on dark linen, oblique frontal angle. Dark petrol blue worn painted planks, heavy dark iron rim with brass studs and fine bright edging, domed polished steel boss, four golden diamond compass motifs, faded hand painted interlace.

[Shield reverse](Reverse.png) used this standalone prompt.

> Stylized-concept. Original AAA grounded fantasy RPG prop texture. Orthographic square close view of the inside face of a weathered oak shield. Flat full bleed square of honey brown, desaturated dark smoked oak horizontal planks, scuffs, cracks, tiny wormholes, knots, remnants of worn petrol teal dye around the periphery, dark softly shadowed edges. No round outline, fill the corners with timber. Exactly two vertical flat dark hammered iron straps with worn bright edges and small aged bronze rivets crossing the full height at 25% and 75% of the picture width. Centre half is only plain oak. No handle, no boss, no foreground objects or scenery, no text. Neutral diffuse lighting. High material realism, fine grain.

## Packaged evidence

| Asset | Views | Decision |
| --- | --- | --- |
| SHOP-19 | [Counter](Counter.jpg) · [Turn](Turn.jpg) | Short wrapped grips, curved guards and sun medallions flank the oxblood planks. Local reflected light lifts the darker bay. The displays now match each other, losing the earlier green variation. |
| VLT-10 | [Approach](Finds.jpg) · [Collection and pack](Rack.mp4) | Tilted rests show both faces without changing the size of the finds. The room still has broad empty areas and the prompt masks part of the axe. |
| KIT-04 | [Find](FoundAxe.jpg) · [Equipped](Equipped.jpg) | The sloped outline and inlay remain readable against the forge. Edges needed a separate strip after black flecks appeared on the first turn. |
| KIT-05 | [Find](FoundShield.jpg) · [Guard](Guard.jpg) · [Carry](Pair.mp4) | A single projection on the face avoids a doubled centre. The reverse needed its own surface after the first assessment. |

The independent reviewer saw the studies and candidate before any old art. Halvar drew first focus, followed by the suns. The shop scored Q3 with visible supports and weaker contrast in shadow. The angled rack, shield face and held axe scored Q3. The first grip and shield reverse scored Q2 for regular bands and repeated grain. The reviewer preferred all three candidate scenes after seeing the earlier build. That preference check was unblinded. The [earlier reference search](../target.md#references) and a further search yielded no verified professional match at equivalent framing and motion. No Q4 sign-off.

## Rebuild

From the project root in PowerShell 7 with Blender 5.2 and Unreal 5.9 installed, use a clean checkout. Shop rebuilds the entire Puzzle set, so check unrelated packages before staging.

```powershell
pwsh -File ./Scripts/RebuildShop.ps1
pwsh -File ./Scripts/Hands/Rebuild.ps1 -Pair
pwsh -File ./Scripts/TestGrain.ps1
```

[Heraldry](../../../Scripts/Heraldry.py) maps local mesh coordinates into the studies. It folds the projection over steep returns to avoid collapsing UV triangles. The meshes supply silhouette, depth, shadows and moving specular response. Painted light remains in the colour maps. Check for stationary glints, stretched decoration and dark borders on turns. The initial import exposed collapsed side UVs and a blank portrait from two differently named UV layers. Joining on UVMap and folding the sides addressed both.

## Manual check

Run this once from the repository root in PowerShell 7.

```powershell
pwsh -File ./Scripts/Game.ps1 Package -Tests HollowVault.Route -Launch
```

[Make a character](../../routes.md#make-a-character) first.

Approach Halvar, turn between the displays and trade. Look for clear faces, fine decoration and readable prompts. In the forge, check both finds from the approach and the side after the grille opens. Take each separately, inspect their portraits, equip both, guard and return to daylight. Watch for missed prompts, visual overlap, flickering edges or painted highlights that distract during movement.

## Decision and costs

The second assessment raised the shield reverse and portrait grip to Q3. Varied smoked oak and darker bands hold up in guard. The mount looks flat, the exposed axe end remains angular in the dark and the bright rim softens in shadow. An additional independent reviewer received four randomly labelled pairs of stills, with no brief or source images. Their locked choices were 1B, 2B, 3A and 4A, all the revised versions.

| Comparison against ffef901 | First focus and trade-off |
| --- | --- |
| [Old counter](../shop/BothHalvar.jpg) · [New](Counter.jpg) | Halvar, then the right display. Repeated bays and darker blades cost some variety and contrast. |
| [Old rack](../combined/Rack.jpg) · [New](Finds.jpg) | Shield then axe. The two stands look rather formal. Placement and asset changes are inseparable here. |
| [Old carry](../combined/Pair.jpg) · [New](Equipped.jpg) | The axe draws attention back from the bright frame. Small dark projection under the silver tip. |
| [Old reverse](../pair/RoundShieldGuard.jpg) · [New](Guard.jpg) | The sentinel stays prominent. Thin rim loses separation in shadow. |

Keep provisional Q3. Human play and continuous motion inspection remain open. The current shots use the packaged Equipment, Shop and Sentinel checks. Rack frames 18, 90 and 116 show approach and each prompt. Pair frame 49 shows both equipped. The Market turn is frame 435 of the Visit pass. Sampled motion cannot exclude brief flicker.

Estimated active agent effort from work sessions, excluding unattended render, packaging and test waits. Shop displays and light about 5 minutes, axe 3, shield 5, angled rests 1, shared projection and import 4, assessment and recording about 6. These overlap with machine time and are not an artist quote. No human labour timed. £0 purchased assets. Generated game-specific colour sources and existing project materials only. No outside models or artwork imported. Service charges unknown.

Two Blender exports matched material, position and UV for 236,951 shop triangles, 8,244 triangles in each axe and 9,820 in the shield. The pair comparison used the same surface checker as TestGrain on the staged and repeated FBX exports. Source artwork stays fixed between exports. These checks do not compare packaged binary metadata.

## Performance

Three packaged walks per route at 2560 × 1440 Epic on the RTX 3090. [Market](Market.csv) uses the final shop before the last dungeon-only finish change. [Deep](Deep.csv) uses the final equipment. Compare with the [previous walks](../combined/README.md).

Shop median p95 went from 10.38 to 10.35 ms. The five individual over-budget frames per walk were reproducible. Comparing timestamped logs with the archived controls located the extra frame in the same cluster near 14.2 seconds, now three frames instead of two. The other two spikes remained near 6.4 and 17.1 seconds. Shop maximum rose from 23.60 to 31.57 ms and peak memory rose about 15 MiB. The logs do not isolate lighting, texture residency or other causes. Investigate that transition before adding more display lighting.

Armoury median p95 rose from 6.53 to 7.31 ms. The earlier pass with the first reverse measured 7.19 ms. Unchanged rooms also slowed, particularly on the third walk. The final Deep runs had no frames above 16.67 ms. All 42 segment p95 measurements passed, worst 11.17 ms. The timings establish headroom on this machine only.
