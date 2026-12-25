"""Delver authoring. Centimetres, +X forward, Z up, one export per moving pivot."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import json
import sys
import wave

import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from Humans.textures import wrapped_noise, save_rgb  # noqa: E402
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[sys.argv.index("--") + 1])
from Plate.pelt import Swatches, brindle, oval, skin  # noqa: E402

rng = Random(490)
part = Swatches()
brindle(part)
part.material("Sable", 0.5, fill=0.02)
part.material("Snout", 0.62, fill=0.03)

v, u = np.indices((512, 512)) / 512
noise = wrapped_noise(u, v, 490)


def relief_normal(name, height, strength):
    x = strength * (np.roll(height, 1, 1) - np.roll(height, -1, 1))
    y = strength * (np.roll(height, -1, 0) - np.roll(height, 1, 0))
    k = 0.5 / np.sqrt(1 + x * x + y * y)
    save_rgb(part, name, [0.5 + x * k, 0.5 + y * k, 0.5 + k])


# Ivory with growth lines along the claw and earth in the grooves.
grooves = noise(5, 120)
save_rgb(part, "ClawColour", [0.86 + 0.1 * grooves + 0.05 * noise(60)] * 3)
part.material("Ivory", 0.4, texture="ClawColour", fill=0.022)
# Damp earth, grit and broken shale.
clods = noise(9) + 0.6 * noise(27) + 0.5 * noise(88) + 0.3 * noise(210)
grit = np.clip(noise(150) - 0.9, 0, 1)
save_rgb(
    part,
    "SpoilColour",
    [c + s * clods + 0.35 * grit for c, s in ((0.74, 0.11), (0.71, 0.1), (0.68, 0.09))],
)
relief_normal("SpoilNormal", 0.5 * clods + 0.8 * grit, 0.8)
part.material("Spoil", 0.93, texture="SpoilColour", normal="SpoilNormal", fill=0.02)
layers = noise(4, 60) + 0.5 * noise(70)
save_rgb(part, "ShaleColour", [0.75 + 0.14 * layers + 0.06 * noise(170)] * 3)
relief_normal("ShaleNormal", layers, 0.6)
part.material("Shale", 0.7, texture="ShaleColour", normal="ShaleNormal", fill=0.02)
meshes: list[str] = []

fur = "6f5f56"
dark = "3d3431"
grizzle = "a3917f"
belly = "8f7c6c"
pink = "a58478"
earth = "6a5645"
claw = "ecd9b4"


def export(name):
    # Tints are sRGB paint chips. Unreal reads the FBX vertex channels as linear.
    cuts.export(name, colors_type="LINEAR")
    meshes.append(name)


def coat(rows, x, angle, length, width, color, lift=0.12):
    """One pointed lock, rooted under the skin of the loft through rows. An angle of 0 is the spine."""
    rows = sorted(rows)

    def skin_at(at):
        at = min(max(at, rows[0][0]), rows[-1][0])
        return [
            np.interp(at, [r[0] for r in rows], [r[k] for r in rows])
            for k in (1, 2, 3, 4)
        ]

    points = []
    for along, out, thick in (
        (-0.12, 0.86, 0.2),
        (0.2, 1.0, 1),
        (0.65, 1.04, 0.75),
        (1, 1.04, 0.1),
    ):
        y, z, wide, high = skin_at(x - along * length)
        out += lift * max(0, along)
        sway = angle + 0.1 * along * rng.uniform(-1, 1)
        points.append(
            (
                x - along * length,
                y + wide * out * sin(sway),
                z + high * out * cos(sway),
                width * thick,
                width * thick * 0.8,
            )
        )
    skin(points, color, n=6)


def rock(x, y, z, size, flat=0.6, color="8d8480"):
    """A split block of shale. Its faces lean, so no two edges run parallel."""
    turn = rng.uniform(0, tau)
    n = rng.choice((5, 6, 7))
    rows = []
    for level, inset in ((-1, 0.82), (-0.25, 1.0), (0.45, 0.93), (1, 0.6)):
        rows.append(
            (
                x + rng.uniform(-0.1, 0.1) * size,
                y + rng.uniform(-0.1, 0.1) * size,
                z + level * size * flat,
                size * inset * rng.uniform(0.85, 1.1),
                size * inset * rng.uniform(0.65, 0.95),
            )
        )
    skin(rows, color, "Shale", vertical=True, n=n)
    mesh = cuts.parts[-1].data
    for face in mesh.polygons:
        face.use_smooth = False
    c, s = cos(turn), sin(turn)
    for vertex in mesh.vertices:
        dx, dy = vertex.co.x - x / 100, vertex.co.y + y / 100
        vertex.co.x = x / 100 + c * dx - s * dy
        vertex.co.y = -y / 100 + s * dx + c * dy


# Barrel chest and a high muscular hump over the forelimbs, narrowing to short haunches.
TRUNK = [
    (-50, 0, -3, 2, 2),
    (-47, 0, -2, 10, 9),
    (-40, 0, -1, 17, 14),
    (-30, 0, 0, 20, 16),
    (-18, 0, 1, 19, 16),
    (-6, 0, 3, 20, 18),
    (6, 0, 5, 23, 20),
    (16, 0, 6, 24, 21),
    (24, 0, 5, 21, 18),
    (31, 0, 3, 16, 14),
    (36, 0, 2, 11, 10),
    (38, 0, 2, 4, 4),
]
skin(
    TRUNK,
    lambda x, y, z: belly if z < -9 else (dark if z > 19 else fur),
    n=32,
)
# Matted hair in close rows from the neck back, with a grizzled stripe down the spine.
for i in range(34):
    for j in range(-15, 16):
        a = (j + 0.5 * (i % 2)) * 0.135 + rng.uniform(-0.05, 0.05)
        coat(
            TRUNK,
            35 - 2.5 * i + rng.uniform(-1.4, 1.4),
            a,
            rng.uniform(8, 14),
            rng.uniform(1.4, 2.3),
            rng.choice((grizzle, "8a786a", fur))
            if abs(j) < 3
            else rng.choice(
                (fur, dark, "5c4e47", "7d6b5f") if abs(j) < 11 else (belly, fur)
            ),
            rng.uniform(0.04, 0.2),
        )
# Clods that it has not shaken off, and a stub of a tail.
for _ in range(18):
    a = rng.uniform(-1.2, 1.2)
    x = rng.uniform(-36, 22)
    r = rng.uniform(1.0, 2.4)
    high = np.interp(x, [k[0] for k in TRUNK], [k[2] + k[4] * cos(a) for k in TRUNK])
    wide = np.interp(x, [k[0] for k in TRUNK], [k[3] * sin(a) for k in TRUNK])
    oval(x, wide * 1.04, high + 0.6, r * 1.3, r, r * 0.7, earth, "Spoil", n=8)
skin(
    [(-46, 0, 1, 4, 4), (-54, 0, 1, 3, 3), (-62, 0, -2, 2, 2), (-66, 0, -4, 0.4, 0.4)],
    pink,
    "Snout",
    n=12,
)
export("Trunk")

# A long wedge of a head. Skin has closed over the eyes.
HEAD = [
    (-9, 0, 2, 8, 8),
    (-4, 0, 2, 13, 12),
    (4, 0, 1, 13.5, 11.5),
    (12, 0, -1, 11, 9),
    (20, 0, -2, 7.6, 6.4),
    (28, 0, -3, 5.2, 4.6),
    (34, 0, -3, 4.4, 4.0),
    (36, 0, -3, 3.4, 3.2),
]
skin(
    HEAD,
    lambda x, y, z: pink if x > 26 else (belly if z < -6 else fur),
    n=26,
)
for i in range(15):
    for j in range(-9, 10):
        a = (j + 0.5 * (i % 2)) * 0.21 + rng.uniform(-0.05, 0.05)
        x = 23 - 2.1 * i + rng.uniform(-0.8, 0.8)
        # Leave the seams over the eyes bare.
        if 5 < x < 21 and 0.75 < abs(a) < 1.35:
            continue
        coat(
            HEAD,
            x,
            a,
            rng.uniform(5, 8.5),
            rng.uniform(0.8, 1.4),
            grizzle if abs(j) < 2 else rng.choice((fur, dark, "7d6b5f")),
            0.1,
        )
for side in (-1, 1):
    # A puckered seam where each eye was, and a torn ear hole.
    skin(
        [
            (7, side * 10.8, 4.4, 0.4, 0.5),
            (10, side * 10.4, 4.2, 1.7, 1.2),
            (14, side * 8.9, 3.4, 1.6, 1.0),
            (17, side * 7.6, 2.6, 0.3, 0.3),
        ],
        "7b5c54",
        "Snout",
        n=10,
    )
    oval(-3, side * 13.3, 4, 3, 1.4, 2.6, "55332f", "Snout", n=10)
    for i in range(5):
        # Whiskers.
        skin(
            [
                (27 - 1.6 * i, side * 4.4, -3 - 0.5 * i, 0.28, 0.28),
                (30 - 1.6 * i, side * 10, -4 + 1.1 * i, 0.2, 0.2),
                (27 - 2 * i, side * 16, -5 + 2 * i, 0.06, 0.06),
            ],
            grizzle,
            "Sable",
            n=5,
        )
# The star that feels for steps: two rings of short fleshy rays round the nostrils.
oval(36, 0, -3, 2.4, 3.4, 3.2, "b08c80", "Snout", n=16)
for layer, count, length, lift in ((0, 12, 6.6, 0), (1, 7, 4.0, 1.4)):
    for i in range(count):
        a = tau * (i + 0.5 * layer) / count
        c, s = cos(a), sin(a)
        r = 3.1 - 0.9 * layer
        skin(
            [
                (35.4 + lift, r * c, -3 + r * s, 1.0, 1.0),
                (
                    37.2 + lift,
                    (r + length * 0.5) * c,
                    -3 + (r + length * 0.5) * s,
                    0.95,
                    0.95,
                ),
                (38.6 + lift, (r + length) * c, -3 + (r + length) * s, 0.35, 0.35),
            ],
            rng.choice(("b58c80", "c39c8e", "a27a70")),
            "Snout",
            n=8,
        )
for side in (-1, 1):
    oval(38.3, side * 1.2, -2.4, 0.6, 0.55, 0.8, "2a1614", "Sable", n=8)
    # Upper gnawing teeth.
    skin(
        [
            (24, side * 1.5, -6, 1.5, 1.2),
            (25, side * 1.5, -9, 1.4, 1.1),
            (24.4, side * 1.4, -12.6, 0.7, 0.9),
        ],
        claw,
        "Ivory",
        True,
        10,
    )
export("Skull")

skin(
    [
        (-5, 0, -1, 6, 4),
        (4, 0, -2, 7, 4),
        (12, 0, -2.5, 5, 3),
        (19, 0, -2.5, 3.4, 2.2),
        (22, 0, -2, 1.6, 1.2),
    ],
    belly,
    n=18,
)
oval(9, 0, 0.8, 8, 3.8, 0.9, "8d3f3b", "Snout")
for side in (-1, 1):
    skin(
        [
            (18.6, side * 1.3, -2, 1.3, 1.0),
            (19.4, side * 1.3, 1, 1.2, 0.9),
            (18.6, side * 1.2, 4.6, 0.6, 0.7),
        ],
        claw,
        "Ivory",
        True,
        10,
    )
export("Jaw")

# One heavy forelimb. The palm faces out and back, as a mole's does, and the claws are as long as it is.
skin(
    [
        (-4, -5, 3, 7, 8),
        (0, 0, 1, 10, 11),
        (5, 5, -3, 9.4, 9.6),
        (10, 9, -7, 7.6, 7),
        (14, 12, -10, 6.8, 5.4),
    ],
    fur,
    n=20,
)
for _ in range(150):
    coat(
        [
            (4, 5, -3, 9.4, 9.6),
            (-4, -5, 3, 7, 8),
            (0, 0, 1, 10, 11),
            (10, 9, -7, 7.6, 7),
            (14, 12, -10, 6.8, 5.4),
        ],
        rng.uniform(-1, 14),
        rng.uniform(-2.4, 2.4),
        rng.uniform(5, 9),
        rng.uniform(1.0, 1.7),
        rng.choice((fur, dark, "7d6b5f", grizzle)),
    )
skin(
    [
        (11, 11, -10, 5.5, 4.5),
        (16, 14, -12, 9, 4.6),
        (22, 16, -13.2, 10.4, 3.8),
        (27, 17, -14, 9.4, 3.0),
        (29, 17, -14.2, 6.0, 2.0),
    ],
    pink,
    "Snout",
    n=20,
)
for i in range(5):
    y = 9 + 4.2 * i
    reach = 16 - 1.5 * abs(i - 2)
    spread = 1.3 * (i - 2)
    skin(
        [
            (25 - abs(i - 2), y, -13.6, 1.9, 1.9),
            (28 + 0.25 * reach, y + 0.4 * spread, -13.2, 2.05, 1.6),
            (28 + 0.62 * reach, y + 0.9 * spread, -14.2, 1.7, 1.1),
            (28 + reach, y + 1.3 * spread, -16.8, 0.45, 0.3),
        ],
        lambda x, y, z: "b99b72" if x < 30 else claw,
        "Ivory",
        n=12,
    )
    oval(24.6 - abs(i - 2), y, -11.6, 2.4, 1.8, 1.5, "8a6b61", "Snout", n=10)
export("Spade")

skin(
    [
        (-4, 0, 5, 6, 7),
        (0, 1, 1, 9, 10),
        (4, 3, -4, 7, 7),
        (6, 4, -8, 4.4, 4),
    ],
    fur,
    n=18,
)
skin(
    [
        (0, 4, -10, 2.6, 2.2),
        (6, 5, -10.6, 4, 2.2),
        (13, 6, -11.4, 4.6, 1.6),
        (16, 6, -11.8, 3, 1),
    ],
    pink,
    "Snout",
    n=16,
)
for i in range(5):
    skin(
        [
            (14, 2.4 + 1.8 * i, -11.2, 0.9, 0.9),
            (18, 2.2 + 1.9 * i, -11.2, 0.75, 0.7),
            (21, 2 + 2 * i, -12.8, 0.2, 0.2),
        ],
        claw,
        "Ivory",
        n=8,
    )
export("Hind")

# The heap that it pushes up: broken ground, split shale and splinters of old props.
rings = []
n = 40
for level, radius in (
    (-3, 1.06),
    (1.5, 1.0),
    (7, 0.84),
    (13, 0.62),
    (18, 0.38),
    (21, 0.14),
):
    wobble = [
        1
        + 0.09 * sin(3 * tau * j / n + level)
        + 0.05 * sin(7 * tau * j / n - 2 * level)
        for j in range(n)
    ]
    rings.append(
        [
            (
                53 * radius * wobble[j] * cos(tau * j / n),
                39 * radius * wobble[j] * sin(tau * j / n),
                level + rng.uniform(-0.8, 0.8) * (level > 0),
            )
            for j in range(n)
        ]
    )
cuts.loft(rings, "Spoil", 0, 70)
heap = cuts.parts[-1].data
tint = heap.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
for i in range(len(heap.vertices)):
    tint.data[i].color_srgb = tuple(k / 255 for k in bytes.fromhex(earth)) + (1,)
for face in heap.polygons:
    face.use_smooth = True
for i in range(46):
    a = rng.uniform(0, tau)
    r = rng.uniform(0.1, 1.12) ** 0.7
    height = 21 * max(0.0, 1 - r) ** 0.75
    rock(
        54 * r * cos(a),
        40 * r * sin(a),
        height + 0.4,
        rng.uniform(2.2, 7.2) * (1.15 - 0.45 * r),
        rng.uniform(0.35, 0.75),
        rng.choice(("8d8480", "746d6c", "9b8d80", "6b6467")),
    )
for i in range(5):
    a = rng.uniform(0, tau)
    x, y = 26 * cos(a), 19 * sin(a)
    dx, dy = rng.uniform(-13, 13), rng.uniform(-9, 9)
    skin(
        [
            (x - dx, y - dy, 8, 1.5, 1.2),
            (x, y, 14, 1.9, 1.4),
            (x + dx, y + dy, 20, 0.5, 0.4),
        ],
        "8a6a4b",
        "Shale",
        n=6,
    )
export("Mound")

rate = 44100


def write(name, seconds, sample, peak=0.86):
    data = [sample(frame / rate) for frame in range(round(rate * seconds))]
    top = max(abs(x) for x in data)
    ends = [
        x * min(1, i / 60, (len(data) - i) / 900) * peak / top
        for i, x in enumerate(data)
    ]
    with wave.open(str(cuts.out / (name + ".wav")), "wb") as f:
        f.setparams((1, 2, rate, 0, "NONE", ""))
        f.writeframes(array("h", (round(32767 * x) for x in ends)).tobytes())


noise_rng = Random(4901)
low = mid = 0.0


def grains(seed, count, start, end, rise=1.0):
    """Stones that knock together. Each is a short ring at its own pitch."""
    r = Random(seed)
    return [
        (
            start + (end - start) * r.random() ** (1 / rise),
            r.uniform(700, 3100),
            r.uniform(0.25, 1),
            r.uniform(70, 170),
        )
        for _ in range(count)
    ]


def stones(t, set_):
    return sum(
        g * exp(-d * (t - at)) * sin(tau * f * (t - at))
        for at, f, g, d in set_
        if 0 <= t - at < 0.09
    )


def rumble(t):
    """One push of the spades through loose ground."""
    global low
    low = 0.985 * low + 0.015 * noise_rng.uniform(-1, 1)
    swell = sin(min(1, t / 0.5) * tau / 2) ** 1.4
    return swell * (
        9 * low + 0.35 * sin(tau * (46 + 5 * sin(9 * t)) * t)
    ) + 0.06 * stones(t, ROLL)


def rattle(t):
    """The ridge has stopped. Loose stones chatter faster and faster."""
    global mid
    mid = 0.9 * mid + 0.1 * noise_rng.uniform(-1, 1)
    build = 0.35 + 0.65 * min(1, t / 0.8)
    return build * (
        0.5 * stones(t, CHATTER) + 0.5 * mid * (0.6 + 0.4 * sin(tau * 21 * t))
    )


def burst(t):
    """Ground thrown up, a grunt under it and the stones coming down."""
    global mid
    mid = 0.8 * mid + 0.2 * noise_rng.uniform(-1, 1)
    grunt = exp(-7 * t) * sin(tau * (118 - 60 * t) * t) * (1 + 0.5 * sin(tau * 31 * t))
    return (
        1.5 * mid * exp(-11 * t)
        + 0.55 * grunt
        + 0.3 * stones(t, SHOWER) * exp(-1.6 * t)
    )


ROLL = grains(1, 16, 0.05, 0.45)
CHATTER = grains(2, 120, 0.0, 0.88, 1.9)
SHOWER = grains(3, 70, 0.08, 0.75, 0.8)
write("Rumble", 0.5, rumble, 0.6)
write("Rattle", 0.92, rattle)
write("Break", 0.85, burst)

(cuts.out / "materials.json").write_text(
    json.dumps(
        dict(
            folder="Mine/Delver",
            meshes=meshes,
            slots=part.recipes,
            sounds=["Rumble", "Rattle", "Break"],
        )
    )
)
