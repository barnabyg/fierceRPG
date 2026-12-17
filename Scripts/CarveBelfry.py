"""Cast the bell, floor wave and fare-counter fittings. See Plate/Warden.py for the automaton."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
import sys
import wave

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts as cut  # noqa: E402
from VaultCuts import box, export, loft, materials, prism, solid  # noqa: E402

if "--" in sys.argv:
    cut.out = Path(sys.argv[sys.argv.index("--") + 1])

for name in ("CastBronze", "Wave", "Paper"):
    materials[name] = bpy.data.materials.new(name)


def turning(x, y, profile, finish, sides=40, stretch=1, *, hollow=False):
    rows = [
        [
            (x + r * cos(a * tau / sides), y + stretch * r * sin(a * tau / sides), z)
            for a in range(sides)
        ]
        for z, r in profile
    ]
    faces = []
    if hollow:
        # Join the wall to the inside of the lip without capping the mouth.
        last = (len(rows) - 1) * sides
        for i in range(sides):
            k = (i + 1) % sides
            faces.append([last + i, last + k, k, i])
    else:
        faces = [
            list(range(sides)),
            list(range((len(rows) - 1) * sides, len(rows) * sides)),
        ]
    for j in range(len(rows) - 1):
        for i in range(sides):
            a = j * sides + i
            b = j * sides + (i + 1) % sides
            faces.append([a, b, b + sides, a + sides])
    solid([p for row in rows for p in row], faces, finish, 0, 100)


# Bell metal is thick at the lip and hollows out around the hanging clapper.
turning(
    0,
    0,
    [
        (-52, 57),
        (-53, 67),
        (-47, 70),
        (-39, 63),
        (-20, 52),
        (23, 41),
        (45, 34),
        (53, 20),
        (54, 6),
        (46, 6),
        (34, 31),
        (0, 39),
        (-38, 54),
    ],
    "CastBronze",
    hollow=True,
)
for z, r in ((-43, 65), (-35, 61), (30, 39)):
    turning(0, 0, [(z - 2, r), (z, r + 1.5), (z + 2, r)], "Bronze", hollow=True)
turning(0, 0, [(-73, 5), (-65, 10), (-58, 7), (-55, 3), (48, 3)], "Iron")
turning(0, 0, [(50, 10), (68, 6)], "Iron")
for i in range(12):
    a = i * tau / 12
    turning(49 * cos(a), 49 * sin(a), [(-19, 2), (-14, 3), (-7, 1)], "Bronze", 8)
export("BurialBell")

# A low hollow ring of light moves across the flags. The mesh radius is 100 cm.
for i in range(80):
    a, b = i * tau / 80, (i + 1) * tau / 80
    verts = [
        (r * cos(t), r * sin(t), z)
        for z in (0, 1.5)
        for t, r in ((a, 94), (b, 94), (b, 100), (a, 100))
    ]
    solid(
        verts,
        [
            (0, 1, 2, 3),
            (4, 5, 6, 7),
            (0, 1, 5, 4),
            (1, 2, 6, 5),
            (2, 3, 7, 6),
            (3, 0, 4, 7),
        ],
        "Wave",
        0,
    )
export("TollWave")


def bed(lower, upper):
    """A splayed course with clipped corners. Each bed gives height and half-width."""
    rings = []
    for z, r in (lower, upper):
        edge = r - 6
        rings.append(
            [
                (x, y, z)
                for x, y in (
                    (-edge, -r),
                    (edge, -r),
                    (r, -edge),
                    (r, edge),
                    (edge, r),
                    (-edge, r),
                    (-r, edge),
                    (-r, -edge),
                )
            ]
        )
    loft(rings, "Granite", 1.2)


def binding(z, r):
    # Dark rolled edges frame the casting. Fold narrow straps over the corners.
    box(0, 0, z, 2 * r, 2 * r, 13, "Iron", 1.4)
    box(0, 0, z, 2 * r + 1.8, 2 * r + 1.8, 8, "CastBronze", 0.8)
    for x in (-1, 1):
        for y in (-1, 1):
            box(x * (r - 3), y * (r - 3), z, 10, 10, 11, "Iron", 0.9)
            box(x * (r + 2), y * (r - 3), z, 2, 3.5, 3.5, "Bronze", 0.7)
            box(x * (r - 3), y * (r + 2), z, 3.5, 2, 3.5, "Bronze", 0.7)


def pier_collar():
    # Start just inside the existing plinth and finish inside the bronze bearing.
    # TollingFloor cladding extends 53.5 cm from the axis at the foot.
    bed((41, 58), (48, 58))
    bed((48, 57), (58, 55))
    binding(63, 54)
    # Cap the last pair of facing stones, which end at 243 cm.
    bed((242, 54), (250, 49))
    binding(255, 48)
    # The stair corbel masks the tablets below 477 cm on the north-east pier.
    for face in (-1, 1):
        for y in (-31, 0, 31):
            for r, depth, w, base, metal in (
                (47, 2, 11, 429, "Iron"),
                (48, 1.8, 8.5, 433, "Bronze"),
                (49, 1.6, 6, 437, "Granite"),
            ):
                prism(
                    face * r,
                    depth,
                    [
                        (y - w, 475),
                        (y - w, base + 10),
                        (y, base),
                        (y + w, base + 10),
                        (y + w, 475),
                    ],
                    metal,
                    0.4,
                )
    binding(478, 51)
    bed((483, 53), (494, 61))
    bed((494, 62), (501, 62))
    export("PierCollar")


pier_collar()


def folios(y, floor, width, layers, tie=None):
    """Compressed leaves with staggered edges and a turned-up top corner."""
    z = floor
    for i, thickness in enumerate(layers):
        front = -20 + (i * 1.7 + y) % 3
        centre = y + (i * 2.1 + width) % 3 - 1.5
        half = width / 2 - i % 3
        rings = []
        for t in (-1, -0.75, 0, 0.8, 1):
            edge = front + 0.65 * sin(i + t * 3)
            top = z + thickness
            if i == len(layers) - 1:
                top += max(0, abs(t) - 0.8) * (6 if t > 0 else 2)
            rings.append(
                [
                    (edge, centre + t * half, z),
                    (-1, centre + t * half, z),
                    (-1, centre + t * half, z + thickness),
                    (edge, centre + t * half, top),
                ]
            )
        loft(rings, "Paper", 0.13)
        z += thickness
    if tie is not None:
        # Binding sunk into the uneven fore-edge.
        box(-18.5, y + tie, (floor + z) / 2, 4.8, 2.1, z - floor, "CastBronze", 0.35)
        box(-10.9, y + tie, z, 19.8, 2.1, 0.65, "CastBronze", 0.25)


def docket(y, z, front):
    """Open spiral end of a receipt wound towards the back of its slot."""
    rings = []
    for i in range(25):
        angle = tau * i / 12
        # Keep the outside round through both 30-degree bearing points.
        radius = 5 if i < 12 else 3.7 - (i - 12) / 8
        rings.append(
            [
                (x, y + r * sin(angle), z - r * cos(angle))
                for x, r in (
                    (front, radius),
                    (-1, radius),
                    (-1, radius - 0.7),
                    (front, radius - 0.7),
                )
            ]
        )
    loft(rings, "Paper")


# Full-width ledges, with each partition fitted between two shoulders.
box(4, 0, -0.5, 8, 144, 102, "Oak", 0.55)
levels = (-54, -20, 14, 53)
for z in levels:
    end = z in (-54, 53)
    box(
        -8 if end else -11, 0, z, 32 if end else 22, 149 if end else 144, 5, "Oak", 0.65
    )
    if end:
        box(-24, 0, z, 1.4, 148, 1.5, "Iron", 0.35)
for low, high in zip(levels, levels[1:]):
    for y in (-69, -24, 24, 69):
        box(-11.5, y, (low + high) / 2, 23, 6, high - low - 5, "Oak", 0.55, 120)
        # Run the grain along the stiles.
        for loop in cut.parts[-1].data.uv_layers.active.data:
            loop.uv = loop.uv.yx
        for z in (low + 5, high - 5):
            box(-23, y, z, 1.4, 2, 2, "Iron", 0.45)

# Scalloped heads, with a dark reveal beneath the projecting cornice.
for left, right in ((-66, -27), (-21, 21), (27, 66)):
    prism(
        -19,
        5,
        [
            (left, 50.5),
            (left, 39),
            (left + 3, 39),
            (left + 4, 43),
            (left + 9, 46),
            (right - 9, 46),
            (right - 4, 43),
            (right - 3, 39),
            (right, 39),
            (right, 50.5),
        ],
        "Oak",
        0.45,
    )

folios(-46, 16.5, 30, (2, 1.7, 2.5, 1.3, 2, 1, 0.6), -4)
folios(47, 16.5, 27, (1.6, 0.8, 1.2))
folios(-47, -17.5, 33, (2, 1, 2, 1, 0.6))
folios(2, -17.5, 31, (2.4, 2, 1.5, 2, 2.2, 1, 1.6, 1.4, 0.5), 5)
folios(44, -51.5, 25, (1.7, 2, 1.5, 1, 0.8), 0)
for y, front in ((-16, -19), (-6, -21), (4, -18)):
    docket(y, -46.5, front)
docket(-11, -46.5 + 75**0.5, -20)
export("ClerkShelves")


# A struck bronze partial series and a shorter dry hammer warning, at game-safe levels.
def sound(name, duration, pitch, taps):
    rate = 44100
    samples = array("h")
    for i in range(int(duration * rate)):
        t = i / rate
        attack = min(1, t * 130)
        tail = min(1, (duration - t) * 12)
        value = sum(g * sin(tau * pitch * f * t) * exp(-t / d) for f, g, d in taps)
        samples.append(int(24500 * attack * tail * value))
    with wave.open(str(cut.out / (name + ".wav")), "wb") as f:
        f.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        f.writeframes(samples.tobytes())


sound(
    "BurialPeal",
    3.5,
    147,
    [
        (0.5, 0.25, 1.6),
        (1, 0.31, 1.25),
        (1.2, 0.13, 0.85),
        (2.41, 0.13, 0.55),
        (3.03, 0.08, 0.35),
    ],
)
sound(
    "HammerCall",
    1.3,
    199,
    [(1, 0.30, 0.55), (1.48, 0.21, 0.35), (2.77, 0.23, 0.22), (5.13, 0.10, 0.1)],
)
