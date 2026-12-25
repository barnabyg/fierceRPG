"""The western road and the closed mine above Hollowmere, in centimetres.

Kept apart from village.py because its meshes share random streams, so an extra call there would change
every mesh after it. The line of the road matches Route in VaultWestRoad.cpp.
"""

import sys
from math import cos, exp, hypot, sin, tau
from pathlib import Path
from random import Random

import bpy
from mathutils import Matrix, Vector, noise
from mathutils.bvhtree import BVHTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Village import planting, valley  # noqa: E402
from Village.joinery import (  # noqa: E402
    Sheet,
    block,
    colour,
    cuts,
    finish_frontage,
    shaft,
    tint,
)
from Village.road import fade  # noqa: E402

for slot in ("Road", "FrontageTimber", "FrontageSlate", "FrontageIron"):
    cuts.materials[slot] = bpy.data.materials.new(slot)

# Centre of the road, the height of its surface and half its width. It climbs above the lowest
# line through the hills, so it can lie on them without cutting into the shared mesh.
ROUTE = (
    (-4370, -55, 301, 138),
    (-4390, -58, 301, 138),
    (-4480, -78, 354, 116),
    (-4550, -115, 401, 130),
    (-4620, -178, 440, 138),
    (-4760, -300, 502, 138),
    (-4906, -395, 584, 138),
    (-5100, -463, 692, 138),
    (-5300, -520, 802, 138),
    (-5450, -545, 868, 150),
    (-5550, -550, 874, 195),
    (-5850, -544, 876, 195),
    (-5950, -536, 878, 150),
    (-6100, -520, 924, 138),
    (-6500, -497, 1057, 138),
    (-6900, -464, 1158, 138),
    (-7300, -400, 1330, 138),
    (-7450, -372, 1416, 150),
    (-7580, -343, 1496, 205),
    (-7710, -328, 1500, 205),
)
STEP = 10
SHADES = ("c8b7a0", "ac9984", "baaa93", "9d9182")
UP = Vector((0, 0, 1))
rng = Random(486)
u = rng.uniform


def hills():
    """Read the height of the existing hills, so the new ground meets them."""
    valley.uplands()
    bpy.ops.import_scene.fbx(filepath=str(cuts.out / "Hills.fbx"))
    skin = next(obj for obj in bpy.context.selected_objects if obj.type == "MESH")
    grass = [i for i, s in enumerate(skin.material_slots) if s.name.startswith("Grass")]
    tree = BVHTree.FromPolygons(
        [skin.matrix_world @ v.co for v in skin.data.vertices],
        [tuple(p.vertices) for p in skin.data.polygons if p.material_index in grass],
    )
    bpy.data.objects.remove(skin)

    def height(x, y):
        hit = tree.ray_cast(Vector((x / 100, -y / 100, 200)), -UP)[0]
        return hit.z * 100 if hit else 300.0

    return height


hill = hills()


def smooth_route():
    dense: list[Vector] = []
    for a, b in zip(ROUTE, ROUTE[1:]):
        count = max(1, round(hypot(b[0] - a[0], b[1] - a[1]) / STEP))
        dense.extend(Vector(a).lerp(Vector(b), i / count) for i in range(count))
    dense.append(Vector(ROUTE[-1]))
    # Round the corners without rising above or cutting below the slope on either side.
    line = []
    for i in range(len(dense)):
        reach = min(6, i, len(dense) - 1 - i)
        near = dense[i - reach : i + reach + 1]
        line.append(sum(near, Vector((0, 0, 0, 0))) / len(near))
    return line


LINE = smooth_route()
LENGTH = (len(LINE) - 1) * STEP


def station(s):
    """Point, half width and level normal, pointing north, at a distance along the road."""
    t = max(0.0, min(len(LINE) - 1.001, s / STEP))
    i = int(t)
    x, y, z, half = LINE[i].lerp(LINE[i + 1], t - i)
    ahead, behind = LINE[min(i + 3, len(LINE) - 1)], LINE[max(i - 3, 0)]
    along = Vector((ahead[0] - behind[0], ahead[1] - behind[1], 0)).normalized()
    return Vector((x, y, z)), half, Vector((-along.y, along.x, 0)) * -1


def ground(s, d):
    """Walk surface inside the half width. Beyond it a bank runs out under the hill."""
    centre, half, north = station(s)
    x, y = centre.x + north.x * d, centre.y + north.y * d
    grain = noise.fractal(Vector((x / 93, y / 93, 1.8)), 0.82, 2.1, 4)
    wheel = abs(abs(d + 5 * sin(s / 71)) - 58 + 6 * grain)
    track = fade(1 - wheel / 25)
    z = centre.z + 0.9 * grain - 1.5 * track * fade(s / 120)
    lip = abs(d) - half
    if lip > 0:
        rough = noise.noise(Vector((x / 61, y / 61, 4)))
        z += 7 * rough * fade(lip / 40)
        z += (hill(x, y) - 26 - z) * fade((lip - 12) / 190)
    return Vector((x, y, z)), grain, track, lip


def cover(s, d):
    """The visible ground at the edge of the road, whether bank or hill."""
    point = ground(s, d)[0]
    return Vector((point.x, point.y, max(point.z, hill(point.x, point.y))))


def resting(x, y):
    """Height of the visible ground under a point near the road."""
    s = LENGTH
    for _ in range(12):
        centre, _, north = station(s)
        away = Vector((x - centre.x, y - centre.y, 0))
        s = max(0, min(LENGTH, s + away.dot(Vector((-north.y, north.x, 0)))))
    return cover(s, away.dot(north)).z


def grid(mat, rows, scale):
    bed = Sheet(mat)
    width = len(rows[0])
    for row in rows:
        for point, rgb in row:
            bed.vertices.append((point.x / 100, -point.y / 100, point.z / 100))
            bed.colors.append(rgb)
            # Bend the texture so that its repeats do not line up across the road.
            bend = [
                26 * noise.noise(Vector((point.x / 116, point.y / 116, seed)))
                for seed in (3, 7)
            ]
            bed.uv.append(((point.x + bend[0]) / scale, (-point.y + bend[1]) / scale))
    for i in range(1, len(rows)):
        for j in range(1, width):
            a = i * width + j
            bed.faces.append((a, a - 1, a - width - 1, a - width))
    bed.build()
    mesh = cuts.parts[-1].data
    if sum(p.normal.z * p.area for p in mesh.polygons) < 0:
        mesh.flip_normals()
    mesh.polygons.foreach_set("use_smooth", [True] * len(mesh.polygons))


def bed():
    soil, stone = Vector(colour("c49969")[:3]), Vector(colour("dbc5a7")[:3])
    scree, green = Vector(colour("ab9780")[:3]), Vector(colour("84a24b")[:3])
    rows = []
    for i in range(LENGTH // STEP + 1):
        s = i * STEP
        half = station(s)[1]
        row = []
        for j in range(-20, 21):
            d = j / 20 * (half + 60)
            point, grain, track, lip = ground(s, d)
            # The village flags give out just past the gate. Pale scree takes over higher up.
            flags = fade(1.25 - s / 210 + 0.8 * grain) * fade((-20 - lip) / 60)
            flags *= 1 - 0.7 * track
            verge = fade((lip + 44 + 60 * grain) / 58)
            # Grass keeps to the crown between the wheels where few carts pass now.
            crown = fade(1 - abs(d) / 34) * fade(0.7 + 2.4 * grain) * fade(s / 320)
            crown *= 0.75 * fade((LENGTH - 160 - s) / 200)
            rgb = soil.lerp(scree, 0.75 * fade(s / 1500))
            rgb = rgb.lerp(green, max(verge, crown)).lerp(stone, flags)
            rgb *= (1 + 0.24 * grain) * (1 - 0.16 * track)
            row.append((point, (*[min(1, c) for c in rgb], flags)))
        rows.append(row)
    grid("Road", rows, 270)
    for side in (-1, 1):
        rows = []
        for i in range(LENGTH // STEP + 1):
            s = i * STEP
            half = station(s)[1]
            row = []
            for j in range(9):
                d = side * (half + 56 + j * 18.5)
                point, grain, _, _ = ground(s, d)
                row.append((point, colour("759251", 1 + 0.16 * grain)))
            rows.append(row)
        grid("Grass", rows, 860)
    cuts.export("WestRoad")


def stone(centre, along, across, size, shade=None, bevel=2.2):
    """A weathered block. No two corners are square."""
    length, depth, height = size
    points = []
    for k in (-0.5, 0.5):
        for a, b in ((-0.5, -0.5), (0.5, -0.5), (0.5, 0.5), (-0.5, 0.5)):
            points.append(
                centre
                + along * length * a * u(0.86, 1)
                + across * depth * b * u(0.8, 1.04)
                + UP * height * k * u(0.88, 1)
            )
    cuts.solid(
        points,
        [(0, 1, 2, 3), (4, 5, 6, 7)]
        + [(i, (i + 1) % 4, (i + 1) % 4 + 4, i + 4) for i in range(4)],
        "Slate",
        bevel,
        150,
    )
    tint(shade or rng.choice(SHADES))


def drystone(place, start, end, height, faces=(-1, 1), depth=24, course=14.0):
    """Lay courses along place(s), which returns a foot, a direction and a normal."""
    low, level = 0.0, 0
    while low < max(height(start + i) for i in range(0, int(end - start), 20)):
        rise = course * u(0.82, 1.18)
        for face in faces:
            s = start + u(0, 18) + 13 * (level % 2)
            while s < end:
                length = min(u(1.5, 3.3) * course, end - s + 8)
                mid = s + length / 2
                if low + rise * 0.6 < height(mid):
                    foot, along, across = place(mid)
                    out = across * face * depth * (0.55 - 0.0012 * low)
                    stone(
                        foot + out + UP * (low + rise / 2),
                        along,
                        across,
                        (length - 0.8, depth * u(0.86, 1.1), rise - 0.6),
                    )
                s += length
        low += rise
        level += 1
    # Upright cope stones hold the top courses down.
    if len(faces) == 2:
        s = start
        while s < end:
            thick = u(9, 16)
            foot, along, across = place(s)
            tall = u(17, 27)
            top = height(s)
            if top > course * 2:
                lean = (along + UP * u(-0.12, 0.3)).normalized()
                stone(
                    foot + UP * (top + tall * 0.36),
                    lean,
                    across,
                    (thick, depth * u(1.5, 1.95), tall),
                )
            s += thick + 0.7


def walls():
    """Field walls below the road and split rails above it, where the ground falls away."""

    def beside(side):
        def place(s):
            half, north = station(s)[1:]
            d = side * (half + 24)
            foot = ground(s, d)[0]
            along = (ground(s + 8, d)[0] - ground(s - 8, d)[0]).normalized()
            return foot - UP * 14, along, north

        return place

    def broken(first, last, tall):
        # Walls settle in the middle and fall away to a few stones at the ends.
        def height(s):
            ends = min(fade((s - first + 26) / 90), fade((last + 26 - s) / 90))
            return (
                14
                + tall * ends * (0.93 + 0.1 * noise.noise(Vector((s / 70, tall, 0))))
                - 26 * fade(noise.noise(Vector((s / 160, 7, tall))) * 3 - 0.7)
            )

        return height

    for side, first, last, tall in (
        (-1, 60, 1130, 72),
        (1, 60, 330, 66),
        (-1, 1690, 2160, 64),
        (1, 2430, 2790, 58),
        (-1, 2640, 3130, 70),
    ):
        drystone(beside(side), first, last, broken(first, last, tall))
    for side, first, last in ((1, 420, 1180), (-1, 2240, 2560), (1, 2850, 3180)):
        rails(side, first, last)
    finish_frontage(0)
    cuts.export("WestWalls")


def rails(side, first, last):
    count = round((last - first) / 178)
    feet = []
    for i in range(count + 1):
        s = first + (last - first) * i / count
        foot = cover(s, side * (station(s)[1] + 20))
        lean = Vector((u(-0.05, 0.05), u(-0.05, 0.05), 1)).normalized()
        top = foot + lean * u(98, 112)
        shaft(foot - lean * 24, top, u(7, 8.6), n=7, tip=6.4, bevel=0.7)
        feet.append((foot, lean))
    for (a, lean_a), (b, lean_b) in zip(feet, feet[1:]):
        run = (b - a).normalized()
        for level in (45, 84):
            # One rail has dropped out of its socket.
            drop = 30 if rng.random() < 0.12 else 0
            shaft(
                a + lean_a * (level + u(-3, 3)) - run * 9,
                b + lean_b * (level - drop + u(-3, 3)) + run * 9,
                u(3.8, 4.8),
                rgb=rng.choice(("a58365", "93745b", "ad8e70")),
                n=6,
                tip=u(3.4, 4.4),
                bevel=0.5,
            )


def dressing():
    """Loose stones, kerbs, logs that check the water on the steep pitches, and rails at the mine."""
    s = 30.0
    while s < LENGTH - 380:
        a, b = station(s - 40)[0], station(s + 40)[0]
        grade = (b.z - a.z) / hypot(b.x - a.x, b.y - a.y)
        if grade > 0.33:
            half = station(s)[1] - u(10, 22)
            skew = u(-10, 10)
            ends = [ground(s + e * skew, e * half)[0] - UP * 3.5 for e in (-1, 1)]
            shaft(
                ends[0],
                ends[1],
                u(6.6, 7.8),
                rgb="8f7156",
                n=9,
                tip=u(5.8, 7),
                bevel=0.6,
            )
            for e, end in zip((-1, 1), ends):
                peg = end + (ends[0] - ends[1]).normalized() * e * -14
                downhill = (a - b).normalized() * 9
                shaft(peg + downhill - UP * 12, peg + downhill + UP * 9, 2.6, n=6)
        s += u(135, 190)
    for side in (-1, 1):
        s = 20.0
        while s < LENGTH - 60:
            length = u(24, 50)
            if rng.random() < 0.62:
                d = side * (station(s)[1] - u(4, 24))
                foot = ground(s, d)[0]
                along = (ground(s + 9, d)[0] - ground(s - 9, d)[0]).normalized()
                turn = Vector((-along.y, along.x, 0))
                along = (along + turn * u(-0.35, 0.35)).normalized()
                stone(
                    foot + UP * u(-3, 2),
                    along,
                    along.cross(UP).normalized(),
                    (length, u(14, 27), u(9, 17)),
                )
            s += length + u(6, 40)
    chips = Sheet("Slate")
    for _ in range(5200):
        s, d = u(5, LENGTH - 30), u(-1, 1)
        half = station(s)[1]
        # Carts sweep the loose stone out of the wheel tracks.
        d = (abs(d) ** 0.55) * (half + 26) * (1 if d > 0 else -1)
        point, _, track, _ = ground(s, d)
        if rng.random() < track:
            continue
        r = 1.8 + 6 * rng.random() ** 2.6
        shade = rng.choice(("c5b7a7", "dec8a6", "a79b89", "f0dfc0"))
        rim = [
            point + Vector((r * cos(a), r * sin(a) * u(0.5, 1), -0.8))
            for a in (tau * (k + u(-0.27, 0.27)) / 6 for k in range(6))
        ]
        tip = point + Vector((r * 0.13, 0, r * u(0.18, 0.36)))
        for k in range(6):
            chips.face([rim[k - 1], rim[k], tip], shade)
    chips.build()
    # Wooden tub rails come out from under the doors, bend over the lip of the yard and stop short below it.
    x0, y0 = ROUTE[-1][0] + 40, ROUTE[-1][1]
    for side in (-1, 1):
        rail = []
        for reach in (-30, 45, 92, 135, 198, 268 - 34 * (side > 0)):
            y = y0 + side * 31 + u(-1, 1)
            rail.append(Vector((x0 + reach, y, resting(x0 + reach, y) + 9.5)))
        for a, b in zip(rail, rail[1:]):
            # The ends overlap, so that no gap opens at a bend.
            lap = (b - a).normalized() * 1.5
            shaft(a - lap, b + lap, 4.6, rgb="8a7159", bevel=0.8)
    for i in range(6):
        x = x0 + 4 + 46 * i + u(-4, 4)
        skew = u(-5, 5)
        a = (x - skew, y0 - 56 + u(-5, 5))
        b = (x + skew, y0 + 56 + u(-5, 5))
        shaft(
            (*a, resting(*a) + 2),
            (*b, resting(*b) + 2),
            5.4,
            rgb="7a6350",
            n=7,
            bevel=0.6,
        )
    finish_frontage(0)
    cuts.export("WestVerge")


def turf():
    mesh = Sheet("Paint")
    for _ in range(9800):
        s = u(20, LENGTH + 40)
        half = station(s)[1]
        side = rng.choice((-1, 1))
        d = side * (half - 24 + 420 * rng.random() ** 1.9)
        root = cover(s, d)
        lip = abs(d) - half
        if root.x < -7590 and lip < 130:
            continue
        patch = noise.noise(Vector((root.x / 123, root.y / 93, 8.2)))
        if rng.random() > (0.2 + 0.8 * fade((lip + 26) / 60)) * (0.85 + patch):
            continue
        dry = noise.noise(Vector((root.x / 180, root.y / 145, 3.6))) > 0.16
        height = u(12, 36) * (0.5 + 0.5 * fade((lip + 20) / 70)) * (0.9 + 0.6 * patch)
        root -= UP * 3
        planting.tuft(mesh, root, height, dry)
        if lip > 0 and rng.random() < 0.1:
            planting.rosette(
                mesh, root, u(15, 30), rng.choice(("5d944c", "61935c", "96ae45"))
            )
            if rng.random() < 0.2:
                for _ in range(rng.randint(3, 6)):
                    planting.bloom(
                        mesh, root, height + u(8, 20), rng.choice(("ffcb53", "cbb2ee"))
                    )
    # Heather and broom hold the bank where no wall does.
    for s, d in (
        (1240, -235),
        (1290, 230),
        (1335, -265),
        (1640, 255),
        (1650, -240),
        (2210, -205),
        (2010, 215),
        (2330, 220),
        (2600, -200),
        (3210, 250),
        (3225, -260),
    ):
        for _ in range(3):
            root = cover(s + u(-45, 45), d + u(-25, 25))
            planting.shrub(mesh, root - UP * 4, u(34, 64))
    mesh.build()
    cuts.export("WestTurf")


def gateway():
    """Stone piers and the field wall on either side. The leaves hang from the piers."""
    x = -4430.0

    def across(y):
        return Vector((x, y, 288)), Vector((0, 1, 0)), Vector((1, 0, 0))

    for y in (-230.0, 114.0):
        low = 0.0
        for level in range(12):
            rise = u(16.5, 19)
            for i in range(4):
                # Alternate long and short stones around the corner.
                turn = i * tau / 4
                out = Vector((round(cos(turn)), round(sin(turn)), 0))
                along = Vector((-out.y, out.x, 0))
                shift = 14.5 if (level + i) % 2 else 0
                stone(
                    Vector((x, y, 288 + low + rise / 2)) + out * 16 + along * 0,
                    along,
                    out,
                    (56 - shift * 1.9, 27, rise - 0.7),
                )
            low += rise
        block(x, y, 288 + low + 6, 68, 68, 13, "Slate", "b5a58e", 3)
        block(x, y, 288 + low + 16, 50, 50, 9, "Slate", "a99a85", 3)
    for first, last in ((-640, -260), (146, 560)):

        def height(y, near=first if first > 0 else last):
            away = abs(y - near)
            return 142 - 30 * fade(away / 430) + 9 * noise.noise(Vector((y / 50, 1, 2)))

        drystone(across, first, last, height, course=16)
    # Pintles for the hinges.
    for y, side in ((-198.0, -1), (82.0, 1)):
        for z in (345, 455):
            shaft((-4408, y + side * 5, z), (-4394, y, z), 2.2, "Iron", n=8)
    finish_frontage(0)
    cuts.export("WestGateway")


def leaf(side, name):
    """One gate leaf, hung at the origin. It reaches 138 cm towards the other pier."""

    def plank(y, z, width, height, depth, x, rgb, wood="Timber"):
        block(x, -side * y, z, depth, width, height, wood, rgb, 0.9)

    for y, tall in ((7.0, 186.0), (130.0, 172.0)):
        plank(y, tall / 2 + 4, 12, tall, 11, -5, "9a7758")
    for z in (34, 98, 158):
        plank(68, z, 130, 13, 7, -4, "a9845f")
    shaft((-4, -side * 14, 36), (-4, -side * 124, 156), 5, rgb="997556", bevel=0.7)
    y = 6.0
    while y < 128:
        width = min(u(11.5, 16.5), 137 - y)
        tall = u(167, 187)
        foot = u(4, 9)
        points = [
            (-side * (y + a), z)
            for a, z in (
                (0.6, foot),
                (width - 0.6, foot + u(-1, 1)),
                (width - 0.8, tall - u(1, 9)),
                (width * u(0.35, 0.65), tall + u(3, 8)),
                (0.8, tall - u(1, 9)),
            )
        ]
        cuts.prism(2.5, 4.2, points, "Timber", 0.6, 185)
        tint(rng.choice(("b08a66", "a17c5b", "bb956f", "8f6f54")), (0, 0, 1))
        for z in (34, 98, 158):
            shaft(
                (4, -side * (y + width / 2), z),
                (5.6, -side * (y + width / 2), z),
                1.3,
                "Iron",
                n=6,
            )
        y += width + u(0.6, 1.8)
    for z in (44, 154):
        plank(50, z, 100, 5.5, 1.2, 5.2, "5a5550", "Iron")
        shaft((0, 0, z - 5), (0, 0, z + 5), 3.4, "Iron", n=10)
        plank(5, z, 12, 5.5, 1.2, 3.8, "5a5550", "Iron")
    # Open bracket for the bar.
    plank(96, 100, 5, 16, 1.5, 5.5, "5a5550", "Iron")
    plank(96, 93.5, 5, 2.5, 16, 12, "5a5550", "Iron")
    plank(96, 99, 5, 13, 1.6, 20, "5a5550", "Iron")
    finish_frontage(0)
    cuts.export(name)


def bar():
    # Lies along Y with its middle at the origin.
    cuts.loft(
        [
            [
                (a * w + 0.8 * sin(y / 40), y, b * h + 1.1 * sin(y / 60))
                for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1))
            ]
            for y, w, h in (
                (-131, 4.6, 5),
                (-126, 5.6, 6.2),
                (-40, 5.9, 6.6),
                (45, 5.7, 6.4),
                (125, 5.6, 6.1),
                (131, 4.7, 5),
            )
        ],
        "Timber",
        0.9,
    )
    tint("8d6b4d", (0, 1, 0))
    finish_frontage(0)
    cuts.export("WestBar")

    # A board on two cords, facing +X. The cords loop over the bar.
    for i, (low, high) in enumerate(((-37, -20.5), (-20, -3))):
        cuts.prism(
            0,
            3.4,
            [
                (-54 + u(0, 2), low),
                (54 - u(0, 3), low + u(-0.6, 0.6)),
                (54 - u(0, 2), high),
                (-54 + u(0, 3), high + u(-0.6, 0.6)),
            ],
            "Timber",
            0.8,
            185,
        )
        tint(("c9a67c", "bd976c")[i], (0, 1, 0))
    for y in (-41.0, 41.0):
        block(-2.6, y, -20, 2.4, 7, 31, rgb="97724f", bevel=0.6)
        for z in (-29, -11):
            shaft((1.4, y, z), (2.8, y, z), 1.3, "Iron", n=6)
        for x in (-7.4, 7.4):
            shaft((0, y, -4), (x, y, 7), 0.9, "Paint", "a78f63", 6)
            shaft((x, y, 7), (x, y, 17), 0.9, "Paint", "a78f63", 6)
        shaft((-7.6, y, 17), (7.6, y, 17), 0.9, "Paint", "a78f63", 6)
    finish_frontage(0)
    cuts.export("WestNotice")


def mine():
    """A low stone face with timber doors, set into the head of the trough. Faces +X."""
    ox, oy, oz = ROUTE[-1][0] + 40.0, float(ROUTE[-1][1]), 1498.0

    def set_back(y):
        # The wings curve out to hold the sides of the yard.
        return 62 * fade((abs(y) - 175) / 270) + 0.18 * max(0, abs(y) - 250)

    def crest(y):
        bank = hill(ox + set_back(y), oy + y) - oz + 24
        level = 318 - 26 * fade(abs(y) / 150)
        return level + (max(96, bank) - level) * fade((abs(y) - 120) / 290)

    def face(y):
        slope = (set_back(y + 6) - set_back(y - 6)) / 12
        along = Vector((slope, 1, 0)).normalized()
        out = Vector((along.y, -along.x, 0))
        return Vector((set_back(y) - 16, y, -14)), along, out

    # Heavy courses on both sides of the doorway, then above the lintel.
    for first, last in ((-470, -128), (128, 470)):
        drystone(face, first, last, lambda y: crest(y) + 14, (1,), 34, 23)
    drystone(
        lambda y: (Vector((-16, y, 262)), Vector((0, 1, 0)), Vector((1, 0, 0))),
        -134,
        134,
        lambda y: crest(y) - 262,
        (1,),
        34,
        21,
    )
    # Dark earth behind the joints.
    for y in map(float, range(-460, 461, 40)):
        if abs(y) >= 140:
            block(
                set_back(y) - 30,
                y,
                crest(y) / 2 - 20,
                26,
                46,
                crest(y) - 10,
                "Slate",
                "4a4038",
                0,
            )
    block(-30, 0, 285, 26, 280, 60, "Slate", "4a4038", 0)
    # Coping slabs.
    y = -474.0
    while y < 474:
        width = u(34, 58)
        mid = y + width / 2
        foot, along, out = face(mid)
        tip = Vector((0, 0, crest(mid + 10) - crest(mid - 10))) / 20
        stone(
            Vector((foot.x + 12, mid, crest(mid) + 1)),
            (along + tip).normalized(),
            out,
            (width, 52, u(14, 19)),
        )
        y += width + 0.8

    # Pit props carry a doubled lintel. Bark has gone from the outer faces.
    for side in (-1, 1):
        shaft(
            (6, side * 127, -22),
            (2, side * 119, 226),
            17,
            rgb="8c6f56",
            n=12,
            tip=14.5,
            bevel=1.2,
        )
        shaft(
            (-22, side * 116, -10),
            (-24, side * 108, 226),
            13,
            rgb="77604c",
            n=10,
            bevel=1,
        )
        # A short brace spreads the load at each corner.
        shaft(
            (2, side * 115, 158), (2, side * 66, 224), 8, rgb="866a52", n=8, bevel=0.8
        )
        block(8, side * 122, 9, 44, 46, 18, "Slate", "988a78", 3)
    shaft((3, -176, 240), (1, 172, 244), 17.5, rgb="957659", n=12, tip=15.5, bevel=1.4)
    shaft((-27, -150, 238), (-27, 150, 238), 14, rgb="77604c", n=10, bevel=1)
    for i in range(9):
        y = -134 + i * 33.5
        shaft(
            (-24, y, 264),
            (17 + u(-3, 3), y + u(-2, 2), 263),
            7.4,
            rgb=rng.choice(("8b6f57", "7d6450", "977b60")),
            n=8,
            bevel=0.8,
        )

    # Two plank doors, shut, strapped and barred. The dark behind them shows through the cracks.
    door = -40
    block(door - 9, 0, 126, 4, 230, 264, "Slate", "231d19", 0)
    for side in (-1, 1):
        y = 1.0
        while y < 100:
            width = min(u(15, 21), 106 - y)
            block(
                door,
                side * (y + width / 2),
                113 + u(-1, 1),
                6,
                width - 0.9,
                222,
                rgb=rng.choice(("7f654f", "745c49", "8a6f57", "6c5544")),
                bevel=0.9,
            )
            for z in (38, 118, 190):
                shaft(
                    (door + 3, side * (y + width / 2), z + 2),
                    (door + 5.4, side * (y + width / 2), z + 2),
                    1.7,
                    "Iron",
                    n=6,
                )
            y += width
        for z in (40, 192):
            block(door + 3.8, side * 58, z, 1.4, 92, 8, "Iron", "57514b", 0.4)
        # Staples for the bar, then a ring for the chain.
        for z in (110, 127):
            block(door + 9, side * 74, z, 14, 6, 2.6, "Iron", "57514b", 0.4)
        block(door + 16, side * 74, 118.5, 2.4, 6, 19, "Iron", "57514b", 0.4)
        for i in range(12):
            a, b = tau * i / 12, tau * (i + 1) / 12
            shaft(
                (door + 6, side * 12 + 7 * cos(a), 88 + 7 * sin(a)),
                (door + 6, side * 12 + 7 * cos(b), 88 + 7 * sin(b)),
                1.1,
                "Iron",
                n=6,
            )
    shaft((door + 9.5, -103, 118), (door + 9.5, 103, 119), 9, rgb="8a6c51", bevel=1)
    # Links sag between the rings and a padlock hangs from the middle.
    links = 9
    for i in range(links):
        t = (i + 0.5) / links * 2 - 1
        middle = Vector((door + 7.5, 13 * t, 82 - 9 * (1 - t * t)))
        flat = i % 2
        run = Vector((0, 1, -18 * t / 13 * -1)).normalized()
        wide = Vector((1, 0, 0)) if flat else run.cross(Vector((1, 0, 0)))
        ring = [
            middle + run * 2.6 * cos(tau * k / 8) + wide * 1.5 * sin(tau * k / 8)
            for k in range(8)
        ]
        for k in range(8):
            shaft(ring[k - 1], ring[k], 0.55, "Iron", n=5)
    block(door + 8, 0, 63, 4.5, 11, 13, "Iron", "4d4742", 1.2)
    for y in (-3.4, 3.4):
        shaft((door + 8, y, 69), (door + 8, y, 75), 0.9, "Iron", n=6)
    # A stone threshold, hollowed by the tubs.
    stone(
        Vector((-14, 0, -2)),
        Vector((0, 1, 0)),
        Vector((1, 0, 0)),
        (214, 34, 15),
        "a4967f",
    )

    # Dressed tablet for the notice, on two corbels, where the visitor meets it at eye level.
    y = 186
    x = set_back(y) + 24
    block(x, y, 142, 9, 70, 54, "Ashlar", "cbbba2", 1.6)
    for edge in (-24.5, 24.5):
        block(x + 4, y, 142 + edge, 5, 70, 5, "Ashlar", "b9a88e", 1)
    for edge in (-32.5, 32.5):
        block(x + 4, y + edge, 142, 5, 5, 44, "Ashlar", "b9a88e", 1)
    for edge in (-22, 22):
        block(x - 3, y + edge, 109, 16, 11, 12, "Ashlar", "a3937c", 2)

    # Spare props left where the last shift stacked them, down the slope against two stakes.
    def on_ground(x, y, above):
        return (x, y, resting(ox + x, oy + y) - oz + above)

    for y in (-226, -256):
        shaft(on_ground(207, y, -18), on_ground(207, y, 46), 4.2, n=8, bevel=0.6)
    for i, (dy, z) in enumerate(
        ((0, 6), (17, 6), (34, 6), (8, 21), (26, 21), (17, 35))
    ):
        shaft(
            on_ground(74 + u(-6, 6), -230 - dy, z),
            on_ground(190 + u(-22, 12), -222 - dy + u(-4, 4), z),
            u(7.6, 8.8),
            rgb=("8f745b", "83694f", "9a7f63")[i % 3],
            n=10,
            bevel=0.7,
        )
    finish_frontage(0)
    for part in cuts.parts:
        part.data.transform(Matrix.Translation((ox / 100, -oy / 100, oz / 100)))

    # Turf runs from the coping back into the hill.
    rows = []
    for j in range(-36, 37):
        y = j * 20
        row = []
        for i in range(0, 34):
            back = i * 22
            wide = 1 - fade((abs(y) - 430) / 250)
            x = ox + set_back(min(470, abs(y))) - 14 - back
            top = oz + crest(min(470, abs(y))) + 6
            natural = hill(x, oy + y)
            swell = 34 * wide * fade(back / 120) * exp(-(((back - 160) / 210) ** 2))
            z = (
                natural
                - 30
                + (top - natural + 30) * wide * (1 - fade((back - 40) / 640))
            )
            grain = noise.fractal(Vector((x / 93, y / 93, 6)), 0.8, 2.1, 4)
            point = Vector((x, oy + y, z + swell + 7 * grain * fade(back / 60)))
            row.append((point, colour("759251", 1 + 0.2 * grain)))
        rows.append(row)
    grid("Grass", rows, 860)
    grass = Sheet("Paint")
    for _ in range(2600):
        row = rng.choice(rows)
        i = int(32 * rng.random() ** 1.7)
        point = row[i][0].lerp(row[i + 1][0], rng.random())
        point.y += u(-10, 10)
        if point.z > hill(point.x, point.y) - 4:
            planting.tuft(grass, point - UP * 5, u(15, 38), rng.random() < 0.45)
    grass.build()
    cuts.export("WestMine")


bed()
walls()
dressing()
turf()
gateway()
leaf(-1, "WestLeafSouth")
leaf(1, "WestLeafNorth")
bar()
mine()
