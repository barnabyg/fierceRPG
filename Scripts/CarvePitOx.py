"""Pit Ox authoring. Centimetres, +X forward, Z up, one export per moving pivot."""

from math import cos, exp, pi, sin, tau
from pathlib import Path
from random import Random
import json
import sys

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from Humans.textures import wrapped_noise, save_rgb  # noqa: E402
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[sys.argv.index("--") + 1])
from Plate.carving import block, chain, dye, relief_normal, tube, write  # noqa: E402
from Plate.pelt import Swatches, brindle, coat, oval, skin  # noqa: E402

rng = Random(491)
part = Swatches()
brindle(part)
part.material("Sable", 0.55, fill=0.02)

v, u = np.indices((512, 512)) / 512
noise = wrapped_noise(u, v, 491)


bone = noise(4, 70) + 0.4 * noise(90)
save_rgb(
    part, "BoneColour", [0.86 + 0.04 * bone + 0.05 * noise(11) + 0.03 * noise(150)] * 3
)
relief_normal(part, "BoneNormal", bone, 0.22)
part.material("Ivory", 0.62, texture="BoneColour", normal="BoneNormal", fill=0.02)
# Oak worn by the neck, with the grain along the beam.
grain = noise(110, 3) + 0.6 * noise(40, 2) + 0.3 * noise(150)
save_rgb(
    part,
    "OakColour",
    [c + s * grain for c, s in ((0.72, 0.15), (0.7, 0.14), (0.67, 0.13))],
)
relief_normal(part, "OakNormal", grain, 0.7)
part.material("YokeOak", 0.74, texture="OakColour", normal="OakNormal", fill=0.02)
# Forged iron, pitted, with rust in the low places.
pits = noise(16) + 0.7 * noise(60) + 0.5 * noise(140)
rust = np.clip(0.5 + 0.9 * noise(7) + 0.4 * noise(33), 0, 1)
save_rgb(
    part,
    "IronColour",
    [
        a * (1 - rust) + b * rust + 0.05 * pits
        for a, b in ((0.52, 0.55), (0.53, 0.36), (0.56, 0.25))
    ],
)
relief_normal(part, "IronNormal", pits, 0.5)
part.material(
    "WroughtIron",
    0.56,
    texture="IronColour",
    normal="IronNormal",
    metallic=0.7,
    fill=0.02,
)
meshes: list[str] = []

hide = "7c7064"
dun = "93836f"
shade = "4c443f"
pale = "b3a48d"
ivory = "dccfb2"
horn = "8f8168"
timber = "8a6b4a"
iron = "b7b4b0"
leather = "4b342a"


def export(name):
    cuts.export(name, colors_type="LINEAR")
    meshes.append(name)


# A wasted barrel: high hips and withers, a sunken back and a drawn-up belly.
BARREL = [
    (-106, 0, 14, 4, 6),
    (-103, 0, 13, 13, 15),
    (-96, 0, 9, 21, 25),
    (-84, 0, 6, 27, 31),
    (-72, 0, 5, 28, 31),
    (-58, 0, 2, 22, 25),
    (-40, 0, -1, 21, 26),
    (-20, 0, -3, 25, 31),
    (2, 0, -3, 28, 34),
    (24, 0, -2, 29, 35),
    (46, 0, 1, 28, 36),
    (64, 0, 5, 25, 35),
    (80, 0, 8, 20, 30),
    (92, 0, 10, 15, 24),
    (100, 0, 11, 6, 10),
]
skin(
    BARREL,
    lambda x, y, z: shade if z > 27 or z < -26 else (dun if abs(y) > 16 else hide),
    n=40,
)
for side in (-1, 1):
    # Ribs under tight hide, broken through in one place.
    for i in range(11):
        x = -34 + 8.2 * i
        wide = float(np.interp(x, [r[0] for r in BARREL], [r[3] for r in BARREL]))
        high = float(np.interp(x, [r[0] for r in BARREL], [r[4] for r in BARREL]))
        middle = float(np.interp(x, [r[0] for r in BARREL], [r[2] for r in BARREL]))
        bare = side > 0 and i in (3, 4, 5)
        points = []
        for k in range(10):
            a = 0.32 + k * 0.235
            out = 1.035 if bare else 0.985
            points.append(
                (
                    x - 5.5 * sin(a) + 3 * a,
                    side * wide * out * sin(a),
                    middle + high * out * cos(a),
                )
            )
        tube(
            points,
            [1.2, 1.9, 2.2, 2.3, 2.3, 2.3, 2.2, 2.0, 1.7, 1.0],
            ivory if bare else pale,
            "Ivory" if bare else "Pelt",
            8,
        )
    if side > 0:
        skin(
            [
                (-14, side * 20, -1, 1, 6),
                (-9, side * 23.6, 0, 3.6, 13),
                (3, side * 25.6, 0, 3.8, 16),
                (13, side * 26, 1, 3.6, 13),
                (19, side * 25, 2, 1, 6),
            ],
            "241a17",
            "Sable",
            n=20,
        )
    # Hip bones and shoulder blades stand up through the hide.
    skin(
        [
            (-88, side * 17, 24, 3, 3),
            (-80, side * 19, 29, 8, 7),
            (-70, side * 20, 28, 8, 7),
            (-60, side * 16, 21, 3, 3),
        ],
        pale,
        n=16,
    )
    skin(
        [
            (47, side * 18, -14, 4, 9),
            (58, side * 21, -4, 8, 17),
            (68, side * 19, 10, 8, 19),
            (76, side * 14, 24, 5, 10),
        ],
        hide,
        n=18,
    )
# The spine, one knuckle at a time.
for i in range(23):
    x = -98 + 8.2 * i
    top = float(np.interp(x, [r[0] for r in BARREL], [r[2] + r[4] for r in BARREL]))
    oval(x, 0, top - 0.5, 3.1, 2.3, 3.4, pale, n=10)
# What is left of the coat: strips along the back, the hips and the brisket.
for _ in range(620):
    x = rng.choice((rng.uniform(-90, 90), rng.uniform(20, 92), rng.uniform(-90, -60)))
    a = rng.choice((rng.gauss(0, 0.5), rng.gauss(pi, 0.45)))
    coat(
        rng,
        BARREL,
        x,
        a,
        rng.uniform(7, 15),
        rng.uniform(1.0, 1.8),
        rng.choice((shade, hide, "5b5149", dun)),
        rng.uniform(0.02, 0.12),
    )
# Harness: a girth, a back strap, and the traces that run from the yoke to the swingletree.
for x, wide in ((34, 7), (-52, 5)):
    rows = []
    for d in (-wide / 2 - 0.6, -wide / 2, wide / 2, wide / 2 + 0.6):
        at = x + d
        rows.append(
            tuple(
                [at, 0]
                + [
                    float(np.interp(at, [r[0] for r in BARREL], [r[k] for r in BARREL]))
                    + (0 if k == 2 else 2.6 if abs(d) <= wide / 2 else 0.4)
                    for k in (2, 3, 4)
                ]
            )
        )
    skin(rows, leather, "Sable", n=36)
    for k in range(14):
        a = tau * (k + 0.5) / 14
        r = rows[1]
        oval(
            x,
            (r[3] + 0.3) * sin(a),
            r[2] + (r[4] + 0.3) * cos(a),
            1.2,
            1.2,
            1.2,
            iron,
            "WroughtIron",
            n=8,
        )
for side in (-1, 1):
    chain((92, side * 27, 2), (34, side * 32.5, -4), 3, 12)
    chain((34, side * 32.5, -4), (-52, side * 27, -6), 5, 17)
    chain((-52, side * 27, -6), (-108, side * 25, -22), 4, 11)
    oval(34, side * 32, -4, 4, 2, 4, iron, "WroughtIron")
    oval(-52, side * 26, -6, 3.6, 2, 3.6, iron, "WroughtIron")
tube(
    [(-108, -30, -22), (-109, 0, -21), (-108, 30, -22)],
    [2.4, 3.2, 2.4],
    timber,
    "YokeOak",
)
for side in (-1, 0, 1):
    tube(
        [
            (-108, side * 25 - 3.4, -22),
            (-108.5, side * 25, -18.4),
            (-108, side * 25 + 3.4, -22),
            (-108.5, side * 25, -25.6),
            (-108, side * 25 - 3.4, -22),
        ],
        0.9,
        iron,
        "WroughtIron",
        6,
    )
# One end of the drag chain still hangs from it.
chain((-109, 0, -24), (-116, 3, -66), 0, 9, 4)
export("Barrel")

# Neck and skull. The hide has gone from the face.
NECK = [
    (-16, 0, -2, 14, 22),
    (-4, 0, -1, 17, 25),
    (12, 0, -2, 16, 22),
    (28, 0, -4, 14, 19),
    (42, 0, -7, 13, 17),
    (52, 0, -10, 13, 15),
    (58, 0, -11, 9, 10),
]
skin(NECK, lambda x, y, z: shade if z > 12 or z < -20 else hide, n=30)
for _ in range(330):
    coat(
        rng,
        NECK,
        rng.uniform(-8, 56),
        rng.choice((rng.gauss(0, 0.6), rng.gauss(pi, 0.6), rng.uniform(-3, 3))),
        rng.uniform(7, 14),
        rng.uniform(1.0, 1.8),
        rng.choice((shade, hide, "5b5149", dun)),
        0.14,
    )
SKULL = [
    (48, 0, -8, 9, 9),
    (52, 0, -7, 15, 12),
    (60, 0, -9, 17, 13),
    (68, 0, -14, 15, 13),
    (78, 0, -21, 11.5, 11.5),
    (90, 0, -29, 9.6, 9.6),
    (101, 0, -36, 9.8, 8.4),
    (107, 0, -40, 8.6, 6.4),
    (110, 0, -42, 5, 3.4),
]
skin(SKULL, lambda x, y, z: "c4b495" if z < -30 else ivory, "Ivory", n=30)
for side in (-1, 1):
    # Brow and cheek ridges round an empty socket.
    skin(
        [
            (55, side * 11, 1, 2, 2),
            (62, side * 15.4, -2, 4.4, 3.4),
            (70, side * 15, -8, 4, 3),
            (76, side * 12, -14, 2, 1.6),
        ],
        ivory,
        "Ivory",
        n=14,
    )
    skin(
        [
            (57, side * 14, -17, 2, 2.4),
            (67, side * 15.4, -20, 3, 3),
            (78, side * 12.4, -26, 2.6, 2.6),
            (90, side * 9.4, -32, 1.4, 1.6),
        ],
        "cdbd9e",
        "Ivory",
        n=14,
    )
    oval(65.5, side * 13.6, -11.4, 5.2, 4.2, 5, "1c1412", "Sable", n=18)
    # A coal-dull spark far back in it.
    oval(66.6, side * 16.6, -11.4, 1.5, 1.0, 1.5, "8f6a35", "Sable", n=10)
    oval(106, side * 4.6, -36.4, 4.2, 2.4, 2.6, "221815", "Sable", n=14)
    # Teeth along the upper jaw.
    for i in range(6):
        block(
            82 + 3.6 * i,
            side * 6.6,
            -37.6 - 1.9 * i,
            3.1,
            2.4,
            4.6,
            "cfc09c",
            "Ivory",
            0.6,
        )
    # Long horns, out and forward, one broken short.
    full: list[tuple[float, float, float]] = [
        (53, side * 12, -1),
        (52, side * 22, 2),
        (54, side * 34, 6),
        (61, side * 44, 12),
        (71, side * 50, 20),
        (82, side * 51, 28),
        (90, side * 49, 33),
    ]
    radii = [5.2, 5.0, 4.4, 3.7, 2.8, 1.6, 0.35]
    if side < 0:
        full = full[:5] + [(74.5, side * 51, 21.5)]
        radii = [5.2, 5.0, 4.4, 3.7, 3.0, 2.2]
    tube(full, radii, horn, "Ivory", 14)
    for k in range(4):
        tube(
            [
                (52.4, side * (17 + 3 * k), 0.4 + 0.9 * k),
                (52.5, side * (18.2 + 3 * k), 0.8 + 0.9 * k),
            ],
            5.5 - 0.15 * k,
            "7a6d57",
            "Ivory",
            14,
        )
    # A torn ear hangs behind each horn.
    skin(
        [
            (49, side * 13, -8, 3, 2.4),
            (46, side * 20, -12, 5, 2),
            (44, side * 27, -17, 3.4, 1.2),
            (43, side * 31, -21, 0.6, 0.5),
        ],
        shade,
        n=12,
    )
# The lower jaw hangs on scraps of hide.
for side in (-1, 1):
    skin(
        [
            (58, side * 11, -22, 3, 7),
            (66, side * 10, -31, 2.6, 5),
            (80, side * 7.4, -39, 2.4, 3.8),
            (94, side * 5, -46, 2.4, 3),
            (102, side * 3, -49, 2.2, 2),
        ],
        "c9b998",
        "Ivory",
        n=14,
    )
skin(
    [(97, 0, -47, 5, 2), (103, 0, -49.5, 6, 2.2), (107, 0, -50.5, 4, 1.4)],
    "c9b998",
    "Ivory",
    n=14,
)
# Nose ring, on a scrap of chain.
tube(
    [(109, 6 * cos(tau * k / 14), -46 + 6 * sin(tau * k / 14)) for k in range(16)],
    0.9,
    iron,
    "WroughtIron",
    8,
)
chain((109, 0, -52), (105, 1, -72), 0, 6, 3)

# The yoke: an oak beam as broad as the road is safe, shod in iron along its whole face.
beam = []
for y, high, deep, lift in (
    (-60, 6, 6, 1),
    (-57, 9, 8, 1),
    (-40, 11, 9, 2),
    (-22, 13, 10, 5),
    (0, 12, 10, 8),
    (22, 13, 10, 5),
    (40, 11, 9, 2),
    (57, 9, 8, 1),
    (60, 6, 6, 1),
):
    beam.append(
        [
            (22 + deep * a, y, 18 + lift + high * b)
            for a, b in (
                (-1, -0.7),
                (-0.7, -1),
                (0.7, -1),
                (1, -0.7),
                (1, 0.7),
                (0.7, 1),
                (-0.7, 1),
                (-1, 0.7),
            )
        ]
    )
cuts.loft(beam, "YokeOak", 0.6, 70)
dye(timber)
for side in (-1, 1):
    # Three broad straps bent over the beam, and a plate along its face.
    for y, high in ((16, 13.4), (36, 11.8), (54, 9.8)):
        block(22, side * y, 21, 21.5, 7, 2 * high + 2.4, iron, "WroughtIron", 1)
        for z in (-0.55, 0.55):
            oval(
                33.2, side * y, 21 + z * high, 1.5, 1.7, 1.7, iron, "WroughtIron", n=10
            )
    block(32.6, side * 35, 19.6, 3, 46, 15, iron, "WroughtIron", 1.2)
    # A blunt spike on each end, from hauling tubs that did not want to move.
    skin(
        [
            (31, side * 45, 19.6, 5, 5),
            (37, side * 45, 19.6, 4.4, 4.4),
            (45, side * 45, 19.6, 1.4, 1.4),
        ],
        iron,
        "WroughtIron",
        n=8,
    )
    # Bows round the neck, pinned above the beam.
    tube(
        [
            (22, side * 15, 36),
            (22, side * 17, 14),
            (22, side * 19, -8),
            (22, side * 15, -25),
            (22, side * 7, -32),
            (22, 0, -33.4),
        ],
        2.6,
        timber,
        "YokeOak",
    )
    oval(22, side * 15, 37, 3.4, 3.4, 2, iron, "WroughtIron")
    chain((20, side * 57, 16), (0, side * 27, -10), 5, 9)
tube(
    [(34, 8 * cos(tau * k / 14), 19 + 8 * sin(tau * k / 14)) for k in range(16)],
    1.8,
    iron,
    "WroughtIron",
    8,
)
export("Head")

TAIL = [
    (3, 0, 1, 5, 5),
    (-5, 0, -2, 4, 4),
    (-10, 0, -16, 2.8, 2.8),
    (-12, 0, -34, 2.2, 2.2),
    (-13, 0, -52, 1.8, 1.8),
]
tube([(r[0], 0, r[2]) for r in TAIL], [5, 4, 2.8, 2.2, 1.6], hide, "Pelt", 12)
for _ in range(26):
    a, loose = rng.uniform(0, tau), rng.uniform(0.5, 3)
    tube(
        [
            (-13, 0, -49),
            (-13 + loose * cos(a), loose * sin(a), -62),
            (-14 + 1.7 * loose * cos(a), 1.7 * loose * sin(a), -72 - rng.uniform(0, 9)),
        ],
        [1.1, 1.0, 0.15],
        rng.choice((shade, "38302c")),
        "Pelt",
        6,
    )
export("Tail")

for rear in (False, True):
    rows = (
        [
            (0, 2, -44, 7, 6),
            (-2, 2, -36, 8, 6.4),
            (0, 2, -24, 13, 8),
            (0, 1, -10, 18, 10),
            (0, -1, 4, 18, 11),
            (-2, -3, 15, 12, 8),
            (-2, -3, 19, 4, 3),
        ]
        if rear
        else [
            (0, 3, -44, 6.4, 6),
            (0, 3, -38, 7, 6.4),
            (0, 2, -26, 9, 7.4),
            (0, 1, -12, 12, 9),
            (0, 0, 2, 13, 10),
            (0, -2, 12, 9, 7),
            (0, -2, 16, 3, 3),
        ]
    )
    skin(rows, lambda x, y, z: shade if z < -30 else hide, vertical=True, n=22)
    for i in range(70):
        pz = rng.uniform(-40, 12)
        wide = float(np.interp(pz, [r[2] for r in rows], [r[4] for r in rows]))
        depth = float(np.interp(pz, [r[2] for r in rows], [r[3] for r in rows]))
        bearing = rng.uniform(-pi, pi)
        px, py = depth * cos(bearing) * 0.96, 1 + wide * sin(bearing) * 0.96
        tube(
            [
                (px, py, pz),
                (px * 1.1, py * 1.12, pz - 5),
                (px * 1.08, py * 1.1, pz - 10),
            ],
            [1.3, 1.1, 0.15],
            rng.choice((shade, hide, dun, "5b5149")),
            "Pelt",
            6,
        )
    export("Haunch" if rear else "Foreleg")
    back = -7 if rear else 0
    skin(
        [
            (0, 0, 6, 3, 3),
            (0, 0, 2, 7.6, 6.6),
            (0, 0, -3, 8, 6.8),
            (back * 0.6, 0, -10, 5.4, 4.8),
            (back * 0.8, 0, -20, 4.3, 3.9),
            (back * 0.4, 0, -29, 4.6, 4.3),
            (0, 0, -33, 6.4, 5.8),
            (1, 0, -36, 6.2, 5.8),
        ],
        lambda x, y, z: shade if z < -8 else hide,
        vertical=True,
        n=18,
    )
    # A ring of long hair over a cloven, iron-shod hoof.
    for i in range(22):
        a = tau * i / 22
        tube(
            [
                (5 * cos(a), 4.6 * sin(a), -31),
                (8.4 * cos(a), 7.4 * sin(a), -36),
                (9.4 * cos(a), 8.4 * sin(a), -40.5),
            ],
            [1.7, 1.5, 0.2],
            rng.choice((shade, "5b5149", dun)),
            "Pelt",
            6,
        )
    for side in (-1, 1):
        skin(
            [
                (2.6, side * 3.7, -43.6, 9.6, 3.7),
                (2.4, side * 3.7, -42, 9.6, 3.8),
                (1.6, side * 3.6, -38, 7.6, 3.6),
                (0.6, side * 3.2, -34, 5.6, 3.0),
            ],
            "4a4038",
            "Ivory",
            vertical=True,
            n=16,
        )
        skin(
            [
                (2.7, side * 3.8, -44, 10.2, 4.1),
                (2.7, side * 3.8, -42.4, 10.2, 4.1),
            ],
            iron,
            "WroughtIron",
            vertical=True,
            n=16,
        )
    export("Hock" if rear else "Shank")


def ring_out(t, partials):
    return (
        sum(g * exp(-d * t) * sin(tau * f * t) for f, g, d in partials)
        if t >= 0
        else 0.0
    )


LINK = [(1840, 1, 34), (2790, 0.8, 40), (4310, 0.5, 55), (930, 0.35, 28)]
taps = Random(4911)
CLINKS = [
    (taps.uniform(0, 0.62), taps.uniform(0.82, 1.24), taps.uniform(0.3, 1))
    for _ in range(15)
]


def chains(t):
    """Slack links drawn tight."""
    return sum(
        g * ring_out((t - at) * p, LINK) for at, p, g in CLINKS if 0 <= t - at < 0.2
    )


hiss = Random(4912)
smooth = 0.0


def rails(t):
    """Iron singing underfoot, louder and higher until the ox moves."""
    global smooth
    smooth = 0.86 * smooth + 0.14 * hiss.uniform(-1, 1)
    build = min(1, t / 1.15) ** 1.5
    lift = 1 + 0.05 * build
    beat = 0.72 + 0.28 * sin(tau * (7 + 9 * build) * t)
    tone = sum(
        g * sin(tau * f * lift * t)
        for f, g in ((412, 1), (415.5, 0.9), (1093, 0.5), (1880, 0.32), (2741, 0.2))
    )
    return build * beat * tone + 0.5 * build * smooth


def hoof(t):
    """An iron shoe on stone between the sleepers."""
    return ring_out(
        t, [(74, 1.3, 26), (132, 0.8, 34), (690, 0.35, 90), (2150, 0.22, 120)]
    )


def crash(t):
    """Yoke against tub: a deep blow, the iron ringing after it and the load settling."""
    global smooth
    smooth = 0.7 * smooth + 0.3 * hiss.uniform(-1, 1)
    settle = smooth * exp(-3.2 * abs(t - 0.34)) * (t > 0.12) * 0.35
    return (
        ring_out(
            t,
            [
                (58, 1.6, 9),
                (97, 1.0, 11),
                (247, 0.8, 7),
                (391, 0.7, 5),
                (868, 0.5, 6),
                (1390, 0.3, 8),
            ],
        )
        + 1.2 * smooth * exp(-22 * t)
        + settle
    )


write("Chains", 0.85, chains, 0.6)
write("Rails", 1.45, rails, 0.8)
write("Hoof", 0.26, hoof, 0.7)
write("Crash", 1.5, crash)

(cuts.out / "materials.json").write_text(
    json.dumps(
        dict(
            folder="Mine/PitOx",
            meshes=meshes,
            slots=part.recipes,
            sounds=["Chains", "Rails", "Hoof", "Crash"],
        )
    )
)
