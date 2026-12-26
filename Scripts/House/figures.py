"""The dead of Orm's House, and what the player carries out of it. Blender runs it with a folder.

Each part has its moving pivot at the origin, +X forward and Z up. Limbs hang along -Z. Hands reach along +X,
apart from those of the bones, which hang.
"""

import sys
from math import cos, exp, pi, sin, tau
from pathlib import Path
from random import Random
from typing import Any

import bpy
from mathutils import Matrix, Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from House import build as b  # noqa: E402
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402
from PortraitStudio import photograph  # noqa: E402

OUT = Path(sys.argv[-1])
for name in ("Bone", "Shade", "Coat", "Flesh", "Wax", "Silver", "Blade"):
    kit.materials[name] = bpy.data.materials.new(name)
IVORY, STAIN = "cfc3a4", "6b5a40"


def bump(a, z, at, height, wide, tall):
    d = (a - at + pi) % tau - pi
    return exp(-((d / wide) ** 2) - ((z - height) / tall) ** 2)


def loft(finish, zs, columns, place, smooth=True):
    """A closed skin round Z. Place takes an angle, where 0 is the front, and a height."""
    rows, uvs, tones = [], [], []
    for z in zs:
        row, uv, tone = [], [], []
        for j in range(columns + 1):
            a = pi - tau * j / columns
            p, colour = place(a, z)
            row.append(p)
            uv.append((j / columns * 2, z / 60))
            tone.append(colour)
        rows.append(row)
        uvs.append(uv)
        tones.append(tone)
    # The seam is at the back.
    kit.surface(finish, rows, uvs, tones, smooth)


def aged(p, seed, tint=IVORY, stain=STAIN):
    t = kit.fade(0.35 + 0.8 * kit.fractal(p[0] / 7 + seed, p[1] / 7, p[2] / 7))
    return kit.shade(
        kit.mix(kit.rgb(tint), kit.rgb(stain), 0.75 * t),
        0.86 + 0.2 * kit.fractal(p[0] / 1.7, p[1] / 1.7, p[2] / 1.7 + seed),
    )


def bone(points, radii, seed=0.0, n=12, flat=1.0):
    """A length of bone, stained unevenly."""
    kit.bar(points, radii, IVORY, finish="Bone", n=n, flat=flat)
    mesh = kit.group[-1].data
    for vertex, colour in zip(mesh.vertices, mesh.color_attributes[-1].data):
        p = (vertex.co.x * 100, -vertex.co.y * 100, vertex.co.z * 100)
        colour.color_srgb = (*aged(p, seed), 1)


def knob(at, size, seed=0.0, flat=1.0):
    n = 14

    def place(a, z):
        t = (z - at[2]) / size / flat
        r = size * max(0.0, 1 - t * t) ** 0.5
        p = (at[0] + r * cos(a), at[1] + r * sin(a), z)
        return p, aged(p, seed)

    loft("Bone", [at[2] + size * flat * -cos(pi * k / 8) for k in range(9)], n, place)


def long_bone(name, length, radius, heads=1, pair=False):
    if pair:
        for y in (-1.7, 1.7):
            bone(
                [(0, y, -1), (0.6, y * 1.4, -length * 0.5), (0, y, 1.5 - length)],
                [radius * 0.8, radius * 0.52, radius * 0.75],
                y,
            )
    else:
        bone(
            [
                (0, 0, -1),
                (0.2, 0, -length * 0.14),
                (0.8, 0, -length * 0.5),
                (0.3, 0, -length * 0.86),
                (0, 0, 1.5 - length),
            ],
            [radius * 1.25, radius * 0.86, radius * 0.72, radius * 0.92, radius * 1.4],
            length,
            14,
        )
    knob((0, 0, -0.6), radius * 1.7, 1)
    for y in (-0.9, 0.9) if heads == 2 else (0,):
        knob((0.4, y * radius * 1.3, 1.2 - length), radius * 1.35, 2 + y)
    b.export(OUT, name)


def skull():
    # From the nape to the crown. The face looks along +X.
    zs = [3.0 + 19.5 * k / 72 for k in range(73)]
    sockets = [(s * 0.46, 11.6) for s in (-1, 1)]

    def hollow(a, z):
        eyes = max(bump(a, z, *s, 0.23, 1.9) for s in sockets)
        nose = bump(a, z, 0, 8.2, 0.12, 1.7)
        cheek = max(bump(a, z, s * 0.95, 7.2, 0.3, 1.5) for s in (-1, 1))
        temple = max(bump(a, z, s * 1.12, 13.4, 0.3, 2.6) for s in (-1, 1))
        return eyes, nose, cheek, temple

    def place(a, z):
        t = (z - 3.0) / 19.5
        dome = max(0.0, 1 - max(0.0, (t - 0.52) / 0.48) ** 2.5) ** 0.5
        base = 0.62 + 0.38 * kit.fade(t * 2.6)
        front, back, wide = (
            8.3 * dome * (0.9 + 0.1 * base),
            10.4 * dome * base,
            7.2 * dome * base,
        )
        c, s = cos(a), sin(a)
        r = (
            (abs(c) / max(front if c > 0 else back, 1e-3)) ** 2.2
            + (abs(s) / max(wide, 1e-3)) ** 2.2
        ) ** (-1 / 2.2)
        eyes, nose, cheek, temple = hollow(a, z)
        r += -4.6 * min(1, eyes * 1.35) - 2.6 * nose - 1.5 * cheek - 0.8 * temple
        for w in (-1, 1):
            r += 0.9 * bump(a, z, w * 0.45, 14.1, 0.3, 0.9) + 1.1 * bump(
                a, z, w * 0.72, 9.0, 0.24, 0.9
            )
        r += 0.7 * bump(a, z, 0, 10.4, 0.08, 1.1) - 0.5 * kit.fade((5.4 - z) / 2) * (
            abs(a) < 0.8
        )
        r += 0.12 * kit.fractal(a * 4, z / 3, 2)
        p = (1.6 + r * c, r * s, z)
        dark = min(1.0, 1.25 * eyes + 1.3 * nose + 0.45 * cheek)
        crack = kit.fade(1 - abs(kit.fractal(a * 1.4, z / 9, 5)) * 26) * (t > 0.5)
        return p, kit.mix(
            kit.mix(aged(p, 4), kit.rgb("0c0a08"), kit.fade(dark * 1.25)),
            kit.rgb("4a3c2b"),
            0.7 * crack,
        )

    loft("Bone", zs, 96, place)
    # Upper teeth, then a jaw that hangs a little open.
    for row, (z, lean) in enumerate(((3.1, 1), (1.3, -1))):
        for k in range(12):
            a = (k - 5.5) * 0.155
            if (row, k) in ((0, 3), (1, 8), (1, 2)):
                continue
            x, y = 2.2 + 6.8 * cos(a), 4.7 * sin(a) * 1.12
            bone(
                [(x - 0.3, y, z + 1.2 * lean), (x + 0.1, y, z), (x, y, z - 0.8 * lean)],
                [0.4, 0.52, 0.42],
                k,
                8,
            )
    jaw = [
        (cos(a) * 7.4 + 1.5, sin(a) * 5.4, -1.5 + 0.2 * abs(a))
        for a in [(-1.5 + 0.25 * k) for k in range(13)]
    ]
    bone(
        jaw,
        [1.1, 1.25, 1.35, 1.4, 1.45, 1.5, 1.6, 1.5, 1.45, 1.4, 1.35, 1.25, 1.1],
        8,
        12,
        0.72,
    )
    bone(
        [(x - 0.3, y * 0.97, z + 1.7) for x, y, z in jaw[1:-1]],
        [0.7] + [0.95] * 9 + [0.7],
        3,
        12,
    )
    for s in (-1, 1):
        bone(
            [(1.6, s * 5.4, -1.6), (-0.4, s * 5.7, 1.4), (-0.8, s * 5.5, 5.8)],
            [1.3, 1.1, 0.7],
            s,
            10,
            0.5,
        )
        # The arch of the cheek.
        bone(
            [
                (6.6, s * 4.4, 8.8),
                (5.0, s * 6.2, 8.5),
                (2.4, s * 7.2, 8.2),
                (-0.6, s * 6.9, 8.4),
                (-2, s * 5.6, 8.8),
            ],
            [1.0, 0.8, 0.6, 0.6, 0.8],
            s,
            9,
            0.7,
        )
    for k in range(2):
        knob((-1.4, 0, 2.4 - 3.0 * k), 2.1, k, 0.7)
    b.export(OUT, "Skull")


def ribs():
    """From the hips to the neck."""
    for k in range(17):
        z = 6 + 45 * k / 16
        x = -6 + 2.4 * sin(pi * k / 16) - 1.2 * (k > 12)
        size = 2.7 - 0.075 * k
        knob((x, 0, z), size, k, 0.56)
        bone([(x - 1.5, 0, z), (x - 4.6, 0, z - 1.6)], [0.8, 0.45], k, 7)
        for s in (-1, 1):
            bone([(x - 1, 0, z), (x - 2, s * 3.6, z + 0.3)], [0.7, 0.45], k, 7)
    for k in range(10):
        z = 45 - 2.75 * k
        wide = 9 + 6.0 * sin(pi * min(1, (k + 1.6) / 9))
        deep = 6.5 + 4.6 * sin(pi * min(1, (k + 1.2) / 9))
        reach = 2.75 if k < 7 else 2.4 - 0.36 * (k - 7)
        for s in (-1, 1):
            if (k, s) == (5, 1):
                reach = 1.5  # One was broken long ago.
            line = []
            for j in range(13):
                a = 0.28 + (reach - 0.28) * j / 12
                line.append(
                    (
                        -3.2 - deep * cos(a) * 0.86 + (0.6 if j == 12 else 0),
                        s * wide * sin(a),
                        z
                        - 7.5 * kit.fade(j / 12)
                        + (3.0 * kit.fade((j - 9) / 3) if k < 7 else 0),
                    )
                )
            bone(line, [0.95 - 0.02 * j for j in range(13)], k + s, 8, 0.6)
    bone(
        [(6.6, 0, 43), (8.4, 0, 37), (8.9, 0, 28), (8.2, 0, 23)],
        [2.0, 1.6, 1.5, 0.7],
        3,
        12,
        0.42,
    )
    for s in (-1, 1):
        bone(
            [
                (6.0, s * 1.6, 43.6),
                (5.2, s * 8, 45.4),
                (0.4, s * 14, 46.4),
                (-1.2, s * 17, 46),
            ],
            [0.95, 0.72, 0.75, 1.1],
            s,
            9,
        )
        # The shoulder blade.
        b.sheet(
            "Bone",
            range(9),
            range(9),
            lambda i, j, s=s: (
                (
                    -9.6 + 1.4 * sin(i / 8 * pi) - 0.24 * j + 1.6 * i / 8,
                    s * (5.4 + (1 - 0.62 * j / 8) * 10.5 * i / 8),
                    45.5 - 14.5 * j / 8,
                ),
                (i / 9, j / 9),
                (*aged((i, j, s), 6), 1),
            ),
            (-1, 0, 0),
        )
        b.sheet(
            "Bone",
            range(9),
            range(9),
            lambda i, j, s=s: (
                (
                    -8.8 + 1.4 * sin(i / 8 * pi) - 0.24 * j + 1.6 * i / 8,
                    s * (5.4 + (1 - 0.62 * j / 8) * 10.5 * i / 8),
                    45.5 - 14.5 * j / 8,
                ),
                (i / 9, j / 9),
                (*aged((i, j, s), 6), 1),
            ),
            (1, 0, 0),
        )
        bone(
            [
                (-10.4, s * 5.6, 41.4),
                (-10.6, s * 11, 44),
                (-6, s * 16.5, 47),
                (-1.6, s * 17.4, 46.6),
            ],
            [0.6, 0.8, 0.9, 1.1],
            s,
            8,
            0.7,
        )
    # What is left of a neckcloth and one brace of an apron.
    strip = [(5.6, -9.6, 46.8), (9.4, -7, 40), (10.6, -3, 30), (9.4, 2, 18), (6, 4, 6)]
    kit.bar(strip, [1.6, 2, 2.1, 2, 1.8], "5d574c", finish="Canvas", flat=0.22, n=8)
    b.export(OUT, "Ribs")


def pelvis():
    rng = Random(5)
    for k in range(4):
        knob((-5.8, 0, 6 - 3 * k), 2.9 - 0.4 * k, k, 0.62)
    for s in (-1, 1):
        for face, back in ((-1, 0.0), (1, 0.9)):

            def place(i, j, s=s, back=back):
                a = -0.5 + 2.5 * i / 14
                r = 5.2 + (8.2 + 0.8 * sin(a * 3)) * j / 10
                p = (
                    -3.6 + r * 0.66 * sin(a) + back - 0.2 * j,
                    s * (3.4 + r * 0.72 * max(0.1, cos(a - 0.8))),
                    -3.4 + r * 0.86 * cos(a - 0.2) * (0.5 + 0.5 * j / 10),
                )
                return p, (i / 14, j / 10), (*aged(p, 7), 1)

            b.sheet("Bone", range(15), range(11), place, (face, 0, 0.2))
        bone(
            [(3.4, s * 0.8, -6), (2.6, s * 5, -5), (0.4, s * 8.6, -3.6)],
            [1.2, 1.0, 1.7],
            s,
            9,
        )
        bone(
            [(3.0, s * 1.2, -6.6), (0.4, s * 4, -10.4), (-1.4, s * 7.4, -5)],
            [1.0, 1.4, 1.3],
            s,
            9,
        )
        knob((0.2, s * 9, -4), 2.5, s)
    # An apron in rags, tied round what used to be a waist.
    ring_ = [
        (8.6 * cos(a) - 0.6, 11.6 * sin(a), 5.4 + 0.5 * sin(3 * a))
        for a in [tau * k / 24 for k in range(25)]
    ]
    kit.bar(ring_, 1.25, "5d574c", finish="Canvas", flat=0.5, n=8, caps=False)
    for k in range(9):
        y = -9.6 + 2.4 * k
        long = rng.uniform(22, 46) * (1.1 - abs(k - 4) * 0.07)
        x = 7.8 - 0.035 * y * y

        def rag(i, j, y=y, long=long, x=x, k=k):
            t = j / 14
            narrow = 1.75 * (1 - 0.75 * kit.fade((t - 0.55) * 2.2))
            p = (
                x + 1.6 * t + 1.1 * sin(5 * t + 1.3 * k),
                y * (1 + 0.24 * t) + (i / 3 - 0.5) * 2 * narrow,
                5.8 - long * t,
            )
            tone = 0.55 + 0.35 * kit.fractal(p[1] / 5, p[2] / 9, k) - 0.22 * t
            return p, (p[1] / 24, p[2] / 24), kit.shade(kit.rgb("8a8272"), tone)

        for face in (-1, 1):
            b.sheet("Canvas", range(4), range(15), rag, (face, 0, 0))
    b.export(OUT, "Pelvis")


def bone_hand():
    """It hangs from the wrist, and the fingers close forwards round a handle."""
    for k in range(3):
        knob((0.2, -1.8 + 1.8 * k, -1.2), 1.15, k, 0.8)
    for k in range(4):
        y = -2.7 + 1.8 * k
        root = (0.4, y, -5.4)
        bone([(0, y * 0.7, -1.6), root], [0.55, 0.62], k, 8)
        knob(root, 0.8, k)
        curl = [
            (root[0] + 1.9, y, -7.9),
            (root[0] + 4.0, y, -8.0),
            (root[0] + 5.0, y, -6.2),
        ]
        for p, q in zip([root, *curl], curl):
            bone([p, q], [0.58, 0.46], k, 7)
            knob(q, 0.62, k)
    bone(
        [(0.6, -2.2, -1.8), (2.4, -3.8, -4.0), (4.4, -2.4, -5.6)], [0.6, 0.6, 0.4], 9, 8
    )
    b.export(OUT, "Hand")


def foot():
    knob((-3.6, 0, -4.8), 2.8, 1, 0.95)
    knob((0.2, 0, -2.2), 2.5, 2, 0.8)
    for k in range(5):
        y = -3.4 + 1.7 * k
        long = 13.5 - 0.7 * abs(k - 1) - 0.4 * k
        bone(
            [
                (1.5, y * 0.55, -3.8),
                (long * 0.6, y * 0.9, -5.4),
                (long * 0.82, y, -6.6),
                (long, y * 1.05, -7.1),
            ],
            [1.0, 0.68, 0.66, 0.42],
            k,
            8,
        )
        knob((long * 0.82, y, -6.5), 0.85, k)
    b.export(OUT, "Foot")


def hatchet():
    """The shaft runs along +X through the hand at the origin, with the edge down."""
    rng = Random(8)
    kit.log(rng, (-13, 0, 0), (31, 0, 0.6), 1.5, "6f583d", n=12, step=4)
    outline = [
        (24.6, 1.9),
        (29.6, 1.9),
        (30.2, -3),
        (33.4, -9),
        (33.0, -11.4),
        (27, -12.2),
        (21.4, -11),
        (22.4, -8),
        (24.4, -3),
    ]
    for y in (-1, 1):
        rows = []
        for t in (0, 1):
            rows.append(
                [
                    (
                        x + (27 - x) * 0.4 * (1 - t),
                        y * (1.7 if z > -2 else 1.7 * (1 + (z + 1) / 13) + 0.12)
                        if t == 0
                        else y * max(0.1, 0.9 * (1 + z / 14)),
                        z + (-4 - z) * 0.4 * (1 - t),
                    )
                    for x, z in [*outline, outline[0]]
                ]
            )
        middle = [(27, y * 1.25, -4)] * len(rows[0])
        grid_: list[Any] = [middle, *rows]
        tones = [
            [
                (*(kit.rgb("d5d2cb") if p[2] < -10 else kit.rgb("6f6761")), 1)
                for p in row
            ]
            for row in grid_
        ]
        if y > 0:
            grid_, tones = [r[::-1] for r in grid_], [r[::-1] for r in tones]
        kit.surface(
            "Forged",
            grid_,
            [[(p[0] / 20, p[2] / 20) for p in row] for row in grid_],
            tones,
            smooth=False,
        )
        # Both ways round, so that neither face can be missing.
        kit.surface(
            "Forged",
            [r[::-1] for r in grid_],
            [[(p[0] / 20, p[2] / 20) for p in row[::-1]] for row in grid_],
            [r[::-1] for r in tones],
            smooth=False,
        )
    b.export(OUT, "Hatchet")


def fingers(finish, tint, thick, long, name):
    """A hand held out along +X, the palm down. Y is mirrored for the left."""
    base = kit.rgb(tint)

    def limb(points, radii):
        kit.bar(points, radii, tint, finish=finish, n=12, flat=0.86)
        mesh = kit.group[-1].data
        for vertex, colour in zip(mesh.vertices, mesh.color_attributes[-1].data):
            t = vertex.co.x * 100
            colour.color_srgb = (
                *kit.shade(base, 0.9 + 0.16 * kit.fractal(t / 3, vertex.co.y * 40, 2)),
                min(1, max(0, (t + 9) / 9)) if finish == "Shade" else 1,
            )

    limb(
        [(-10, 0, 0), (-4, 0, 0.2), (0, 0, 0.3), (5, 0, 0.6), (9, 0, 0.2)],
        [2.3 * thick, 2.1 * thick, 2.5 * thick, 3.6 * thick, 3.2 * thick],
    )
    for k in range(4):
        y = (-2.7 + 1.8 * k) * thick
        reach = long * (0.86, 1, 0.97, 0.8)[k]
        spread = 1.5 + 0.07 * k
        limb(
            [
                (7, y, 0.8),
                (9 + reach * 0.34, y * spread, 1.4),
                (9 + reach * 0.7, y * spread * 1.1, 0.4),
                (9 + reach, y * spread * 1.15, -2.2),
            ],
            [1.05 * thick, 0.92 * thick, 0.78 * thick, 0.3 * thick],
        )
        limb(
            [
                (9 + reach * 0.96, y * spread * 1.15, -1.8),
                (9 + reach * 1.14, y * spread * 1.16, -3.4),
            ],
            [0.36 * thick, 0.06],
        )
    limb(
        [
            (1, -2.6 * thick, 0),
            (5, -5.6 * thick, -0.4),
            (9.5, -7.4 * thick, -1.6),
            (12.5, -7.6 * thick, -3),
        ],
        [1.4 * thick, 1.1 * thick, 0.9 * thick, 0.3 * thick],
    )
    b.export(OUT, name)


def shroud():
    """A sheet of cold air in the shape of somebody under a cloth."""
    zs = [-4 + 180 * (k / 110) for k in range(111)]

    def place(a, z):
        c, s = cos(a), sin(a)
        t = z / 176
        # Head over 148, shoulders at 138, then a long fall.
        head = kit.fade((z - 137) / 13)
        crown = max(0.0, 1 - (max(0.0, z - 158) / 18) ** 2) ** 0.5
        wide = (24 - 6.5 * kit.fade(t * 1.5) + 7.5 * kit.fade((z - 92) / 40)) * (
            1 - head
        ) + 9.6 * crown * head
        deep = (22 - 9 * kit.fade(t * 1.4)) * (1 - head) + 10.8 * crown * head
        r = ((abs(c) / max(deep, 0.02)) ** 2.1 + (abs(s) / max(wide, 0.02)) ** 2.1) ** (
            -1 / 2.1
        )
        fall = (1 - head) * kit.fade((150 - z) / 120)
        folds = (
            sin(9 * a + 1.6 * sin(z / 31))
            + 0.6 * sin(17 * a - z / 23)
            + 0.7 * kit.fractal(2.4 * c, 2.4 * s, z / 60)
        )
        r += 2.7 * folds * (0.15 * (1 - head) + fall)
        r += 0.8 * kit.fractal(3 * c, 3 * s, z / 12)
        # The cloth is drawn in over the eyes and the mouth.
        eyes = max(bump(a, z, w * 0.42, 164.5, 0.22, 2.5) for w in (-1, 1))
        mouth = bump(a, z, 0, 154.6, 0.24, 4.2)
        r -= 5.4 * eyes + 5.0 * mouth
        r += 1.4 * bump(a, z, 0, 161, 0.12, 2.8) + 1.0 * bump(a, z, 0, 149, 0.4, 1.6)
        dark = kit.fade(1.5 * max(eyes, mouth))
        colour = kit.mix(
            kit.shade(
                (0.86, 0.93, 1.0), 0.6 + 0.24 * folds * (0.3 * (1 - head) + fall) + 0.2
            ),
            (0.0, 0.01, 0.03),
            dark,
        )
        # It has no hem. It thins out, in tatters.
        ragged = 13 * kit.fractal(5 * c, 5 * s, 3) + 9 * sin(13 * a)
        alpha = kit.fade((z - 14 - ragged) / 44)
        return (r * c + 3 * head, r * s, z), (*colour, max(alpha, dark))

    loft("Shade", zs, 128, place)
    b.export(OUT, "Shroud")


def orm_robe():
    zs = [-2 + 160 * k / 96 for k in range(97)]

    def place(a, z):
        c, s = cos(a), sin(a)
        waist = bump(0, z, 0, 96, 1, 15)
        wide = (
            27
            - 9 * kit.fade(z / 100)
            + 9.5 * kit.fade((z - 104) / 34)
            - 18.5 * kit.fade((z - 141) / 13)
        )
        deep = (
            25
            - 11 * kit.fade(z / 96)
            + 3 * kit.fade((z - 104) / 26)
            - 6.4 * kit.fade((z - 140) / 14)
        )
        wide -= 1.6 * waist
        deep -= 1.2 * waist
        r = ((abs(c) / deep) ** 2.2 + (abs(s) / wide) ** 2.2) ** (-1 / 2.2)
        skirt = kit.fade((94 - z) / 80)
        folds = (
            sin(8 * a + 0.8 * sin(z / 26))
            + 0.5 * sin(15 * a + 1)
            + 0.5 * kit.fractal(2 * c, 2 * s, z / 50)
        )
        r += 2.6 * folds * skirt + 0.35 * kit.fractal(4 * c, 4 * s, z / 9)
        # The coat laps over in front, left over right.
        lap = kit.fade(1 - abs((a - 0.16 + 0.1 * (z - 96) / 60) * 9))
        r += 0.9 * lap * (z > 14)
        if z < 9:
            r += 1.8 * kit.fractal(9 * c, 9 * s, 1)
        tone = (
            0.72
            + 0.18 * folds * skirt
            + 0.18 * kit.fractal(3 * c, 3 * s, z / 14)
            + 0.35 * lap
        )
        colour = kit.mix(kit.rgb("4a4a55"), kit.rgb("6f6a66"), kit.fade((26 - z) / 40))
        lift = 6 * kit.fractal(7 * c, 7 * s, 2) * max(0.0, 1 - z / 12)
        return (r * c, r * s, z + lift), kit.shade(colour, tone)

    loft("Coat", zs, 120, place)
    # A high collar, turned down, a belt and two rows of buttons.
    for turn, (r0, r1, z0, z1) in enumerate(
        ((8.2, 9.6, 147, 160), (9.6, 12.6, 160, 150))
    ):

        def collar(i, j, r0=r0, r1=r1, z0=z0, z1=z1):
            a = 0.34 + (tau - 0.68) * i / 40
            r, z = r0 + (r1 - r0) * j / 6, z0 + (z1 - z0) * j / 6
            p = (r * 0.92 * cos(a) + 0.5, r * sin(a), z + 1.4 * cos(a) * (turn == 0))
            return (
                p,
                (i / 12, j / 12),
                kit.shade(kit.rgb("3a3a44"), 0.85 + 0.2 * kit.fractal(i / 5, j / 3, 1)),
            )

        for face in (1, -1):
            b.sheet("Coat", range(41), range(7), collar, (face, 0, 0.01))
    belt = [
        (14.2 * cos(a), 18.4 * sin(a), 95 + 0.6 * sin(2 * a))
        for a in [tau * k / 40 for k in range(41)]
    ]
    kit.bar(belt, 2.2, "2a211c", finish="Strap", flat=0.36, n=8, caps=False)
    wood.box("Brass", (15.0, 1, 95), (1.4, 6, 5), "8f7a4c")
    for k in range(7):
        z = 104 + 5.6 * k
        x = 13.0 + 3.0 * kit.fade((z - 104) / 26) - 2.0 * kit.fade((z - 132) / 14)
        for y in (-3.4, 4.6):
            kit.stone(
                Random(k),
                (x + 0.4, y, z),
                0.95,
                "9a8452",
                finish="Brass",
                flat=1,
                fine=False,
            )
    # A silver chain with the key that nobody needs now.
    chain = [
        (15.2 - 0.02 * y * y, y, 103 - 5.6 * sin(pi * (y + 9) / 18))
        for y in [-9 + 1.0 * k for k in range(19)]
    ]
    kit.bar(chain, 0.42, "b9b9bd", finish="Silver", n=6)
    b.export(OUT, "Robe")

    for name, long, r0, r1 in (("Sleeve", 33, 6.6, 5.2), ("Cuff", 31, 5.2, 7.4)):

        def sleeve(a, z, long=long, r0=r0, r1=r1):
            t = -z / long
            r = r0 + (r1 - r0) * max(0.0, t) ** (1 if long == 33 else 1.7)
            fold = kit.fractal(2 * cos(a), 2 * sin(a), z / 7) + 0.6 * sin(
                z / 2.6 + 2 * a
            ) * kit.fade(1 - abs(t - 0.85) * 3)
            if z > 0:
                r *= max(0.05, (1 - (z / 5.6) ** 2)) ** 0.5
            r += 0.55 * fold
            tone = 0.78 + 0.2 * fold
            return (r * cos(a), r * sin(a), z), kit.shade(kit.rgb("4a4a55"), tone)

        loft("Coat", [5.5 - (long + 6.5) * k / 34 for k in range(35)][::-1], 30, sleeve)
        if name == "Cuff":
            kit.bar(
                [
                    (7.6 * cos(a), 7.6 * sin(a), 1.6 - long)
                    for a in [tau * k / 24 for k in range(25)]
                ],
                0.9,
                "3a3a44",
                finish="Coat",
                n=8,
                caps=False,
            )
            kit.bar(
                [(0, 0, -long + 9), (0, 0, -long - 1)],
                [3, 2.4],
                "8c8d93",
                finish="Flesh",
                n=14,
            )
        b.export(OUT, name)


def orm_head():
    zs = [-4 + 30.5 * k / 100 for k in range(101)]

    def put(a, z):
        c, s = cos(a), sin(a)
        steps = [-4, 0, 2.6, 5, 9, 14, 19, 23, 25.6, 26.5]

        def between(values):
            for (z0, v0), (z1, v1) in zip(
                zip(steps, values), zip(steps[1:], values[1:])
            ):
                if z <= z1:
                    t = (z - z0) / (z1 - z0)
                    return v0 + (v1 - v0) * kit.fade(t) * 0.5 + (v1 - v0) * t * 0.5
            return values[-1]

        front = between([5, 5, 7.6, 8.8, 8.7, 8.9, 9.4, 7.8, 4.2, 0.4])
        back = between([5.4, 5.4, 5.2, 5.6, 8.0, 10.4, 10.8, 8.8, 4.8, 0.4])
        wide = between([4.8, 4.8, 4.8, 5.6, 6.6, 7.5, 7.7, 6.6, 3.6, 0.4])
        r = (
            (abs(c) / (front if c > 0 else back)) ** 2.25 + (abs(s) / wide) ** 2.25
        ) ** (-1 / 2.25)
        eyes = max(bump(a, z, w * 0.41, 13.4, 0.2, 1.7) for w in (-1, 1))
        cheek = max(bump(a, z, w * 0.8, 6.8, 0.3, 2.9) for w in (-1, 1))
        for w in (-1, 1):
            r += 1.0 * bump(a, z, w * 0.36, 16.0, 0.26, 0.9) + 1.0 * bump(
                a, z, w * 0.76, 10.4, 0.24, 1.3
            )
            r += 0.8 * bump(a, z, w * 0.17, 8.9, 0.07, 0.8) - 0.5 * bump(
                a, z, w * (0.26 + 0.045 * (9 - z)), 7.6, 0.05, 1.8
            )
        r += -2.7 * eyes - 1.5 * cheek
        r += 1.5 * bump(a, z, 0, 13, 0.08, 2.4) + 2.7 * bump(a, z, 0, 9.8, 0.1, 1.7)
        r += (
            0.55 * bump(a, z, 0, 6.6, 0.26, 0.5)
            - 1.0 * bump(a, z, 0, 5.7, 0.3, 0.32)
            + 0.6 * bump(a, z, 0, 4.8, 0.24, 0.55)
            + 0.9 * bump(a, z, 0, 2.6, 0.26, 1.1)
        )
        for k, line in enumerate((18, 19.2)):
            r -= 0.25 * bump(a, z, 0, line + 0.3 * sin(5 * a + k), 0.4, 0.2)
        return r, eyes, cheek

    def place(a, z):
        r, eyes, cheek = put(a, z)
        p = (1.4 + r * cos(a), r * sin(a), z)
        dark = min(1, 1.1 * eyes + 0.4 * cheek + 0.6 * bump(a, z, 0, 5.7, 0.28, 0.4))
        tone = 0.94 + 0.14 * kit.fractal(p[0] / 2, p[1] / 2, z / 2)
        # Under the hair the scalp is as dark as the hair.
        hair = kit.fade((abs(a) - 0.5 - 0.5 * kit.fade((19 - z) / 6)) * 7) * kit.fade(
            (z - 4) / 4
        )
        hair = max(hair, kit.fade((z - 23.6 + 0.8 * sin(7 * a)) / 1.4))
        skin = kit.mix(
            kit.shade(kit.rgb("a9acb4"), tone), kit.rgb("1b1b22"), 0.9 * kit.fade(dark)
        )
        return p, kit.mix(skin, kit.rgb("2a2a31"), hair)

    loft("Flesh", zs, 128, place)
    for w in (-1, 1):
        x = 7.9
        kit.stone(
            Random(3), (x - 0.7, w * 3.2, 13.3), 1.32, "c9ced8", finish="Flesh", flat=1
        )
        kit.stone(
            Random(4), (x + 0.42, w * 3.25, 13.2), 0.5, "10131a", finish="Void", flat=1
        )
        # Heavy lids, brows, ears.
        kit.bar(
            [
                (x + 0.2, w * 1.7, 14.0),
                (x + 0.75, w * 3.2, 14.7),
                (x - 0.3, w * 4.9, 13.9),
            ],
            [0.5, 0.85, 0.5],
            "8f929b",
            finish="Flesh",
            n=9,
        )
        kit.bar(
            [
                (x + 0.1, w * 1.9, 12.4),
                (x + 0.4, w * 3.2, 11.8),
                (x - 0.4, w * 4.7, 12.4),
            ],
            [0.4, 0.62, 0.4],
            "85888f",
            finish="Flesh",
            n=9,
        )
        kit.bar(
            [
                (-0.6, w * 7.0, 9),
                (-0.8, w * 8.1, 11),
                (-1.4, w * 8.5, 14),
                (-1.2, w * 7.4, 15.6),
            ],
            [0.6, 1.1, 1.3, 0.6],
            "9a9da5",
            finish="Flesh",
            n=10,
            flat=0.6,
        )
        for k in range(16):
            t = k / 15
            kit.bar(
                [
                    (x + 1.6 - 1.4 * t, w * (1.2 + 4.2 * t), 15.8 + 0.5 * sin(pi * t)),
                    (x + 1.7 - 1.6 * t, w * (2.2 + 4.3 * t), 16.4 + 0.3 * sin(pi * t)),
                ],
                [0.3, 0.08],
                "3b3c44",
                finish="Coat",
                n=8,
            )
    rng = Random(12)
    # Lank hair to the shoulders, and a short beard.
    for k in range(460):
        a = rng.uniform(0.5, tau - 0.5)
        z = rng.uniform(17, 26) if 0.75 < a < tau - 0.75 else rng.uniform(22, 26)
        long = rng.uniform(18, 34) if abs(a - pi) < 1.9 else rng.uniform(14, 24)
        line, radii = [], []
        for j in range(8):
            t = j / 7
            down = z - long * t**1.15
            r = (
                put(a, max(1.0, min(26, down)))[0]
                if down > 5
                else put(a, 5)[0] + (5 - down) * 0.12
            )
            r += 0.9 + 0.7 * rng.random() * t
            line.append((1.4 + r * cos(a), r * sin(a) * 1.03, down))
            radii.append(0.42 * (1 - 0.8 * t) + 0.06)
        kit.bar(
            line,
            radii,
            rng.choice(("34353d", "43444e", "5a5b66", "2a2a31")),
            finish="Coat",
            n=8,
        )
    for k in range(150):
        a = rng.gauss(0, 0.5)
        z = rng.uniform(1.4, 5.0) if abs(a) < 0.5 else rng.uniform(2, 8)
        r = put(a, z)[0]
        base = Vector((1.4 + (r - 0.2) * cos(a), (r - 0.2) * sin(a), z))
        drop = rng.uniform(2.5, 6.5)
        kit.bar(
            [
                tuple(base),
                tuple(base + Vector((1.0 * cos(a), 0.9 * sin(a), -drop * 0.45))),
                tuple(base + Vector((0.7 * cos(a), 0.5 * sin(a), -drop))),
            ],
            [0.34, 0.28, 0.06],
            rng.choice(("43444e", "5a5b66", "777885")),
            finish="Coat",
            n=8,
        )
    b.export(OUT, "Head")


# What stands about the house.
def flame(at, high, name=None):
    """A still flame. Its light flickers instead."""
    x, y, z = at

    def place(a, h):
        t = (h - z) / high
        r = high * 0.17 * sin(pi * min(1, t**0.62)) * (1 - 0.35 * t) + 0.02
        core = kit.fade(1 - abs(t - 0.3) * 1.6)
        return (x + r * cos(a), y + r * sin(a), h), (
            *kit.mix((1, 0.34, 0.05), (1, 0.8, 0.4), core),
            1,
        )

    loft("Flame", [z + high * k / 14 for k in range(15)], 14, place)
    if name:
        b.export(OUT, name)


def lamp():
    rng = Random(31)
    iron = "4b4541"
    # Three feet, a shaft with a twist in it, a tray and an oil lamp under glass.
    for k in range(3):
        a = tau * k / 3 + 0.5
        c, s = cos(a), sin(a)
        kit.bar(
            [
                (2 * c, 2 * s, 21),
                (9 * c, 9 * s, 17),
                (15 * c, 15 * s, 5),
                (20 * c, 20 * s, 1.4),
                (24 * c, 24 * s, 2.6),
            ],
            [1.5, 1.6, 1.5, 1.4, 1.9],
            iron,
            n=9,
        )
    kit.bar(
        [(0, 0, 14), (0, 0, 24), (0, 0, 60), (0, 0, 140)],
        [2.2, 1.7, 1.5, 1.5],
        iron,
        n=12,
    )
    for z in (24, 74, 122, 138):
        kit.bar(
            [(0, 0, z - 1.8), (0, 0, z), (0, 0, z + 1.8)],
            [1.8, 3.1, 1.8],
            "5f5853",
            n=14,
        )
    for k in range(4):
        twist = [
            (2.1 * cos(tau * (k / 4 + t)), 2.1 * sin(tau * (k / 4 + t)), 78 + 40 * t)
            for t in [j / 16 for j in range(17)]
        ]
        kit.bar(twist, 0.7, iron, n=6)
    kit.bar([(0, 0, 139), (0, 0, 141), (0, 0, 142.6)], [4, 11.5, 12.4], iron, n=24)
    brass = "a5854c"
    kit.bar(
        [
            (0, 0, 143),
            (0, 0, 144.5),
            (0, 0, 149),
            (0, 0, 153),
            (0, 0, 156),
            (0, 0, 157.6),
        ],
        [6.4, 7.4, 8.6, 7.4, 3.6, 4.4],
        brass,
        finish="Brass",
        n=24,
    )
    kit.bar(
        [(4.0, 0, 157), (7.4, 0, 157), (8.4, 0, 157)],
        [0.5, 0.5, 1.6],
        brass,
        finish="Brass",
        n=10,
    )
    kit.bar([(0, 0, 157), (0, 0, 160)], [1.5, 1.2], "4d463c", finish="Canvas", n=10)

    def chimney(a, z):
        t = (z - 157) / 32
        r = 3.6 + 2.5 * sin(pi * min(1, t * 1.7)) * (t < 0.6) + 0.25 * (t > 0.95)
        return (r * cos(a), r * sin(a), z), (
            0.75,
            0.78,
            0.76,
            0.12 + 0.3 * kit.fade((t - 0.7) * 3),
        )

    loft("Glass", [157 + 32 * k / 20 for k in range(21)], 24, chimney)
    # The flint and steel hang from the tray on a cord.
    kit.bar(
        [(11, 3, 141), (12.4, 3.2, 132), (12, 3, 121)],
        0.3,
        "8d7a55",
        finish="Canvas",
        n=5,
    )
    kit.stone(rng, (12, 3, 118.6), 2.3, "3c3d42", flat=1)
    b.export(OUT, "LampStand")
    flame((0, 0, 160), 11, "LampFlame")


def hearth():
    rng = Random(32)
    for y in (-34, 0, 34):
        kit.bar([(-30, y, 12), (22, y, 12)], 1.3, wood.IRON, n=8)
        kit.bar(
            [(-28, y, 0), (-30, y, 13), (-31, y, 24)], [1.5, 1.5, 2.2], wood.IRON, n=9
        )
    for y, x, z, a in (
        (-22, -4, 19, 0.1),
        (3, 6, 19, -0.12),
        (24, -8, 19, 0.05),
        (-10, 0, 31, -0.5),
        (12, 2, 32, 0.45),
    ):
        c, s = cos(a), sin(a)
        ends = (
            (x - 26 * s, y - 26 * c, z),
            (x + 26 * s, y + 26 * c, z + rng.uniform(-1, 2)),
        )
        kit.log(
            rng,
            *ends,
            rng.uniform(5.4, 7),
            rng.choice(("4a4038", "37302b", "5b4c3f")),
            n=16,
        )
    wood.mound(
        rng, (-4, 0, 0), (32, 44), 9, 26, sizes=(1.5, 4), tints=("4a4642", "2b2927")
    )
    b.export(OUT, "HearthFire")
    for x, y, high in (
        (-6, -20, 34),
        (2, -4, 46),
        (-8, 12, 38),
        (3, 25, 28),
        (-14, 0, 24),
        (6, -30, 20),
    ):
        flame((x, y, 26), high)
    b.export(OUT, "HearthFlame")


def candle():
    def wax(a, z):
        t = z / 15
        r = (
            1.9
            + 0.5 * kit.fade(1 - t * 6)
            + 0.22 * kit.fractal(2 * cos(a), 2 * sin(a), z / 5)
            + 0.4 * max(0, sin(3 * a + 1)) * kit.fade((t - 0.4) * 2)
        )
        if z > 14.6:
            r *= 0.55
        return (r * cos(a), r * sin(a), z), kit.shade(
            kit.rgb("e8dcba"), 0.86 + 0.14 * t
        )

    loft("Wax", [15 * k / 24 for k in range(25)], 20, wax)
    kit.bar([(0, 0, 14.2), (0, 0, 15)], [1.6, 0.2], "d9cba2", finish="Wax", n=14)
    kit.bar(
        [(0, 0, 14.6), (0.2, 0, 16), (0.7, 0, 17)],
        [0.24, 0.22, 0.16],
        "2a241e",
        finish="Strap",
        n=6,
    )
    kit.bar(
        [(0, 0, -0.4), (0, 0, 0.3), (0, 0, 1)],
        [5, 6.4, 6.9],
        "8b7a58",
        finish="Brass",
        n=26,
    )
    kit.bar(
        [(6, 0, 0.6), (9.6, 0, 1.6), (10.6, 0, 3.4), (8.2, 0, 3.6)],
        [0.6, 0.6, 0.6, 0.4],
        "8b7a58",
        finish="Brass",
        n=8,
    )


def door():
    """The study door. Its hinges are at -Y. X is the way through it."""
    rng = Random(33)
    for k in range(5):
        y = -58 + 116 * (k + 0.5) / 5
        kit.board(
            rng,
            (0, y, 1),
            (0, y, 206),
            22.6,
            5,
            (1, 0, 0),
            ("523e2d", "5e4732", "4a3626")[k % 3],
        )
    wood.box("MineTimber", (0, 0, 103), (2.4, 113, 203), "3a2b1e")
    for way in (-1, 1):
        for z in (26, 104, 182):
            kit.board(
                rng,
                (way * 3.4, -57, z),
                (way * 3.4, 57, z),
                14,
                3,
                (way, 0, 0),
                "4a3626",
            )
        for z in (26, 182):
            kit.bar(
                [(way * 5.2, -58, z), (way * 5.2, 20, z), (way * 5.2, 34, z)],
                [2.8, 2.4, 0.8],
                wood.IRON,
                flat=0.3,
                n=8,
            )
            for y in (-46, -18, 8):
                kit.stone(rng, (way * 6, y, z), 1.4, "7d746d", finish="Forged", flat=1)
        kit.bar(b.circle((0, 0, 0), 4.4, 16), 0.8, "a5854c", finish="Brass", n=8)
        ring_ = kit.group[-1]
        ring_.data.transform(
            Matrix.Translation((way * 0.062, -0.44, 1.0))
            @ Matrix.Rotation(pi / 2, 4, "Y")
        )
        wood.box("Forged", (way * 4.6, 44, 112), (1.4, 11, 19), "5f5853")
        wood.box("Void", (way * 5.5, 44, 108), (0.3, 1.6, 4.4), "050505")
    b.export(OUT, "InnerDoor")


def candlesticks():
    for y in (-8, 9):
        rows = (
            (0, 6.6),
            (0.8, 7),
            (1.8, 6.4),
            (3, 3),
            (4.4, 1.6),
            (7, 2.5),
            (9, 1.5),
            (13, 1.25),
            (17, 2.3),
            (19, 1.3),
            (22, 1.5),
            (23.4, 3.6),
            (24.4, 3.8),
            (24.9, 2.2),
            (27.4, 2.1),
            (27.6, 1.6),
        )
        kit.bar(
            [(0, y, z) for z, _ in rows],
            [r for _, r in rows],
            "c9ccd1",
            finish="Silver",
            n=28,
        )
        mesh = kit.group[-1].data
        for vertex, colour in zip(mesh.vertices, mesh.color_attributes[-1].data):
            p = vertex.co * 100
            black = kit.fade(0.45 + kit.fractal(p.x / 3, p.y / 3, p.z / 4))
            colour.color_srgb = (
                *kit.mix((0.8, 0.8, 0.8), (0.2, 0.19, 0.2), 0.8 * black),
                1,
            )


def sabre():
    """The hand is at the origin and the blade runs along +Z, curving back to -X. The edge faces +X."""
    count = 40
    back = lambda t: -11 * t**2.1  # noqa: E731
    for side in (-1, 1):
        rows, tones = [], []
        for k in range(count + 1):
            t = k / count
            z = 9 + 82 * t
            wide = (
                3.3
                * (1 - 0.34 * t)
                * (1 if t < 0.88 else ((1 - t) / 0.12) ** 0.7 + 0.02)
            )
            x = back(t) + 1.0
            row = []
            for s, y in (
                (-1, 0.34),
                (-0.6, 0.34),
                (-0.42, 0.14),
                (0.0, 0.14),
                (0.18, 0.32),
                (1, 0.02),
            ):
                row.append((x + wide * s * 0.62, side * y * (1 - 0.5 * t), z))
            rows.append(row if side > 0 else row[::-1])
            tone = [
                kit.shade((0.84, 0.86, 0.9), 0.8 + 0.12 * kit.fractal(z / 5, s, side))
                for s in range(6)
            ]
            tone[-1 if side > 0 else 0] = (0.97, 0.98, 1)
            tones.append(tone)
        for flip in (False, True):
            r = [q[::-1] for q in rows] if flip else rows
            c = [q[::-1] for q in tones] if flip else tones
            kit.surface("Blade", r, [[(p[0] / 20, p[2] / 40) for p in q] for q in r], c)
    # The grip, wired, with a brass knuckle bow, a cross and a pommel like a bird's head.
    kit.bar(
        [(0.6, 0, -8.6), (0.3, 0, -4), (0, 0, 1), (0.2, 0, 7.4)],
        [1.5, 1.75, 1.6, 1.7],
        "2b2320",
        finish="Strap",
        n=16,
        flat=0.8,
    )
    wire = [
        (0.2 + 1.8 * cos(tau * t * 11), 1.5 * sin(tau * t * 11), -7.6 + 14 * t)
        for t in [k / 132 for k in range(133)]
    ]
    kit.bar(wire, 0.2, "b89a58", finish="Brass", n=5)
    kit.bar(
        [(-6, 0, 9.6), (-3, 0, 8.6), (0, 0, 8.2), (4, 0, 8.2), (6.6, 0, 7.4)],
        [1.5, 0.9, 1.5, 1.0, 0.8],
        "c09a50",
        finish="Brass",
        n=12,
    )
    kit.bar(
        [(6.6, 0, 7.4), (7.6, 0, 3), (7.0, 0, -3), (4.6, 0, -8), (1.4, 0, -10.4)],
        [0.8, 0.75, 0.75, 0.75, 0.9],
        "c09a50",
        finish="Brass",
        n=10,
    )
    kit.bar(
        [(0.8, 0, -8.4), (0.6, 0, -10), (-0.6, 0, -11.6), (-2.2, 0, -11.4)],
        [1.7, 2.0, 1.7, 0.7],
        "c09a50",
        finish="Brass",
        n=14,
    )


def portrait(name, view, roll):
    """Photograph the open group as the game will finish it, then leave it as it was."""
    looks = dict(
        Wax=(0.45, 0),
        Brass=(0.32, 0.9),
        Silver=(0.28, 0.95),
        Blade=(0.22, 0.95),
        Strap=(0.6, 0),
        Canvas=(0.9, 0),
    )
    kept = []
    for shown in kit.group:
        slot = shown.data.materials[0].name.split(".")[0]
        kept.append(shown.data.materials[0])
        rough, metal = looks[slot]
        mat = bpy.data.materials.new("Studio")
        mat.use_nodes = True
        nodes, link = mat.node_tree.nodes, mat.node_tree.links.new
        shader = nodes["Principled BSDF"]
        shader.inputs["Roughness"].default_value = rough
        shader.inputs["Metallic"].default_value = metal
        tint = nodes.new("ShaderNodeVertexColor")
        tint.layer_name = "Dye"
        link(tint.outputs["Color"], shader.inputs["Base Color"])
        grain, relief = nodes.new("ShaderNodeTexNoise"), nodes.new("ShaderNodeBump")
        grain.inputs["Scale"].default_value = 90
        relief.inputs["Strength"].default_value = 0.12
        link(grain.outputs[0], relief.inputs["Height"])
        link(relief.outputs["Normal"], shader.inputs["Normal"])
        shown.data.materials[0] = mat
    corners = [
        shown.matrix_world @ v.co for shown in kit.group for v in shown.data.vertices
    ]
    photograph(corners, view, roll, OUT / f"Portrait{name}.png")
    for shown, mat in zip(kit.group, kept):
        shown.data.materials[0] = mat
    for extra in [o for o in bpy.data.objects if o.type in ("CAMERA", "LIGHT")]:
        bpy.data.objects.remove(extra)


def turn(matrix):
    for shown in kit.group:
        shown.data.transform(matrix)


def main():
    skull()
    ribs()
    pelvis()
    bone_hand()
    foot()
    hatchet()
    long_bone("UpperArm", 30, 1.45)
    long_bone("Forearm", 26, 1.35, pair=True)
    long_bone("Thigh", 43, 2.0, heads=2)
    long_bone("Shin", 40, 1.75, heads=2)
    shroud()
    fingers("Shade", "dfeaf8", 0.92, 15, "ShadeHand")
    orm_robe()
    orm_head()
    fingers("Flesh", "a2a6ae", 1.0, 11, "Palm")
    lamp()
    hearth()
    door()
    candle()
    portrait("Candle", (1, -0.6, 0.5), 0)
    b.export(OUT, "Candle")
    flame((0.6, 0, 16), 6.5, "CandleFlame")
    candlesticks()
    portrait("Candlesticks", (1, -0.35, 0.35), 0)
    b.export(OUT, "Candlesticks")
    sabre()
    portrait("Sabre", (0, -1, 0.1), -45)
    b.export(OUT, "HeldSabre")
    sabre()
    # Lying on a rack.
    turn(Matrix.Translation((0, 0, 0.015)) @ Matrix.Rotation(pi / 2, 4, "X"))
    b.export(OUT, "Sabre")


main()
