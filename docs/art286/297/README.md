# Traffic wear · VLT-17C · #297

17 December 2026 · I3 · original Q2 provisional · goal Q3 · awaiting packaged review

In the [locked controls](../287/README.md), the keeper and dark patch take
attention before the path. The scuffs disappear among the flags in FlagsWear.
DeskWear near is weakest. The raised board and book are clear but there is
little indication of handling between them. I checked approach, near and
sampled motion for all three and ordinary Deep stills.

Use the [Montacute House account](../287/References.md) for concentrated wear
along a path. Infer shorter rubs on the desk. The Word Wall approach and Boyle
ledger are gameplay leads for keeping the route and clue legible. Direct
scale and polish matches remain unverified.

Seven overlapping areas of pressure broaden and fade along U, local Z in
Unreal 5.9 deferred decals. Dragged grit picks out lighter warm scuffs.
Local changes of direction soften the parallel lines of the first study
and avoid the repeated wave of the second. Keep the old projections,
roughness 0.48 and translucent RGB and alpha mapping. Original project
procedural work only, no third-party inputs or purchases. Estimated four
active minutes including one minute of refinement, £0.

## Rebuild and coverage

From the project root with Blender 5.2.2 LTS and FFmpeg on PATH, use a fresh directory.

```powershell
$out = (New-Item -ItemType Directory Saved/Traffic297).FullName
Blender -b -t 3 --factory-startup --python-exit-code 1 -P Scripts/CarveDeep.py -- $out
ffmpeg -i "$out/Wear.png" -vf alphaextract -frames:v 1 "$out/Alpha.png"
```

[Coverage alone](Alpha.png) · [generator](../../../Scripts/CarveDeep.py) ·
[Deep import](../../../Scripts/ImportDeep.py). Select only the Wear texture
package for this change. Wear.png SHA-256 at 512 × 512 RGBA

- Original 48FE90486781F91673F440792AEF4A6DB56720BE554C2E956A438306D733E5B2
- Candidate 8CDD9BF5053D97D1C987239A1434F417E74B99564106D6163FDA30292C523A2B

The original failed the directional check. Weight each pixel by opacity
and require the standard deviation of U to exceed 1.5 times that of V.
The spreads changed from 86.7 × 126.1 to 115.9 × 60.5 pixels. Mean opacity
fell from 17.4% to 16.8%, with transparent borders. Against the original
export, Scale matched byte for byte and check_grain.compare matched all ten
FBXs by face position, UV and material. Ruff format, lint and mypy passed.

Use the [launch command and route](../287/README.md#test-instructions-for-every-record).
Compare bare, coverage and finished passes at both bridge approaches, burial
hall, treasury, Tollhouse floor and desk, Registry and Belfry. Turn and return
across overlaps. Watch for repeated stripes, false guidance and glare. Expect
visible joints, clear ledger contrast, accessible pickups and readable attacks.
Check movement and interactions in the package. Continuous playback, reserved
angles, independent grades and timing remain open.
