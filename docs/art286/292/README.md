# VLT-05D · Damp seepage · #292

17 December 2026 · I4 · provisional Q2 → goal Q4 · pending review

The pillars frame a dark recess on approach. In SeepNear, the lit courses between them have narrow vertical streaks but almost no legible change at their foot. In the moving control the edges of the masonry dominate. Aim for narrow sources separated by dry stone and a larger, darker wet area lower down.

[MPA Mortar and Flooded District leads](../287/References.md) inform joint paths and the passage-scale wet bank comparison respectively. Pooling is inferred. The gameplay lead needs visual confirmation. Original procedural work using project code only. No third-party inputs or purchases.

## Coverage

[WeaveCamp](../../../Scripts/WeaveCamp.py) spreads five unequal runs along broken beds into two merging patches. Reduced the upper cross-flow after the first mask showed two conspicuous bars. Kept the shared random draws, 512 × 512 RGBA layout, projection transforms and 0.28 roughness. A single mask can suggest joints but cannot track individual block geometry.

[Original at left and revised at right](Alpha.png) show opacity in white. Blender 5.2.2 image pixels split into thirds from the bottom with NumPy array_split gave these means. The last column counts pixels above 0.55 as a percentage of the full image.

| Export | Foot | Middle | Head | Strong coverage |
|---|---:|---:|---:|---:|
| Original | 0.1031 | 0.2735 | 0.1074 | 4.28% |
| Revised | 0.3594 | 0.1828 | 0.0563 | 18.38% |

Focused check originally failed and now passes. Mean bottom 170 rows exceeds twice the top 170, strong coverage exceeds 12% and every outer pixel is transparent. These are construction checks only. Against 4b6f478, check_grain.compare matched 19,268 TravellersKit faces by position, UV and material. All sibling PNGs matched by bytes. Ruff format, Ruff check and mypy passed on the generator.

## Rebuild

From the project root with Blender 5.2.2 and FFmpeg on PATH, use separate directories for 4b6f478 (Base) and this revision (Final). To compare, place both exports under Saved in the same checkout.

~~~powershell
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/WeaveCamp.py -- "$PWD/Saved/Final"
ffmpeg -i Saved/Base/Seep.png -i Saved/Final/Seep.png -filter_complex '[0]alphaextract[a];[1]alphaextract[b];[a][b]hstack,scale=768:384' Saved/Alpha.png
~~~

| Standalone input or output | SHA-256 |
|---|---|
| WeaveCamp.py | 032B835C153D63E4F594B4D609A97DA82D0F3FDCF8E37A6F0AE8CD183E83D5AC |
| Base Seep.png | 9AC420732E3C8ED2078C9CB32096A00C9AF0F0A5058374404CA5F3ECF6F1BDD7 |
| Final Seep.png | 4D1558C8B66970D61B00069E16BF47AF0B048FA448B30C8919549872C0BF3B95 |

Integration selects /Game/Lodgings/Seep via RebuildLodgings.ps1. Follow [launch command and manual route](../287/README.md). Compare dry, coverage and finished passes at camp, Bell Cistern with and without Scale, Root Chapel, bridge, Registry and Ferry Grave. Check normal, close and moving views for correct downward flow, legible joints, dry gaps and unobtrusive floor patches without repeated outlines, clipping or flicker. Confirm route and shrine visibility, interactions, collision, water states and mineral marks. Leave withheld views to reviewers.

Packaged checks, timings and grades pending integration. Estimated 4 active agent minutes including 0.5 minute revising upper joints. £0 spent.

### Integration correction

The measurements, illustration and hash above describe the isolated maker trial. In the packaged coverage check the wall projected the pattern sideways. Unreal 5.9 DeferredDecal.usf lines 153–159 map local Z to U. The generator now transposes the array in Blender coordinates before saving. Read height from left to right in the final texture. To reproduce the illustrated candidate orientation apply FFmpeg `transpose=clock,vflip` to the revised PNG before extracting alpha. Comparing all four decoded channels this way produced an exact match. The corrected [packaged views](../287/CorrectA.jpg) use a red diagnostic tint. Final Seep.png SHA-256 is `9FF2D3D784E655E51DC2A4C823DD55D9EE28AA13C0CF753720D85E19E1DC8AAA`.
