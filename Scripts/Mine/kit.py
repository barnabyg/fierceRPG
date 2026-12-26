"""Rock, timber and iron for the rooms of the mine. Centimetres in Unreal axes, X forward and Y right.

Every function adds one mesh to the open group. A vertex colour carries the tint, and its alpha says how
dry the surface is, so a low alpha shines as if it were wet.
"""

from functools import lru_cache
from math import cos, floor, hypot, pi, radians, sin, tau
from pathlib import Path
from random import Random
from typing import Any

import bmesh
import bpy
from mathutils import Vector, noise

FINISHES = (
    "MineRock",
    "MineTimber",
    "MineBark",
    "MineGround",
    "Forged",
    "Brass",
    "Canvas",
    "Strap",
    "Copper",
)
# Shale, peeled oak, and oak underfoot with mud in the grain.
SHALE = ("8f979c", "7d858c", "9a9a97", "737c86", "888581", "a0a5a6")
OAK = ("a98d69", "9c805d", "b39a78", "8d7353")
WORN = ("74604a", "6b5844", "7f6a51")
materials = {name: bpy.data.materials.new(name) for name in FINISHES}
group: list[bpy.types.Object] = []


def fractal(x, y, z, octaves=4):
    return noise.fractal(Vector((x, y, z)), 0.9, 2.1, octaves)


@lru_cache(maxsize=None)
def cell(*key):
    """A steady random number from 0 to 1 for a block of rock."""
    return Random(hash(tuple(int(k) for k in key))).random()


def fade(t):
    t = min(1.0, max(0.0, t))
    return t * t * (3 - 2 * t)


def mix(a, b, t):
    return tuple(p + (q - p) * t for p, q in zip(a, b))


def rgb(text):
    return tuple(k / 255 for k in bytes.fromhex(text))


def shade(colour, amount):
    return tuple(max(0.0, min(1.0, c * amount)) for c in colour)


def add(finish, points, faces, uvs, colours, smooth=True, keep=False):
    """Join the shape to the group. UVs are per corner. Keep says that the winding is already right."""
    mesh = bpy.data.meshes.new(finish)
    mesh.from_pydata([(x / 100, -y / 100, z / 100) for x, y, z in points], [], faces)
    layer = mesh.uv_layers.new()
    # The textures repeat, so move each face by whole repeats to lie near zero. Unreal keeps half precision,
    # which breaks a texture up into blocks far from there.
    flat: list[tuple[float, float]] = []
    for face in uvs:
        left, low = floor(min(p[0] for p in face)), floor(min(p[1] for p in face))
        flat.extend((p[0] - left, p[1] - low) for p in face)
    layer.data.foreach_set("uv", [k for uv in flat for k in uv])
    tint = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
    for item, colour in zip(tint.data, colours, strict=True):
        item.color_srgb = colour if len(colour) == 4 else (*colour, 1.0)
    mesh.polygons.foreach_set("use_smooth", [smooth] * len(faces))
    if smooth:
        mesh.set_sharp_from_angle(angle=radians(52))
    mesh.materials.append(materials[finish])
    obj = bpy.data.objects.new(finish, mesh)
    bpy.context.collection.objects.link(obj)
    if not keep:
        shell = bmesh.new()
        shell.from_mesh(mesh)
        bmesh.ops.recalc_face_normals(shell, faces=shell.faces[:])
        shell.to_mesh(mesh)
        shell.free()
    group.append(obj)
    return obj


def surface(finish, rows, uv_rows, colour_rows, smooth=True, skip=None):
    """An open sheet through a grid of points. The visible side is the one that sees columns run to the
    right as rows run up."""
    width = len(rows[0])
    faces, uvs = [], []
    for j in range(len(rows) - 1):
        for i in range(width - 1):
            if skip and skip(i, j):
                continue
            a = j * width + i
            faces.append((a, a + 1, a + width + 1, a + width))
            uvs.append(
                (
                    uv_rows[j][i],
                    uv_rows[j][i + 1],
                    uv_rows[j + 1][i + 1],
                    uv_rows[j + 1][i],
                )
            )
    return add(
        finish,
        [p for row in rows for p in row],
        faces,
        uvs,
        [c for row in colour_rows for c in row],
        smooth,
        keep=True,
    )


def frame_along(points):
    """A centre, and two directions across it, at each point of a line."""
    line = [Vector(p) for p in points]
    side = None
    for i, p in enumerate(line):
        ahead = (line[min(i + 1, len(line) - 1)] - line[max(i - 1, 0)]).normalized()
        if side is None:
            side = ahead.orthogonal().normalized()
        side = (side - ahead * side.dot(ahead)).normalized()
        yield p, ahead, side, ahead.cross(side)


def log(rng, start, end, radius, tint, taper=0.92, n=26, step=7.0, wear=None):
    """A peeled trunk with a grain, splits along it, knots and sawn ends."""
    a, b = Vector(start), Vector(end)
    length = (b - a).length
    count = max(3, round(length / step))
    bow = rng.uniform(-1, 1) * length / 140
    seed = rng.uniform(0, 900)
    knots = [
        (rng.uniform(0.08, 0.92), rng.uniform(0, tau)) for _ in range(rng.randint(3, 6))
    ]
    split = [
        (rng.uniform(0, tau), rng.uniform(0, 0.5), rng.uniform(0.55, 1))
        for _ in range(3)
    ]
    line = [a.lerp(b, i / count) for i in range(count + 1)]
    points, colours, uvs = [], [], []
    faces: list[tuple[int, ...]] = []
    base = rgb(tint)
    for i, (p, _, right, up) in enumerate(frame_along(line)):
        t = i / count
        p = p + right * bow * sin(pi * t)
        for j in range(n):
            angle = tau * j / n
            r = radius * (1 + (taper - 1) * t)
            r += 0.55 * fractal(3 * cos(angle), 3 * sin(angle), seed + t * length / 60)
            dark = 1.0
            for turn, low, high in split:
                away = abs((angle - turn - 0.25 * sin(5 * t + seed) + pi) % tau - pi)
                if low < t < high and away < 0.14:
                    r -= 1.3 * (1 - away / 0.14) * fade(4 * min(t - low, high - t))
                    dark *= 0.45
            for at, turn in knots:
                off = hypot(
                    (t - at) * length / 5, ((angle - turn + pi) % tau - pi) * r / 5
                )
                if off < 1.5:
                    r += 1.0 * fade(1 - off / 1.5)
                    dark *= 0.72 + 0.28 * min(1, abs(off - 0.7) * 2)
            points.append(tuple(p + right * r * cos(angle) + up * r * sin(angle)))
            tone = dark * (0.86 + 0.2 * fractal(cos(angle), sin(angle), seed + 6 * t))
            colours.append(
                shade(base, tone) if not wear else shade(base, tone * wear(points[-1]))
            )
    turns = max(1, round(tau * radius / 34)) * 0.5
    for i in range(count):
        for j in range(n):
            k = (j + 1) % n
            faces.append((i * n + j, i * n + k, (i + 1) * n + k, (i + 1) * n + j))
            v0, v1 = (
                seed + i * length / count / 90,
                seed + (i + 1) * length / count / 90,
            )
            u0, u1 = turns * j / n, turns * (j + 1) / n
            uvs.append(((u0, v0), (u1, v0), (u1, v1), (u0, v1)))
    add("MineTimber", points, faces, uvs, colours)
    # The sawn ends show the rings, and are paler than the sides.
    for i, middle, outward in ((0, a, a - b), (count, b, b - a)):
        rim = [Vector(p) for p in points[i * n : (i + 1) * n]]
        middle = sum(rim, Vector()) / n
        disc, tones, corners = [tuple(middle)], [shade(base, 0.62)], [(0.5, 0.5)]
        outward = outward.normalized()
        for ring in range(1, 7):
            for j in range(n):
                q = middle.lerp(rim[j], ring / 6)
                disc.append(tuple(q + outward * 0.18 * (ring % 2)))
                tones.append(
                    shade(base, (1.12 if ring % 2 else 0.78) * (1 if ring < 6 else 0.7))
                )
                corners.append(
                    (
                        0.5 + 0.03 * ring * cos(tau * j / n),
                        0.5 + 0.03 * ring * sin(tau * j / n),
                    )
                )
        fan: list[tuple[int, ...]] = [(0, 1 + j, 1 + (j + 1) % n) for j in range(n)]
        for ring in range(5):
            for j in range(n):
                k = (j + 1) % n
                p, q = 1 + ring * n, 1 + (ring + 1) * n
                fan.append((p + j, q + j, q + k, p + k))
        # Point every face outwards.
        first = fan[0]
        normal = (Vector(disc[first[1]]) - middle).cross(
            Vector(disc[first[2]]) - middle
        )
        if normal.dot(outward) < 0:
            fan = [face[::-1] for face in fan]
        add(
            "MineTimber",
            disc,
            [f[::-1] for f in fan],
            [[corners[c] for c in f[::-1]] for f in fan],
            tones,
            keep=True,
        )


def bark(rng, start, end, radius, turn, spread, low=0.0, high=1.0):
    """A ragged strip of bark that is still on a trunk. Its edges curl away from the wood."""
    a, b = Vector(start), Vector(end)
    length = (b - a).length
    seed = rng.uniform(0, 900)
    rows, uv, tones = [], [], []
    count = max(4, round((high - low) * length / 5))
    line = [a.lerp(b, low + (high - low) * i / count) for i in range(count + 1)]
    n = 22
    for i, (p, _, right, up) in enumerate(frame_along(line)):
        t = i / count
        ends = fade(5 * min(t, 1 - t) + 0.12)
        left = spread * ends * (0.75 + 0.5 * fractal(seed, 4 * t, 1))
        far = spread * ends * (0.75 + 0.5 * fractal(seed, 4 * t, 7))
        row, line_uv, line_tone = [], [], []
        for j in range(n + 1):
            s = j / n
            angle = turn - left + (left + far) * s
            edge = min(s, 1 - s)
            lift = (
                1.35
                + 0.9 * fractal(2 * angle, 5 * t, seed)
                + 1.5 * fade(1 - edge * 9)
                - 2.4 * fade(1 - edge * 24)
            )
            row.append(
                tuple(p + (right * cos(angle) + up * sin(angle)) * (radius + lift))
            )
            line_uv.append((radius * angle / 48, seed + t * (high - low) * length / 48))
            line_tone.append(shade((0.9, 0.88, 0.86), 0.55 + 0.45 * fade(edge * 7)))
        rows.append(row)
        uv.append(line_uv)
        tones.append(line_tone)
    surface("MineBark", *([r[::-1] for r in part] for part in (rows, uv, tones)))


def board(rng, start, end, width, thick, face, tint, broken=False, splinter=26):
    """A split board. Its long edges wander, and a broken one ends in splinters. Face is the way it looks."""
    a, b, out = Vector(start), Vector(end), Vector(face).normalized()
    along = (b - a).normalized()
    across = out.cross(along).normalized()
    length = (b - a).length
    seed = rng.uniform(0, 900)
    count, n = max(4, round(length / 12)), 6
    base = rgb(tint)
    cup = rng.uniform(-0.8, 0.8)
    sag = rng.uniform(0, 1.6)
    points, colours, uvs = [], [], []
    faces: list[tuple[int, ...]] = []
    for i in range(count + 1):
        t = i / count
        half = width / 2 * (0.94 + 0.13 * fractal(seed, 3.1 * t, 0))
        for layer in (1, -1):
            for j in range(n + 1):
                s = j / n * 2 - 1
                p = a.lerp(b, t)
                if broken and i == count:
                    p = p - along * rng.uniform(0, splinter)
                p = p + across * (half * s + 1.1 * fractal(seed + 9, 3.7 * t, 2))
                bevel = 0.5 * thick * fade((abs(s) - 0.72) / 0.28)
                rough = 0.35 * fractal(seed + 3 * s, 7 * t, 5)
                p = p + out * (
                    layer * (thick / 2 - bevel)
                    + rough
                    + cup * s * s
                    - sag * sin(pi * t)
                )
                points.append(tuple(p))
                tone = 0.84 + 0.22 * fractal(seed + s, 2.4 * t, 8)
                for end_ in (0.045, 0.955):
                    # Rust has run from the nails.
                    near = hypot((t - end_) * length / 4, s * 2.2)
                    if near < 1:
                        tone *= 0.45 + 0.55 * near
                colours.append(shade(base, tone))
    row = 2 * (n + 1)
    # Round the outside of each section: over the face, down the edge and back along the reverse.
    order = list(range(n + 1)) + list(range(2 * n + 1, n, -1))
    girth = [width * j / n for j in range(n + 1)] + [
        width + thick + width * j / n for j in range(n + 1)
    ]
    for i in range(count):
        for k in range(row):
            m = (k + 1) % row
            p, q = order[k], order[m]
            faces.append(
                (i * row + p, i * row + q, (i + 1) * row + q, (i + 1) * row + p)
            )
            g0, g1 = girth[k], girth[k] + (width / n if m else thick)
            v0, v1 = (
                seed + i / count * length / 90,
                seed + (i + 1) / count * length / 90,
            )
            uvs.append(((g0 / 60, v0), (g1 / 60, v0), (g1 / 60, v1), (g0 / 60, v1)))
    for i in (0, count):
        for j in range(n):
            p = i * row
            faces.append((p + j, p + j + 1, p + n + 2 + j, p + n + 1 + j))
            uvs.append(((0, 0), (0.1, 0), (0.1, 0.05), (0, 0.05)))
    add("MineTimber", points, faces, uvs, colours)


def bar(points, radius, tint, finish="Forged", n=10, flat=1.0, caps=True, laid=False):
    """A bent rod. Flat squashes it across its second direction. Laid shades it as strands of rope."""
    line = list(frame_along(points))
    verts = []
    faces: list[tuple[int, ...]] = []
    uvs: list[Any] = []
    travelled = 0.0
    lengths = []
    for i, (p, _, right, up) in enumerate(line):
        r = radius[i] if isinstance(radius, (list, tuple)) else radius
        if i:
            travelled += (p - line[i - 1][0]).length
        lengths.append(travelled / 40)
        for j in range(n):
            angle = tau * j / n
            verts.append(tuple(p + right * r * cos(angle) + up * r * flat * sin(angle)))
    for i in range(len(line) - 1):
        for j in range(n):
            k = (j + 1) % n
            faces.append((i * n + j, i * n + k, (i + 1) * n + k, (i + 1) * n + j))
            uvs.append(
                (
                    (j / n / 4, lengths[i]),
                    ((j + 1) / n / 4, lengths[i]),
                    ((j + 1) / n / 4, lengths[i + 1]),
                    (j / n / 4, lengths[i + 1]),
                )
            )
    if caps:
        for start in (0, (len(line) - 1) * n):
            faces.append(tuple(range(start, start + n)))
            uvs.append(
                [(0.1 * cos(tau * j / n), 0.1 * sin(tau * j / n)) for j in range(n)]
            )
    tone = rgb(tint)
    tones = [tone] * len(verts)
    if laid:
        tones = [
            shade(tone, 0.55 if (c % n + c // n) % 3 == 0 else 1)
            for c in range(len(verts))
        ]
    add(finish, verts, faces, uvs, tones)


def stone(rng, centre, size, tint, finish="MineRock", flat=0.6, dry=1.0, fine=True):
    """A broken piece. Random planes cut it, so no two are alike."""
    planes = []
    for _ in range(13):
        d = Vector((rng.gauss(0, 1), rng.gauss(0, 1), rng.gauss(0, 1))).normalized()
        planes.append((d, rng.uniform(0.62, 1.0)))
    # Small ones in a heap can do with fewer faces.
    ring, levels = (14, 8) if fine else (9, 6)
    points, colours = [], []
    turn = rng.uniform(0, tau)
    offset = (rng.random(), rng.random())
    base = rgb(tint)
    for i in range(levels + 1):
        for j in range(ring):
            up, around = pi * i / levels, tau * j / ring
            d = Vector((sin(up) * cos(around), sin(up) * sin(around), cos(up)))
            facing = [reach / d.dot(n) for n, reach in planes if d.dot(n) > 0.05]
            r = min([1.05, *facing])
            q = d * r * size
            x, y = q.x * cos(turn) - q.y * sin(turn), q.x * sin(turn) + q.y * cos(turn)
            points.append((centre[0] + x, centre[1] + y, centre[2] + q.z * flat))
            tone = 0.8 + 0.3 * fractal(d.x + size, d.y, d.z)
            colours.append((*shade(base, tone * (0.72 + 0.28 * (d.z + 1) / 2)), dry))
    faces, uvs = [], []
    for i in range(levels):
        for j in range(ring):
            k = (j + 1) % ring
            face = (i * ring + j, i * ring + k, (i + 1) * ring + k, (i + 1) * ring + j)
            faces.append(face)
            uvs.append(
                [
                    (
                        offset[0] + (points[c][0] + 0.6 * points[c][2]) / 130,
                        offset[1] + (points[c][1] - 0.6 * points[c][2]) / 130,
                    )
                    for c in face
                ]
            )
    obj = add(finish, points, faces, uvs, colours, smooth=False)
    obj.data.validate()


def ledge(layer, along):
    """How far back one bed stands at a place along it, leaning into the next block over a few centimetres."""
    long = 46 + 40 * cell(layer, 7)
    t = along / long
    block = floor(t)
    here, after = (
        15 * cell(layer, b, 11) + 6 * (cell(layer, b, 13) - 0.5) * (t - b - 0.5)
        for b in (block, block + 1)
    )
    gap = 1 - (t - block)
    joint = min(gap, 1 - gap) * long
    return here + (after - here) * fade(1 - gap * long / 7) + 2.6 * fade(1 - joint / 5)


def hewn(x, y, z, dip=0.24):
    """How far a point of a hewn face stands back, from 0 to about 24 cm, and which bed it is in.

    The shale lies in tilted beds. Each bed broke off in blocks, so neighbours stand at different depths.
    """
    bed = (z + dip * x + 9 * fractal(x / 170, y / 170, z / 170, 2)) / 24
    layer = floor(bed)
    along = x * 0.93 + y + 10 * fractal(x / 60, z / 60, y / 60, 2)
    depth = ledge(layer, along + 35 * cell(layer, 5))
    gap = 1 - (bed - layer)
    if gap < 0.3:
        above = ledge(layer + 1, along + 35 * cell(layer + 1, 5))
        depth += (above - depth) * fade(1 - gap / 0.3)
    depth += 2.8 * fade(1 - min(gap, 1 - gap) * 6)
    depth += 3.4 * fractal(x / 34, y / 34, z / 34) + 1.3 * fractal(
        x / 10, y / 10, z / 10, 3
    )
    return max(0.0, depth + 3), layer


def strap(rng, start, end, y):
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
            (p.x, p.y + rng.uniform(-0.6, 0.6), p.z + 4.9),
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


def fold(rng, foot):
    for k in range(3):
        rows, uvs, tones = [], [], []
        for j in range(10):
            t = j / 9
            row = [
                (
                    foot[0] - 9 + 2 * i + rng.uniform(-0.2, 0.2),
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


def export(folder: Path, name: str):
    bpy.ops.object.select_all(action="DESELECT")
    for obj in group:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = group[0]
    if len(group) > 1:
        bpy.ops.object.join()
    bpy.context.object.name = name
    bpy.ops.export_scene.fbx(
        filepath=str(folder / (name + ".fbx")),
        use_selection=True,
        colors_type="LINEAR",
        add_leaf_bones=False,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    bpy.ops.object.delete()
    group.clear()
