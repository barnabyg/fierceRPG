"""The apse's exposed root fan and ascending glass call. Units in cm."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
import sys
import wave

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts  # noqa: E402

VaultCuts.materials["Ivory"] = bpy.data.materials.new("Ivory")


def root(knots, material="Ivory", sides=9):
    """Interpolate both the centreline and the taper, with shallow longitudinal ridges."""
    rows = [Vector(row) for row in knots]
    samples = []
    for i, b in enumerate(rows[:-1]):
        a, c, d = rows[max(0, i - 1)], rows[i + 1], rows[min(i + 2, len(rows) - 1)]
        for n in range(5):
            t = n / 5
            samples.append(
                (
                    2 * b
                    + (-a + c) * t
                    + (2 * a - 5 * b + 4 * c - d) * t**2
                    + (-a + 3 * b - 3 * c + d) * t**3
                )
                / 2
            )
    samples.append(rows[-1])
    vertices = []
    faces = [list(range(sides))]
    for j, v in enumerate(samples):
        tangent = (
            samples[min(j + 1, len(samples) - 1)].xyz - samples[max(0, j - 1)].xyz
        ).normalized()
        u = tangent.cross(Vector((1, 0, 0))).normalized()
        w = tangent.cross(u)
        for n in range(sides):
            angle = tau * n / sides
            radius = max(v.w, 0.17) * (1 + 0.12 * cos(3 * angle + j / 14))
            vertices.append(tuple(v.xyz + radius * (u * cos(angle) + w * sin(angle))))
            if j:
                a = (j - 1) * sides + n
                b = (j - 1) * sides + (n + 1) % sides
                faces.append([a, b, b + sides, a + sides])
    faces.append(list(range(len(vertices) - sides, len(vertices))))
    VaultCuts.solid(vertices, faces, material, 0, 72)


# X, Y, Z, radius. The wall is at X=40. The landing extends to Y=45,
# then drops 20 cm every 25 cm. Bury the tips just inside the stone.
crown = (9, 98, 380, 22)
split = (-11, 59, 297, 20)
elbow = (-38, -14, 211, 16)
ankle = (-54, -27, 51, 10)
root(
    [
        crown,
        (3, 91, 336, 19),
        split,
        (-36, 9, 244, 17),
        elbow,
        (-24, -22, 152, 12),
        (-30, -15, 104, 11),
        ankle,
        (-65, -37, 15, 9),
        (-84, -36, 5, 6),
        (-130, -14, -3, 1),
    ],
    sides=16,
)

# A high fork follows the wall behind the halo.
shoulder = (-4, -74, 247, 12)
root(
    [
        (*split[:3], 14),
        (-12, 5, 265, 13),
        shoulder,
        (15, -121, 207, 9),
        (20, -156, 120, 7),
        (-1, -193, 73, 6),
        (-19, -207, 14, 5),
        (-62, -221, -3, 1),
    ],
    sides=13,
)
root(
    [
        (*shoulder[:3], 8),
        (-6, -126, 242, 6),
        (3, -188, 207, 4),
        (25, -203, 167, 3),
        (44, -248, 149, 1),
    ]
)
root(
    [
        (*elbow[:3], 9),
        (-42, -48, 171, 7),
        (-32, -90, 133, 5),
        (-35, -99, 99, 4),
        (-6, -128, 48, 2),
        (43, -146, 30, 1),
    ]
)
root([(*ankle[:3], 7), (-56, -57, 25, 5), (-51, -74, 8, 4), (-24, -98, -3, 1)])

# The outer buttress twists forward and grips the fourth tread down.
knee = (-44, 89, 124, 14)
heel = (-57, 107, -21, 9)
root(
    [
        (19, 118, 380, 18),
        (8, 124, 308, 16),
        (-9, 80, 229, 13),
        (-27, 76, 171, 12),
        knee,
        (-46, 118, 76, 11),
        (-39, 119, 29, 9),
        heel,
        (-71, 105, -48, 8),
        (-92, 107, -56, 5),
        (-142, 115, -63, 1),
    ],
    sides=15,
)
root(
    [
        (*knee[:3], 10),
        (-62, 58, 85, 8),
        (-61, 19, 63, 6),
        (-70, 12, 23, 5),
        (-92, 24, 5, 4),
        (-111, 37, -3, 1),
    ]
)
root(
    [
        (*heel[:3], 6),
        (-60, 137, -46, 5),
        (-52, 147, -85, 4),
        (-68, 150, -97, 3),
        (-105, 158, -103, 1),
    ]
)
root(
    [
        (-9, 80, 229, 9),
        (-5, 126, 201, 7),
        (10, 159, 134, 5),
        (28, 195, 116, 3),
        (44, 207, 72, 1),
    ]
)
root(
    [
        (-36, 9, 244, 8),
        (-6, 26, 194, 6),
        (4, 12, 123, 5),
        (23, 13, 96, 3),
        (44, 45, 65, 1),
    ]
)

isolated = "--" in sys.argv
if isolated:
    VaultCuts.out = Path(sys.argv[sys.argv.index("--") + 1])
VaultCuts.export("ApseRoots")

if not isolated:
    samples = array("h")
    for i in range(57330):
        t = i / 44100
        phase = tau * (380 * t + 185 * t * t)
        voice = sin(phase) + 0.28 * sin(phase * 2.012) + 0.17 * sin(phase * 3.08)
        swell = sin(t / 1.3 * tau / 2) ** 1.7
        samples.append(
            round(
                12600 * voice * swell * (0.85 + 0.15 * cos(31 * t))
                + 850 * sin(9000 * t) * exp(-14 * t)
            )
        )
    with wave.open(str(Path.cwd() / "Saved" / "RootCall.wav"), "wb") as output:
        output.setparams((1, 2, 44100, 0, "NONE", ""))
        output.writeframes(samples.tobytes())
