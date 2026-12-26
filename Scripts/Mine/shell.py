"""The rock round a room: walls, floor, roof and the openings through them. World centimetres.

North is +Y and east is +X, as in VaultMineRooms.cpp, which holds the same planes as hidden collision. The
drawn rock stands behind those planes, apart from the corners, which are rounded off.
"""

from math import ceil, exp, hypot, inf
from random import Random

from mathutils import Vector

from Mine.kit import SHALE, add, fade, fractal, hewn, mix, rgb, shade, stone

OCHRE, VERDIGRIS, SOOT = rgb("b5773c"), rgb("5fa58c"), rgb("3a3836")
OUT = {"E": (1, 0), "W": (-1, 0), "N": (0, 1), "S": (0, -1)}
SPILL = 26  # How far each sheet runs on behind the next one at a corner.


def grid(start, end, breaks=(), step=6.5):
    """Places from start to end, about a step apart, that include every break between them."""
    stops = [start, *sorted({b for b in breaks if start + 0.5 < b < end - 0.5}), end]
    line = [start]
    for a, b in zip(stops, stops[1:]):
        count = max(1, ceil((b - a) / step))
        line += [a + (b - a) * i / count for i in range(1, count + 1)]
    return line


def sheet(finish, us, vs, place, towards, skip=None, smooth=True):
    """A skin over a grid. Place gives a point, its UV and its colour. Towards is the side that is seen."""
    made = [place(u, v) for v in vs for u in us]
    width = len(us)
    faces, uvs = [], []
    for j in range(len(vs) - 1):
        for i in range(width - 1):
            if skip and skip((us[i] + us[i + 1]) / 2, (vs[j] + vs[j + 1]) / 2):
                continue
            a = j * width + i
            faces.append((a, a + 1, a + width + 1, a + width))
    if not faces:
        return
    # Winding is judged in Blender's axes, where Y is turned round.
    area = Vector()
    for face in faces[:: max(1, len(faces) // 60)]:
        a, b, _, d = (Vector(made[c][0]) for c in face)
        turn = (b - a).cross(d - a)
        area += Vector((-turn.x, -turn.y, -turn.z))
    if area.dot(Vector(towards)) < 0:
        faces = [f[::-1] for f in faces]
    uvs = [[made[c][1] for c in f] for f in faces]
    used = sorted({c for f in faces for c in f})
    at = {c: k for k, c in enumerate(used)}
    add(
        finish,
        [made[c][0] for c in used],
        [tuple(at[c] for c in f) for f in faces],
        uvs,
        [made[c][2] for c in used],
        smooth,
        keep=True,
    )


class Shell:
    """One space. Floor and roof are heights, or functions of X and Y.

    Damp is a list of (x, y, radius) where water comes down. Lamps are (x, y, z) and leave soot above them.
    A lode gives the strength of the ore at a point. Open sides have no wall. A mouth is an open side where
    the rock comes back to its plane to meet an opening.
    """

    def __init__(self, seed, low, high, floor, roof, **settings):
        self.rng = Random(seed)
        self.low, self.high = low, high
        self.floor = floor if callable(floor) else lambda x, y: floor
        self.roof = roof if callable(roof) else lambda x, y: roof
        self.level = not callable(floor) and not callable(roof)
        self.gaps = settings.pop("gaps", {})
        self.damp = settings.pop("damp", ())
        self.lamps = settings.pop("lamps", ())
        self.lode = settings.pop("lode", None)
        self.vein = settings.pop("vein", VERDIGRIS)
        self.open = settings.pop("open", "")
        self.mouths = settings.pop("mouths", "")
        self.holes = settings.pop("holes", ())
        self.roof_holes = settings.pop("roof_holes", ())
        self.arch = settings.pop("arch", 30)
        # Less relief on a side that has another room close behind it.
        self.relief = settings.pop("relief", {})
        # How far the rock stands back at least, to leave room for boards.
        self.behind = settings.pop("behind", 0)
        self.swell = settings.pop("swell", 0)
        self.bank = settings.pop("bank", 11)
        self.step = settings.pop("step", 5.8)
        self.tone = settings.pop("tone", 1.0)
        assert not settings, settings

    # Distances in plan.
    def edge(self, x, y):
        """How far inside the walls a place is. Open sides do not count."""
        room = {
            "E": self.high[0] - x,
            "W": x - self.low[0],
            "N": self.high[1] - y,
            "S": y - self.low[1],
        }
        return min((d for s, d in room.items() if s not in self.open), default=inf)

    def face(self, side):
        """The plane of a wall, and whether it runs along Y."""
        x, y = OUT[side]
        return (
            (self.high[0] if x > 0 else self.low[0], True)
            if x
            else (self.high[1] if y > 0 else self.low[1], False)
        )

    def opening(self, x, y, height, reach=60):
        """Falls to nothing where the floor or roof meets a doorway at the same height, a hole or a mouth."""
        near = inf
        for side, gaps in self.gaps.items():
            at, along = self.face(side)
            off, s = (abs(x - at), y) if along else (abs(y - at), x)
            for start, end, sill, head in gaps:
                if min(abs(sill - height), abs(head - height)) < 31:
                    near = min(near, hypot(off, max(start - s, s - end, 0)))
        for side in self.mouths:
            at, along = self.face(side)
            near = min(near, abs((x if along else y) - at))
        for x0, y0, x1, y1 in (
            self.holes if height < self.roof(x, y) - 60 else self.roof_holes
        ):
            near = min(near, hypot(max(x0 - x, x - x1, 0), max(y0 - y, y - y1, 0)))
        return fade(near / reach)

    def paint(self, x, y, z, layer, depth, wall):
        """Shale, with rust where water runs, ore in the lode and soot over the lamps."""
        base = rgb(SHALE[int(layer * 7 + 3) % len(SHALE)])
        base = shade(
            base,
            self.tone
            * (
                0.82
                + 0.3 * fractal(x / 50, y / 50, z / 50)
                - 0.012 * (11 - min(depth, 24))
            ),
        )
        wet = max(
            (
                fade(1.25 - hypot(x - a, y - b) / r + 0.25 * fractal(x / 9, y / 9, 2))
                for a, b, r in self.damp
            ),
            default=0,
        )
        rust = max(
            fade(1.5 * wet - 0.15 + 0.5 * fractal((x + y) / 8, z / 70, 3)),
            fade(1.7 * fractal(x / 95, y / 95, z / 42, 3) - 0.62),
        )
        base = mix(base, shade(OCHRE, 0.9), 0.62 * rust)
        if self.lode:
            ore = self.lode(x, y, z) * (
                0.5 + 0.7 * abs(fractal(x / 7, y / 7, z / 7) * 1.6)
            )
            base = mix(base, self.vein, min(0.85, ore))
        for a, b, c in self.lamps:
            smoke = exp(-((hypot(x - a, y - b) / 46) ** 2)) * fade((z - c + 4) / 55)
            base = mix(base, SOOT, 0.7 * smoke)
        foot = fade(1 - (z - self.floor(x, y)) / 42) if wall else 0
        return (*shade(base, 1 - 0.38 * foot), max(0.12, 1 - 0.85 * wet - 0.3 * foot))

    def skin(self, side):
        """The wall as a function. Along and up give a point, its UV and its colour."""
        at, along = self.face(side)
        out = Vector((*OUT[side], 0))
        a, b = (self.low[1], self.high[1]) if along else (self.low[0], self.high[0])
        first, last = ("S", "N") if along else ("W", "E")
        gaps = self.gaps.get(side, ())
        relief = self.relief.get(side, 1.0)

        def spot(s):
            return (at, s) if along else (s, at)

        def shut(s, z, reach):
            near = min(
                (
                    hypot(max(p - s, s - q, 0), max(low - z, z - high, 0))
                    for p, q, low, high in gaps
                ),
                default=inf,
            )
            if first in self.mouths:
                near = min(near, max(0, s - a))
            if last in self.mouths:
                near = min(near, max(0, b - s))
            return fade(near / reach)

        def heights(s):
            x, y = spot(min(b, max(a, s)))
            return self.floor(x, y) - 14, self.roof(x, y) + SPILL

        def place(s, v):
            x, y = spot(s)
            low, high = heights(s)
            z = v if self.level else low + (high - low) * v
            depth, layer = hewn(x, y, z)
            swell = self.swell * abs(fractal(x / 190, y / 190, z / 150, 2))
            corner = min(
                s - a if first not in self.open else inf,
                b - s if last not in self.open else inf,
            )
            lean = max(0.0, self.arch - max(0.0, corner)) * 0.7
            if high - low > 215 + SPILL:
                lean = max(lean, max(0.0, 1.5 * self.arch - (high - SPILL - z)) * 0.6)
            push = (self.behind + depth * relief + swell) * shut(
                s, z, 28
            ) - lean * shut(s, z, 75)
            p = Vector((x, y, z)) + out * push
            return tuple(p), (s / 235, z / 235), self.paint(x, y, z, layer, depth, True)

        return place, heights

    def wall(self, side):
        place, heights = self.skin(side)
        _, along = self.face(side)
        a, b = (self.low[1], self.high[1]) if along else (self.low[0], self.high[0])
        first, last = ("S", "N") if along else ("W", "E")
        gaps = self.gaps.get(side, ())
        us = grid(
            a - (0 if first in self.open else SPILL),
            b + (0 if last in self.open else SPILL),
            [k for g in gaps for k in g[:2]],
            self.step,
        )
        low, high = heights((a + b) / 2)
        if self.level:
            vs = grid(low, high, [k for g in gaps for k in g[2:]], self.step)
        else:
            tallest = max(h - k for k, h in map(heights, us))
            vs = grid(0, 1, (), self.step / tallest)

        def skip(s, z):
            return any(p < s < q and k < z < h for p, q, k, h in gaps)

        sheet("MineRock", us, vs, place, (-OUT[side][0], -OUT[side][1], 0), skip)

    def plan(self, breaks):
        """The grid of a floor or a roof."""
        low = [self.low[i] - (0 if "WS"[i] in self.open else SPILL) for i in (0, 1)]
        high = [self.high[i] + (0 if "EN"[i] in self.open else SPILL) for i in (0, 1)]
        return [
            grid(
                low[i],
                high[i],
                [h[k] for h in breaks for k in (i, i + 2)],
                self.step,
            )
            for i in (0, 1)
        ]

    def over(self):
        """The roof."""

        def place(x, y):
            z = self.roof(x, y)
            depth, layer = hewn(x, y, z + 0.5 * fractal(x / 80, y / 80, 3) * 40)
            swell = self.swell * abs(fractal(x / 210, y / 210, 5, 2))
            lean = 0.0
            if z - self.floor(x, y) > 215:
                lean = max(0.0, 1.5 * self.arch - max(0.0, self.edge(x, y))) * 0.6
            shut = self.opening(x, y, z)
            up = z + (depth * 0.8 + swell - lean) * shut
            return (
                (x, y, up),
                (x / 235, y / 235),
                self.paint(x, y, z, layer, depth, False),
            )

        us, vs = self.plan(self.roof_holes)
        sheet("MineRock", us, vs, place, (0, 0, -1), self.inside(self.roof_holes))

    @staticmethod
    def inside(holes):
        return lambda x, y: any(a < x < c and b < y < d for a, b, c, d in holes)

    def ground(self, worn=None, pools=()):
        """Trodden mud with spoil against the walls. Worn gives how much a place is walked on."""

        def place(x, y):
            level = self.floor(x, y)
            shut = self.opening(x, y, level)
            near = self.edge(x, y)
            bank = fade((46 - near + 14 * fractal(x / 48, y / 48, 2)) / 48) * shut
            rough = 1.5 * fractal(x / 26, y / 26, 4) + 0.7 * fractal(x / 7, y / 7, 9, 3)
            tread = worn(x, y) if worn else 0
            z = (
                level
                + bank * (self.bank + 6 * fractal(x / 33, y / 33, 6))
                + (rough - 2 * tread) * shut
            )
            damp = max(
                (
                    fade(
                        1.3 - hypot(x - a, y - b) / r + 0.5 * fractal(x / 40, y / 40, 8)
                    )
                    for a, b, r in (*pools, *self.damp)
                ),
                default=0,
            )
            damp = max(damp, 0.4 * tread)
            base = mix(rgb("a08f79"), rgb("85888a"), min(1, bank + 0.25))
            base = shade(base, self.tone * (0.86 + 0.34 * fractal(x / 60, y / 60, 1)))
            base = shade(mix(base, OCHRE, 0.32 * damp), 1 - 0.42 * damp)
            return (x, y, z), (x / 150, y / 150), (*base, max(0.14, 1 - damp))

        us, vs = self.plan(self.holes)
        sheet("MineGround", us, vs, place, (0, 0, 1), self.inside(self.holes))

    def litter(self, count, grit=0, clear=()):
        """Loose stone at the foot of the walls, and grit where people walk."""
        rng = self.rng
        sides = [s for s in "EWNS" if s not in self.open]
        spans = [
            self.high[1] - self.low[1] if s in "EW" else self.high[0] - self.low[0]
            for s in sides
        ]
        for _ in range(count):
            side = rng.choices(sides, spans)[0]
            at, along = self.face(side)
            back = abs(rng.gauss(0, 13)) - 2
            k = 1 if along else 0
            s = rng.uniform(self.low[k], self.high[k])
            inward = OUT[side][0 if along else 1]
            x, y = (at - inward * back, s) if along else (s, at - inward * back)
            if self.opening(x, y, self.floor(x, y)) < 0.9 or self.inside(clear)(x, y):
                continue
            size = rng.uniform(2, 6.5) if rng.random() < 0.8 else rng.uniform(7, 11)
            stone(
                rng,
                (x, y, self.floor(x, y) + (11 if back < 20 else 5)),
                size,
                rng.choice(SHALE),
                flat=rng.uniform(0.45, 0.8),
                fine=size > 9,
            )
        for _ in range(grit):
            x = rng.uniform(self.low[0] + 20, self.high[0] - 20)
            y = rng.uniform(self.low[1] + 20, self.high[1] - 20)
            if self.inside(self.holes)(x, y) or self.inside(clear)(x, y):
                continue
            stone(
                rng,
                (x, y, self.floor(x, y) - 0.2),
                rng.uniform(1, 3.4),
                rng.choice(SHALE),
                flat=0.45,
                fine=False,
            )

    def reveal(self, side, gap, deep=30.0, floor=True):
        """The four faces of an opening through the rock, from this wall out to the next."""
        at, along = self.face(side)
        out = OUT[side][0 if along else 1]
        start, end, sill, head = gap
        ts = grid(0, deep, (), 5)

        def sided(s, facing):
            def place(t, z):
                x, y = (at + out * t, s) if along else (s, at + out * t)
                depth, layer = hewn(x, y, z)
                push = depth * 0.5 * fade(min(t, deep - t) / 9)
                push *= fade(min(z - sill, head - z) / 9 + 0.01)
                p = (x, y - facing * push, z) if along else (x - facing * push, y, z)
                return p, (t / 235, z / 235), self.paint(x, y, z, layer, depth, True)

            view = (0, facing, 0) if along else (facing, 0, 0)
            sheet("MineRock", ts, grid(sill, head), place, view)

        sided(start, 1)
        sided(end, -1)

        def flat(z, up, finish):
            def place(t, s):
                x, y = (at + out * t, s) if along else (s, at + out * t)
                depth, layer = hewn(x, y, z)
                push = depth * 0.5 * fade(min(t, deep - t) / 9) * (0.1 if up else 1)
                tone = self.paint(x, y, z, layer, depth, False)
                if up:
                    tone = (
                        *shade(rgb("a08f79"), 0.86 + 0.3 * fractal(x / 40, y / 40, 1)),
                        0.8,
                    )
                return (
                    (x, y, z - up * push + (0.3 if up else 0)),
                    (x / 200, y / 200),
                    tone,
                )

            sheet(finish, ts, grid(start, end), place, (0, 0, up or -1))

        flat(head, 0, "MineRock")
        if floor:
            flat(sill, 1, "MineGround")

    def dig(self, sides="EWNS", **ground):
        for side in sides:
            if side not in self.open:
                self.wall(side)
        self.over()
        self.ground(**ground)


def pillar(shell, x0, y0, x1, y1, low, high, step=6.5):
    """Rock left standing. One skin runs all the way round it."""
    middle = ((x0 + x1) / 2, (y0 + y1) / 2)
    ring = [(x, y0) for x in grid(x0, x1, (), step)][:-1]
    ring += [(x1, y) for y in grid(y0, y1, (), step)][:-1]
    ring += [(x, y1) for x in grid(x0, x1, (), step)[::-1]][:-1]
    ring += [(x0, y) for y in grid(y0, y1, (), step)[::-1]]

    def place(i, z):
        x, y = ring[round(i)]
        depth, layer = hewn(x, y, z)
        corner = max(
            0.0, 26 - min(abs(x - x0), abs(x - x1)) - min(abs(y - y0), abs(y - y1))
        )
        # Wider at the foot and the head, where nobody could swing a pick.
        waist = 5 * fade(min(z - low, high - z) / 60)
        push = 1 + depth * 0.7 + corner * 0.6 + waist
        inward = Vector((middle[0] - x, middle[1] - y, 0)).normalized()
        p = Vector((x, y, z)) + inward * push
        # UVs follow the side, so that the texture is not squeezed at the corners.
        return (
            tuple(p),
            (i * step / 235, z / 235),
            shell.paint(x, y, z, layer, depth, True),
        )

    for k in range(4):
        # Four parts, because each has its own way to look.
        counts = [len(grid(x0, x1, (), step)) - 1, len(grid(y0, y1, (), step)) - 1] * 2
        first = sum(counts[:k])
        view = ((0, -1, 0), (1, 0, 0), (0, 1, 0), (-1, 0, 0))[k]
        sheet(
            "MineRock",
            list(range(first, first + counts[k] + 1)),
            grid(low - 14, high + SPILL, (), step),
            place,
            view,
        )
