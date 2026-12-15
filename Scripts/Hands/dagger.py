"""Cistern watch leaf motif in the same vertex finish as the lesson iron."""

import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Explorer"))
from vault_geometry import colors, export, faces, surface, tube, verts  # noqa: E402

copper = "a74622"
rim = "eb8842"
patina = "273938"


def collar(z, height, radius, tint):
    tube(
        [(0, 0, z + height * k) for k in (-0.5, -0.34, 0.34, 0.5)],
        [radius * k for k in (0.87, 1, 1, 0.87)],
        tint,
        16,
    )


collar(-1, 14, 1.61, "472723")
for h in (-6, -3, 0, 3, 5):
    collar(h, 0.7, 1.76, copper)
collar(-8, 2.5, 2.12, copper)
collar(-8, 0.6, 2.16, rim)
collar(-9.4, 1.1, 1.45, patina)
tube(
    [(0, y, 7 + abs(y) * 0.18) for y in (-5, -4.6, 0, 4.6, 5)],
    [0.8, 1.22, 1.67, 1.22, 0.8],
    copper,
    8,
)
for sign in (-1, 1):
    tube(
        [(0, sign * y, 7 + y * 0.18) for y in (3.7, 4.35)],
        [1.36, 1.34],
        rim,
        8,
    )
    tube(
        [(sign * depth, 0, 7.7) for depth in (0, 1.81, 2.1)],
        [2.45, 2.45, 2.05],
        copper,
        4,
    )
    for depth, size, tint in [(2.19, 1.63, patina), (2.26, 0.91, rim)]:
        tube(
            [(sign * x, 0, 7.7) for x in (2, depth)],
            [size, size],
            tint,
            4,
        )

# Each band spans both faces of the short leaf, tapering to the same tip.
first = len(faces)
profile = [(-1, 0.04), (-0.74, 0.49), (-0.17, 0.94), (0, 1)]
profile += [(-u, v) for u, v in reversed(profile[:-1])]
for ((a, b), (c, d)), tint in zip(
    zip(profile, profile[1:]),
    ("acc5c8", "526d77", "203743", "203743", "74959f", "c0d6d7"),
):
    surface(
        [
            [
                (thickness * t, width * u, z)
                for t, u in ((-b, a), (b, a), (d, c), (-d, c))
            ]
            for z, width, thickness in (
                (8, 1.8, 0.72),
                (13, 2.8, 0.83),
                (19, 2.5, 0.64),
                (36, 0.07, 0.08),
            )
        ],
        tint,
    )

flat = range(first, len(faces))
points = verts.copy()
polygons = faces.copy()
dye = colors.copy()
export("HeldDagger", flat)
verts[:] = [(z, y, 2.7 - x) for x, y, z in points]
faces[:] = polygons
colors[:] = dye
export("Dagger", flat)
