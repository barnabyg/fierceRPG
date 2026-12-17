# VLT-10B · Shared forge body · #290

17 December 2026 · I4 · Q2 provisional → Q4 goal · [Register](../../asset-register.md)

Smithy and ForgeBody first draw the eye to the fire. In SmithyNear the piers
end in air, the base has continuous vertical joints and the work edge is a
thin black stripe. ForgeBodyNear is the hardest test because the coals flare
white and the flue already overlaps the lintel. Bring the masonry forward on
either side, close the gap to the hood and carry the plate on a projecting
stone course. Keep the work area and the light open.

## Construction

The [History Museum cue and furnace gameplay lead](../287/References.md)
suggest a raised bed with an open working area and readable tools beside
bright coals. The gameplay lead lacks a verified camera match. I adapted
the project cutters to keep the same plate, equipment and material slots.
No outside assets, new licences or generated imagery. No wear pass.

Three staggered courses carry a granite ledge. Each jamb advances 28 cm at
the foot. A sloping capital supports the wedges of a shallow arch. At centre
the underside is 171 cm above ground, 82.5 cm above the plate. The hood,
stack, fuel and separate flue keep their positions. UV draws resume after
the original 15 base and eight pier stones.

[Front elevation from the two FBXs](Opening.txt) samples every 4 cm across
and 6 cm vertically, from x = −104 to 104 and z = 197 down to 83 cm. Cast
from y = −200 towards positive y in game coordinates. Spaces are misses,
dots are behind y = 0, plus signs are forward of it and hashes are at least
22 cm forward. At x = ±85 the original misses at z = 185 in a 5 cm gap.
The candidate hits every centimetre from z = 90 through 190 on both sides.
This checks construction only.

## Rebuild and checks

From the root, run in a fresh directory with Blender 5.2.2 LTS d13f752e3b9c.

~~~powershell
$output = New-Item -ItemType Directory Saved/Forge290
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveArmoury.py -- $output.FullName
~~~

SHA-256 of maker inputs and local output follows. Compare re-exports by
surface because FBX headers can vary.

| File | SHA-256 |
|---|---|
| [CarveArmoury.py](../../../Scripts/CarveArmoury.py) | 8E9136644AF50AB343A8162491C2501293AC9A57F9C59A62E5795A2B7113901F |
| [VaultCuts.py](../../../Scripts/VaultCuts.py) | 59589D65A6CFFB890D90A60D9C51E1B37E867EE7A8A9924BE73769D63564E3D7 |
| [ImportArmoury.py](../../../Scripts/ImportArmoury.py) | 3969DCB930D2E65746DE2E99F4401685C24F5739818335732A40DD595A8C30E3 |
| Forge.fbx | 08FA8E971E7C44FC05A313F351E6DF34BFDA8319F147347259CF795BFB016135 |

Ruff format and lint, mypy and Blender reimport passed. Forge rose from
3,120 to 3,620 triangles. All original Iron, Bronze and Oak faces and
hood faces matched by material, position and UV. The [surface comparison](../../../Scripts/Village/check_grain.py)
matched 1,040 mace and 4,262 shield triangles. Both WAVs matched by bytes.
Use the [shared import and manual launch procedure](../287/README.md)
with Forge alone selected. The importer leaves generated collision off.
Smithy disables forge collision and the Armoury retains its blocking box.

## Pending group review

Repeat Smithy and ForgeBody approaches and close views, then check both
sides in Market, Journey and Deep. Confirm the arch meets the flue without
flicker, the lip stays distinct in shadow and both openings admit light.
Finish Bryn’s lesson. Watch the sentinel strike against the coals and check
grille, rack, passage and traces. Package, withheld angle, continuous playback,
independent grading and timings remain open. Maker estimate including checks
and notes 5 active minutes, no art rework, £0.
