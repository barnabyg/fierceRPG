"""The timber doorway, tub road and stacked props of the mine's yard. Centimetres from MineDoor in VaultWestRoad.h.

West.py builds the stone face, the threshold and the tablet that these stand against.
"""

import sys
from math import cos, sin, tau
from pathlib import Path
from random import Random

from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402

OUT = Path(sys.argv[-1])
ORIGIN = Vector((-7670, -328, 1498))
rng = Random(495)
u = rng.uniform
DOOR = -40
# Paler than the tints of kit.py, which were chosen by lamplight. Weather has taken the colour out of the doors.
OAK = ("e6cba2", "d8bb92", "f0d8b2", "cfb088")
GREY = ("dccbb2", "cbbaa1", "e8d8c0", "bfae96")
WORN = ("c4ab8c", "b59c7f", "cfb799")
SHALE = ("f0ece4", "e2ddd4", "f6efe2", "d6d2cb")
# Ground heights from resting() in west.py, every 30 cm from the doors, for each 40 cm across the yard.
WEST = -320
GROUND = (
    (32.4, 11.5, -10.4, -32.4, -54.7, -77.1, -97.9, -116.5, -136.3, -165.1, -191.8),
    (12.5, -9.4, -25.5, -45.5, -69.4, -89.4, -105.0, -121.8, -137.3, -153.3, -168.4),
    (2.9, -5.0, -14.8, -31.2, -51.9, -69.9, -88.2, -103.2, -120.5, -136.5, -148.1),
    (0.1, -3.8, -12.3, -26.1, -43.6, -60.6, -76.8, -93.4, -109.8, -125.8, -141.4),
    (0.3, -2.8, -10.1, -22.3, -38.1, -55.9, -72.2, -89.1, -105.9, -122.2, -137.9),
    (0.3, -1.3, -7.7, -18.1, -33.1, -50.2, -67.7, -84.7, -102.4, -119.1, -135.8),
    (0.1, -1.2, -6.7, -16.8, -30.2, -46.2, -63.0, -79.9, -96.9, -113.7, -130.3),
    (0.3, -0.6, -4.1, -12.4, -24.6, -40.1, -57.7, -75.2, -92.2, -109.1, -126.0),
    (0.9, -0.1, -3.3, -10.1, -21.1, -35.1, -52.8, -71.0, -88.7, -105.6, -122.8),
    (0.4, -0.6, -3.5, -10.1, -20.2, -31.8, -47.9, -65.5, -82.9, -100.2, -117.2),
    (0.2, -0.5, -2.4, -7.5, -15.6, -26.9, -42.2, -60.7, -78.4, -96.2, -113.2),
)


def at(x, y, z):
    return tuple(ORIGIN + Vector((x, y, z)))


def ground(x, y):
    """Height of the yard, between the measured points."""
    a = max(0.0, min(len(GROUND) - 1.001, (y - WEST) / 40))
    b = max(0.0, min(len(GROUND[0]) - 1.001, x / 30))
    i, j = int(a), int(b)
    near, far = GROUND[i], GROUND[i + 1]
    s = near[j] + (near[j + 1] - near[j]) * (b - j)
    t = far[j] + (far[j + 1] - far[j]) * (b - j)
    return s + (t - s) * (a - i)


def on_ground(x, y, above):
    return at(x, y, ground(x, y) + above)


def nail(x, y, z, size=1.7):
    kit.stone(rng, at(x, y, z), size, "7d746d", finish="Forged", flat=1)


def band(centre, axle, radius):
    """An iron band round a log that lies in any direction."""
    axis = Vector(axle).normalized()
    line = [tuple(Vector(centre) + v) for v in wood.ring(axis, radius, 24)]
    kit.bar(line, 2.6, "7d746d", flat=0.3, n=8, caps=False)


def frame():
    for side in (-1, 1):
        wood.leg(rng, at(6, side * 127, -22), at(2, side * 119, 228), 16.5, tints=OAK)
        wood.leg(rng, at(-22, side * 116, -10), at(-24, side * 108, 228), 13, 0, OAK)
        # A short brace spreads the load at each corner.
        kit.log(
            rng,
            at(3, side * 112, 152),
            at(3, side * 62, 228),
            8,
            rng.choice(OAK),
        )
        # Driven staples tie the leg to the lintel.
        kit.bar(
            [
                at(8, side * 128, 206),
                at(20.5, side * 128, 208),
                at(21.5, side * 128, 238),
                at(9, side * 128, 240),
            ],
            1.4,
            wood.IRON,
        )
    kit.log(rng, at(3, -176, 241), at(1, 172, 245), 17.5, rng.choice(OAK))
    for y in (-158, -66, 66, 154):
        band(at(2, y, 243 + y / 87), (0, 1, 0), 18)
    for low, high in ((0.05, 0.27), (0.44, 0.6), (0.72, 0.93)):
        kit.bark(
            rng, at(3, -176, 241), at(1, 172, 245), 17.6, u(4, 5.4), 0.8, low, high
        )
    kit.log(rng, at(-27, -150, 239), at(-27, 150, 239), 14, rng.choice(OAK))
    # The ends of the roof poles, sawn off by eye.
    for i in range(10):
        across = -134 + i * 29.8 + u(-2, 2)
        kit.log(
            rng,
            at(-24, across, 266),
            at(16 + u(-5, 6), across + u(-3, 3), 265 + u(-1, 1)),
            u(6.2, 8.2),
            rng.choice(OAK),
            step=5,
        )
    kit.export(OUT, "YardTimber")


def doors():
    """Two leaves, weathered from outside. They are always shut, because the way in is a change of place."""
    for side in (-1, 1):
        y = 1.0
        while y < 100:
            width = min(u(15, 21), 106 - y)
            middle = side * (y + width / 2)
            face = DOOR + u(-0.8, 0.8)
            # Rot has shortened the feet of the boards.
            kit.board(
                rng,
                at(face, middle, u(1, 5)),
                at(face, middle + u(-0.3, 0.3), 224 + u(-1.5, 1)),
                width - 0.6,
                6,
                (1, 0, 0),
                rng.choice(GREY),
            )
            for z in (40, 118, 192):
                nail(DOOR + 5.2, middle + u(-1, 1), z + u(-1, 1))
            y += width
        # Long hinge straps, drawn out to a point.
        for z in (40, 192):
            kit.bar(
                [
                    at(DOOR + 4.4, side * t, z + lift)
                    for t, lift in ((106, 0), (70, 0.3), (38, -0.2), (18, 0.4))
                ],
                [4.4, 4.0, 3.2, 0.7],
                "625b56",
                flat=0.24,
            )
            kit.bar(
                [
                    at(DOOR + 5, side * 105, z - 8),
                    at(DOOR + 5, side * 105, z + 8),
                ],
                2.6,
                "625b56",
            )
        # Hooks for the bar, bolted through.
        kit.bar(
            [
                at(DOOR + 3.6, side * 74, 134),
                at(DOOR + 4.4, side * 74, 110),
                at(DOOR + 9, side * 74, 107),
                at(DOOR + 16.4, side * 74, 108),
                at(DOOR + 17.4, side * 74, 127),
            ],
            [3, 3, 3, 3, 2],
            wood.IRON,
            flat=0.4,
        )
        nail(DOOR + 5.4, side * 74, 130, 2)
        # A ring on a plate for the chain.
        wood.box("Forged", at(DOOR + 4, side * 12, 94), (1.6, 9, 12), "6d645d")
        loop = [
            at(
                DOOR + 6.6,
                side * 12 + 7 * sin(tau * k / 20),
                88 + 7 * cos(tau * k / 20),
            )
            for k in range(21)
        ]
        kit.bar(loop, 1.1, "7d746d", n=9, caps=False)
    kit.board(
        rng,
        at(DOOR + 11, -104, 117),
        at(DOOR + 11, 104, 118.4),
        15,
        9,
        (1, 0, 0),
        OAK[1],
    )
    # Links sag between the rings, each a quarter turn from the last.
    links = 9
    for i in range(links):
        t = (i + 0.5) / links * 2 - 1
        middle = Vector((DOOR + 8, 13 * t, 82 - 9 * (1 - t * t)))
        run = Vector((0, 1, 18 * t / 13)).normalized()
        wide = Vector((1, 0, 0)) if i % 2 else run.cross(Vector((1, 0, 0)))
        ring = [
            at(
                *(
                    middle
                    + run * 2.7 * cos(tau * k / 12)
                    + wide * 1.6 * sin(tau * k / 12)
                )
            )
            for k in range(13)
        ]
        kit.bar(ring, 0.55, "7d746d", n=7, caps=False)
    wood.box("Forged", at(DOOR + 8.4, 0, 62), (4.6, 11, 13), "6d645d")
    nail(DOOR + 10.8, 0, 61, 1.5)
    shackle = [
        at(DOOR + 8.4, y, z)
        for y, z in (
            (-3.4, 68),
            (-3.4, 73),
            (-2, 76),
            (0, 77),
            (2, 76),
            (3.4, 73),
            (3.4, 68),
        )
    ]
    kit.bar(shackle, 0.9, "7d746d", n=8)
    kit.export(OUT, "YardDoors")


def track():
    """The tub road bends over the lip of the yard and stops where somebody took up the rest."""
    ends = (-30, 28, 62, 92, 135, 198, 262)
    for side in (-1, 1):
        y = side * 31
        for a, b in zip(ends, ends[1:]):
            if side > 0 and b == ends[-1]:
                b = 232
            start, end = on_ground(a - 1, y, 8.4), on_ground(b + 1, y, 8.4)
            kit.board(rng, start, end, 8.4, 7.4, (0, 0, 1), rng.choice(WORN))
            kit.strap(rng, start, end, start[1])
    for i in range(6):
        x, skew = 4 + 46 * i + u(-4, 4), u(-5, 5)
        kit.log(
            rng,
            on_ground(x - skew, -56 + u(-5, 5), 1.2),
            on_ground(x + skew, 56 + u(-5, 5), 1.2),
            u(5.4, 6.4),
            rng.choice(WORN),
            n=18,
        )
    # Stone that shook out of the tubs lies along both sides.
    for _ in range(120):
        x, away = u(0, 285), 44 + abs(rng.gauss(0, 20))
        size = 1.4 + 5.2 * rng.random() ** 3
        kit.stone(
            rng,
            on_ground(x, rng.choice((-1, 1)) * away, size * 0.2),
            size,
            rng.choice(SHALE),
            fine=size > 3,
        )
    kit.export(OUT, "YardTrack")


def stack():
    """Props that were never used, held by two stakes, and the tools left beside them."""
    for y in (-226, -256):
        kit.log(rng, on_ground(207, y, -18), on_ground(207, y, 46), 4.2, OAK[1], n=16)
    for away, z in ((0, 7), (18, 7), (36, 7), (9, 22), (27, 22), (18, 37)):
        start = on_ground(74 + u(-9, 9), -230 - away, z)
        end = on_ground(190 + u(-20, 11), -224 - away + u(-3, 3), z)
        radius, turn = u(7.8, 9), u(0, tau)
        kit.log(rng, start, end, radius, rng.choice(OAK))
        for k in range(2):
            low = u(0, 0.45)
            kit.bark(
                rng,
                start,
                end,
                radius + 0.2,
                turn + 2.4 * k,
                u(0.6, 1.1),
                low,
                low + u(0.25, 0.5),
            )
    wood.shovel(rng, on_ground(43, -206, 1), on_ground(23, -214, 128))
    wood.pick(rng, on_ground(46, -226, 1), at(28, -232, 96), (0, 1, 0))
    kit.export(OUT, "YardStack")


for part in (frame, doors, track, stack):
    part()
