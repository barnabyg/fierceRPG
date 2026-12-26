"""The Drift, the first room of the mine. World centimetres, X forward and Y right as in the game.

VaultMineRooms.cpp holds the same floor, walls and posts as hidden collision. Nothing drawn here stands
further into the passage than those do, except for loose stone at the foot of the walls.
"""

import sys
from math import cos, exp, pi, sin, tau
from pathlib import Path
from random import Random

from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Mine.kit import (  # noqa: E402
    add,
    bar,
    bark,
    board,
    export,
    fade,
    fractal,
    hewn,
    log,
    mix,
    rgb,
    shade,
    stone,
    surface,
)

OUT = Path(sys.argv[-1])
rng = Random(495)
u = rng.uniform
MIDDLE, HALF, TALL = -328, 150, 260
MOUTH, BRINK, FOOT, END = -7900, -8250, -9150, -9272
SETS = (-7990, -8210, -8420, -8640, -8860, -9080)
# Shale, the ochre that water leaves on it and the green of the copper in it.
SHALE = ("8f979c", "7d858c", "9a9a97", "737c86", "888581", "a0a5a6")
OCHRE, VERDIGRIS, SOOT = rgb("b5773c"), rgb("5fa58c"), rgb("3a3836")
OAK = ("a98d69", "9c805d", "b39a78", "8d7353")
# Oak underfoot is darker, with mud in the grain.
WORN = ("74604a", "6b5844", "7f6a51")
# Where water comes down a wall: the place along the passage, the side and how wide.
SEEPS = ((-8330, 1, 34), (-8740, -1, 46), (-8990, 1, 40), (-8070, -1, 18))


def level(x):
    return 1240 - 280 * max(0.0, min(1.0, (BRINK - x) / 900))


def seep(x, side):
    """How much water runs down the wall here, from 0 to 1."""
    return max(
        fade(1.25 - abs(x - at - 9 * sin(x / 13)) / wide) if side == s else 0.0
        for at, s, wide in SEEPS
    )


def rock():
    """Both walls and the roof as one skin. It stands behind the collision, apart from the two upper corners."""
    step = 3.6
    along = [MOUTH - i * step for i in range(round((MOUTH - END) / step) + 1)]
    path: list[tuple[float, float, int, int]] = []
    for i in range(round(TALL / step) + 5):
        path.append((-HALF, -14 + i * step, -1, 0))
    top = path[-1][1]
    for i in range(1, round(2 * HALF / step)):
        path.append((-HALF + i * step, top, 0, 1))
    for i in range(round(TALL / step) + 5):
        path.append((HALF, top - i * step, 1, 0))
    rows, uvs, tones = [], [], []
    for y0, z0, out_y, out_z in path:
        row, uv, tone = [], [], []
        side = -1 if y0 < 0 else 1
        for x in along:
            y, z = MIDDLE + y0, level(x) + z0
            depth, layer = hewn(x, y, z)
            # Close in to the edge of the opening at the foot of the slope.
            shut = fade((x - END) / 55) * fade((MOUTH - x + 12) / 30)
            if not out_z:
                # Leave room for the boards.
                depth = 9 + 0.75 * depth
            depth *= shut
            # The roof is an arch, so the upper corners come in.
            corner = max(0.0, abs(y0) - 78) / 72 * max(0.0, z0 - 168) / 92
            inward = 46 * corner * shut
            if out_z:
                spot = (x, y, z + depth - inward)
                uv.append((x / 235, y / 235))
            else:
                spot = (x, y + out_y * (depth - inward), z)
                uv.append((x / 235, z / 235))
            row.append(spot)
            base = rgb(SHALE[int(layer * 7 + 3) % len(SHALE)])
            base = shade(
                base,
                0.82 + 0.3 * fractal(x / 50, y / 50, z / 50) - 0.012 * (11 - depth),
            )
            wet = 0.0 if out_z else seep(x, side) * fade((z0 + 20) / 60)
            rust = max(
                fade(1.5 * wet - 0.15 + 0.5 * fractal(x / 8, z / 70, 3)),
                fade(1.7 * fractal(x / 95, y / 60, z / 42, 3) - 0.62),
            )
            base = mix(base, shade(OCHRE, 0.9), 0.62 * rust)
            # A thin lode crosses the passage at a slant.
            lode = abs(z0 - 96 + 0.36 * (x + 8560) + 16 * fractal(x / 47, 2, z / 40))
            green = fade(1 - lode / 15) * fade(1 - abs(x + 8560) / 330)
            base = mix(
                base,
                VERDIGRIS,
                0.7 * green * (0.55 + 0.6 * abs(fractal(x / 7, y / 7, z / 7))),
            )
            for at, face in LAMPS:
                if face == side or out_z:
                    smoke = exp(-(((x - at) / 34) ** 2)) * fade((z0 - 170) / 70)
                    smoke *= fade((side * y0 - 40) / 80) if out_z else 1
                    base = mix(base, SOOT, 0.75 * smoke)
            foot = fade(1 - z0 / 42) * (not out_z)
            base = shade(base, 1 - 0.38 * foot)
            tone.append((*base, max(0.12, 1 - 0.85 * wet - 0.3 * foot)))
        rows.append(row)
        uvs.append(uv)
        tones.append(tone)
    # Columns run west, so turn them round to face into the passage.
    surface(
        "MineRock",
        [r[::-1] for r in rows],
        [r[::-1] for r in uvs],
        [r[::-1] for r in tones],
    )
    mouth()
    export(OUT, "DriftRock")


def mouth():
    """The wall that the doors hang in."""
    rows, uvs, tones = [], [], []
    for j in range(66):
        z = 1226 + 4.5 * j
        row, uv, tone = [], [], []
        for i in range(88):
            y = MIDDLE - 196 + 4.5 * i
            depth, layer = hewn(y, 40, z)
            row.append((MOUTH - 1 + depth * 0.8, y, z))
            uv.append((y / 235, z / 235))
            base = rgb(SHALE[int(layer * 7 + 3) % len(SHALE)])
            tone.append((*shade(base, 0.85 + 0.3 * fractal(1, y / 50, z / 50)), 0.95))
        rows.append(row)
        uvs.append(uv)
        tones.append(tone)
    surface("MineRock", rows, uvs, tones)


# The first lamp hangs on the east side of its post, by the boards. The others hang to the west.
LAMPS = ((-8192, 1), (-8658, -1), (-9098, 1))


def floor():
    """Trodden mud and grit, worn hollow in the middle, with spoil banked against the walls."""
    step = 5.5
    along = [
        MOUTH + 12 - i * step for i in range(round((MOUTH + 12 - END + 24) / step) + 1)
    ]
    rows, uvs, tones = [], [], []
    for j in range(67):
        y0 = -HALF - 31.5 + 5.5 * j
        row, uv, tone = [], [], []
        for x in along:
            shut = fade((x - END - 6) / 60)
            bank = fade((abs(y0) - 104 + 14 * fractal(x / 48, y0 / 300, 2)) / 48)
            rough = 1.5 * fractal(x / 26, y0 / 26, 4) + 0.7 * fractal(
                x / 7, y0 / 7, 9, 3
            )
            worn = 2.4 * exp(-(((abs(y0) - 58) / 22) ** 2))
            z = (
                level(x)
                + (bank * (11 + 6 * fractal(x / 33, y0 / 33, 6)) + rough - worn) * shut
            )
            row.append((x, MIDDLE + y0, z - (1 - shut) * 0.4))
            uv.append((x / 150, y0 / 150))
            side = -1 if y0 < 0 else 1
            damp = seep(x, side) * fade((abs(y0) - 30) / 90)
            # What runs off the walls gathers in the ruts at the foot of the slope.
            damp = max(
                damp,
                fade((FOOT + 70 - x) / 120) * fade(0.55 + fractal(x / 40, y0 / 40, 8)),
            )
            damp = max(damp, 0.45 * worn / 2.4)
            base = mix(rgb("a08f79"), rgb("85888a"), bank * 0.8)
            base = shade(base, 0.86 + 0.34 * fractal(x / 60, y0 / 60, 1))
            base = shade(mix(base, OCHRE, 0.32 * damp), 1 - 0.42 * damp)
            tone.append((*base, max(0.14, 1 - damp)))
        rows.append(row)
        uvs.append(uv)
        tones.append(tone)
    surface("MineGround", rows, uvs, tones)
    # Loose stone on the banks. It is thickest where a board has given way.
    for _ in range(330):
        slip = rng.random() < 0.36
        x = rng.gauss(-8745, 34) if slip else u(END + 30, MOUTH - 12)
        side = -1 if slip else rng.choice((-1, 1))
        off = HALF + 4 - abs(rng.gauss(0, 17 if slip else 13))
        size = u(2.0, 6.5) if rng.random() < 0.8 else u(7, 13 if slip else 9.5)
        high = level(x) + (12 if off > 128 else 6)
        if slip:
            high += max(0.0, 26 - abs(x + 8745) * 0.55) * fade((off - 105) / 45)
        damp = seep(x, side)
        tint = rng.choice(SHALE)
        stone(
            rng,
            (x, MIDDLE + side * off, high),
            size,
            tint,
            flat=u(0.45, 0.8),
            dry=1 - 0.7 * damp,
        )
    # Grit in the way itself, pressed nearly flush.
    for _ in range(120):
        x, y0 = u(END + 30, MOUTH - 20), u(-100, 100)
        stone(
            rng,
            (x, MIDDLE + y0, level(x) - 0.2),
            u(1.0, 3.2),
            rng.choice(SHALE),
            flat=0.45,
        )
    export(OUT, "DriftFloor")


def track():
    """The tub road. Squared oak rails with worn iron straps, on split sleepers bedded in the mud."""
    for x in range(MOUTH - 26, END + 8, -62):
        at, skew = x + u(-4, 4), u(-6, 6)
        z = level(at) + 0.4
        log(
            rng,
            (at - skew, MIDDLE - u(50, 60), z),
            (at + skew, MIDDLE + u(50, 60), z),
            6.2,
            rng.choice(WORN),
            n=14,
        )
    # Joints fall on the bends, so that the rails follow the floor.
    ends = [MOUTH - 4, -8080, BRINK, -8400, -8580, -8765, -8950, FOOT, END + 6]
    for side in (-1, 1):
        y = MIDDLE + side * 31
        for a, b in zip(ends, ends[1:]):
            start, end = (a - 1, y, level(a) + 6.2), (b + 1, y, level(b) + 6.2)
            board(rng, start, end, 8.4, 7.4, (0, 0, 1), rng.choice(WORN))
            strap(start, end, y)
    export(OUT, "DriftTrack")


def strap(start, end, y):
    """A flat iron strip, bright where the wheels run and nailed down."""
    a, b = Vector(start), Vector(end)
    count = 24
    points, faces, uvs, tones = [], [], [], []
    for i in range(count + 1):
        p = a.lerp(b, (i + 0.25) / (count + 0.5))
        lift = 4.0 + (1.1 if i in (0, count) else 0) + 0.25 * fractal(p.x / 9, y, 2)
        for across, up in ((-3.2, 0), (-3.0, 0.7), (3.0, 0.7), (3.2, 0)):
            points.append((p.x, p.y + across, p.z + lift + up))
            rust = 0.62 + 0.3 * fractal(p.x / 14, across, 5)
            tones.append(mix(rgb("b8794e"), (0.92, 0.91, 0.9), min(1, rust)))
    for i in range(count):
        for k in range(3):
            c = i * 4 + k
            faces.append((c, c + 1, c + 5, c + 4))
            uvs.append(
                (
                    (k / 5, i / 6),
                    ((k + 1) / 5, i / 6),
                    ((k + 1) / 5, (i + 1) / 6),
                    (k / 5, (i + 1) / 6),
                )
            )
    add("Forged", points, faces, uvs, tones, smooth=False)
    for i in (2, 9, 15, 22):
        p = a.lerp(b, i / count)
        stone(
            rng,
            (p.x, p.y + u(-0.6, 0.6), p.z + 4.9),
            1.0,
            "6d625b",
            finish="Forged",
            flat=0.45,
        )


def lashing(x, y, z, radius):
    """Iron strap round a post, with the ends turned back."""
    ring = [
        (
            x + (radius + 0.5) * cos(tau * k / 18),
            y + (radius + 0.5) * sin(tau * k / 18),
            z + 0.7 * sin(tau * k / 18),
        )
        for k in range(19)
    ]
    bar(ring, 1.5, "7d746d", flat=0.32, n=8, caps=False)


def timbering():
    """Six sets of peeled oak. The legs spread at the foot, and the caps are wedged against the roof."""
    for k, x in enumerate(SETS):
        z = level(x)
        for side in (-1, 1):
            y = MIDDLE + side * 141
            lean = -side * u(1.0, 2.6)
            skin = rng.choice(OAK)
            foot = (x + u(-1, 1), y, z - 6)
            head = (x + u(-1.5, 1.5), y + lean, z + 236)
            log(
                rng,
                foot,
                head,
                u(10.6, 11.8),
                skin,
                wear=lambda p, z=z: 1 - 0.45 * fade(1 - (p[2] - z) / 34),
            )
            # Some bark is left, mostly on the side that nobody brushes past.
            for _ in range(rng.randint(1, 3)):
                low = u(0.05, 0.6)
                bark(
                    rng,
                    foot,
                    head,
                    11.2,
                    u(0, tau),
                    u(0.4, 0.9),
                    low,
                    low + u(0.15, 0.38),
                )
            # A stone pad under the foot.
            stone(rng, (x, y, z + 1), 19, rng.choice(SHALE), flat=0.3)
            if k in (1, 4):
                lashing(x, y + lean * 0.8, z + 196, 10.6)
        cap = z + 246.5
        sag = u(-1.5, 1.5)
        log(
            rng,
            (x + u(-1, 1), MIDDLE - 157, cap + sag),
            (x + u(-1, 1), MIDDLE + 157, cap - sag),
            u(11.4, 12.6),
            rng.choice(OAK),
            taper=0.96,
        )
        if rng.random() < 0.7:
            low = u(0.15, 0.5)
            bark(
                rng,
                (x, MIDDLE - 157, cap + sag),
                (x, MIDDLE + 157, cap - sag),
                11.6,
                u(0, tau),
                0.7,
                low,
                low + 0.36,
            )
        # Wedges driven between the cap and the roof poles, and at the head of each leg.
        for y in (-96, -20, 64, 120):
            at = MIDDLE + y + u(-9, 9)
            board(
                rng,
                (x - 13, at, cap + 13.4),
                (x + 14, at + u(-3, 3), cap + 14.6),
                u(8, 12),
                4.2,
                (0, 0, 1),
                rng.choice(OAK),
            )
        for side in (-1, 1):
            y = MIDDLE + side * 126
            for dx in (-7, 7):
                board(
                    rng,
                    (x + dx, y, cap - 13),
                    (x + dx * 0.9, y - side * 21, cap - 16),
                    6,
                    3.4,
                    (0, 0, 1),
                    rng.choice(OAK),
                )
    lagging()
    export(OUT, "DriftTimber")


def lagging():
    """Boards behind the legs and poles over the caps. They thin out as the passage goes down."""
    stops = [MOUTH - 4, *SETS, FOOT - 100]
    for k, (a, b) in enumerate(zip(stops, stops[1:])):
        for side in (-1, 1):
            y = MIDDLE + side * 154.5
            z0 = 9.0
            while z0 < 206:
                wide = u(14, 25)
                keep = 0.86 - 0.1 * k
                slipped = side < 0 and k == 4
                if (
                    rng.random() < keep
                    and not (slipped and z0 > 70)
                    and not (k == 1 and side > 0 and z0 > 120)
                ):
                    split = slipped and z0 > 36
                    lap = u(9, 24)
                    start, end = a + lap, b - lap
                    if split:
                        end = a + (b - a) * u(0.3, 0.45)
                    dip = u(-3, 3) if k else 0
                    mid = z0 + wide / 2
                    if a > BRINK > b:
                        # Boards cannot bend at the brink, so they run level and stop there.
                        end = BRINK + 6
                    board(
                        rng,
                        (start, y + side * u(0, 3), level(start) + mid + dip),
                        (end, y + side * u(0, 3), level(end) + mid - dip),
                        wide - 1.4,
                        u(2.8, 4),
                        (0, -side, 0),
                        rng.choice(OAK),
                        broken=split,
                    )
                z0 += wide
        # Split poles carry the roof from one cap to the next.
        y = -118.0
        while y < 122:
            if rng.random() < 0.94 - 0.13 * k:
                start, end = a + u(6, 22), b - u(6, 22)
                pole = (
                    (start, MIDDLE + y, level(start) + 263),
                    (end, MIDDLE + y + u(-6, 6), level(end) + 263),
                )
                if a > BRINK > b:
                    pole = pole[0], (BRINK + 4, pole[1][1], level(BRINK) + 263)
                log(rng, *pole, u(4.4, 6.4), rng.choice(OAK), n=12, step=12)
            y += u(13, 24)
    # A leg from an older set leans where the boards gave way, sawn off and left.
    log(
        rng,
        (-8796, MIDDLE - 137, level(-8796) - 2),
        (-8762, MIDDLE - 149, level(-8762) + 176),
        8.6,
        "7f6a50",
        n=20,
    )


def hook(x, side, z, way):
    """An iron bracket on a post for a lamp, to the west of it or, with way -1, to the east."""
    y = MIDDLE + side * 134
    line = [
        (x + way * dx, y - side * dy, z + dz)
        for dx, dy, dz in (
            (9, -2, -16),
            (2, 0, -6),
            (-4, 0.6, 0),
            (-12, 1, 1.5),
            (-18, 1, 0),
            (-20, 1, -3),
        )
    ]
    bar(line, [1.4, 1.3, 1.2, 1.1, 1.0, 0.8], "5f5853")
    plate = [(x + way * 8, y + side * 2.6, z + dz) for dz in (-24, 8)]
    bar(plate, 2.2, "5f5853", flat=0.4)


def ironwork():
    for x, side in LAMPS:
        way = -1 if x == LAMPS[0][0] else 1
        hook(x, side, level(x) + 182, way)
    # A chain hangs from the second cap, where the tubs were let down.
    x, y = SETS[1] - 15, MIDDLE - 118
    for k in range(15):
        z = level(x) + 236 - 5.4 * k
        turn = k % 2 * pi / 2
        ring = [
            (
                x + 1.7 * cos(tau * t / 12) * cos(turn),
                y + 1.7 * cos(tau * t / 12) * sin(turn),
                z + 3.6 * sin(tau * t / 12),
            )
            for t in range(13)
        ]
        bar(ring, 0.65, "655d57", n=7, caps=False)
    export(OUT, "DriftIron")


def lamp_store():
    """The lamp bench. Twelve pegs, three lamps. The other nine went down."""
    x, y, z = -8090, -440, 1240
    for dx in (-23, 23):
        for dy in (-28, 28):
            log(
                rng,
                (x + dx, y + dy, z - 2),
                (x + dx * 0.97, y + dy * 0.98, z + 73),
                3.9,
                "97795a",
                n=14,
            )
        board(
            rng,
            (x + dx, y - 27, z + 20),
            (x + dx, y + 27, z + 20),
            8,
            3.4,
            (1, 0, 0),
            "9c805d",
        )
        board(
            rng,
            (x + dx, y - 27, z + 66),
            (x + dx, y + 27, z + 66),
            9,
            3.4,
            (1, 0, 0),
            "9c805d",
        )
    for k in range(3):
        across = x - 19 + 19 * k
        board(
            rng,
            (across, y - 35, z + 75.8),
            (across, y + 35, z + 75.8),
            18.4,
            4.2,
            (0, 0, 1),
            rng.choice(OAK),
        )
    for k in range(2):
        across = x - 13 + 26 * k
        board(
            rng,
            (across, y - 31, z + 24.5),
            (across, y + 31, z + 24.5),
            23,
            3,
            (0, 0, 1),
            rng.choice(OAK),
        )
    # Oil jars and a folded cloth on the shelf and the end of the bench.
    for dx, dy, size, tint in (
        (-13, 14, 9.6, "8a5f43"),
        (9, 18, 7.8, "9b7352"),
        (-10, -8, 8.6, "76553f"),
    ):
        jar((x + dx, y + dy, z + 26), size, tint)
    jar((x - 17, y - 22, z + 78), 6.2, "8a5f43")
    fold((x + 14, y - 24, z + 78))
    # The peg rail, with the name of the place cut over it.
    for high, wide in ((173, 18), (150, 11)):
        board(
            rng,
            (x - 82, -473.4, z + high),
            (x + 82, -473.4, z + high),
            wide,
            3.6,
            (0, 1, 0),
            "b39a78" if high > 160 else "8d7353",
        )
    for k in range(12):
        px = x - 71.5 + 13 * k
        bar(
            [(px, -473, z + 150), (px, -463, z + 151), (px, -459.5, z + 154)],
            1.05,
            "bca283",
            finish="MineTimber",
            n=9,
        )
    export(OUT, "DriftBench")


def jar(foot, size, tint):
    """A thrown jar with a stopper."""
    outline = [
        (0.0, 0.0),
        (0.62, 0.0),
        (0.72, 0.05),
        (0.98, 0.55),
        (1.0, 0.85),
        (0.86, 1.2),
        (0.5, 1.45),
        (0.42, 1.55),
        (0.54, 1.66),
        (0.5, 1.72),
        (0.36, 1.7),
        (0.34, 1.86),
        (0.2, 1.92),
        (0.0, 1.93),
    ]
    n = 24
    points, faces, uvs, tones = [], [], [], []
    for r, h in outline:
        for j in range(n):
            a = tau * j / n
            points.append(
                (
                    foot[0] + size * r * cos(a),
                    foot[1] + size * r * sin(a),
                    foot[2] + size * h,
                )
            )
            tone = (
                rgb("a58a63")
                if h > 1.69
                else shade(rgb(tint), 0.85 + 0.35 * fractal(2 * a, h * 9, size))
            )
            tones.append((*tone, 0.55))
    for i in range(len(outline) - 1):
        for j in range(n):
            k = (j + 1) % n
            faces.append((i * n + j, i * n + k, (i + 1) * n + k, (i + 1) * n + j))
            uvs.append(
                (
                    (j / n, i / 13),
                    ((j + 1) / n, i / 13),
                    ((j + 1) / n, (i + 1) / 13),
                    (j / n, (i + 1) / 13),
                )
            )
    add("MineGround", points, faces, uvs, tones)


def fold(foot):
    for k in range(3):
        rows, uvs, tones = [], [], []
        for j in range(10):
            t = j / 9
            row = [
                (
                    foot[0] - 9 + 2 * i + u(-0.2, 0.2),
                    foot[1] - 8 + 16 * t,
                    foot[2]
                    + 1.0
                    + 1.5 * k
                    + 0.5 * fractal(i / 3, t * 3, k)
                    - 1.4 * fade(1 - 6 * min(t, 1 - t)),
                )
                for i in range(10)
            ]
            rows.append(row)
            uvs.append([(i / 12, t / 1.2) for i in range(10)])
            tones.append([shade(rgb("a79c86"), 0.8 + 0.1 * k)] * 10)
        surface("Canvas", rows, uvs, tones, smooth=False)


def tally():
    """Two columns of hooks. Nine brass tags hang under BELOW, and nothing under HOME."""
    x, z, face = -8060, 1385, -186
    for k in range(4):
        across = x - 41.5 + 27.6 * k
        board(
            rng,
            (across, face + 1.6, z - 35),
            (across, face + 1.6, z + 35),
            27,
            4,
            (0, -1, 0),
            rng.choice(OAK[:3]),
        )
    for high in (-37, 37):
        board(
            rng,
            (x - 58, face, z + high),
            (x + 58, face, z + high),
            7.5,
            6,
            (0, -1, 0),
            "8d7353",
        )
    for dx in (-58, 58):
        board(
            rng,
            (x + dx, face, z - 40),
            (x + dx, face, z + 40),
            7.5,
            6,
            (0, -1, 0),
            "8d7353",
        )
    # Seen from the passage, which is south of the board, east is on the left hand.
    for column, tags in ((24, True), (-24, False)):
        for row in range(3):
            for k in range(3):
                hx, hz = x + column + 13 * (k - 1), z + 5 - 14 * row
                bar(
                    [
                        (hx, face - 0.5, hz),
                        (hx, face - 3.6, hz - 0.4),
                        (hx, face - 4.4, hz + 1.8),
                    ],
                    0.42,
                    "6d645d",
                    n=7,
                )
                if tags:
                    tag((hx, face - 3.0, hz), row * 3 + k)
    export(OUT, "DriftTally")


def tag(at, seed):
    """A round brass tag with a hole, on its hook."""
    n, swing = 22, 0.10 * ((seed * 7) % 5 - 2)
    points, faces, uvs, tones = [], [], [], []
    middle = 4.1

    def flat(p):
        # Lean the projection, so that the rim gets some of the texture too.
        return (p[0] + p[1]) / 9, (p[2] - 0.37 * p[1]) / 9

    for layer in (0, 1):
        for r in (0.05, 0.8, 2.9, 3.4):
            for j in range(n):
                a = tau * j / n
                lift = 0.3 + 0.9 * (1 - (r / 3.4) ** 2)
                across, down = r * cos(a), -middle + r * sin(a)
                points.append(
                    (
                        at[0] + across * cos(swing) + down * sin(swing),
                        at[1] - (lift if layer else -0.1),
                        at[2] + down * cos(swing) - across * sin(swing),
                    )
                )
                tones.append(
                    shade(
                        rgb("d8b06a"),
                        0.62 + 0.16 * r / 3.4 + 0.2 * fractal(across, down, seed),
                    )
                )
    for layer in (0, 1):
        for i in range(3):
            for j in range(n):
                k = (j + 1) % n
                p = (layer * 4 + i) * n
                faces.append((p + j, p + k, p + n + k, p + n + j))
                uvs.append([flat(points[c]) for c in faces[-1]])
    for j in range(n):
        k = (j + 1) % n
        faces.append((3 * n + j, 3 * n + k, 7 * n + k, 7 * n + j))
        uvs.append([flat(points[c]) for c in faces[-1]])
    add("Brass", points, faces, uvs, tones)


def door():
    """The inside of one leaf, about its middle at the floor. Planks, ledges and a brace, with hinge straps."""
    for k in range(5):
        y = -41.6 + 20.8 * k
        board(
            rng,
            (0, y, 1),
            (0, y + u(-0.4, 0.4), 229),
            20.3,
            7,
            (-1, 0, 0),
            rng.choice(OAK),
        )
    for z in (38, 118, 198):
        board(rng, (-5.4, -50, z), (-5.4, 50, z), 17, 4.6, (-1, 0, 0), "8d7353")
    for low, high in ((47, 109), (127, 189)):
        board(rng, (-5.2, -44, low), (-5.2, 44, high), 14, 4, (-1, 0, 0), "97795a")
    for z in (38, 198):
        bar(
            [(-8.6, 52, z), (-8.4, 20, z), (-8.4, -30, z), (-8.2, -42, z)],
            [3.4, 3.2, 2.4, 0.6],
            "625b56",
            flat=0.26,
        )
        for y in (44, 28, 10, -8, -26):
            stone(rng, (-9.4, y, z), 1.7, "7d746d", finish="Forged", flat=1)
    for k, z in enumerate((38, 118, 198)):
        for y in (-38, -20, 2, 22, 40):
            if k == 1:
                stone(
                    rng,
                    (-7.9, y + u(-1, 1), z + u(-4, 4)),
                    1.2,
                    "6d645d",
                    finish="Forged",
                    flat=1,
                )
    ring = [
        (-9.8, -40 + 5.4 * sin(tau * t / 20), 104 - 5.4 * cos(tau * t / 20))
        for t in range(21)
    ]
    bar(ring, 0.95, "7d746d", n=9, caps=False)
    stone(rng, (-9, -40, 110), 2.6, "6d645d", finish="Forged", flat=1)
    export(OUT, "DriftDoor")


def doorway():
    """Legs and a lintel round the doors, and a sill."""
    for side in (-1, 1):
        y = MIDDLE + side * 117
        log(rng, (-7909, y, 1236), (-7909, y - side * 0.5, 1474), 10, rng.choice(OAK))
    log(
        rng,
        (-7909, MIDDLE - 134, 1481),
        (-7909, MIDDLE + 134, 1481),
        11,
        rng.choice(OAK),
    )
    board(
        rng,
        (-7906, MIDDLE - 108, 1239.6),
        (-7906, MIDDLE + 108, 1239.6),
        22,
        4,
        (0, 0, 1),
        "8d7353",
    )
    export(OUT, "DriftDoorway")


for part in (rock, floor, track, timbering, ironwork, lamp_store, tally, door, doorway):
    part()
