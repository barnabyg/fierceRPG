# VLT-17D · Mineral waterlines · #298

17 December 2026 · I4 · provisional Q2 → goal Q4 · candidate pending review

In the [locked controls](../287/README.md), reflections draw the eye at
the Bell Cistern. A green upright stripe crosses several risers and a wide
green stain covers the hull. Neither suggests a former level. LockScale
is weakest because the rail obscures much of the far bank. I checked
Scale, HullScale and LockScale approaches, closing stills and sampled motion.

Use the [Lake Mead and Flooded District references](../287/References.md)
for pale residue over darker sediment and the separation of wet banks from
live water. The gameplay lead is indirect. No external artwork was used.
Adapt the project's original procedural deposit in [CarveDeep.py](../../../Scripts/CarveDeep.py)
with its [existing helpers](../../../Scripts/Humans/textures.py). A separate
seed 298 shapes the broken edge. V runs along these walls and U rises
with local Z. At the two long lock walls U = 0.66 puts the upper edge
about 26 cm above high water. Keep a few lower remnants and fade silt down.

![Original above, candidate below, white shows opacity](Coverage.png)

Standalone wall projection at cistern lip proportions. Extract each PNG
alpha, rotate anticlockwise, resize to 960 × 150 and stack. Mean opacity
fell from 20.77% to 14.93%. For texels where linear red × alpha exceeds
0.10, the largest counts in any wall row and column changed from 44 and
484 to 390 and 88. All candidate border pixels are transparent.

## Reproduce

From the project root with Blender 5.2.2 and a fresh output directory run

```powershell
New-Item -ItemType Directory Saved/Scale298
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveDeep.py -- "$PWD/Saved/Scale298"
```

Scale.png SHA-256, original then candidate

```
F5B908F6930B7DD8B76BF472AF1D4D0673C67D16ED60469AE950833B6633C44F
1C256844F235BA0C7CC16E1DEB3CF6E50FB58184BE2666C0B8DD3FC922E9B106
```

On 14b9a66 plus this edit, Wear matched by bytes and all ten FBXs
matched the controls by material, position and UV via check_grain.compare.
Ruff format and lint and mypy passed on CarveDeep.py. Stage only the
512 × 512 RGBA Scale texture via [ImportDeep.py](../../../Scripts/ImportDeep.py).
Preserve M_Scale roughness 0.34, projection bounds and Seep placements.

Use the [shared launch command, checks and performance budget](../287/README.md#test-instructions-for-every-record).
Check bare surfaces, coverage and final colour alone and with Seep.
Watch the gauge, reflections and stationary crust before and after
both sluice drops. Expect access past the wreck and an unambiguous
moving edge. Packaged evidence, continuous playback, interactions,
independent reviews and timings remain open. Estimated maker effort
4 minutes including 0.5 minutes fixing the final alpha row. £0 spent.

## Tread correction · B2

The first packaged pass lost the cistern comparison. ScaleNear showed
bright streaks across the upper step. Hull grain survived, but the lock
remained hard to read. On the [causeway](../../../Scripts/CarveCistern.py)
the granite tops are 0, −26 and −52 cm. For the [lip projection](../../../Source/HollowVault/VaultDeep.cpp)
U = 0.5 + (Z + 36) / 98. Each flat tread stretches one texture column
through its depth. Limit lime to U 0.652–0.802 and 0.404–0.536, leaving
only a broad low-opacity wash across the treads.

![First wall and upper tread, then corrected wall and upper tread](Treads.png)

Each wall proof uses the rotation above. Beneath each is raw rotated
alpha row 203 (U sample 308) stretched to 960 × 56. This predicts the
sampling defect without lighting or mip filtering. Upper tread peak
alpha fell from 85.9% to 18.8%, lower from 44.3% to 16.5%. The deck
stayed clear. At the same lime threshold the new row and column maxima
are 264 and 90. All ten meshes and Wear matched a fresh 391a17f export
by the checks above. Ruff and mypy passed. Rebuild as above for B2 SHA-256
`463150B46921726513B57FBF316DA06DE8B41DCD06E8CF9EC5742A960FE15976`.

Allow another estimated 3 minutes of maker rework, £0. Repeat the packaged
checks, especially plank grain, visibility of the higher deposit behind
the lock rail and the moving view across the treads. B2 remains ungraded.
