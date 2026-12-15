"""Original close, pickup and portrait artwork for the two game items."""

import math as m
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "Explorer"))
from vault_geometry import colors, export, faces, line, oval, rng, surface, tube, verts  # noqa: E402


def medallion(sun, metal, glint):
    # Both sides are visible in the world. Raised relief keeps a dark border
    # under the badge even in the bright practice fixtures.
    for side in (-1, 1):

        def point(depth, radius, angle):
            return side * depth, radius * m.cos(angle), 7.6 + radius * m.sin(angle)

        def ring(steps, profile, tint):
            surface(
                [
                    [point(x, r, side * m.tau * i / steps) for i in range(steps)]
                    for x, r in profile
                ],
                tint,
            )

        n = 32 if sun else 4
        ring(n, [(0, 2.7), (1.24, 2.7), (1.61, 2.44)], metal)
        ring(n, [(1.57, 2.36), (1.73, 2.23)], glint)
        ring(n, [(1.73, 2.09), (1.79, 2)], "152239" if sun else "342825")
        if sun:
            for i in range(12):
                angle = m.pi * i / 6
                surface(
                    [
                        [
                            point(x, r, angle + side * t)
                            for r, t in [
                                (0.68, 0),
                                (1.18, -0.18),
                                (length, 0),
                                (1.18, 0.18),
                            ]
                        ]
                        for x, length in [(1.77, 2.19), (1.96, 1.98)]
                    ],
                    glint if i % 2 else metal,
                )
            ring(24, [(1.78, 1.06), (2.12, 0.93)], glint)
            oval((2.11 * side, 0, 7.6), (0.49, 0.8, 0.8), "bc1422")
        else:
            ring(4, [(1.78, 1.72), (2.08, 1.34)], "b67c43")
            ring(4, [(2.08, 1.06), (2.34, 0.44)], glint)


def ornament(sun):
    metal, glint = ("bc762a", "f9c665") if sun else ("4d4844", "c6b79c")
    tube([(0, 0, -6), (0, 0, 7)], [1.52, 1.52], "653421", 24)
    for z in (-5.6, 4.85):
        tube([(0, 0, z + d) for d in (-0.36, 0, 0.36)], [1.56, 1.72, 1.58], metal, 24)
    tube(
        [(0, 0, z) for z in (-9.2, -8.8, -8, -6.8, -6, -5.7)],
        [0.95, 1.72, 2.24, 2.24, 1.7, 1.52],
        metal,
        16,
    )
    tube([(0, 0, -7.72), (0, 0, -7.23)], [2.29, 2.29], glint, 16)
    for s in (-1, 1):

        def at(y):
            return 6.94 + 0.025 * y * y

        path = [(0, s * y, at(y)) for y in (0, 2, 4, 6.6, 7.5, 8.4, 9, 9.32)]
        tube(path, [1.38, 1.32, 1.01, 0.84, 0.94, 1.24, 1.24, 0.88], metal, 10)
        for f in (-1, 1):
            line(
                [
                    (x * f, y * s, at(y) + 0.28)
                    for x, y in [
                        (1.28, 2),
                        (0.96, 4),
                        (0.79, 6.6),
                        (0.9, 7.5),
                        (1.2, 8.4),
                        (1.2, 9),
                    ]
                ],
                0.104,
                glint,
            )
        tube(path[-4:-2], [0.99, 1.3], glint, 10)
    medallion(sun, metal, glint)


def ribbon(sun):
    # Long planar bands with broad changes of value painted along the length.
    palette = (
        ["e2e9ea", "91afc6", "efc16e", "182e51", "efc16e", "bfd1df", "f3ece0"]
        if sun
        else ["ccd0cf", "586271", "a0acb0", "323a42", "a0acb0", "899399", "dcdfd9"]
    )
    profile = [
        (-1, 0),
        (-0.84, 0.53),
        (-0.21, 1),
        (-0.15, 0.84),
        (0.15, 0.84),
        (0.21, 1),
        (0.84, 0.53),
        (1, 0),
    ]
    for side in (-1, 1):
        for i, c in enumerate(palette):
            rows = []
            for z, w, h in [
                (7, 2.26, 0.61),
                (14, 2.26, 0.61),
                (21, 2.05, 0.56),
                (52, 1.86, 0.5),
                (87, 1.48, 0.38),
                (96, 1.11, 0.31),
                (104, 0.04, 0.05),
            ]:
                left, right = [(side * x * h, y * w, z) for y, x in profile[i : i + 2]]
                rows.append(
                    [
                        left,
                        right,
                        (right[0] - side * 0.03, right[1], z),
                        (left[0] - side * 0.03, left[1], z),
                    ][::side]
                )
            surface(rows, c)


for title, handheld, ornate in [
    ("IronSword", "HeldIron", False),
    ("Sunbrand", "HeldSun", True),
]:
    rng.seed(156)
    ornament(ornate)
    first = len(faces)
    ribbon(ornate)
    flat = range(first, len(faces))
    points = verts.copy()
    polygons = faces.copy()
    dye = colors.copy()
    # Slight backward lean inside the closed fist offsets perspective shortening.
    a = m.radians(-4)
    verts[:] = [
        (x * m.cos(a) + z * m.sin(a), -y, z * m.cos(a) - x * m.sin(a))
        for x, y, z in points
    ]
    faces[:] = [tuple(reversed(f)) for f in polygons]
    export(handheld, flat)
    # Match the existing pickup footprint, centre and table height.
    verts[:] = [((z - 47.4) * 0.91, -y, 2.7 - x) for x, y, z in points]
    faces[:] = [tuple(reversed(f)) for f in polygons]
    colors[:] = dye
    export(title, flat)
