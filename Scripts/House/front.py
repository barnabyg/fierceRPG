"""The outside of Orm's House, on the north bank of the west road. Blender runs it with a folder.

Centimetres from the middle of the front door's sill, X east and Y north. The front faces south.
"""

import sys
from math import hypot
from pathlib import Path
from random import Random
from typing import Any

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from House import build as b  # noqa: E402
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402

OUT = Path(sys.argv[-1])
WEST, EAST, BACK = -470, 470, 480
FOOT, FLOOR, EAVES, RIDGE = -190, 292, 590, 980
DOOR = (-62, 62, 0, 222)
LOW = [(x - 48, x + 48, 84, 204) for x in (-345, -190, 190, 345)]
HIGH = [(x - 45, x + 45, 348, 492) for x in (-345, -190, 0, 215, 365)]
LIT = 3
rng = Random(204)


def soot(x, z):
    """The smoke came out of Eira's window."""
    u, v = x - 215, z - 440
    return kit.fade(
        (
            1.2
            - hypot(u / 95, v / (190 if v > 0 else 70))
            - 0.3 * kit.fractal(x / 40, z / 40, 1)
        )
        * 1.6
    )


def walls():
    """Squared stone below, plaster over timber above. Y runs back from each face."""
    faces: tuple[tuple[Any, ...], ...] = (
        ("S", WEST, EAST, lambda u, back: (u, back), (0, -1, 0), [DOOR, *LOW], HIGH),
        (
            "E",
            0,
            BACK,
            lambda u, back: (EAST - back, u),
            (1, 0, 0),
            [],
            [(170, 260, 360, 480)],
        ),
        (
            "W",
            0,
            BACK,
            lambda u, back: (WEST + back, u),
            (-1, 0, 0),
            [],
            [(170, 260, 360, 480)],
        ),
        ("N", WEST, EAST, lambda u, back: (u, BACK - back), (0, 1, 0), [], []),
    )
    for name, start, end, put, towards, low, high in faces:

        def masonry(u, v, put=put):
            course = 34.0
            row = int((v + 400) // course)
            t = (v + 400) / course % 1
            long = 52 + 30 * kit.cell(row, 1)
            column = int((u + 2000 + 30 * kit.cell(row, 4)) // long)
            s = (u + 2000 + 30 * kit.cell(row, 4)) / long % 1
            edge = min(min(s, 1 - s) * long, min(t, 1 - t) * course)
            joint = kit.fade(1 - edge / 4)
            back = (
                3.4 * joint
                - 3.0 * (kit.cell(row, column, 3) - 0.4)
                - 1.3 * kit.fractal(u / 16, v / 16, 2)
            )
            tone = (0.68 + 0.34 * kit.cell(row, column, 8)) * (1 - 0.42 * joint)
            colour = kit.mix(
                kit.rgb("b5afa3"), kit.rgb("9da19e"), kit.cell(row, column, 6)
            )
            moss = kit.fade(0.2 + kit.fractal(u / 50, v / 50, 9) - (v + 60) / 160)
            colour = kit.mix(colour, kit.rgb("5e6a44"), 0.55 * moss)
            x, y = put(u, back)
            return (x, y, v), (u / 150, v / 150), (*kit.shade(colour, tone), 1)

        def inside(u, v, gaps=low):
            return any(g[0] < u < g[1] and g[2] < v < g[3] for g in gaps)

        b.sheet(
            "Block",
            b.grid(start - 3, end + 3, [g for q in low for g in q[:2]], 6.5),
            b.grid(FOOT, FLOOR, [g for q in low for g in q[2:]], 6.5),
            masonry,
            towards,
            inside,
        )

        def loss(u, v):
            return (
                kit.fractal(u / 70, v / 70, 40)
                + 0.4 * kit.fractal(u / 16, v / 16, 41)
                - 0.4
            )

        def plaster(u, v, put=put, name=name):
            streak = kit.fade(0.5 + 0.6 * kit.fractal(u / 11, v / 160, 5)) * kit.fade(
                (v - 300) / 250
            )
            colour = kit.mix(kit.rgb("b3ada0"), kit.rgb("6e6a5e"), 0.55 * streak)
            if name == "S":
                colour = kit.mix(colour, kit.rgb("17140f"), 0.93 * soot(u, v))
            gone = kit.fade(loss(u, v) * 9 + 0.2)
            x, y = put(u, 4 + 0.9 * kit.fractal(u / 22, v / 22, 3) + 8 * gone)
            return (
                (x, y, v),
                (u / 150, v / 150),
                (
                    *kit.shade(
                        colour,
                        1.25 - 0.4 * gone + 0.12 * kit.fractal(u / 40, v / 40, 8),
                    ),
                    1,
                ),
            )

        def laths(u, v, put=put):
            x, y = put(u, 8)
            return (
                (x, y, v),
                (u / 60, v / 60),
                kit.shade(kit.rgb("6b5a45"), 0.4 if v % 7 < 2 else 0.85),
            )

        us = b.grid(start - 3, end + 3, [g for q in high for g in q[:2]], 7)
        vs = b.grid(FLOOR, EAVES + 6, [g for q in high for g in q[2:]], 7)

        def open_(u, v, gaps=high):
            return any(g[0] < u < g[1] and g[2] < v < g[3] for g in gaps)

        b.sheet("Plaster", us, vs, plaster, towards, open_)
        b.sheet(
            "MineTimber",
            us,
            b.grid(FLOOR, EAVES + 6, [g for q in high for g in q[2:]], 3.5),
            laths,
            towards,
            lambda u, v: open_(u, v) or loss(u, v) < -0.12,
        )

    # The gables.
    for x, way in ((EAST - 4, 1), (WEST + 4, -1)):

        def gable(u, v, x=x):
            half = BACK / 2
            wide = half * (1 - (v - EAVES) / (RIDGE - EAVES))
            y = half + (u - half) / half * wide
            colour = kit.mix(
                kit.rgb("b3ada0"),
                kit.rgb("6e6a5e"),
                kit.fade(0.4 + kit.fractal(u / 12, v / 120, 6)),
            )
            return (x, y, v), (y / 150, v / 150), (*colour, 1)

        b.sheet(
            "Plaster",
            b.grid(0, BACK, step=12),
            b.grid(EAVES, RIDGE, step=12),
            gable,
            (way, 0, 0),
        )
    # Steps up to the door, hollow in the middle.
    for k, (z, deep) in enumerate(((-1, 46), (-19, 76))):

        def tread(u, v, z=z):
            return (
                (
                    u,
                    v,
                    z
                    - 2.2 * kit.fade(1 - abs(u) / 60)
                    + 0.5 * kit.fractal(u / 9, v / 9, k),
                ),
                (u / 120, v / 120),
                (
                    *kit.shade(
                        kit.rgb("86837b"), 0.85 + 0.2 * kit.fractal(u / 20, v / 20, 1)
                    ),
                    1,
                ),
            )

        b.sheet(
            "Flag",
            b.grid(-88 - 12 * k, 88 + 12 * k),
            b.grid(-deep, 4),
            tread,
            (0, 0, 1),
        )

        def riser(u, v, deep=deep):
            return (
                (u, -deep + 0.8 * kit.fractal(u / 9, v / 9, 2), v),
                (u / 120, v / 120),
                (
                    *kit.shade(
                        kit.rgb("77746c"), 0.8 + 0.2 * kit.fractal(u / 20, v / 20, 1)
                    ),
                    1,
                ),
            )

        b.sheet(
            "Flag",
            b.grid(-88 - 12 * k, 88 + 12 * k),
            b.grid(z - 40, z),
            riser,
            (0, -1, 0),
        )
        for side in (-1, 1):
            x = side * (88 + 12 * k)
            b.sheet(
                "Flag",
                b.grid(-deep, 6),
                b.grid(z - 40, z),
                lambda u, v, x=x: ((x, u, v), (u / 120, v / 120), kit.rgb("6d6a63")),
                (side, 0, 0),
            )
    # Quoins, and a chimney at each end.
    for x, side in ((WEST, -1), (EAST, 1)):
        for k in range(14):
            z = FOOT + 17 + 34 * k
            long = 44 if k % 2 else 28
            block(
                x - side * (long / 2 - 5),
                long / 2 - 8 if k % 2 else 12,
                z,
                long,
                44 if not k % 2 else 28,
                32,
            )
        base = RIDGE - 120
        for k in range(12):
            z = base + 24 * k
            shift = 0 if k % 2 else 9
            for dx in (-24, 24):
                for dy in (-24, 24):
                    block(
                        x - side * 62 + dx,
                        BACK / 2 + dy + (shift - 4.5) * 0.5,
                        z,
                        47,
                        47 - shift,
                        23,
                    )
        for dx in (-22, 22):
            kit.bar(
                [
                    (x - side * 62 + dx, BACK / 2, base + 280),
                    (x - side * 62 + dx, BACK / 2, base + 318),
                    (x - side * 62 + dx, BACK / 2, base + 322),
                ],
                [13, 11, 13.5],
                "7c5340",
                finish="Block",
                n=16,
            )
    # Nothing can be seen inside by day.
    b.night((WEST + 38, 38, FOOT), (EAST - 38, BACK - 38, EAVES + 40), out=True)
    b.export(OUT, "FrontStone")


def block(x, y, z, dx, dy, dz):
    wood.box(
        "Block",
        (x, y, z),
        (dx - 1, dy - 1, dz - 1),
        rng.choice(("b5afa3", "a8a49b", "9da19e", "beb7a7")),
        rng.uniform(-0.012, 0.012),
    )


def beam(x0, z0, x1, z1, wide=20.0, deep=13.0, y=-1.0):
    mid = soot((x0 + x1) / 2, (z0 + z1) / 2)
    tint = b.CHAR[0] if mid > 0.5 else rng.choice(("7c6650", "8a7255", "6d5a47"))
    kit.board(rng, (x0, y, z0), (x1, y, z1), wide, deep, (0, -1, 0), tint)


def window(gap, shut, glass=True):
    a, c, low, high = gap
    for x in (a - 6, c + 6):
        beam(x, low - 8, x, high + 8, 14, 16, -2)
    beam(a - 20, low - 7, c + 20, low - 7, 13, 24, -6)
    beam(a - 16, high + 9, c + 16, high + 9, 18, 18, -3)
    mid = (a + c) / 2
    # Dark behind the glass.
    b.sheet(
        "Void",
        [a, mid, c],
        [low, (low + high) / 2, high],
        lambda u, v: ((u, 34, v), (0, 0), (0.004, 0.004, 0.006)),
        (0, -1, 0),
    )
    for side, x in ((1, a), (-1, c)):
        kit.board(rng, (x, 16, low), (x, 16, high), 34, 4, (side, 0, 0), "3a3027")
    if glass:
        count = (4, 5)

        def pane(u, v):
            return (
                (u, 12 + 0.4 * kit.fractal(u / 9, v / 9, 5), v),
                (u / 60, v / 60),
                (*kit.rgb("56626a"), 0.35),
            )

        broken = {(rng.randrange(4), rng.randrange(5)) for _ in range(3)}

        def out(u, v):
            return (
                int((u - a) / (c - a) * count[0]),
                int((v - low) / (high - low) * count[1]),
            ) in broken

        b.sheet(
            "Glass",
            b.grid(a, c, [a + (c - a) * k / 4 for k in range(5)], 12),
            b.grid(low, high, [low + (high - low) * k / 5 for k in range(6)], 12),
            pane,
            (0, -1, 0),
            out,
        )
    for k in range(1, 4):
        x = a + (c - a) * k / 4
        kit.board(
            rng,
            (x, 9, low),
            (x, 9, high),
            3.4 if k != 2 else 7,
            4,
            (0, -1, 0),
            "4f4134",
        )
    for k in range(1, 5):
        z = low + (high - low) * k / 5
        kit.board(rng, (a, 9.6, z), (c, 9.6, z), 3, 3.4, (0, -1, 0), "4f4134")
    for side in (-1, 1):
        edge = a if side < 0 else c
        wide = (c - a) / 2 - 1
        if shut == "open" or (shut == "hangs" and side > 0):
            middle, tilt = edge + side * (wide / 2 + 8), 0
        elif shut == "hangs":
            middle, tilt = edge + side * (wide / 2 + 3), 13
        elif shut == "shut":
            middle, tilt = edge - side * wide / 2, 0
        else:
            continue
        for k in range(4):
            x = middle - wide / 2 + wide * (k + 0.5) / 4
            lean = tilt * (high - low) / 160
            kit.board(
                rng,
                (x + lean, -13, low),
                (x - lean, -13, high),
                wide / 4 - 0.7,
                3,
                (0, -1, 0),
                rng.choice(("71807a", "64716b", "7e8a82")),
            )
        for z in (low + 20, high - 20):
            kit.board(
                rng,
                (middle - wide / 2 + 1, -15.6, z + tilt * 0.5),
                (middle + wide / 2 - 1, -15.6, z - tilt * 0.5),
                10,
                3,
                (0, -1, 0),
                "434c47",
            )


def side_shutters():
    """The gable windows are nailed up."""
    y: float
    for x, way in ((EAST, 1), (WEST, -1)):
        for y in (164, 266):
            kit.board(
                rng, (x + way, y, 350), (x + way, y, 490), 14, 14, (way, 0, 0), "6d5a47"
            )
        for z in (353, 488):
            kit.board(
                rng,
                (x + way * 3, 148, z),
                (x + way * 3, 282, z),
                14,
                18,
                (way, 0, 0),
                "7c6650",
            )
        for k in range(5):
            y = 170 + 90 * (k + 0.5) / 5
            kit.board(
                rng,
                (x + way, y, 361),
                (x + way, y, 480),
                17.4,
                3,
                (way, 0, 0),
                rng.choice(("71807a", "64716b", "7e8a82")),
            )
        for z in (385, 452):
            kit.board(
                rng,
                (x + way * 4, 160, z - 5),
                (x + way * 4, 270, z + 5),
                11,
                3,
                (way, 0, 0),
                "7c6650",
            )


def timber():
    x: float
    side_shutters()
    beam(WEST - 6, FLOOR, EAST + 6, FLOOR, 24, 22, -4)
    beam(WEST - 6, EAVES - 8, EAST + 6, EAVES - 8, 22, 18, -3)
    beam(WEST - 4, 336, EAST + 4, 336, 13, 11)
    posts = (WEST + 8, -268, -118, -66, 66, 140, 290, EAST - 8)
    for x in posts:
        beam(x, FLOOR, x, EAVES - 14, 19)
    for x0, x1 in ((WEST + 14, -412), (412, EAST - 14), (-112, -72), (72, 134)):
        beam(x0, FLOOR + 14, x1, EAVES - 26, 12, 9)
    # The jetty rests on brackets.
    for x in (WEST + 12, -266, -92, 92, 266, EAST - 12):
        kit.board(
            rng, (x, -5, FLOOR - 50), (x, -16, FLOOR - 10), 14, 12, (0, -1, 0), "4f4134"
        )
    for k in range(20):
        x = WEST + 20 + 49 * k
        if abs(x) < 520:
            kit.board(
                rng,
                (x, -30, EAVES + 2),
                (x, 20, EAVES + 26),
                9,
                11,
                (0, 0, -1),
                "4f4134",
            )
    for gap, shut in zip(LOW, ("shut", "hangs", "shut", "shut")):
        window(gap, shut, shut != "shut")
    for k, (gap, shut) in enumerate(
        zip(HIGH, ("open", "shut", "hangs", "none", "shut"))
    ):
        window(gap, shut, k != LIT and shut != "shut")
    # The front door: planks, studs, a ring and a hood over it.
    for x in (-72, 72):
        beam(x, -4, x, 236, 22, 20, -4)
    beam(-92, 234, 92, 234, 24, 22, -5)
    wood.box("MineTimber", (0, 10, 110), (122, 3, 220), "33281f")
    for k in range(6):
        x = -61 + 122 * (k + 0.5) / 6
        kit.board(
            rng,
            (x, 5, 1),
            (x, 5, 221),
            19.8,
            6,
            (0, -1, 0),
            ("4d3b2c", "584433", "443427")[k % 3],
        )
    for z in (38, 186):
        kit.bar(
            [(-60, 0.6, z), (20, 0.4, z), (42, 0.8, z), (50, 0.8, z + 7)],
            [3.6, 3.2, 1.4, 0.6],
            wood.IRON,
            flat=0.3,
            n=8,
        )
    for z in (24, 62, 112, 160, 206):
        for k in range(6):
            kit.stone(
                rng,
                (-51 + 20.3 * k, 0.6, z),
                1.7,
                "6b635d",
                finish="Forged",
                flat=1,
                fine=False,
            )
    kit.bar(
        [
            (p[0] + 40, -2.6 - 1.4 * (p[1] < 0), 104 + p[1])
            for p in b.circle((0, 0, 0), 7, 18)
        ],
        1.1,
        "7d746d",
        n=8,
    )
    wood.box("Forged", (40, 1, 113), (9, 1.6, 9), "5f5853")
    for side in (-1, 1):
        kit.board(
            rng,
            (side * 84, -4, 212),
            (side * 84, -62, 262),
            12,
            12,
            (0, 0, 1),
            "4f4134",
        )
        kit.board(
            rng,
            (side * 84, -4, 256),
            (side * 84, -70, 256),
            12,
            12,
            (side, 0, 0),
            "4f4134",
        )
    for row in range(5):
        for k in range(8):
            slate(
                -96 + 27.5 * k + 13 * (row % 2),
                -76 + 17 * row,
                264 + 7.5 * row,
                27,
                27,
                0.42,
            )
    b.export(OUT, "FrontTimber")

    # A lit pane is a warm shade on the wall behind the candle.
    a, c, low, high = HIGH[LIT]

    def warm(u, v):
        near = kit.fade(1.15 - hypot((u - 215) / 62, (v - 384) / 120))
        return (u, 32, v), (0, 0), (*kit.shade((1.0, 0.74, 0.4), 0.16 + 0.6 * near), 1)

    b.sheet("Flame", b.grid(a, c), b.grid(low, high), warm, (0, -1, 0))
    b.export(OUT, "FrontGlow")


def slate(x, y, z, wide, long, pitch, back=False):
    """One slate. Its lower edge is at Y and Z. Pitch is rise over run."""
    if rng.random() < 0.035:
        return
    run = (1 + pitch * pitch) ** 0.5
    way = -1 if back else 1
    dy, dz = long / run * way, long * pitch / run
    turn = rng.uniform(-0.02, 0.02) if rng.random() > 0.05 else rng.uniform(-0.12, 0.12)
    tone = rng.uniform(0.7, 1.12)
    moss = kit.fade(0.1 + kit.fractal(x / 70, y / 70, 3))
    colour = kit.shade(
        kit.mix(
            kit.rgb(rng.choice(("7f8993", "747e86", "8d9194"))),
            kit.rgb("565f3e"),
            0.5 * moss,
        ),
        tone,
    )
    points = []
    for up in (0, 1):
        for s, t in ((-0.5, 0), (0.5, 0), (0.5, 1), (-0.5, 1)):
            points.append(
                (
                    x + s * (wide - 1) + turn * long * t,
                    y + dy * t + rng.uniform(-0.6, 0.6),
                    z + dz * t + up * 1.7 + 2.0 * (1 - t) + rng.uniform(-0.3, 0.3),
                )
            )
    faces = [
        (0, 1, 2, 3),
        (4, 5, 6, 7),
        (0, 1, 5, 4),
        (1, 2, 6, 5),
        (2, 3, 7, 6),
        (3, 0, 4, 7),
    ]
    kit.add(
        "Slate",
        points,
        faces,
        [[(points[c][0] / 60, points[c][1] / 60) for c in f] for f in faces],
        [(*colour, 0.85)] * 8,
        smooth=False,
    )


def roof():
    x: float
    half = BACK / 2
    over = 34
    pitch = (RIDGE - EAVES) / half
    run = (1 + pitch * pitch) ** 0.5
    rows = int((half + over) * run / 24)
    for back in (False, True):
        for row in range(rows + 1):
            up = 24 * row / run
            y = (-over + up) if not back else (BACK + over - up)
            z = EAVES - over * pitch + up * pitch + 14
            # The ridge has sagged.
            for k in range(37):
                x = WEST - 26 + 27 * k + 13 * (row % 2)
                sag = -16 * kit.fade(1 - abs(x - 60) / 420) * up * run / (half * run)
                slate(x, y, z + sag, 27, 40, pitch, back)
    # Boards under the slates close the gaps.
    for y0, y1, way in ((-over + 2, half, 1), (BACK + over - 2, half, -1)):

        def under(u, t, y0=y0, y1=y1):
            y = y0 + (y1 - y0) * t
            z = EAVES + (min(y, BACK - y)) * pitch + 4
            z -= 16 * kit.fade(1 - abs(u - 60) / 420) * t
            return (u, y, z), (u / 60, y / 60), kit.rgb("2b241d")

        b.sheet(
            "MineTimber",
            b.grid(WEST - 24, EAST + 24, step=30),
            b.grid(0, 1, step=0.1),
            under,
            (0, -way, 1),
        )
        # The side that is seen from below is another sheet, a little lower.
        b.sheet(
            "MineTimber",
            b.grid(WEST - 24, EAST + 24, step=30),
            b.grid(0, 1, step=0.1),
            lambda u, t, top=under: ((p := top(u, t))[0][:2] + (p[0][2] - 2,), *p[1:]),
            (0, way, -1),
        )
    for k in range(27):
        x = WEST - 20 + 36.5 * k
        z = RIDGE + 22 - 16 * kit.fade(1 - abs(x - 60) / 420)
        kit.bar(
            [(x - 19, half, z), (x + 19, half, z + rng.uniform(-1, 1))],
            11,
            rng.choice(("7c5340", "6e4b3c", "85604c")),
            finish="Block",
            n=10,
            flat=0.7,
        )
    for x in (WEST - 27, EAST + 27):
        for y0, y1 in ((-over, half), (BACK + over, half)):
            kit.board(
                rng,
                (x, y0, EAVES - over * pitch + 6),
                (x, y1, RIDGE + 8),
                26,
                5,
                (1 if x > 0 else -1, 0, 0),
                "4f4134",
            )
    b.export(OUT, "FrontRoof")


walls()
timber()
roof()
