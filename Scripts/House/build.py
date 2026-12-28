"""Plaster, panelling, flags and furniture for Orm's House, over the kit that the mine uses.

Centimetres from the south-west corner of the hall floor, X east and Y north, as in VaultHouseRooms.cpp.
"""

from math import cos, floor, pi, sin, tau
from random import Random

import bmesh
import bpy
from mathutils import Vector

from Mine import carpentry as wood
from Mine import kit
from Mine.shell import grid, sheet

for name in ("Plaster", "Flag", "Block", "Glass", "Slate", "Void", "Flame"):
    kit.materials[name] = bpy.data.materials.new(name)

OUT = {"E": (1, 0), "W": (-1, 0), "N": (0, 1), "S": (0, -1)}
# Old dark oak, and the same oak once the fire had been at it.
OAK = ("6b513a", "5e4732", "755a40", "523e2d")
CHAR = ("26211e", "1d1a18", "2f2823")
LIME = "a9a496"
THICK = 30


class Room:
    """A box of plaster. Openings are {side: [(start, end, sill, head)]}, along the wall and up it.

    Burned is a list of (x, y, z, radius) round which everything is black.
    """

    def __init__(self, seed, low, high, gaps=None, burned=(), tone=1.0):
        self.rng = Random(seed)
        self.seed = seed
        self.low, self.high = low, high
        self.gaps = gaps or {}
        self.burned = burned
        self.tone = tone

    def soot(self, x, y, z):
        """From 0 where it is clean to 1 where it burned. Smoke goes up."""
        most = 0.0
        for bx, by, bz, reach in self.burned:
            up = z - bz
            far = Vector((x - bx, y - by, up * (0.42 if up > 0 else 1.3))).length
            far += 0.3 * reach * kit.fractal(x / 60, y / 60, z / 60)
            most = max(most, kit.fade((1.25 - far / reach) * 1.4))
        return most

    def plane(self, side):
        x, y = OUT[side]
        if x:
            return self.high[0] if x > 0 else self.low[0], True
        return self.high[1] if y > 0 else self.low[1], False

    def span(self, side):
        k = 1 if OUT[side][0] else 0
        return self.low[k], self.high[k]

    def at(self, side, along, z, back=0.0):
        """A place on a wall. Back is how far behind its face."""
        face, along_y = self.plane(side)
        out = OUT[side]
        if along_y:
            return (face + out[0] * back, along, z)
        return (along, face + out[1] * back, z)

    def loss(self, x, y, z):
        """Above 0 the plaster has come away."""
        return (
            kit.fractal(x / 95 + self.seed, y / 95, z / 80)
            + 0.35 * kit.fractal(x / 17, y / 17, z / 17)
            + 0.8 * self.soot(x, y, z)
            - 0.61
        )

    def wall(self, side, finish="Plaster", low=None):
        z0, z1 = low if low is not None else self.low[2], self.high[2]
        gaps = self.gaps.get(side, ())
        a, b = self.span(side)
        us = grid(a - 4, b + 4, [g for gap in gaps for g in gap[:2]], 6.5)
        vs = grid(z0, z1, [g for gap in gaps for g in gap[2:]], 6.5)

        def inside(u, v):
            return any(g[0] < u < g[1] and g[2] < v < g[3] for g in gaps)

        out = OUT[side]

        def skin(back, tint, rough, whole=True):
            def place(u, v):
                p = self.at(side, u, v)
                lump = 0.7 * kit.fractal(p[0] / 40, p[1] / 40, v / 40) + rough * (
                    kit.fractal(p[0] / 11, p[1] / 11, v / 11)
                )
                gone = 0.0 if whole else kit.fade(self.loss(*p) * 9 + 0.2)
                q = self.at(side, u, v, back + 1.2 + lump + 9 * gone)
                damp = kit.fade(
                    1 - (v - z0) / 120 + 0.5 * kit.fractal(u / 50, 3, v / 50)
                )
                tone = self.tone * (0.9 + 0.14 * kit.fractal(u / 70, v / 70, 9))
                tone *= 1 - 0.32 * damp
                colour = kit.mix(kit.rgb(tint), kit.rgb("6f7263"), 0.35 * damp)
                colour = kit.shade(colour, tone * (1 - 0.4 * gone))
                colour = kit.mix(colour, kit.rgb("16130f"), 0.93 * self.soot(*p))
                return q, (u / 150, v / 150), (*colour, 1.0 - 0.25 * damp)

            return place

        towards = (-out[0], -out[1], 0)
        if finish == "Plaster":
            # It thins and sinks behind the stone where it has come away, so the break has a soft edge.
            sheet("Plaster", us, vs, skin(0, LIME, 0.25, False), towards, inside)
            sheet(
                "Block",
                us,
                vs,
                skin(3.4, "9b9184", 0.5),
                towards,
                lambda u, v: inside(u, v) or self.loss(*self.at(side, u, v)) < -0.12,
            )
        else:
            sheet(finish, us, vs, skin(0, "a59c8e", 0.6), towards, inside)

    def tint(self, p, tints=OAK):
        return self.rng.choice(CHAR if self.soot(*p) > 0.45 else tints)

    def panelling(self, side, high=104, keep=0.97):
        """Upright boards with a rail and a skirting, broken by the openings."""
        floor_ = self.low[2]
        a, b = self.span(side)
        edges = [a]
        for g in sorted(self.gaps.get(side, ())):
            if g[2] < floor_ + high:
                edges += [g[0] - 12, g[1] + 12]
        edges.append(b)
        inward = tuple(-k for k in OUT[side]) + (0,)
        for start, end in zip(edges[::2], edges[1::2]):
            if end - start < 8:
                continue
            count = max(1, round((end - start) / 23))
            each = (end - start) / count
            for k in range(count):
                u = start + each * (k + 0.5)
                p = self.at(side, u, floor_ + high / 2, -1.6)
                if self.rng.random() > keep or self.soot(*p) > 0.8:
                    continue
                kit.board(
                    self.rng,
                    self.at(side, u, floor_ + 3, -1.6),
                    self.at(side, u, floor_ + high, -1.6),
                    each - 0.7,
                    2.6,
                    inward,
                    self.tint(p),
                )
            for z, wide, deep in ((floor_ + 8, 17, 4.4), (floor_ + high, 10, 6.5)):
                mid = self.at(side, (start + end) / 2, z)
                kit.board(
                    self.rng,
                    self.at(side, start, z, -3),
                    self.at(side, end, z, -3),
                    wide,
                    deep,
                    inward,
                    self.tint(mid),
                )

    def frame(self, side, gap, reveal=True):
        """Jambs and a lintel, and the lining of the wall between two rooms."""
        a, b, sill, head = gap
        inward = tuple(-k for k in OUT[side]) + (0,)
        tint = self.tint(self.at(side, a, (sill + head) / 2))
        for u in (a - 6, b + 6):
            kit.board(
                self.rng,
                self.at(side, u, sill, -2.4),
                self.at(side, u, head + 14, -2.4),
                15,
                6,
                inward,
                tint,
            )
        kit.board(
            self.rng,
            self.at(side, a - 19, head + 9, -3.6),
            self.at(side, b + 19, head + 9, -3.6),
            19,
            8,
            inward,
            tint,
        )
        if not reveal:
            return
        run = (0, 1, 0) if OUT[side][0] else (1, 0, 0)
        for u, way in ((a - 1, 1), (b + 1, -1)):
            kit.board(
                self.rng,
                self.at(side, u, sill, THICK / 2),
                self.at(side, u, head, THICK / 2),
                THICK + 6,
                4,
                tuple(way * k for k in run),
                tint,
            )
            # The far face of the wall has jambs of its own.
        kit.board(
            self.rng,
            self.at(side, a, head + 1, THICK / 2),
            self.at(side, b, head + 1, THICK / 2),
            THICK + 6,
            4,
            (0, 0, -1),
            tint,
        )
        kit.board(
            self.rng,
            self.at(side, a, sill - 1.4, THICK / 2),
            self.at(side, b, sill - 1.4, THICK / 2),
            THICK + 8,
            4,
            (0, 0, 1),
            "5b4a38",
        )

    def boards(self, along_x=True, area=None, top=None, hole=None):
        """An oak floor. A hole is left where the fire came through."""
        x0, y0, x1, y1 = area or (*self.low[:2], *self.high[:2])
        z = self.low[2] if top is None else top
        low, high = (y0, y1) if along_x else (x0, x1)
        count = round((high - low) / 24)
        each = (high - low) / count
        # Dark under the gaps between them.
        under = kit.rgb("0c0a08")
        sheet(
            "Void",
            [x0 - 9, x1 + 9],
            [y0 - 9, y1 + 9],
            lambda x, y: ((x, y, z - 7), (x / 150, y / 150), under),
            (0, 0, 1),
        )
        for k in range(count):
            s = low + each * (k + 0.5)
            a, b = (x0, x1) if along_x else (y0, y1)
            u = a
            while u < b - 1:
                end = min(b, u + self.rng.uniform(170, 330))
                if b - end < 70:
                    end = b
                mid = ((u + end) / 2, s, z) if along_x else (s, (u + end) / 2, z)
                height = z - 2.6 + self.rng.uniform(-0.6, 0.1)
                p, q = (
                    ((u, s, height), (end - 0.4, s, height))
                    if along_x
                    else ((s, u, height), (s, end - 0.4, height))
                )
                kit.board(
                    self.rng,
                    p,
                    q,
                    each + 1.2,
                    5,
                    (0, 0, 1),
                    self.tint(mid, ("6f5a44", "7c654c", "655240", "84705a")),
                )
                u = end

    def flags(self, area=None, size=(74, 52)):
        """Stone flags, worn hollow where people walked."""
        x0, y0, x1, y1 = area or (*self.low[:2], *self.high[:2])
        z = self.low[2]

        def place(x, y):
            row = floor(y / size[1])
            shift = size[0] * (0.5 * (row % 2) + 0.24 * kit.cell(row, 3))
            column = floor((x + shift) / size[0])
            u, v = (x + shift) / size[0] % 1, y / size[1] % 1
            edge = min(u, 1 - u) * size[0], min(v, 1 - v) * size[1]
            joint = kit.fade(1 - min(edge) / 3.4)
            high = 1.1 * (kit.cell(row, column, 5) - 0.6) - 1.7 * joint
            high += 0.5 * kit.fractal(x / 30, y / 30, 2) + 0.16 * kit.fractal(
                x / 6, y / 6, 4
            )
            tone = 0.72 + 0.36 * kit.cell(row, column, 9)
            tone *= (1 - 0.5 * joint) * self.tone
            colour = kit.mix(
                kit.rgb("8d8a82"), kit.rgb("7d7466"), kit.cell(row, column, 2)
            )
            colour = kit.mix(
                kit.shade(colour, tone), kit.rgb("151210"), 0.85 * self.soot(x, y, z)
            )
            return (
                (x, y, z + high - 0.6),
                (x / 170, y / 170),
                (*colour, 0.72 + 0.28 * joint),
            )

        sheet(
            "Flag",
            grid(x0 - 4, x1 + 4, step=5),
            grid(y0 - 4, y1 + 4, step=5),
            place,
            (0, 0, 1),
        )

    def ceiling(
        self, z=None, area=None, along_x=True, every=130.0, depth=20.0, wide=20.0
    ):
        """Plaster between squared beams."""
        x0, y0, x1, y1 = area or (*self.low[:2], *self.high[:2])
        z = self.high[2] if z is None else z

        def place(x, y):
            tone = 0.62 + 0.16 * kit.fractal(x / 60, y / 60, 7)
            colour = kit.mix(
                kit.shade(kit.rgb(LIME), tone),
                kit.rgb("12100e"),
                0.95 * self.soot(x, y, z),
            )
            return (
                (x, y, z + 0.8 * kit.fractal(x / 26, y / 26, 1)),
                (x / 150, y / 150),
                colour,
            )

        sheet(
            "Plaster",
            grid(x0 - 4, x1 + 4, step=12),
            grid(y0 - 4, y1 + 4, step=12),
            place,
            (0, 0, -1),
        )
        low, high = (y0, y1) if along_x else (x0, x1)
        count = max(1, round((high - low) / every))
        for k in range(count + 1):
            s = low + (high - low) * k / count
            s = min(max(s, low + wide / 2), high - wide / 2)
            ends = ((x0 - 6, s), (x1 + 6, s)) if along_x else ((s, y0 - 6), (s, y1 + 6))
            mid = ((ends[0][0] + ends[1][0]) / 2, (ends[0][1] + ends[1][1]) / 2, z - 30)
            kit.board(
                self.rng,
                (*ends[0], z - depth / 2),
                (*ends[1], z - depth / 2),
                wide,
                depth,
                (0, 0, -1),
                self.tint(mid),
            )

    def window(self, side, along, sill, wide=92, high=130, shut=True, hanging=True):
        """A window on the inside of a wall, with its shutters nailed up or gone."""
        inward = tuple(-k for k in OUT[side]) + (0,)
        for u in (along - wide / 2 - 5, along + wide / 2 + 5):
            p = self.at(side, u, sill)
            kit.board(
                self.rng,
                self.at(side, u, sill - 8, -3),
                self.at(side, u, sill + high + 8, -3),
                12,
                8,
                inward,
                self.tint(p),
            )
        for z in (sill - 5, sill + high + 5):
            kit.board(
                self.rng,
                self.at(side, along - wide / 2 - 14, z, -4.5),
                self.at(side, along + wide / 2 + 14, z, -4.5),
                12,
                13 if z < sill else 9,
                inward,
                self.tint(self.at(side, along, z)),
            )
        if shut:
            for k in range(6):
                u = along - wide / 2 + wide * (k + 0.5) / 6
                kit.board(
                    self.rng,
                    self.at(side, u, sill, -0.6),
                    self.at(side, u, sill + high, -0.6),
                    wide / 6 - 0.8,
                    2.6,
                    inward,
                    self.tint(self.at(side, u, sill)),
                )
            for z in (sill + 26, sill + high - 26):
                kit.board(
                    self.rng,
                    self.at(side, along - wide / 2, z, -3),
                    self.at(side, along + wide / 2, z, -3),
                    11,
                    3,
                    inward,
                    OAK[1],
                )
        else:
            panes(self, side, along, sill, wide, high)
        if hanging:
            rail = sill + high + 18
            kit.bar(
                [
                    self.at(side, along - wide / 2 - 24, rail, -9),
                    self.at(side, along + wide / 2 + 24, rail, -9),
                ],
                1.3,
                wood.IRON,
            )
            for way in (-1, 1):
                wood.cloth(
                    self.rng,
                    self.at(side, along + way * (wide / 2 + 2), rail - 1, -6),
                    40,
                    high + 30,
                    inward,
                    "5a4038",
                    3,
                )


def panes(room, side, along, sill, wide, high, tint="4a5a68"):
    inward = tuple(-k for k in OUT[side]) + (0,)
    us, vs = (
        [along - wide / 2, along, along + wide / 2],
        [sill, sill + high / 2, sill + high],
    )
    sheet(
        "Glass",
        us,
        vs,
        lambda u, v: (room.at(side, u, v, -0.4), (u / 60, v / 60), kit.rgb(tint)),
        inward,
    )
    for k in range(1, 3):
        u = along - wide / 2 + wide * k / 3
        kit.board(
            room.rng,
            room.at(side, u, sill, -1.4),
            room.at(side, u, sill + high, -1.4),
            3.4,
            3,
            inward,
            OAK[3],
        )
    for k in range(1, 4):
        z = sill + high * k / 4
        kit.board(
            room.rng,
            room.at(side, along - wide / 2, z, -1.2),
            room.at(side, along + wide / 2, z, -1.2),
            3.2,
            3,
            inward,
            OAK[3],
        )


def squeezed(corners, least=1e-12):
    """Whether a triangle has next to no area for its length."""
    p, q, r = corners
    long = max((q - p).length, (r - p).length, (r - q).length)
    area = (q - p).cross(r - p)
    return (abs(area) if isinstance(area, float) else area.length) < max(
        2e-3 * long * long, least
    )


def export(folder, name):
    """Unreal can't light a face with no width, so leave those out. A face whose texture has been squeezed to
    a line gets a flat one.
    """
    for obj in kit.group:
        shell = bmesh.new()
        shell.from_mesh(obj.data)
        spots = shell.loops.layers.uv.active
        poor = {
            piece[0].face
            for piece in shell.calc_loop_triangles()
            if squeezed([k.vert.co for k in piece])
            or squeezed([k[spots].uv for k in piece], 4e-6)
        }
        pieces = bmesh.ops.triangulate(shell, faces=list(poor))["faces"]
        # A board's edges meet in faces that are only a line.
        thin = [f for f in pieces if squeezed([v.co for v in f.verts])]
        bmesh.ops.delete(shell, geom=thin, context="FACES_ONLY")
        for face in pieces:
            if not face.is_valid or not squeezed(
                [k[spots].uv for k in face.loops], 4e-6
            ):
                continue
            face.normal_update()
            i, j = sorted(range(3), key=lambda axis: abs(face.normal[axis]))[:2]
            start = face.verts[0].co.copy()
            # A tiny one needs a larger share of the texture.
            scale = max(1 / 1.5, 0.004 / face.calc_area() ** 0.5)
            for loop in face.loops:
                across = loop.vert.co - start
                loop[spots].uv = across[i] * scale, across[j] * scale
        shell.to_mesh(obj.data)
        shell.free()
    kit.export(folder, name)


def night(low, high, out=False):
    """A black box. From inside it closes every crack in the rooms, and from outside it fills the windows."""
    way = 1 if out else -1
    for axis in range(3):
        i, j = (k for k in range(3) if k != axis)
        for end, box in ((-1, low), (1, high)):
            towards = [0, 0, 0]
            towards[axis] = way * end

            def place(u, v, axis=axis, i=i, j=j, box=box):
                p = [0.0, 0.0, 0.0]
                p[axis], p[i], p[j] = box[axis], u, v
                return tuple(p), (u / 150, v / 150), (0.004, 0.004, 0.006)

            sheet("Void", [low[i], high[i]], [low[j], high[j]], place, tuple(towards))


# Furniture. Each takes the middle of its foot.
def turned(rng, foot, high, radius, tint):
    """A turned leg."""
    x, y, z = foot
    steps = (
        (0, 0.6),
        (0.05, 1),
        (0.1, 0.7),
        (0.2, 0.62),
        (0.45, 1.05),
        (0.6, 0.7),
        (0.72, 0.62),
        (0.76, 1),
        (0.8, 1.05),
        (1, 1.05),
    )
    kit.bar(
        [(x, y, z + high * t) for t, _ in steps],
        [radius * r for _, r in steps],
        tint,
        finish="MineTimber",
        n=14,
    )


def table(rng, centre, size, high, tint="5e4732", base=0.0):
    x, y, z = centre
    dx, dy = size[0] / 2, size[1] / 2
    wood.planks(
        rng,
        x - dx,
        y - dy,
        x + dx,
        y + dy,
        z + high,
        size[0] > size[1],
        5,
        (tint,),
        22,
        0.4,
    )
    for sx in (-1, 1):
        for sy in (-1, 1):
            turned(
                rng, (x + sx * (dx - 12), y + sy * (dy - 12), z), high - 4, 5.4, tint
            )
        kit.board(
            rng,
            (x + sx * (dx - 12), y - dy + 12, z + high - 11),
            (x + sx * (dx - 12), y + dy - 12, z + high - 11),
            12,
            3.4,
            (sx, 0, 0),
            tint,
        )
    for sy in (-1, 1):
        kit.board(
            rng,
            (x - dx + 12, y + sy * (dy - 12), z + high - 11),
            (x + dx - 12, y + sy * (dy - 12), z + high - 11),
            12,
            3.4,
            (0, sy, 0),
            tint,
        )


def chair(rng, foot, yaw, tint="5e4732", fallen=False):
    """A ladder-back. Yaw is the way that a person in it would face."""
    x, y, z = foot
    c, s = cos(yaw), sin(yaw)

    def put(a, b, h):
        if fallen:
            # Tipped over on its back.
            a, h = -h + 48, a + 22
        return (x + a * c - b * s, y + a * s + b * c, z + h)

    def face(a, b, h):
        if fallen:
            a, h = -h, a
        return (a * c - b * s, a * s + b * c, h)

    for b in (-19, 19):
        kit.log(rng, put(18, b, 0), put(18, b, 45), 2.3, tint, n=10)
        kit.log(rng, put(-19, b, 0), put(-24, b, 104), 2.4, tint, n=10)
        kit.bar([put(18, b, 17), put(-19, b, 17)], 1.4, tint, finish="MineTimber", n=8)
    kit.board(rng, put(-22, 0, 45), put(22, 0, 45), 43, 3.4, face(0, 0, 1), tint)
    for h in (62, 78, 95):
        lean = -20.5 - h * 0.036
        kit.board(rng, put(lean, -19, h), put(lean, 19, h), 9, 2, face(1, 0, 0), tint)


def cupboard(rng, low, high, front, tint="5e4732", rows=4, fill=None):
    """Open shelves in a case. Front is the side that is open. Fill puts something at (x, y, z, room)."""
    out = OUT[front]
    along_y = bool(out[0])
    x0, y0, z0 = low
    x1, y1, z1 = high
    deep = (x1 - x0) if along_y else (y1 - y0)
    mid = ((x0 + x1) / 2, (y0 + y1) / 2)
    a, b = (y0, y1) if along_y else (x0, x1)

    def put(along, z, off=0.0):
        return (
            (mid[0] + out[0] * off, along, z)
            if along_y
            else (along, mid[1] + out[1] * off, z)
        )

    for u in (a + 2, b - 2):
        kit.board(
            rng,
            put(u, z0),
            put(u, z1),
            deep,
            4,
            (0, 1, 0) if along_y else (1, 0, 0),
            tint,
        )
    count = round((b - a) / 26)
    for k in range(count):
        u = a + (b - a) * (k + 0.5) / count
        kit.board(
            rng,
            put(u, z0, -deep / 2 + 1.5),
            put(u, z1, -deep / 2 + 1.5),
            (b - a) / count - 0.5,
            2,
            (*out, 0),
            tint,
        )
    for k in range(rows + 1):
        z = z0 + 6 + (z1 - z0 - 8) * k / rows
        kit.board(rng, put(a + 3, z), put(b - 3, z), deep - 2, 3.4, (0, 0, 1), tint)
        if fill and k < rows:
            fill(put, a + 6, b - 6, z + 1.7, (z1 - z0) / rows - 8, deep)


INKS = ("3f2a22", "2f3830", "4d402d", "2b3238", "3b2527", "3f3226")


def books(rng):
    def fill(put, a, b, z, room, deep):
        u = a + rng.uniform(0, 14)
        while u < b - 8:
            thick, tall = rng.uniform(3, 7.5), room * rng.uniform(0.62, 0.95)
            if rng.random() < 0.12:
                u += rng.uniform(8, 34)
                continue
            p, q = put(u + thick / 2, z + tall / 2, 1), put(1, 0)
            along_y = abs(q[1] - 1) < 1e-6
            size = (deep * 0.7, thick, tall) if along_y else (thick, deep * 0.7, tall)
            wood.box("Strap", p, size, rng.choice(INKS))
            u += thick + 0.4

    return fill


def crockery(rng):
    def fill(put, a, b, z, room, deep):
        u = a + 12
        while u < b - 10:
            pick = rng.random()
            x, y, h = put(u, z, rng.uniform(-2, 3))
            if pick < 0.4:
                kit.jar(
                    (x, y, h),
                    min(9, room / 2.3),
                    rng.choice(("7c6f5e", "6e4b38", "85806f")),
                )
            elif pick < 0.75:
                for k in range(rng.randint(2, 5)):
                    wood.bowl((x, y, h + 2.4 * k), 9, "8a7b66")
            u += rng.uniform(21, 32)

    return fill


def cobweb(rng, corner, along, up, size=70.0):
    """Threads across a corner, thick with dust. Along and up are unit vectors from the corner."""
    c, a, b = Vector(corner), Vector(along), Vector(up)
    spokes = 6
    ends = [
        (a * cos(t) + b * sin(t)) * size * rng.uniform(0.7, 1)
        for t in (pi / 2 * k / (spokes - 1) for k in range(spokes))
    ]
    for e in ends:
        kit.bar(
            [tuple(c), tuple(c + e)], 0.16, "9b978d", finish="Canvas", n=4, caps=False
        )
    for ring_ in (0.28, 0.45, 0.63, 0.82):
        line = []
        for i, e in enumerate(ends):
            line.append(tuple(c + e * ring_))
            if i < spokes - 1:
                line.append(tuple(c + (e + ends[i + 1]) * 0.5 * ring_ * 0.93))
        kit.bar(line, 0.12, "9b978d", finish="Canvas", n=4, caps=False)


def circle(centre, radius, n=20):
    return [
        (
            centre[0] + radius * cos(tau * k / n),
            centre[1] + radius * sin(tau * k / n),
            centre[2],
        )
        for k in range(n + 1)
    ]
