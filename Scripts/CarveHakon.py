"""Hakon authoring. Centimetres, +X forward, Z up, one export per moving pivot. Limbs hang along -Z."""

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
from Plate.carving import block, dye, relief_normal, rock, tube, write  # noqa: E402
from Plate.pelt import Swatches, oval, skin  # noqa: E402

z: float
rng = Random(492)
part = Swatches()
part.material("Sable", 0.55, fill=0.02)

v, u = np.indices((512, 512)) / 512
noise = wrapped_noise(u, v, 492)

# Felted wool that has soaked up fifty years of ore water and dried as hard as bark.
weave = np.sin(tau * 64 * u) * np.sin(tau * 64 * v)
stains = noise(5) + 0.6 * noise(14)
crust = np.clip(noise(30) + 0.6 * noise(75) - 0.7, 0, 1)
save_rgb(
    part,
    "WoolColour",
    [
        c + 0.1 * stains + 0.04 * weave + k * crust
        for c, k in ((0.68, 0.26), (0.67, 0.2), (0.66, 0.12))
    ],
)
relief_normal(part, "WoolNormal", 0.22 * weave + 0.7 * crust + 0.3 * noise(48), 0.7)
part.material("Wool", 0.88, texture="WoolColour", normal="WoolNormal", fill=0.02)
hidegrain = noise(70) + 0.7 * noise(140)
save_rgb(part, "HideColour", [0.72 + 0.1 * noise(8) + 0.09 * hidegrain] * 3)
relief_normal(part, "HideNormal", hidegrain, 0.35)
part.material("BootHide", 0.6, texture="HideColour", normal="HideNormal", fill=0.02)
# Skin gone grey, with ore settled in the creases.
pores = noise(120) + 0.6 * noise(220)
veins = np.abs(noise(9) + 0.5 * noise(21))
save_rgb(
    part,
    "FaceColour",
    [
        c + s * noise(12) + 0.04 * pores - k * np.exp(-9 * veins)
        for c, s, k in ((0.78, 0.07, 0.17), (0.76, 0.06, 0.12), (0.74, 0.05, 0.1))
    ],
)
relief_normal(part, "FaceNormal", 0.6 * pores - 0.8 * np.exp(-9 * veins), 0.45)
part.material("Face", 0.66, texture="FaceColour", normal="FaceNormal", fill=0.03)
facets = noise(12) + 0.8 * noise(40)
save_rgb(
    part,
    "OreColour",
    [c + s * facets for c, s in ((0.74, 0.17), (0.68, 0.15), (0.6, 0.14))],
)
relief_normal(part, "OreNormal", facets, 0.8)
part.material(
    "Ore", 0.42, texture="OreColour", normal="OreNormal", metallic=0.45, fill=0.03
)
grain = noise(110, 3) + 0.6 * noise(40, 2)
save_rgb(
    part, "AshColour", [0.76 + 0.12 * grain, 0.73 + 0.12 * grain, 0.68 + 0.11 * grain]
)
relief_normal(part, "AshNormal", grain, 0.5)
part.material("AshWood", 0.55, texture="AshColour", normal="AshNormal", fill=0.02)
pits = noise(18) + 0.7 * noise(70)
save_rgb(part, "SteelColour", [c + 0.09 * pits for c in (0.6, 0.58, 0.56)])
relief_normal(part, "SteelNormal", pits, 0.4)
part.material(
    "Steel", 0.44, texture="SteelColour", normal="SteelNormal", metallic=0.85, fill=0.02
)
meshes: list[str] = []

coat = "4f5450"
lining = "39332f"
leather = "5a4030"
flesh = "a39c90"
sunk = "6d655f"
beard = "8f8a80"
rust = "a8744a"
ores = ("b0824e", "93764f", "7f8a84", "c29a5b")
brass = "b98f4a"


def export(name):
    cuts.export(name, colors_type="LINEAR")
    meshes.append(name)


def crystals(rows, count, low, high, span=(-pi, pi)):
    """Ore grown over the outside of a loft. Heaviest where water would have run."""
    for _ in range(count):
        t = rng.uniform(0, len(rows) - 1.001)
        a, b = rows[int(t)], rows[int(t) + 1]
        f = t - int(t)
        x, y, z, wide, high_ = (p + (q - p) * f for p, q in zip(a, b))
        angle = rng.uniform(*span)
        rock(
            rng,
            x + wide * cos(angle),
            y + high_ * sin(angle),
            z,
            rng.uniform(low, high),
            rng.uniform(0.5, 1.2),
            rng.choice(ores),
            "Ore",
        )


def cloth(levels, color, folds=9, gap=0.0, thick=1.6, material="Wool", seed=0.0):
    """A hanging sheet round +Z with folds that deepen downwards. A gap leaves it open at the front."""
    n = 72
    rings = []
    for k, (z, front, side, back, depth) in enumerate(levels):
        opening = gap * (0.35 + 0.65 * k / max(1, len(levels) - 1))
        outer: list[tuple[float, float, float]] = []
        inner: list[tuple[float, float, float]] = []
        for j in range(n + 1):
            a = opening / 2 + (tau - opening) * j / n
            c, s = cos(a), sin(a)
            along = front if c > 0 else back
            r = 1 + depth * (
                sin(folds * a + seed)
                + 0.45 * sin((2 * folds + 1) * a + 1.3 * k * 0.4 + seed)
            )
            for ring_, trim in ((outer, 0), (inner, thick)):
                ring_.append(((along * r - trim) * c, (side * r - trim) * s, z))
        rings.append(outer + inner[::-1])
    cuts.loft(rings, material, 0, 60)
    dye(color)
    for face in cuts.parts[-1].data.polygons:
        face.use_smooth = True


# --- Torso. The pivot is at the hips and the shoulders are 52 above it.
CHEST = [
    (0, 0, -4, 15, 18),
    (0, 0, 4, 15.5, 18.5),
    (0, 0, 12, 15.5, 18.5),
    (0.5, 0, 22, 17, 20.5),
    (1, 0, 32, 18.5, 23),
    (0, 0, 41, 17.5, 25),
    (-1.5, 0, 48, 15, 25.5),
    (-2, 0, 53, 11.5, 19),
    (-1, 0, 58, 8.5, 11),
    (0, 0, 61, 7, 8),
]
skin(CHEST, coat, "Wool", vertical=True, n=44)
for side in (-1, 1):
    # Hunched shoulders under a second layer of felt.
    oval(-1.5, side * 23, 47.5, 13.2, 14.5, 10.4, "5b605a", "Wool", n=36)
    for k in range(9):
        # The torn edge hangs in strips.
        a = side * (0.15 + 0.35 * k)
        x, y = -1.5 + 12.4 * cos(a), side * 23 + 13.6 * sin(a)
        if side * y < 21:
            continue
        drop = rng.uniform(5, 11)
        tube(
            [(x, y, 49), (x * 1.04, y + side * 0.8, 45), (x, y, 45 - drop)],
            [2.2, 2.6, 0.6],
            "5b605a",
            "Wool",
            10,
        )
    # Lapels turned back from the chest, and what is left of a scarf.
    skin(
        [
            (15.4, side * 5, 52, 2.6, 5),
            (18.4, side * 8, 43, 2.2, 6.6),
            (20.2, side * 6.6, 33, 2, 5),
            (19.2, side * 3, 23, 1.7, 2.4),
            (17.6, side * 1.6, 15, 1.2, 0.8),
        ],
        lining,
        "Wool",
        vertical=True,
        n=14,
    )
for i in range(4):
    z = 34 - 8 * i
    oval(19.6 - 0.75 * i, 3.4, z, 1.0, 1.7, 1.7, brass, "Steel", n=14)
tube(
    [
        (
            10 * cos(tau * k / 20) + 1,
            10.4 * sin(tau * k / 20),
            58.4 + 1.2 * sin(3 * tau * k / 20),
        )
        for k in range(22)
    ],
    3.6,
    "6a4038",
    "Wool",
    12,
)
tube(
    [(12, 4, 57), (17.5, 5, 50), (20.4, 5.6, 41), (20.6, 6.4, 33)],
    [3, 3.4, 3, 1.2],
    "6a4038",
    "Wool",
    12,
)
# A broad belt with a buckle, a roll of drill steels and a tally tag.
skin(
    [
        (0, 0, 3.4, 16.4, 19.4),
        (0, 0, 4, 17.3, 20.3),
        (0, 0, 10, 17.4, 20.4),
        (0, 0, 10.6, 16.4, 19.4),
    ],
    leather,
    "BootHide",
    vertical=True,
    n=44,
)
for dy, dz, sy, sz in (
    (-4.4, 0, 1.4, 8),
    (4.4, 0, 1.4, 8),
    (0, 3.4, 9, 1.4),
    (0, -3.4, 9, 1.4),
):
    block(17.9, dy, 7 + dz, 1.5, sy, sz, brass, "Steel", 0.4)
for i in range(5):
    tube(
        [
            (6 - 3.2 * i, 20.6 + 0.8 * sin(i), 16),
            (6 - 3.2 * i, 21.4 + 0.8 * sin(i), -13),
        ],
        1.15,
        "a9a49c",
        "Steel",
        8,
    )
    tube(
        [
            (6 - 3.2 * i, 21.4 + 0.8 * sin(i), -13),
            (6 - 3.2 * i, 21.4 + 0.8 * sin(i), -16),
        ],
        [1.15, 0.25],
        "a9a49c",
        "Steel",
        8,
    )
block(-0.4, 21.6, 7, 19, 4.6, 5, leather, "BootHide", 1)
skin(
    [(16, -12, -3.2, 0.5, 2.6), (16, -12, -1, 0.6, 3), (16, -12, 1.4, 0.5, 2.2)],
    brass,
    "Steel",
    vertical=True,
    n=18,
)
# Two straps over the back for a pack that he no longer has.
for side in (-1, 1):
    tube(
        [
            (-15, side * 11, 12),
            (-19.6, side * 13, 30),
            (-17.6, side * 13, 47),
            (-9, side * 13, 59),
            (4, side * 13, 57.6),
            (16.8, side * 13.4, 44),
            (18.4, side * 13.4, 28),
            (16.6, side * 13, 12),
        ],
        1.7,
        leather,
        "BootHide",
        8,
    )
crystals(CHEST[3:8], 46, 1.0, 3.2, (pi * 0.55, pi * 1.45))
for side in (-1, 1):
    for _ in range(38):
        a, r = rng.uniform(0, tau), rng.uniform(0, 1)
        rock(
            rng,
            -2 + 11 * r * cos(a),
            side * (25 + 8 * r * sin(a)),
            58.6 - 4.6 * r - 0.5 * max(0, 8 * r * sin(a)),
            rng.uniform(1.1, 3.0) * (1.2 - 0.5 * r),
            rng.uniform(0.5, 1.0),
            rng.choice(ores),
            "Ore",
        )
export("Torso")

# --- Coat skirts, open at the front so that a knee can come through.
SKIRT = [
    (6, 16.4, 19.6, 17, 0.0),
    (0, 17.4, 20.6, 18.4, 0.008),
    (-12, 19, 22.4, 21, 0.03),
    (-24, 20.6, 24.4, 23.6, 0.05),
    (-36, 22.4, 26.4, 26, 0.066),
    (-47, 24, 28.4, 28, 0.08),
]
cloth(SKIRT, coat, 9, 0.62, 1.8)
cloth(
    [(z + 1, f - 2.6, s - 2.6, b - 2.6, d) for z, f, s, b, d in SKIRT],
    lining,
    9,
    0.7,
    1,
)
for side in (-1, 1):
    skin(
        [
            (13.6, side * 17.4, -9, 5.6, 1.6),
            (13.8, side * 18, -11, 6.4, 2.2),
            (14.4, side * 19, -20, 6.4, 2.2),
            (14.8, side * 19.4, -23, 5, 1.6),
        ],
        "464b48",
        "Wool",
        vertical=True,
        n=20,
    )
for _ in range(110):
    # The hem is one crust.
    a = rng.uniform(0.5, tau - 0.5)
    t = rng.random() ** 2.4
    along = 24 if cos(a) > 0 else 28
    rock(
        rng,
        (along + 0.6 - 7 * t) * cos(a),
        (28.6 - 7 * t) * sin(a),
        -46 + 34 * t,
        rng.uniform(1.0, 3.1) * (1 - 0.5 * t),
        rng.uniform(0.8, 1.7),
        rng.choice(ores),
        "Ore",
    )
export("Skirt")

# --- Head. The pivot is the base of the neck. The face is one surface, pushed into shape.
skin(
    [(-1, 0, -6, 7.4, 7.6), (0, 0, 2, 6.6, 6.8), (1, 0, 9, 6.4, 6.4), (2, 0, 13, 6, 6)],
    sunk,
    "Face",
    vertical=True,
    n=24,
)
rows, columns = 84, 112


def bump(a, z, at, height, wide, tall):
    return exp(-(((a - at) / wide) ** 2) - ((z - height) / tall) ** 2)


rings = []
for i in range(rows):
    f = i / (rows - 1)
    z = 5.4 + 30.4 * f
    # Chin, cheek, temple and crown.
    wide = float(
        np.interp(
            z,
            [5, 7, 10, 15, 20, 26, 30, 33.5, 35.8],
            [1.6, 4.4, 6.0, 7.0, 7.5, 7.8, 7.0, 4.6, 0.5],
        )
    )
    front = float(
        np.interp(
            z,
            [5, 7, 10, 15, 20, 26, 30, 33.5, 35.8],
            [2.6, 7.6, 8.7, 8.7, 8.8, 9.2, 8.2, 5.4, 0.5],
        )
    )
    back = float(
        np.interp(
            z,
            [5, 7, 10, 15, 20, 26, 30, 33.5, 35.8],
            [0.8, 1.6, 3.4, 7.0, 10, 11, 9.6, 6.2, 0.5],
        )
    )
    ring = []
    for j in range(columns):
        # Crowd the points together at the front.
        q = 2 * j / columns - 1
        a = pi * (0.55 * q + 0.45 * q * abs(q) ** 1.4)
        c, s = cos(a), sin(a)
        r = ((abs(c) / (front if c > 0 else back)) ** 2.3 + (abs(s) / wide) ** 2.3) ** (
            -1 / 2.3
        )
        for side in (-1, 1):
            r += -2.5 * bump(a, z, side * 0.42, 21.3, 0.2, 1.9)
            r += 1.35 * bump(a, z, side * 0.4, 24.4, 0.26, 1.1)
            r += 1.25 * bump(a, z, side * 0.72, 17.4, 0.26, 1.7)
            r += -1.5 * bump(a, z, side * 0.72, 12.6, 0.3, 2.7)
            # Grooves from the nose to the mouth, and pouches under the eyes.
            r += -0.6 * bump(a, z, side * (0.24 + 0.05 * (16 - z)), 14.6, 0.05, 1.8)
            r += 0.45 * bump(a, z, side * 0.42, 18.9, 0.17, 0.7)
            r += 1.0 * bump(a, z, side * 0.17, 15.6, 0.075, 1.0)
        # A broken nose, a thin mouth and a heavy jaw.
        r += 1.5 * bump(a, z, 0.02, 21, 0.085, 2.2) + 3.0 * bump(
            a, z, 0.03, 17.2, 0.11, 2.1
        )
        r += 0.75 * bump(a, z, 0, 13.1, 0.3, 0.7) - 1.1 * bump(
            a, z, 0, 12.0, 0.33, 0.36
        )
        r += 0.7 * bump(a, z, 0, 10.9, 0.27, 0.6) + 1.0 * bump(a, z, 0, 7.8, 0.3, 1.4)
        for k, line in enumerate((26.0, 27.3, 28.6)):
            r += -0.3 * bump(a, z, 0, line + 0.4 * sin(5 * a + k), 0.42, 0.22)
        ring.append((2.2 + r * c, r * s, z))
    rings.append(ring)
cuts.loft(rings, "Face", 0, 40)
face = cuts.parts[-1].data
dye(flesh)
for i, vertex in enumerate(face.vertices):
    x, y, z = vertex.co.x * 100, -vertex.co.y * 100, vertex.co.z * 100
    a = np.arctan2(y, x - 2.2)
    hollow = sum(
        bump(a, z, side * 0.42, 21.2, 0.21, 1.8)
        + 0.6 * bump(a, z, side * 0.72, 12.8, 0.34, 3)
        for side in (-1, 1)
    )
    hollow = min(1.0, hollow + 0.8 * bump(a, z, 0, 12, 0.32, 0.5))
    base, dark = (
        [int(h[k : k + 2], 16) / 255 for k in (0, 2, 4)] for h in (flesh, "37302d")
    )
    face.color_attributes[-1].data[i].color_srgb = tuple(
        p + (q - p) * 0.85 * hollow for p, q in zip(base, dark)
    ) + (1,)
for polygon in face.polygons:
    polygon.use_smooth = True
for side in (-1, 1):
    # Clouded eyes, half under heavy lids.
    oval(7.9, side * 3.35, 21.1, 1.35, 1.35, 1.3, "b9b6a6", "Face", n=20)
    oval(9.05, side * 3.4, 20.8, 0.32, 0.6, 0.6, "74807a", "Sable", n=16)
    oval(9.28, side * 3.42, 20.8, 0.16, 0.26, 0.26, "181513", "Sable", n=12)
    oval(7.95, side * 3.35, 22.0, 1.62, 1.75, 1.35, "857b70", "Face", n=22)
    oval(7.9, side * 3.35, 19.6, 1.45, 1.7, 0.95, "7d7369", "Face", n=22)
    # Ears.
    skin(
        [
            (0.4, side * 7.2, 16, 0.8, 0.6),
            (0.2, side * 8.3, 18, 1.7, 0.8),
            (-0.5, side * 8.9, 21, 2.5, 0.9),
            (-0.7, side * 8.7, 23.4, 1.9, 0.8),
            (-0.4, side * 8.0, 24.6, 0.7, 0.5),
        ],
        flesh,
        "Face",
        vertical=True,
        n=14,
    )
    for i in range(15):
        x = 9.9 - 0.22 * i
        tube(
            [
                (x + 0.6, side * (1.5 + 0.33 * i), 24.0 + 0.06 * i),
                (x + 1.0, side * (2.2 + 0.36 * i), 24.9 - 0.03 * i),
                (x + 0.5, side * (3.0 + 0.38 * i), 24.7 - 0.12 * i),
            ],
            [0.42, 0.36, 0.08],
            rng.choice((beard, "a7a297", "6f6a62")),
            "Wool",
            6,
        )


def strand(a, z, length, spread, width):
    """One lock of beard. Ore water has stuck the ends together."""
    wide = float(np.interp(z, [5, 7, 10, 15, 20], [2.4, 4.6, 6.0, 7.0, 7.5]))
    deep = float(np.interp(z, [5, 7, 10, 15, 20], [3.4, 7.7, 8.8, 8.7, 8.8]))
    x, y = 2.2 + deep * cos(a), wide * sin(a)
    out = rng.uniform(0.6, 1.6)
    points = [
        (x - 0.5 * cos(a), y - 0.5 * sin(a), z + 0.5),
        (x + out * cos(a), y + out * sin(a), z - 0.22 * length),
        (
            x + (out + 0.4) * cos(a) * 0.9,
            (y + out * sin(a)) * (1 - 0.3 * spread),
            z - 0.62 * length,
        ),
        (
            x + out * cos(a) * 0.5 + rng.uniform(-0.6, 0.6),
            y * (1 - 0.75 * spread) + rng.uniform(-0.6, 0.6),
            z - length,
        ),
    ]
    tube(
        points,
        [width * 0.7, width, width * 0.8, width * 0.12],
        rng.choice((beard, "a7a297", "7b766d", "b3a68c", "68635c")),
        "Wool",
        7,
    )


for i in range(330):
    a = rng.uniform(-1.45, 1.45)
    top = 15.2 + 3.6 * max(0, abs(a) - 0.75) - (1.6 if abs(a) < 0.75 else 0)
    z = rng.uniform(5.6, top)
    if 11.0 < z < 13.4 and abs(a) < 0.34:
        continue
    strand(
        a,
        z,
        rng.uniform(4, 9) + 9 * max(0, 1 - abs(a)) * (z < 11),
        rng.uniform(0.3, 0.9),
        rng.uniform(0.5, 0.95),
    )
for i in range(44):
    # Moustache.
    side = rng.choice((-1, 1))
    t = rng.random()
    tube(
        [
            (11.6 - 0.5 * t, side * (0.5 + 1.6 * t), 14.3 - 0.3 * t),
            (11.7 - 0.8 * t, side * (2.0 + 1.8 * t), 13.3 - 0.8 * t),
            (10.2 - t, side * (3.6 + 1.5 * t), 10.6 - 2.2 * t),
        ],
        [0.45, 0.6, 0.1],
        rng.choice((beard, "a7a297", "7b766d")),
        "Wool",
        6,
    )
for _ in range(34):
    a = rng.gauss(0, 0.6)
    rock(
        rng,
        2.2 + 9 * cos(a),
        6.6 * sin(a),
        rng.uniform(-7, 6),
        rng.uniform(0.35, 1.1),
        rng.uniform(0.9, 2.2),
        rng.choice(ores),
        "Ore",
    )
# A thick leather cap, stiffened with resin, with a clay-set candle on its brim.
CAP = [
    (1.4, 0, 23.6, 11.4, 9.4),
    (1.2, 0, 26, 11.7, 9.8),
    (0.8, 0, 30, 11.4, 9.6),
    (0.4, 0, 34, 9.6, 8.2),
    (0.2, 0, 37, 6.4, 5.6),
    (0.2, 0, 38.6, 1.2, 1.2),
]
skin(
    [(1.6, 0, 26.2, 11.5, 9.6)] + [r for r in CAP[1:]],
    leather,
    "BootHide",
    vertical=True,
    n=36,
)
skin(
    [
        (1.6, 0, 25.0, 14.0, 11.6),
        (1.6, 0, 25.8, 14.6, 12.2),
        (1.6, 0, 26.8, 13.6, 11.4),
        (1.4, 0, 27.6, 11.8, 9.9),
    ],
    "4b3527",
    "BootHide",
    vertical=True,
    n=40,
)
for k in range(6):
    a = tau * k / 6 + 0.3
    tube(
        [
            (1.4 + 11.6 * cos(a), 9.8 * sin(a), 28),
            (0.9 + 10.8 * cos(a), 9.2 * sin(a), 32),
            (0.5 + 7.6 * cos(a), 6.6 * sin(a), 36),
            (0.3, 0, 38.8),
        ],
        0.5,
        "3d2a1f",
        "BootHide",
        6,
    )
oval(13.2, 0, 28.4, 3.2, 3.6, 2.8, "8a7a68", "Ore", n=14)
tube(
    [(13.8, 0, 28), (13.9, 0.1, 31), (13.9, 0, 34.4)],
    [1.5, 1.4, 1.25],
    "d9cba6",
    "Face",
    14,
)
tube([(13.9, 0, 34.2), (13.9, 0.1, 35.4)], 0.18, "1c1714", "Sable", 6)
for k in range(5):
    a = tau * k / 5
    tube(
        [
            (13.9 + 1.4 * cos(a), 1.4 * sin(a), 33 - 0.6 * k),
            (14 + 1.7 * cos(a), 1.7 * sin(a), 29.5),
        ],
        [0.35, 0.55],
        "d9cba6",
        "Face",
        6,
    )
part.recipes["Flame"] = dict(part.recipes["Sable"], fill=6.0)
cuts.materials["Flame"] = cuts.materials["Sable"].copy()
cuts.materials["Flame"].name = "Flame"
tube(
    [(13.9, 0, 34.8), (13.9, 0, 36.2), (13.95, 0.1, 38), (13.8, 0, 40.4)],
    [0.3, 0.85, 0.6, 0.08],
    "ffb347",
    "Flame",
    12,
)
export("Head")

# --- Limbs.
SLEEVE = [
    (0, 0, 7, 5, 5),
    (0, 0, 4, 9, 8.6),
    (0, 0, -4, 9.6, 9),
    (0, 0, -14, 8.4, 8),
    (0, 0, -24, 7.6, 7.2),
    (0, 0, -31, 7.8, 7.4),
    (0, 0, -34, 5, 5),
]
skin(SLEEVE, coat, "Wool", vertical=True, n=26)
for z in (-12, -17, -23, -27):
    skin(
        [(0, 0, z - 1.3, 7.7, 7.3), (0, 0, z, 8.9, 8.4), (0, 0, z + 1.3, 7.8, 7.4)],
        "464b48",
        "Wool",
        vertical=True,
        n=26,
    )
crystals(SLEEVE[2:6], 20, 0.8, 2.2)
export("UpperArm")
CUFF = [
    (0, 0, 5, 5, 5),
    (0, 0, 2, 7.8, 7.4),
    (0, 0, -8, 7.4, 7),
    (0, 0, -18, 6.6, 6.2),
    (0, 0, -23, 7.2, 6.8),
    (0, 0, -24, 5.4, 5.2),
]
skin(CUFF, coat, "Wool", vertical=True, n=26)
skin(
    [
        (0, 0, -17.4, 7.0, 6.6),
        (0, 0, -18, 8.2, 7.8),
        (0, 0, -23.6, 8.4, 8),
        (0, 0, -24.2, 7, 6.6),
    ],
    "464b48",
    "Wool",
    vertical=True,
    n=26,
)
skin(
    [(0, 0, -21, 4.6, 4.2), (0, 0, -26, 4.2, 3.6), (0, 0, -31, 4.4, 3.4)],
    flesh,
    "Face",
    vertical=True,
    n=18,
)
crystals(CUFF[1:5], 24, 0.8, 2.4)
export("Forearm")
# A closed fist round a haft that runs along Z. The knuckles face +X.
skin(
    [
        (-3.4, 0, -4.6, 1.6, 2.6),
        (-4.0, 0, -2, 2.4, 3.8),
        (-4.0, 0, 2, 2.4, 3.9),
        (-3.4, 0, 4.8, 1.6, 2.8),
    ],
    flesh,
    "Face",
    vertical=True,
    n=18,
)
for i in range(4):
    z = 3.6 - 2.3 * i
    size = 1.22 - 0.05 * abs(i - 1)
    tube(
        [
            (-3.4, -3.0, z),
            (0.0, -3.9, z - 0.1),
            (3.0, -2.6, z - 0.2),
            (3.7, 0.3, z - 0.3),
            (2.0, 2.7, z - 0.3),
            (-0.6, 3.0, z - 0.3),
        ],
        [size, size * 1.1, size * 1.12, size * 1.05, size, size * 0.8],
        "968e83",
        "Face",
        10,
    )
    oval(3.0, -2.7, z - 0.2, 1.25, 1.25, 1.15, "857b71", "Face", n=12)
tube(
    [(-3.6, 2.6, 3.6), (-1.6, 3.9, 4.6), (1.4, 3.5, 4.4), (3.0, 1.6, 3.8)],
    [1.5, 1.4, 1.25, 0.9],
    "968e83",
    "Face",
    10,
)
for _ in range(9):
    a = rng.uniform(2.2, 4.1)
    rock(
        rng,
        -3.6 + 2.6 * cos(a),
        3.8 * sin(a),
        rng.uniform(-3, 4),
        rng.uniform(0.4, 1.0),
        1.2,
        rng.choice(ores),
        "Ore",
    )
export("Fist")
skin(
    [
        (0, 0, 8, 6, 6),
        (0, 0, 4, 11, 10),
        (0, 0, -8, 10.6, 9.6),
        (0, 0, -24, 8.8, 8.2),
        (0, 0, -38, 7.8, 7.2),
        (0, 0, -46, 7.8, 7.2),
        (0, 0, -49, 5, 5),
    ],
    "4a4138",
    "Wool",
    vertical=True,
    n=26,
)
# Leather knee pads, for low headings.
skin(
    [
        (6.0, 0, -36, 1.8, 5),
        (7.6, 0, -40, 2.6, 6.4),
        (7.8, 0, -45, 2.7, 6.6),
        (6.0, 0, -50, 1.8, 5),
    ],
    leather,
    "BootHide",
    vertical=True,
    n=18,
)
export("Thigh")
BOOTLEG = [
    (0, 0, 4, 6, 6),
    (0, 0, 0, 7.8, 7.4),
    (-0.6, 0, -10, 7.8, 7),
    (-0.4, 0, -22, 6.8, 6.2),
    (0, 0, -36, 5.8, 5.6),
    (0, 0, -43, 6, 5.8),
]
skin(BOOTLEG, "4a4138", "Wool", vertical=True, n=24)
skin(
    [
        (-0.3, 0, -15, 7.6, 7),
        (-0.3, 0, -16, 8.6, 8),
        (0, 0, -30, 7.6, 7.2),
        (0, 0, -43, 7.4, 7),
        (0, 0, -45, 6, 6),
    ],
    leather,
    "BootHide",
    vertical=True,
    n=24,
)
for z in (-21, -34):
    skin(
        [
            (-0.2, 0, z - 1.2, 7.9, 7.4),
            (-0.2, 0, z - 0.8, 8.7, 8.2),
            (-0.2, 0, z + 0.8, 8.7, 8.2),
            (-0.2, 0, z + 1.2, 7.9, 7.4),
        ],
        "33251c",
        "BootHide",
        vertical=True,
        n=24,
    )
    oval(0, 8.4, z, 1.6, 0.6, 1.4, brass, "Steel", n=12)
crystals(BOOTLEG[3:6], 14, 0.8, 2.0)
export("Shin")
skin(
    [
        (-8.6, 0, -4, 3, 3.4),
        (-7, 0, -2.6, 5.2, 5.4),
        (-1, 0, -1.6, 6.4, 6.6),
        (6, 0, -3.4, 6.2, 5),
        (12, 0, -4.8, 6.4, 3.8),
        (17, 0, -5.4, 5.4, 3.2),
        (20, 0, -6, 2.6, 1.6),
    ],
    leather,
    "BootHide",
    n=24,
)
cuts.loft(
    [
        [
            (x * k, y * k, z)
            for x, y in (
                (-10, -5),
                (-10, 5),
                (-4, 6),
                (6, 6.4),
                (14, 6.8),
                (19, 5),
                (21, 0),
                (19, -5),
                (14, -6.8),
                (6, -6.4),
                (-4, -6),
            )
        ]
        for z, k in ((-9, 1.0), (-6.6, 1.0))
    ],
    "BootHide",
    0.3,
    40,
)
dye("2b201a")
for k in range(10):
    oval(
        -8 + 5.6 * (k % 5),
        3.4 * (1 if k > 4 else -1),
        -9,
        0.8,
        0.8,
        0.5,
        "a9a49c",
        "Steel",
        n=8,
    )
export("Boot")

# --- The drilling hammer, 100 from the end of the haft to the head.
tube(
    [(0, 0, 0), (0, 0, 2), (0, 0, 30), (0.4, 0, 60), (0, 0, 92), (0, 0, 101)],
    [1.9, 2.3, 1.9, 1.75, 2.0, 2.0],
    "a27f55",
    "AshWood",
    16,
)
for z in (4, 9, 14, 40, 45, 50):
    skin(
        [
            (0, 0, z - 2, 2.1, 2.1),
            (0, 0, z - 1.6, 2.5, 2.5),
            (0, 0, z + 1.6, 2.5, 2.5),
            (0, 0, z + 2, 2.1, 2.1),
        ],
        "3c2b20",
        "BootHide",
        vertical=True,
        n=14,
    )
octagon = [(cos(tau * (k + 0.5) / 8), sin(tau * (k + 0.5) / 8)) for k in range(8)]
cuts.loft(
    [
        [(x, r * a, 97 + r * b) for a, b in octagon]
        for x, r in (
            (-15, 5.4),
            (-13.4, 6.9),
            (-9, 6.6),
            (-5, 5.4),
            (5, 5.4),
            (9, 6.6),
            (13.4, 6.9),
            (15, 5.4),
        )
    ],
    "Steel",
    0.5,
    40,
)
dye("aba7a1")
block(0, 0, 97, 8.4, 11.6, 12.6, "8f8a84", "Steel", 0.8)
for _ in range(16):
    x = rng.uniform(-14, 14)
    a = rng.uniform(0, tau)
    rock(
        rng,
        x,
        6 * cos(a),
        97 + 6 * sin(a),
        rng.uniform(0.5, 1.5),
        0.8,
        rng.choice(ores),
        "Ore",
    )
export("Hammer")

# --- Sounds.
grit = Random(4921)
low = mid = 0.0


def ring_out(t, partials):
    return (
        sum(g * exp(-d * t) * sin(tau * f * t) for f, g, d in partials)
        if t >= 0
        else 0.0
    )


def hiss(amount):
    global mid
    mid = (1 - amount) * mid + amount * grit.uniform(-1, 1)
    return mid


def knock(t):
    """Steel on rock, and the hall answering."""
    blow = ring_out(
        t,
        [
            (63, 1.6, 12),
            (118, 1.1, 17),
            (412, 0.7, 24),
            (983, 0.5, 30),
            (2310, 0.3, 42),
        ],
    )
    echo = 0.3 * ring_out(t - 0.17, [(63, 1, 9), (118, 0.6, 12)]) + 0.16 * ring_out(
        t - 0.36, [(63, 1, 8)]
    )
    return blow + echo + 1.3 * hiss(0.4) * exp(-34 * t)


def scrape(t):
    """The head dragged back over stone, rising until it leaves the ground."""
    stick = 0.55 + 0.45 * sin(tau * (13 + 5 * sin(3.1 * t)) * t)
    swell = min(1, t / 0.14) * (0.55 + 0.45 * t / 1.25)
    f = 620 + 240 * t
    tone = (
        sin(tau * f * t)
        + 0.7 * sin(tau * 1.52 * f * t)
        + 0.45 * sin(tau * 2.71 * f * t)
    )
    return swell * (1.5 * hiss(0.5) * stick + 0.27 * tone * stick)


def heft(t):
    """A stiff coat creaking, and a breath let out through a full beard."""
    creak = sin(tau * (84 + 60 * t) * t + 5 * sin(tau * 23 * t)) * exp(
        -5 * abs(t - 0.16)
    )
    breath = hiss(0.16) * sin(min(1, t / 0.6) * pi) ** 2
    return 0.4 * creak + 3 * breath


def sweep(t):
    return hiss(0.12 + 0.2 * exp(-((t - 0.2) ** 2) / 0.006)) * exp(
        -((t - 0.2) ** 2) / 0.012
    )


def crash(t):
    """Shoulder into timber: a crack, then earth from the roof."""
    crack = ring_out(t, [(92, 1.5, 11), (174, 1, 15), (531, 0.8, 26), (1240, 0.5, 40)])
    fall = hiss(0.3) * (exp(-26 * t) + 0.5 * exp(-3 * abs(t - 0.4)) * (t > 0.1))
    return crack + 1.5 * fall


def quench(t):
    """Three wicks go out, one after another."""
    return sum(hiss(0.55) * exp(-9 * (t - at)) for at in (0, 0.16, 0.34) if t >= at)


def step(t):
    return ring_out(t, [(71, 1.2, 30), (143, 0.6, 38)]) + 0.8 * hiss(0.45) * exp(
        -30 * t
    )


write("Knock", 1.1, knock)
write("Scrape", 1.3, scrape, 0.8)
write("Heft", 0.65, heft, 0.6)
write("Sweep", 0.42, sweep, 0.7)
write("Crash", 1.0, crash)
write("Quench", 0.9, quench, 0.6)
write("Step", 0.2, step, 0.5)

(cuts.out / "materials.json").write_text(
    json.dumps(
        dict(
            folder="Mine/Hakon",
            meshes=meshes,
            slots=part.recipes,
            sounds=["Knock", "Scrape", "Heft", "Sweep", "Crash", "Quench", "Step"],
        )
    )
)
