# VLT-05C · Soot deposits · #291

17 December 2026 · I3 · Original Q2 provisional · Q3 goal

Runa and the flames catch the eye first. SootNear is weakest. The fire stones and their shadows hide most of the round stain. CeilingSoot loses the courses at the rib and the flue mark blends into the hood shadow. Test an uneven fan with a lighter core and wisps reaching the exposed flags.

## Coverage study

[Reference notes](../287/References.md) use Chimney Champ's smoke fan above an opening and the Kingdom Come Deliverance II furnace as a lead for iron against firelight. Camera distance and mods are unknown. The direction of spread across horizontal stone is inferred. The original hearth design supplies the colours and scale. This is original procedural work with no external assets or additional attribution.

![Opacity with the original left and candidate right, white denotes more residue](Coverage.png)

The [generator](../../../Scripts/WeaveCamp.py) uses an independent field seeded with 291 to break up the rising fan. Keep the original grain sequence, ash colour and 0.98 roughness. In the 512² RGBA export, measure alpha in a band 65–85% of the way from centre to side. The original fails the proposed mean above 0.29, upper minus lower above 0.12 and peak below 0.83. The first trial reached only 0.266 in the band. Extending the wisps gave the following result.

| Opacity | Original | Trial for review |
|---|---:|---:|
| Band mean | 0.197 | 0.314 |
| Upper minus lower band | −0.030 | 0.145 |
| Peak | 0.878 | 0.808 |

The outermost 1% of radius stays clear. The isolated export against fdd046a preserved Seep and both wool maps byte for byte. The grain comparison matched all 15,900 kit faces by material, position and UV. Ruff format, lint and mypy passed on WeaveCamp.py.

## Rebuild and review

From the root with Blender 5.2.2 and FFmpeg on PATH, export once at fdd046a and again with this change in separate fresh directories. To repeat the proof, name the first output Saved/Original and the second Saved/Final.

~~~powershell
New-Item -ItemType Directory Saved/Final
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/WeaveCamp.py -- "$PWD/Saved/Final"
ffmpeg -i Saved/Original/Soot.png -i Saved/Final/Soot.png -filter_complex "[0]alphaextract[a];[1]alphaextract[b];[a][b]hstack,scale=640:320" Saved/Coverage.png
~~~

Soot.png SHA-256 changed from B587C679F6FA9045B5786AF599848F3ED8D3C1B909965751F491E83B0A0F3E83 to A91661BEDAAD9EC5F15FF358E8E5A8E79467ABE6CD6370C117FB717FA019AA66. Integration owns the shared [Lodgings import](../../../Scripts/ImportLodgings.py) and /Game/Lodgings/Soot. Keep the deferred translucent material and all five placements unchanged.

Use the [packaged launch and route](../287/README.md) to check Journey and Vault around Runa, then Deep at the sentinel and rack. Compare bare stone, coverage and final Soot, CeilingSoot and FlueSoot at approach, close and on the move. Look for residue beyond the hearth stones, courses visible across the rib and clear iron against the wall even during attacks. Check for a circular edge overhead and any loss of contrast when combined with the new forge. Packaged review, gameplay, timings and independent grading remain open.

Estimated maker effort 3 minutes including 0.5 minute rework on coverage. £0 spent.
### Integration correction

The measurements, illustration and hash above describe the isolated maker trial. In the packaged coverage check the wall projected the pattern sideways. Unreal 5.9 DeferredDecal.usf lines 153–159 map local Z to U. The generator now transposes the array in Blender coordinates before saving. Read height from left to right in the final texture. To reproduce the illustrated candidate orientation apply FFmpeg `transpose=clock,vflip` to the revised PNG before extracting alpha. Comparing all four decoded channels this way produced an exact match. The corrected [packaged views](../287/CorrectA.jpg) use a red diagnostic tint. Final Soot.png SHA-256 is `AD2FCFE3BB82469D098E0E97A308EBD2074E3FC7BF0DA2D6DCA6C220A17D10F4`.
