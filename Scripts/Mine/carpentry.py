"""Timber, iron and tools for the rooms of the mine, built from kit.py. World centimetres."""

from math import cos, hypot, pi, radians, sin, tau

from mathutils import Vector

from Mine.kit import (
    OAK,
    SHALE,
    WORN,
    add,
    bar,
    bark,
    board,
    fade,
    fractal,
    lashing,
    log,
    rgb,
    shade,
    stone,
    surface,
)

IRON = "5f5853"
HEMP = "a48c62"


def leg(rng, foot, head, radius=10.8, strips=2, tints=OAK):
    """An upright with some of its bark left, on a stone pad."""
    log(
        rng,
        foot,
        head,
        radius,
        rng.choice(tints),
        wear=lambda p: 1 - 0.45 * fade(1 - (p[2] - foot[2]) / 34),
    )
    for _ in range(rng.randint(1, strips) if strips else 0):
        low = rng.uniform(0.05, 0.55)
        bark(
            rng,
            foot,
            head,
            radius + 0.3,
            rng.uniform(0, tau),
            rng.uniform(0.4, 0.9),
            low,
            low + rng.uniform(0.15, 0.38),
        )
    stone(
        rng, (foot[0], foot[1], foot[2] + 5), radius * 1.75, rng.choice(SHALE), flat=0.3
    )


def wedges(rng, at, count, spread, top):
    """Split wedges driven in over a cap. Spread is the direction that they are set out along."""
    along = Vector(spread)
    for k in range(count):
        t = (k + 0.5) / count * 2 - 1 + rng.uniform(-0.1, 0.1)
        p = Vector(at) + along * t
        across = along.normalized().cross(Vector((0, 0, 1))) * 14
        board(
            rng,
            tuple(p - across + Vector((0, 0, top))),
            tuple(p + across + Vector((0, 0, top + 1.2))),
            rng.uniform(8, 12),
            4.2,
            (0, 0, 1),
            rng.choice(OAK),
        )


def timber_set(rng, foot, width, height, along_x=False, bands=False):
    """Two legs and a cap across a passage. The size is that of the hidden posts in VaultMineRooms.cpp."""
    x, y, z = foot
    across = Vector((1, 0, 0)) if along_x else Vector((0, 1, 0))
    for side in (-1, 1):
        p = Vector(foot) + across * side * (width / 2 - 8)
        head = p - across * side * rng.uniform(1, 2.6) + Vector((0, 0, height - 20))
        leg(rng, tuple(p - Vector((0, 0, 6))), tuple(head))
        if bands:
            lashing(p.x, p.y, z + height - 60, 11)
    middle = Vector((x, y, z + height - 9))
    sag = Vector((0, 0, rng.uniform(-1.5, 1.5)))
    left = tuple(middle - across * (width / 2 + 7) + sag)
    right = tuple(middle + across * (width / 2 + 7) - sag)
    log(rng, left, right, rng.uniform(11.4, 12.4), rng.choice(OAK), taper=0.96)
    low = rng.uniform(0.1, 0.5)
    bark(rng, left, right, 11.8, rng.uniform(0, tau), 0.7, low, low + 0.36)
    wedges(rng, tuple(middle), max(3, round(width / 75)), across * (width / 2 - 24), 14)


def lagging(rng, start, end, out, low=10, high=200, keep=0.85, tint=OAK):
    """Boards behind the legs along one wall. Out points from the room to the wall."""
    a, b, away = Vector(start), Vector(end), Vector(out)
    z = low
    along = (b - a).normalized()
    while z < high:
        wide = rng.uniform(14, 25)
        if rng.random() < keep:
            up = Vector((0, 0, z + wide / 2))
            dip = Vector((0, 0, rng.uniform(-2.5, 2.5)))
            back = away * rng.uniform(0, 3)
            board(
                rng,
                tuple(a + up + dip + back + along * rng.uniform(0, 12)),
                tuple(b + up - dip + back - along * rng.uniform(0, 12)),
                wide - 1.4,
                rng.uniform(2.8, 4),
                tuple(-away),
                rng.choice(tint),
            )
        z += wide


def prop(rng, foot, height, radius=15.5):
    """A stout pit prop with a headboard under the roof."""
    x, y, z = foot
    top = z + height + 5
    leg(
        rng,
        (x, y, z - 6),
        (x + rng.uniform(-2, 2), y + rng.uniform(-2, 2), top),
        radius,
        3,
    )
    turn = rng.uniform(-0.25, 0.25)
    reach = Vector((38 * cos(turn), 38 * sin(turn), 0))
    for k in (0, 1):
        p = Vector((x, y, top + 3 + 6 * k))
        side = Vector((0, 0, rng.uniform(-0.6, 0.6)))
        board(
            rng,
            tuple(p - reach * (1 - 0.2 * k) + side),
            tuple(p + reach * (1 - 0.2 * k) - side),
            34 - 5 * k,
            6,
            (0, 0, 1),
            rng.choice(OAK),
        )


def planks(rng, x0, y0, x1, y1, top, along_x, thick=5.0, tint=WORN, wide=22.0, gap=0.8):
    """A deck of boards over a rectangle. Along_x is the way that they run."""
    low, high = (y0, y1) if along_x else (x0, x1)
    count = max(1, round((high - low) / wide))
    each = (high - low) / count
    for k in range(count):
        s = low + each * (k + 0.5)
        z = top - thick / 2 + rng.uniform(-0.7, 0.2)
        start, end = ((x0, s, z), (x1, s, z)) if along_x else ((s, y0, z), (s, y1, z))
        board(rng, start, end, each - gap, thick, (0, 0, 1), rng.choice(tint))


def step(rng, x0, y0, x1, y1, top, drop, along_x, sides="EWNS"):
    """A tread with boards closing it in below. Along_x is the way that the tread boards run."""
    planks(rng, x0, y0, x1, y1, top, along_x)
    z = top - 5 - (drop - 4) / 2
    for side in sides:
        x = {"E": x1 - 2, "W": x0 + 2}.get(side)
        y = {"N": y1 - 2, "S": y0 + 2}.get(side)
        if x is not None:
            line, face = (
                ((x, y0 + 2, z), (x, y1 - 2, z)),
                (1 if side == "E" else -1, 0, 0),
            )
        else:
            line, face = (
                ((x0 + 2, y, z), (x1 - 2, y, z)),
                (0, 1 if side == "N" else -1, 0),
            )
        board(rng, *line, drop - 4, 3.4, face, rng.choice(OAK))


def crate(rng, x0, y0, x1, y1, low, high, lid=True):
    """A nailed box. Its top is at the given height, so that things can stand on it."""
    rows = max(1, round((high - low - 4) / 17))
    each = (high - low - 4) / rows
    for k in range(rows):
        z = low + each * (k + 0.5)
        tint = rng.choice(OAK)
        for x, face in ((x0 + 2, -1), (x1 - 2, 1)):
            board(
                rng, (x, y0 + 1, z), (x, y1 - 1, z), each - 0.8, 3, (face, 0, 0), tint
            )
        for y, face in ((y0 + 3, -1), (y1 - 3, 1)):
            board(
                rng,
                (x0 + 3, y, z),
                (x1 - 3, y, z),
                each - 0.8,
                3,
                (0, face, 0),
                rng.choice(OAK),
            )
    for x in (x0, x1):
        for y in (y0 + 5, y1 - 5):
            out = 1 if x == x1 else -1
            board(
                rng,
                (x + out * 0.8, y, low),
                (x + out * 0.8, y, high - 4),
                7,
                2.6,
                (out, 0, 0),
                "8d7353",
            )
    if lid:
        planks(rng, x0 - 2, y0 - 2, x1 + 2, y1 + 2, high, False, 4, OAK, 17)


def rope(points, radius=1.5, tint=HEMP):
    bar(points, radius, tint, finish="Canvas", n=9, laid=True)


def coil(rng, foot, size=30.0, turns=5, thick=2.2):
    """A coil of rope on the floor."""
    line = []
    for k in range(turns * 22):
        a = tau * k / 22
        r = size - 2.4 * (k / 22 % 3) + rng.uniform(-0.5, 0.5)
        line.append(
            (
                foot[0] + r * cos(a),
                foot[1] + r * sin(a),
                foot[2] + thick + 0.8 * thick * k / 22,
            )
        )
    rope(line, thick)


def wheel(centre, axle, radius, thick=4.0, tint=IRON):
    """A cast wheel. Axle is the way that its axle points."""
    c, a = Vector(centre), Vector(axle).normalized()
    bar([tuple(c - a * thick / 2), tuple(c + a * thick / 2)], radius, tint, n=22)
    bar([tuple(c - a * thick), tuple(c + a * thick)], radius * 0.3, tint, n=12)
    bar(
        [tuple(c + a * (thick / 2 + 0.6) + v) for v in ring(a, radius * 0.86, 22)],
        1.1,
        "7d746d",
        n=6,
        caps=False,
    )


def ring(axis, radius, n):
    side = axis.orthogonal().normalized()
    up = axis.cross(side)
    return [
        (side * cos(tau * k / n) + up * sin(tau * k / n)) * radius for k in range(n + 1)
    ]


def tub(rng, x, y, z):
    """A coal tub, 1.1 by 1.2 m, boarded and strapped and full of broken stone."""
    for side in (-1, 1):
        for k in range(4):
            high = z + 32 + 19 * k
            board(
                rng,
                (x + side * 52, y - 58, high),
                (x + side * 52, y + 58, high),
                18.4,
                4.4,
                (side, 0, 0),
                rng.choice(OAK),
            )
            board(
                rng,
                (x - 50, y + side * 57, high),
                (x + 50, y + side * 57, high),
                18.4,
                4.4,
                (0, side, 0),
                rng.choice(OAK),
            )
        for dy in (-38, 0, 38):
            bar(
                [(x + side * 55.2, y + dy, z + 22), (x + side * 55.2, y + dy, z + 101)],
                3.2,
                IRON,
                flat=0.3,
                n=8,
            )
            for high in (31, 50, 69, 88):
                stone(
                    rng,
                    (x + side * 56, y + dy, z + high),
                    1.6,
                    "7d746d",
                    finish="Forged",
                    flat=1,
                )
        for dx in (-26, 26):
            bar(
                [(x + dx, y + side * 60.2, z + 22), (x + dx, y + side * 60.2, z + 101)],
                3.2,
                IRON,
                flat=0.3,
                n=8,
            )
        for dy in (-40, 40):
            wheel((x + side * 40, y + dy, z + 17), (1, 0, 0), 10.5)
        bar(
            [(x - 57, y + side * 60, z + 101), (x + 57, y + side * 60, z + 101)],
            2.2,
            IRON,
            flat=0.6,
            n=8,
        )
        bar(
            [(x + side * 55, y - 61, z + 101), (x + side * 55, y + 61, z + 101)],
            2.2,
            IRON,
            flat=0.6,
            n=8,
        )
        # The coupling.
        bar(
            [
                (x, y + side * v, z + h)
                for v, h in ((58, 24), (68, 24), (71, 28), (68, 31), (63, 29))
            ],
            1.5,
            IRON,
            n=8,
        )
        board(
            rng,
            (x + side * 34, y - 60, z + 24),
            (x + side * 34, y + 60, z + 24),
            12,
            7,
            (0, 0, 1),
            "74604a",
        )
    for dy in (-40, 40):
        bar([(x - 46, y + dy, z + 17), (x + 46, y + dy, z + 17)], 2.4, IRON, n=10)
    planks(rng, x - 50, y - 55, x + 50, y + 55, z + 30, False, 4)
    mound(rng, (x, y, z + 88), (47, 52), 18, 90, sizes=(5, 13))


def mound(rng, foot, reach, height, count, sizes=(4, 14), tints=SHALE, dirt=True):
    """A heap of broken stone, with dirt between the pieces."""
    x, y, z = foot
    rx, ry = reach if isinstance(reach, tuple) else (reach, reach)
    seed = rng.uniform(0, 900)

    def rise(r, a):
        lump = 0.8 + 0.5 * fractal(1.4 * cos(a) + seed, 1.4 * sin(a), 2.2 * r)
        return height * (1 - fade(r) ** 0.8) * lump

    if dirt:
        n, rings = 48, 18
        rows, uvs, tones = [], [], []
        for i in range(rings + 1):
            r = 1.12 * (1 - i / rings)
            row, uv, tone = [], [], []
            for j in range(n + 1):
                a = -tau * j / n
                px, py = x + rx * r * cos(a), y + ry * r * sin(a)
                high = (
                    rise(r, a)
                    + 1.8 * fractal(px / 9, py / 9, seed)
                    - 6 * fade((r - 0.9) * 5)
                )
                row.append((px, py, z + high))
                uv.append((px / 150, py / 150))
                tone.append(
                    (
                        *shade(
                            rgb("8f877b"), 0.72 + 0.4 * fractal(px / 22, py / 22, 3)
                        ),
                        0.9,
                    )
                )
            rows.append(row)
            uvs.append(uv)
            tones.append(tone)
        surface("MineGround", rows, uvs, tones)
    for _ in range(count):
        r, a = rng.random() ** 0.6, rng.uniform(0, tau)
        size = rng.uniform(*sizes) * (0.6 + 0.4 * rng.random() + 0.35 * r)
        stone(
            rng,
            (x + rx * r * cos(a), y + ry * r * sin(a), z + rise(r, a) + size * 0.12),
            size,
            rng.choice(tints),
            flat=rng.uniform(0.5, 0.85),
            fine=size > 9,
        )


def boulder(rng, centre, size, tint=None, flat=0.8, dry=1.0):
    """A block that fell from the roof, big enough to need detail of its own."""
    planes = []
    for _ in range(15):
        d = Vector((rng.gauss(0, 1), rng.gauss(0, 1), rng.gauss(0, 1))).normalized()
        planes.append((d, rng.uniform(0.66, 1.0)))
    n = max(24, min(72, round(size)))
    levels = n // 2
    base = rgb(tint or rng.choice(SHALE))
    seed = rng.uniform(0, 900)
    points, colours = [], []
    faces: list[tuple[int, ...]] = []
    for i in range(levels + 1):
        for j in range(n):
            up, around = pi * i / levels, tau * j / n
            d = Vector((sin(up) * cos(around), sin(up) * sin(around), cos(up)))
            cuts = sorted(reach / d.dot(k) for k, reach in planes if d.dot(k) > 0.05)
            r = min([1.08, *cuts])
            # Chipped along the edges, where two cuts meet.
            edge = fade(1 - (cuts[1] - cuts[0]) / 0.09) if len(cuts) > 1 else 0
            r -= 0.035 * edge * (0.6 + fractal(d.x * 5 + seed, d.y * 5, d.z * 5))
            q = d * r * size
            q += d * (
                0.05 * size * fractal(q.x / 30 + seed, q.y / 30, q.z / 12)
                + 0.8 * fractal(q.x / 6, q.y / 6, q.z / 6)
            )
            points.append((centre[0] + q.x, centre[1] + q.y, centre[2] + q.z * flat))
            tone = (
                0.8 + 0.34 * fractal(q.x / 40 + seed, q.y / 40, q.z / 25) + 0.2 * edge
            )
            colours.append((*shade(base, tone * (0.66 + 0.34 * (d.z + 1) / 2)), dry))
    uvs = []
    for i in range(levels):
        for j in range(n):
            k = (j + 1) % n
            face = (i * n + j, i * n + k, (i + 1) * n + k, (i + 1) * n + j)
            faces.append(face)
            uvs.append(
                [
                    (
                        (points[c][0] + 0.7 * points[c][2]) / 190,
                        (points[c][1] - 0.7 * points[c][2]) / 190,
                    )
                    for c in face
                ]
            )
    add("MineRock", points, faces, uvs, colours).data.validate()


def track(rng, x, y0, y1, z, half=40.0):
    """An iron-strapped tub road that runs north and south."""
    y = y0 + 20
    while y < y1:
        skew = rng.uniform(-5, 5)
        log(
            rng,
            (x - half - rng.uniform(22, 30), y - skew, z - 1.5),
            (x + half + rng.uniform(22, 30), y + skew, z - 1.5),
            6.2,
            rng.choice(WORN),
            n=14,
        )
        y += rng.uniform(58, 68)
    for side in (-1, 1):
        y = y0
        while y < y1 - 30:
            end = min(y1, y + rng.uniform(200, 260))
            ends = (
                (x + side * half, y - 0.6, z + 1.5),
                (x + side * half, end + 0.6, z + 1.5),
            )
            board(rng, *ends, 8.4, 7.4, (0, 0, 1), rng.choice(WORN))
            rail(rng, *ends)
            y = end


def rail(rng, start, end):
    """The strap of kit.py runs along X, so this lays it along Y."""
    a, b = Vector(start), Vector(end)
    count = 24
    points, faces, uvs, tones = [], [], [], []
    for i in range(count + 1):
        p = a.lerp(b, i / count)
        lift = 4.0 + 0.25 * fractal(p.y / 9, p.x, 2)
        for across, up in ((3.2, 0), (3.0, 0.7), (-3.0, 0.7), (-3.2, 0)):
            points.append((p.x + across, p.y, p.z + lift + up))
            tones.append(
                shade((0.92, 0.88, 0.84), 0.72 + 0.4 * fractal(p.y / 14, across, 5))
            )
    for i in range(count):
        for k in range(3):
            c = i * 4 + k
            faces.append((c, c + 1, c + 5, c + 4))
            uvs.append(
                [
                    (u / 5, v / 6)
                    for u, v in ((k, i), (k + 1, i), (k + 1, i + 1), (k, i + 1))
                ]
            )
    add("Forged", points, faces, uvs, tones, smooth=False)
    for i in (2, 9, 15, 22):
        p = a.lerp(b, i / count)
        stone(rng, (p.x, p.y, p.z + 4.9), 1.0, "6d625b", finish="Forged", flat=0.45)


def signboard(rng, x, y, z, yaw, letters, height):
    """A board behind a sign. The place, the turn, the text and its height are those given to Scenery.Sign."""
    out = Vector((cos(radians(yaw)), sin(radians(yaw)), 0))
    side = Vector((-out.y, out.x, 0))
    half = side * (len(letters) * height * 0.33 + 9)
    p = Vector((x, y, z + height * 0.5)) - out * 2.4
    board(
        rng,
        tuple(p - half),
        tuple(p + half),
        height * 1.6 + 3,
        3.4,
        tuple(out),
        rng.choice(("b39a78", "a98d69")),
    )
    for k in (-0.86, 0.86):
        at = p + half * k + out * 1.9
        stone(rng, tuple(at), 1.5, "7d746d", finish="Forged", flat=1)


def lamp_hook(x, y, z, side):
    """An iron arm on the west side of a post for a lantern, which hangs 20 cm from the post's middle."""
    line = (
        (9, -2, -16),
        (2, 0, -6),
        (-4, 0.6, 0),
        (-12, 1, 1.5),
        (-18, 1, 0),
        (-20, 1, -3),
    )
    bar(
        [(x + dx, y - side * dy, z + dz) for dx, dy, dz in line],
        [1.4, 1.3, 1.2, 1.1, 1.0, 0.8],
        IRON,
    )


def handle(rng, start, end, radius=1.7):
    log(rng, start, end, radius, "a98d69", n=12, step=5)


def pick(rng, foot, head, across=(1, 0, 0)):
    """A pick leaning somewhere, head up."""
    handle(rng, foot, head)
    h, a = Vector(head), Vector(across).normalized()
    down = (Vector(foot) - h).normalized()
    line = [
        tuple(h + a * t * 30 + down * (abs(t) ** 2 * 8 - 1))
        for t in (-1, -0.6, -0.2, 0.2, 0.6, 1)
    ]
    bar(line, [0.5, 1.6, 2.6, 2.6, 1.6, 0.5], "7d746d", n=10)


def hammer(rng, foot, head, across=(1, 0, 0)):
    handle(rng, foot, head, 1.6)
    h, a = Vector(head), Vector(across).normalized()
    bar(
        [tuple(h - a * 9), tuple(h - a * 8), tuple(h + a * 8), tuple(h + a * 9)],
        [2.6, 3.4, 3.4, 2.6],
        "6d645d",
        n=8,
    )


def shovel(rng, foot, head):
    """Blade down. Head is the top of the handle."""
    f, h = Vector(foot), Vector(head)
    up = (h - f).normalized()
    handle(rng, tuple(f + up * 24), head)
    side = up.cross(Vector((0, 0, 1)))
    side = side.normalized() if side.length > 0.1 else Vector((1, 0, 0))
    out = side.cross(up)
    rows = []
    for t in (0, 0.25, 0.6, 1):
        wide = 11.5 * (0.45 + 0.55 * fade(t * 2.4)) * (1 - 0.15 * fade((t - 0.7) * 3))
        rows.append(
            [
                tuple(f + up * 30 * t + side * wide * s + out * (3 * s * s))
                for s in (-1, -0.5, 0, 0.5, 1)
            ]
        )
    for flip in (False, True):
        grid = [r[::-1] for r in rows] if flip else rows
        surface(
            "Forged",
            grid,
            [[(i / 6, j / 6) for i in range(5)] for j in range(4)],
            [[(0.6, 0.56, 0.52)] * 5] * 4,
        )


def cloth(rng, top, wide, long, face, tint, folds=5.0):
    """A coat or a blanket that hangs from its top edge."""
    p, out = Vector(top), Vector(face).normalized()
    side = out.cross(Vector((0, 0, 1)))
    seed = rng.uniform(0, 90)
    n, m = 30, 26
    rows, uvs, tones = [], [], []
    for j in range(m + 1):
        t = 1 - j / m
        row, tone = [], []
        for i in range(n + 1):
            s = i / n * 2 - 1
            deep = (0.25 + 0.75 * t) * (
                sin(folds * pi * s + seed) + 0.6 * fractal(3 * s + seed, 2 * t, 1)
            )
            narrow = 0.55 + 0.45 * fade(t * 2.2)
            at = p + side * wide / 2 * s * narrow + out * (4 + 3.4 * deep)
            row.append(
                tuple(at - Vector((0, 0, long * t + 2 * fractal(s * 2, seed, 1) * t)))
            )
            tone.append(
                shade(rgb(tint), 0.72 + 0.22 * deep + 0.1 * fractal(4 * s, 5 * t, seed))
            )
        rows.append(row)
        tones.append(tone)
        uvs.append([(i / n * wide / 40, t * long / 40) for i in range(n + 1)])
    surface("Canvas", rows, uvs, tones)
    surface(
        "Canvas",
        [r[::-1] for r in rows],
        [r[::-1] for r in uvs],
        [r[::-1] for r in tones],
    )


def spread(rng, x0, y0, x1, y1, z, tint, lumps=3.0):
    """A blanket lying down."""
    n = 26
    seed = rng.uniform(0, 90)
    rows, uvs, tones = [], [], []
    for j in range(n + 1):
        row, tone = [], []
        for i in range(n + 1):
            x, y = x1 + (x0 - x1) * i / n, y0 + (y1 - y0) * j / n
            edge = min(i, n - i, j, n - j) / n
            bump = lumps * (1 + fractal(x / 16 + seed, y / 16, 1)) * fade(edge * 9)
            row.append(
                (
                    x + 2 * fractal(y / 14, seed, 2),
                    y + 2 * fractal(x / 14, seed, 5),
                    z + bump + 0.3,
                )
            )
            tone.append(
                shade(
                    rgb(tint),
                    0.72
                    + 0.12 * bump / max(lumps, 1)
                    + 0.12 * fractal(x / 6, y / 6, 2),
                )
            )
        rows.append(row)
        tones.append(tone)
        uvs.append([(i / 9, j / 9) for i in range(n + 1)])
    surface("Canvas", rows, uvs, tones)


def straw(rng, x0, y0, x1, y1, z, count):
    """Loose straw, thicker in the middle."""
    points: list[tuple[float, float, float]] = []
    faces, uvs, tones = [], [], []
    for _ in range(count):
        x = (x0 + x1) / 2 + (x1 - x0) / 2 * max(-1, min(1, rng.gauss(0, 0.5)))
        y = (y0 + y1) / 2 + (y1 - y0) / 2 * max(-1, min(1, rng.gauss(0, 0.5)))
        near = (
            1
            - hypot((x * 2 - x0 - x1) / (x1 - x0), (y * 2 - y0 - y1) / (y1 - y0)) / 1.5
        )
        a, size = rng.uniform(0, tau), rng.uniform(7, 17)
        d, w = (
            Vector((cos(a) * size, sin(a) * size, rng.uniform(-2, 3))),
            Vector((-sin(a), cos(a), 0)) * 0.45,
        )
        p = Vector((x, y, z + 0.8 + rng.random() * 9 * max(0, near)))
        k = len(points)
        points += [
            tuple(p - d - w),
            tuple(p + d - w),
            tuple(p + d + w),
            tuple(p - d + w),
        ]
        # Y is turned round in Blender, so this winding faces up.
        faces.append((k + 3, k + 2, k + 1, k))
        uvs.append([(0, 0), (0.3, 0), (0.3, 0.02), (0, 0.02)])
        tones += [shade(rgb("b99a5a"), rng.uniform(0.6, 1.1))] * 4
    add("Canvas", points, faces, uvs, tones, smooth=False, keep=True)


def box(finish, centre, size, tint, yaw=0.0, tilt=0.0):
    """A small plain block with its edges taken off, for books and plates."""
    hx, hy, hz = (s / 2 for s in size)
    b = min(size) * 0.14
    points = []
    for z, inset in ((-hz, b), (-hz + b, 0), (hz - b, 0), (hz, b)):
        for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
            p = Vector((sx * (hx - inset), sy * (hy - inset), z))
            p = Vector(
                (
                    p.x * cos(tilt) + p.z * sin(tilt),
                    p.y,
                    p.z * cos(tilt) - p.x * sin(tilt),
                )
            )
            points.append(
                (
                    centre[0] + p.x * cos(yaw) - p.y * sin(yaw),
                    centre[1] + p.x * sin(yaw) + p.y * cos(yaw),
                    centre[2] + p.z,
                )
            )
    faces: list[tuple[int, ...]] = [(0, 1, 2, 3), (12, 13, 14, 15)]
    faces += [
        (4 * i + j, 4 * i + (j + 1) % 4, 4 * i + 4 + (j + 1) % 4, 4 * i + 4 + j)
        for i in range(3)
        for j in range(4)
    ]
    flat = [
        [
            ((points[c][0] + points[c][2]) / 40, (points[c][1] + points[c][2]) / 40)
            for c in f
        ]
        for f in faces
    ]
    add(finish, points, faces, flat, [rgb(tint)] * 16, smooth=False)


def bowl(foot, size, tint):
    """A turned wooden bowl."""
    outline = [
        (0, 0),
        (0.5, 0),
        (0.56, 0.05),
        (0.86, 0.3),
        (1, 0.62),
        (0.98, 0.68),
        (0.92, 0.66),
        (0.78, 0.34),
        (0.5, 0.14),
        (0, 0.1),
    ]
    n = 24
    points, faces, uvs, tones = [], [], [], []
    for r, h in outline:
        for k in range(n):
            a = tau * k / n
            points.append(
                (
                    foot[0] + size * r * cos(a),
                    foot[1] + size * r * sin(a),
                    foot[2] + size * h,
                )
            )
            tones.append(
                shade(
                    rgb(tint),
                    0.75 + 0.3 * fractal(2 * cos(a), 2 * sin(a), h * 5 + size),
                )
            )
    for i in range(len(outline) - 1):
        for k in range(n):
            m = (k + 1) % n
            faces.append((i * n + k, i * n + m, (i + 1) * n + m, (i + 1) * n + k))
            uvs.append(
                [
                    (u / 24, v / 9)
                    for u, v in ((k, i), (k + 1, i), (k + 1, i + 1), (k, i + 1))
                ]
            )
    add("MineTimber", points, faces, uvs, tones)
