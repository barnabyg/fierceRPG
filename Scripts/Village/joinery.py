"""Village kit in cm. Use the Vault bevelled solids and batch the foliage as triangles."""

import sys
from pathlib import Path
from math import tau, sin, cos, exp
from random import Random
import bpy
import bmesh
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[-1])
rng = Random(846)
u = rng.uniform
for name in "Timber Slate Lime Grass Bark Paint Needles Paving Glow Peaks Casement Leadlight LanternPane".split():
    cuts.materials[name] = bpy.data.materials.new(name)


# Original UV pair counts from each saved grain state, including whole-asset totals.
CASK_UV_PAIRS = 8
LOG_LOAD_UV_PAIRS = 36
CASK_WAGON_UV_PAIRS = 108
LOG_WAGON_UV_PAIRS = 128
BENCH_UV_PAIRS = 15
STALL_FRAME_UV_PAIRS = 8
COUNTER_UV_PAIRS = 34
STALL_LAMP_UV_PAIRS = 16
STALL_PANEL_UV_PAIRS = 11
GREENS_STALL_UV_PAIRS = 187
WARES_STALL_UV_PAIRS = 159
WELL_MASONRY_UV_PAIRS = 72
WINDLASS_TO_WATER_UV_PAIRS = 26
WINDLASS_TO_ROOF_UV_PAIRS = 43
WELL_UV_PAIRS = 147


def colour(rgb, factor=1):
    return tuple(min(1, int(rgb[i : i + 2], 16) / 255 * factor) for i in (0, 2, 4)) + (
        1,
    )


def tint(rgb, grain=None):
    if grain is not None:
        cuts.parts[-1]["grain"] = grain
    mesh = cuts.parts[-1].data
    # Join foliage and solids into a single FBX UV set. Blender joins layers by name.
    mesh.uv_layers.active.name = "UVMap"
    paint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for v, c in zip(mesh.vertices, paint.data, strict=True):
        c.color_srgb = colour(rgb, 0.91 + 0.09 * v.normal.z)


def block(x, y, z, d, w, h, mat="Timber", rgb="c29b72", bevel=1):
    cuts.box(x, y, z, d, w, h, mat, bevel, 185 if mat == "Timber" else 270)
    axis = max(range(3), key=(d, w, h).__getitem__)
    tint(rgb, tuple(float(i == axis) for i in range(3)))


def shaft(start, end, radius, mat="Timber", rgb="986c4e", n=4, tip=None, bevel=0):
    a, b = Vector(start), Vector(end)
    axis = (b - a).normalized()
    v = axis.cross(
        Vector((0, 0, 1)) if abs(axis.z) < 0.98 else Vector((1, 0, 0))
    ).normalized()
    w = axis.cross(v)
    points = [
        p + r * (v * cos(tau * (i + 0.5) / n) + w * sin(tau * (i + 0.5) / n))
        for p, r in ((a, radius), (b, tip or radius))
        for i in range(n)
    ]
    cuts.solid(
        points,
        [list(range(n)), list(range(n, n * 2))]
        + [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)],
        mat,
        bevel,
        180,
    )
    tint(rgb, (axis.x, -axis.y, axis.z) if mat == "Timber" else None)


class Sheet:
    def __init__(self, mat):
        self.mat = mat
        self.vertices = []
        self.faces = []
        self.uv = []
        self.colors = []

    def face(self, points, rgb, uv=None):
        first = len(self.vertices)
        # The Vault FBX basis mirrors Y.
        self.faces.append(tuple(reversed(range(first, first + len(points)))))
        self.vertices.extend((x / 100, -y / 100, z / 100) for x, y, z in points)
        self.colors.extend([colour(rgb)] * len(points) if isinstance(rgb, str) else rgb)
        self.uv.extend(uv or [(x / 270, y / 270) for x, y, z in points])

    def build(self):
        mesh = bpy.data.meshes.new(self.mat)
        mesh.from_pydata(self.vertices, [], self.faces)
        paint = mesh.color_attributes.new(
            name="Tint", type="BYTE_COLOR", domain="POINT"
        )
        for c, rgb in zip(paint.data, self.colors, strict=True):
            c.color_srgb = rgb
        uv = mesh.uv_layers.new(name="UVMap")
        for loop in mesh.loops:
            uv.data[loop.index].uv = self.uv[loop.vertex_index]
        mesh.materials.append(cuts.materials[self.mat])
        obj = bpy.data.objects.new(self.mat, mesh)
        bpy.context.collection.objects.link(obj)
        cuts.parts.append(obj)


def finish_frontage(first):
    """Opt structural pieces into daylight without changing other village meshes."""
    for part in cuts.parts[first:]:
        mesh = part.data
        label = mesh.materials[0].name
        if label not in {"Timber", "Lime", "Iron", "Slate", "Paint"}:
            continue
        # Leave flower-box planting on its original two-sided paint.
        if label == "Paint" and "grain" not in part:
            continue
        slot = "Frontage" + label
        if slot not in cuts.materials:
            cuts.materials[slot] = bpy.data.materials.new(slot)
        mesh.materials[0] = cuts.materials[slot]
        if label not in {"Timber", "Paint"}:
            continue

        # Project the grain along each beam, including diagonal braces. Keep
        # a different starting point on the texture for each piece of wood.
        grain = Vector(part["grain"])
        layer = mesh.uv_layers.active.data
        # Bevel and triangulation can reorder corners between Blender runs.
        # Pick the same seeded UV pair regardless of which corner comes first.
        offset = Vector(min(tuple(corner.uv) for corner in layer))
        for face in mesh.polygons:
            across = grain.cross(face.normal)
            if across.length < 0.1:
                continue
            across.normalize()
            for i in face.loop_indices:
                point = mesh.vertices[mesh.loops[i].vertex_index].co
                layer[i].uv = offset + Vector((point.dot(across), point.dot(grain))) / (
                    1.85 if label == "Timber" else 2.7
                )


def worn_border(x, y, z, half_width, half_height, pigment):
    """Gilded strips broken at the corners and along the grain."""
    wear = Random(x)
    for s in (-1, 1):
        for vertical, extent in ((False, half_width), (True, half_height)):
            start = -extent + wear.uniform(0, 3)
            while start < extent - 9:
                end = min(start + wear.uniform(28, 83), extent)
                chip = wear.uniform(1.5, 6.5)
                points = [
                    (start, -1.6),
                    (end - 2, -1.6),
                    (end, -0.7),
                    (end - chip, wear.uniform(-0.2, 0.8)),
                    (end - 1, 1.6),
                    (start + 2, 1.6),
                    (start + wear.uniform(1, 4), 0.6),
                ]
                cuts.prism(
                    x,
                    2,
                    [
                        (y + s * half_width + b, z + a)
                        if vertical
                        else (y + a, z + s * half_height + b)
                        for a, b in points
                    ],
                    "Paint",
                    0.16,
                )
                tint(pigment, (0, 0, 1) if vertical else (0, 1, 0))
                start = end + wear.uniform(0.4, 3.5)


def wheel(x, y, z, r):
    def radial(angle, radius, offset=0):
        return x + radius * cos(angle), y + offset, z + radius * sin(angle)

    # Four bent felloes, with joints midway between neighbouring spokes.
    # The tyre follows the same stations so no daylight shows under the iron.
    step = tau / 48
    inner, seat, tread = r - 4.6, r + 2, r + 3.5
    for quarter, shade in enumerate(("bb885e", "ae7952", "be8c65", "b48155")):
        start = (12 * quarter - 3) * step
        sections = []
        for i in range(13):
            width = 3.7 if i in (0, 12) else 4
            sections.append(
                [
                    radial(start + i * step, radius, offset)
                    for radius, offset in (
                        (inner, -3.1),
                        (inner + 0.7, -width),
                        (seat, -width),
                        (seat, width),
                        (inner + 0.7, width),
                        (inner, 3.1),
                    )
                ]
            )
        cuts.loft(sections, "Timber")
        mid = start + 6 * step
        tint(shade, (-sin(mid), 0, cos(mid)))

    profile = (
        (seat - 0.25, -4.1),
        (tread - 0.35, -4.1),
        (tread, -3.75),
        (tread, 3.75),
        (tread - 0.35, 4.1),
        (seat - 0.25, 4.1),
    )
    points = [radial(i * step, d, w) for i in range(48) for d, w in profile]
    faces = []
    n = len(profile)
    for a in range(len(points)):
        b = a + 1 if (a + 1) % n else a + 1 - n
        faces.append((a, b, (b + n) % len(points), (a + n) % len(points)))
    cuts.solid(points, faces, "Iron", 0)
    tint("afa497")

    # Broader roots bear in the nave. A through peg locks each outer tenon.
    for i in range(8):
        angle = i * tau / 8
        along = Vector((cos(angle), 0, sin(angle)))
        across = Vector((-sin(angle), 0, cos(angle)))
        cuts.loft(
            [
                [
                    Vector((x, y + side * depth, z))
                    + along * distance
                    + across * hand * width
                    for side, hand in ((1, 1), (1, -1), (-1, -1), (-1, 1))
                ]
                for distance, width, depth in (
                    (9, 3.1, 2.7),
                    (14, 3, 2.6),
                    (inner - 4, 1.9, 1.8),
                    (inner + 4, 2.2, 2),
                )
            ],
            "Timber",
            0.4,
        )
        tint("cb986b" if i % 3 else "ba865d", tuple(along))
        shaft(
            radial(angle, inner + 3, -4.25),
            radial(angle, inner + 3, 4.25),
            1,
            rgb="785137",
            n=8,
            bevel=0.13,
        )

    # Keep all 25 original UV draws. The single axle in wagon ends 8 cm
    # outboard, exposing a black washer inside the timber and iron bands.
    side = 1 if y > 0 else -1

    def axle(offset):
        return x, y + side * offset, z

    shaft(axle(-8), axle(7.6), 10.6, rgb="c99361", n=16, bevel=0.8)
    for sign in (-1, 1):
        shaft(axle(sign * 3.5), axle(sign * 6.1), 11, "Iron", n=16, bevel=0.3)
    shaft(axle(7.8), axle(10), 3.8, "Bronze", n=6, bevel=0.4)


def roof(width, depth, h, rise, slate):
    # Rows of overlapping shakes, each with a projecting irregular drip edge.
    tiles = Sheet("Slate")
    for side in (-1, 1):
        for i in range(12):
            d = width / 12
            y = side * i * d
            e = y + side * (d + 4)
            z = h + rise * (1 - i / 12)
            for j in range(-1, int(2 * depth / 31) + 1):
                x1 = max(-depth, -depth + 31 * j + (i % 2) * 15)
                x2 = min(depth, -depth + 31 * (j + 1) + (i % 2) * 15)
                if x2 - x1 < 2:
                    continue
                edge = z - rise * (d + 4) / width + u(-2, 1)
                face = [(x1, y, z), (x2, y, z), (x2, e, edge), (x1, e, edge)]
                shade = colour(slate, u(0.7, 1.2))
                uv = [(x / 132, y1 / 132) for x, y1, _ in face]
                tiles.face(face[::side], [shade] * 4, uv[::side])
                tiles.face(
                    [face[2], face[3], (x1, e, edge - 4), (x2, e, edge - 4)][::side],
                    "423830",
                    [(0, 0), (0.25, 0), (0.25, 0.04), (0, 0.04)],
                )
        for x in (-depth, depth):
            shaft(
                (x, 0, h + rise + 3),
                (x, side * (width + 13), h - rise * 13 / width),
                12,
            )
        shaft((-depth, side * width, h - 8), (depth, side * width, h - 8), 13)
    tiles.build()
    shaft((-depth - 14, 0, h + rise + 3), (depth + 14, 0, h + rise + 3), 14, n=8)


def wagon_cask(x, y, z, r, h):
    """Dry cargo only. Shop displays and both water vessels keep their old cuts."""
    grain = cuts.rng.getstate()
    tall = h > 90
    count = 20 if tall else 18
    turn = tau / count
    phase = 0.13 if tall else -0.05

    def radius(t):
        return r * (1 - 0.16 * (2 * t - 1) ** 2)

    def point(angle, distance, height):
        return x + distance * cos(angle), y + distance * sin(angle), z + height

    # A small V between the planed faces closes at the shoulder of each stave.
    oak = ("b48055", "c89363", "ad764b", "bd8254", "cb925e")
    chestnut = ("a96a40", "b87949", "9f603c", "c0804c", "ab7147")
    for i in range(count):
        left = phase + i * turn
        right = left + turn
        rings = []
        for j in range(9):
            d = radius(j / 8)
            height = (h + 0.5) * j / 8
            rings.append(
                [
                    point(left, d - 3, height),
                    point(left, d - 0.65, height),
                    point(left + 0.016, d, height),
                    point(right - 0.016, d, height),
                    point(right, d - 0.65, height),
                    point(right, d - 3, height),
                ]
            )
        cuts.loft(rings, "Timber", bevel=0)
        tint((oak if tall else chestnut)[(i * 3 + i // 5) % 5], (0, 0, 1))

    # Each iron band follows the local slope. Fold the edges back into the wood.
    levels = (0.065, 0.34, 0.66, 0.935) if tall else (0.08, 0.29, 0.71, 0.92)
    for index, level in enumerate(levels):
        half = 2.6 if index in (0, 3) else 2.1
        mid = (h + 0.5) * level
        rings = []
        for offset, lip in (
            (-half, 0.65),
            (0.32 - half, 1),
            (half - 0.32, 1),
            (half, 0.65),
        ):
            d = radius(level + offset / (h + 0.5))
            rings.append(
                [point(phase + i * turn, d + lip, mid + offset) for i in range(count)]
            )
        cuts.loft(rings, "Iron", bevel=0)
        tint("ad9180")
        # Stagger the pair of rivets at the join between neighbouring hoops.
        seam = phase + (count // 4 + 0.5 + (index % 2) * 2) * turn
        for angle in (seam - 0.075, seam + 0.075):
            d = radius(level)
            shaft(
                point(angle, d, mid),
                point(angle, d + 1.5, mid),
                0.85,
                "Iron",
                "dac3a1",
                n=8,
                bevel=0.15,
            )

    # Cut parallel boards from a circular head, seating the edge inside the staves.
    for i in range(0, 14, 2):
        arc = [i, i + 1, i + 2] + [-j for j in (i + 2, i + 1, i) if 0 < j < 14]
        cuts.loft(
            [
                [point(j * tau / 28, radius(1) - 1.55, height) for j in arc]
                for height in (h - 4, h - 1)
            ],
            "Timber",
            bevel=0.23,
        )
        tint(oak[i % 5], (0, 1, 0))
    shaft((x, y, z), (x, y, z + 2), radius(0) - 1, n=count)
    bung = x + r * (0.335 if tall else -0.335)
    shaft(
        (bung, y, z + h - 1.5),
        (bung, y, z + h + 1.3),
        3.7,
        "Timber",
        "8c5334",
        n=12,
        tip=4,
        bevel=0.35,
    )
    resume_grain(grain, CASK_UV_PAIRS)


def cask(x, y, z, r, h, water=False):
    for lo, hi, a, b in ((0, 0.5, 0.86, 1), (0.5, 1, 1, 0.86)):
        shaft(
            (x, y, z + h * lo), (x, y, z + h * hi), r * a, "Timber", "b47c4e", 16, r * b
        )
    for level in (0.08, 0.36, 0.64, 0.92):
        mid = z + h * level
        shaft(
            (x, y, mid - h * 0.03),
            (x, y, mid + h * 0.03),
            r * (1.03 - 0.28 * abs(level - 0.5)),
            "Iron",
            n=16,
        )
    shaft(
        (x, y, z + h),
        (x, y, z + h + 0.5),
        r * 0.76,
        "Paint" if water else "Timber",
        "34606a" if water else "d09c64",
        16,
    )
    if water:
        for s in (-1, 1):
            shaft(
                (x, y + s * r * 0.84, z + h - 4),
                (x, y + s * r * 0.84, z + h + 16),
                1,
                "Iron",
                n=6,
            )
        shaft((x, y - r, z + h + 16), (x, y + r, z + h + 16), 2, n=8)
    else:
        shaft((x + r * 0.4, y, z + h), (x + r * 0.4, y, z + h + 2), r * 0.13, n=8)


def flower_box(x, y, z, side):
    block(x, y, z, 31, 112, 22, "Timber", "864734")
    for dy in (-44, 44):
        block(x, y + dy, z, 33, 5, 24, "Iron", bevel=0.5)
        shaft((x - 24 * side, y + dy, z - 38), (x + 10 * side, y + dy, z - 10), 5)
    block(x, y, z + 11, 26, 106, 3, "Paint", "452c24")
    blooms = Sheet("Paint")
    garden = Random(x + y + z)
    for i in range(21):
        root = Vector((x + garden.uniform(-7, 7), y - 46 + 4.6 * i, z + 12))
        head = root + Vector(
            (
                side * garden.uniform(-3, 13),
                garden.uniform(-4, 4),
                garden.uniform(12, 32),
            )
        )
        shaft(root, head, 0.55, "Paint", "587133", 5, 0.32)
        # Creased leaves arch over the rim, with the youngest leaves higher up.
        up = Vector((0, 0, 1))
        for j in range(5):
            angle = j * 2.4 + i
            reach = Vector((side * cos(angle), sin(angle), 0))
            across = up.cross(reach) * garden.uniform(2, 4)
            base = root.lerp(head, 0.08 + j * 0.13)
            mid = base + reach * 6 + up * 4
            tip = base + reach * garden.uniform(10, 16) + up * (j * 3 - 5)
            leaf = garden.choice(["63813c", "476d39", "8ba043"])
            for sign in (-1, 1):
                blooms.face(
                    [base, mid + sign * across, tip, mid + up],
                    [colour(leaf, f) for f in (0.5, 0.87, 1.16, 1)],
                    [(0, 0), (0.5, sign), (1, 0), (0.5, -0.1 * sign)],
                )
        # Tilt each corolla towards the street and cup the petals around the disc.
        normal = Vector(
            (
                side * garden.uniform(0.4, 1.4),
                garden.uniform(-0.8, 0.8),
                garden.uniform(0.35, 1),
            )
        ).normalized()
        right = up.cross(normal).normalized()
        vertical = normal.cross(right)
        radius = garden.uniform(4, 6.6)
        pigment = garden.choice(["ffebb6", "ffb828", "e94252", "fff7dc"])
        count = 8 if pigment.startswith("fff") else 6
        for j in range(count):
            angle = tau * j / count + i
            ray = (right * cos(angle) + vertical * sin(angle)) * radius
            edge = normal.cross(ray) * (2.3 / count)
            rim = head + ray + normal * garden.uniform(0.4, 2.1)
            blooms.face(
                [
                    head,
                    head + ray * 0.62 - edge,
                    rim - edge * 0.56,
                    rim + edge * 0.56,
                    head + ray * 0.62 + edge,
                ],
                [colour(pigment, f) for f in (0.52, 0.92, 1.14, 1.14, 0.92)],
            )
        shaft(
            head - normal * 0.4,
            head + normal * 1.5,
            radius * 0.36,
            "Paint",
            "a44920" if count == 6 else "ffac19",
            9,
            radius * 0.24,
        )
    blooms.build()


def leadlight(side, y, z, face, warm):
    """Separate cames and projecting sill in front of twelve uneven panes."""
    panes = Random(y + z * side)
    block(side * (face - 7), y, z, 12, 99, 116, "Timber", "704832")
    for col in range(-1, 2):
        for row in range(4):
            c = panes.choice(
                ("cd8841", "b16e35", "dea855", "a86235")
                if warm
                else ("708e95", "59777e", "79938c", "576b76")
            )
            block(
                side * (face + panes.uniform(0, 1)),
                y + col * 27,
                z + row * 25 - 37.5,
                4,
                27,
                25,
                "Leadlight",
                c,
                0.4,
            )
            # One UV square per light lets dirt collect against its lead border.
            mesh = cuts.parts[-1].data
            for loop in mesh.loops:
                p = mesh.vertices[loop.vertex_index].co
                mesh.uv_layers.active.data[loop.index].uv = (
                    0.5 + (100 * p.y + y + col * 27) / 27,
                    0.5 + (100 * p.z - z - row * 25 + 37.5) / 25,
                )
    for dy in (-41, -14, 14, 41):
        block(side * (face + 4), y + dy, z, 5, 4, 105, "Iron")
    for dz in (-50, -25, 0, 25, 50):
        block(side * (face + 5), y, z + dz, 5, 86, 3, "Iron", bevel=0.5)
    block(side * (face + 2), y, z - 60, 35, 121, 11, rgb="edc795", bevel=2)
    block(side * (face + 2), y, z + 59, 26, 119, 9, rgb="b67e53")


def sheathing(width, depth, h, rise):
    # Close the underside of the single-sided shakes between bargeboards.
    for side in (-1, 1):
        for row in range(12):
            a, b = row / 12, (row + 1) / 12
            cuts.prism(
                0,
                depth * 2,
                [
                    (side * t * width, h + rise * (1 - t) - d)
                    for t, d in ((a, 6), (b, 6), (b, 14), (a, 14))
                ],
                "Timber",
                0.6,
                185,
            )
            tint("d1ac81", (1, 0, 0))


def weather_lime(sill, exposure):
    """Subdivide the street face only. Keep the bevels and interpolated plaster UVs."""
    mesh = cuts.parts[-1].data
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bm.normal_update()
    # Replace just the broad front triangles. Subdividing through the bevel
    # creates long thin triangles with nearly coincident UVs in Unreal.
    front = [f for f in bm.faces if f.normal.x > 0.999 and f.calc_area() > 1]
    uv = bm.loops.layers.uv.active
    paint = bm.verts.layers.color["Tint"]
    points = [v.co.copy() for face in front for v in face.verts]
    x = points[0].x
    loop = front[0].loops[0]
    offset = loop[uv].uv - Vector((loop.vert.co.y, loop.vert.co.z)) / 2.7
    base = tuple(loop.vert[paint])
    bmesh.ops.delete(bm, geom=front, context="FACES")
    low, high = min(p.z for p in points), max(p.z for p in points)
    extent = max(p.y for p in points)
    rain = Random(sill)
    # Concentrate runs at sill ends. The lower floor also catches drips
    # beneath the open shutters, but sits in the lee of the projecting loft.
    outlets = [-134, -14, 14, 134]
    if sill == 104:
        outlets.extend([-250, -170, 170, 250])
    tracks = [
        (y + rain.uniform(-5, 5), rain.uniform(4, 13), rain.uniform(12, 32))
        for y in outlets
    ]
    # Sample densely only where water reaches the wall. One row above
    # the sill fades back to dry lime, the rest of the wall stays plain.
    rows = [low, *(sill / 100 + i * 0.03 for i in range(-4, 4)), high]
    previous: list[bmesh.types.BMVert] = []
    for z in rows:
        row: list[bmesh.types.BMVert] = []
        for i in range(97):
            y = extent * (i / 48 - 1)
            v = bm.verts.new((x, y, z))
            drop = max(0, sill + 3 - 100 * z)
            stain = max(
                exp(-(((100 * y + centre) / width) ** 2) - drop / length)
                for centre, width, length in tracks
            )
            damp = exposure * stain * min(1, max(0, (sill + 8 - z * 100) / 5))
            r, g, b, a = base
            v[paint] = (r * (1 - damp), g * (1 - damp), b * (1 - damp * 1.15), a)
            if previous and i:
                face = bm.faces.new((previous[i - 1], previous[i], v, row[-1]))
                for loop in face.loops:
                    loop[uv].uv = (
                        offset + Vector((loop.vert.co.y, loop.vert.co.z)) / 2.7
                    )
            row.append(v)
        previous = row
    bmesh.ops.triangulate(bm, faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()


def cottage(name, h, rise, slate, shutter):
    tall = h > 400
    loft = name == "Manor"
    width = 333 if name == "Cottage" else 355
    if name in ("RidgeHall", "PottersHall"):
        # These two sites sit on stepped masonry behind the rocky banks.
        for tier in range(6):
            block(
                0,
                0,
                -62 - tier * 132,
                750 + tier * 30,
                656 + tier * 30,
                134,
                "Ashlar",
                bevel=5,
            )
    if loft:
        block(368, 0, 344, 42, 584, 178, "Lime", "f6dbb5")
        weather_lime(276, 1.0)
        for z in (252, 430):
            block(385, 0, z, 42, 614, 21)
        for y in (-281, -147, 0, 147, 281):
            block(393, y, 341, 21, 19, 174)
            shaft((356, y, 195), (401, y, 248), 10, bevel=1)
    block(0, 0, 35, 726, 616, 85, "Moss")
    if name == "HighCroft":
        # Course of dressed stone lifting the upper timbers clear of the wet bank.
        for side in (-1, 1):
            for k in range(-3, 4):
                block(359 * side, 88 * k, 91, 25, 86, 35, "Ashlar", bevel=2.2)
                block(104 * k, 307 * side, 91, 102, 26, 35, "Ashlar", bevel=2.2)
    block(0, 0, h / 2 + 40, 704, 598, h - 72, "Lime", "f8e1ba" if tall else "edcd95")
    if loft:
        weather_lime(104, 0.75)
    cuts.prism(0, 704, [(-300, h - 6), (300, h - 6), (0, h + rise)], "Lime", 1, 280)
    tint("e6ca9d")
    for s in (-1, 1):
        for x in (-350, -173, 0, 173, 350):
            block(x, s * 300, h / 2, 21, 22, h + 12)
        for z in [80, 246, h]:
            block(0, s * 301, z, 724, 21, 16)
            block(s * 352, 0, z, 21, 624, 16)
        for y in (-145, 145, 0):
            block(s * 353, y, h / 2 + 50, 18, 16, h - 100)
        for half in (-1, 1):
            shaft((s * 364, half * 278, h - 8), (s * 364, 0, h + rise - 14), 12)
            shaft((s * 361, half * 152, 97), (s * 361, half * 280, 239), 10)
            for x in (half * 88, half * 258):
                shaft((x - 60, s * 311, 256), (x + 60, s * 311, h - 10), 10)
        for y in range(-250, 251, 50):
            block(
                s * 355,
                y,
                h + (rise * (1 - abs(y) / 300)) / 2,
                15,
                9,
                rise * (1 - abs(y) / 300),
            )
        # Only shuttered or recessed leaded windows. No door frame, handle or entrance step.
        for z in [164, 336] if tall else [164]:
            for y in (-74, 74):
                face = 411 if loft and s == 1 and z > 200 else 370
                if name == "ShutterHouse" and y > 0:
                    for n in range(-2, 3):
                        block(s * 367, y + n * 21, z, 16, 20, 119, "Paint", shutter)
                    for dz in (-40, 40):
                        block(s * 378, y, z + dz, 9, 111, 10)
                    shaft(
                        (s * 380, y - 41, z - 39),
                        (s * 380, y + 41, z + 39),
                        6,
                        bevel=0.6,
                    )
                else:
                    leadlight(
                        s,
                        y,
                        z,
                        face,
                        (z == 164) == (y < 0)
                        if tall
                        else y * s < 0 and name != "HighCroft",
                    )
            for x in (-260, 90):
                block(x, s * 311, z, 103, 15, 119, "Iron")
                for i in range(-2, 3):
                    block(x + i * 19, s * 319, z, 18, 11, 110, "Paint", shutter)
                for dz in (-37, 37):
                    block(x, s * 326, z + dz, 95, 8, 9)
        flower_box(s * 380, 0, 91, s)
        for y in (-208, 208):
            for i in range(-2, 3):
                block(
                    s * 363,
                    y + i * 18,
                    164,
                    10,
                    17,
                    116,
                    "Timber",
                    shutter,
                )
            for dz in (-42, 42):
                block(s * 370, y, 164 + dz, 5, 90, 7, "Iron")
                for dy in (-35, 35):
                    shaft(
                        (s * 372, y + dy, 164 + dz),
                        (s * 375, y + dy, 164 + dz),
                        2,
                        "Bronze",
                        n=6,
                    )
        for x in (-350, -173, 0, 173, 350):
            block(x, s * 304, 45, 31, 32, 85, "Granite")
            shaft((x, s * 307, h - 64), (x, s * 350, h - 22), 8)
        # Carved sun over each gable.
        for r, offset, mat in (
            (40, 365, "Timber"),
            (32, 372, "Bronze"),
            (26, 376, "Iron"),
            (13, 381, "Bronze"),
        ):
            shaft((s * (offset - 8), 0, h + 78), (s * offset, 0, h + 78), r, mat, n=16)
        for i in range(8):
            a = tau * i / 8
            shaft(
                (s * 378, 12 * cos(a), h + 78 + 12 * sin(a)),
                (s * 378, 28 * cos(a), h + 78 + 28 * sin(a)),
                4,
                "Bronze",
                tip=1,
            )
    sheathing(width, 407, h - 15, rise + 33)
    roof(width, 407, h - 15, rise + 33, slate)
    top = h + rise + 88
    if name == "RidgeHall":
        for x in (-402, 402):
            shaft((x, 0, top - 88), (x, 0, top + 40), 23, "Timber", "be7745", 8, 5)
            shaft((x, 0, top - 39), (x, 0, top - 17), 31, "Bronze", n=8, tip=13)
    if name == "PottersHall":
        top += 148
        block(-166, 117, top - 205, 130, 80, 385, "Ashlar")
        for x in (-204, -128):
            for dz, r in ((0, 24), (63, 32)):
                shaft(
                    (x, 117, top + dz),
                    (x, 117, top + dz + 69 if not dz else top + dz + 16),
                    r,
                    "Slate",
                    "b15b36",
                    10,
                )
    elif name == "SmokeHouse":
        top += 106
        for row in range(12):
            block(
                -166,
                117,
                top - 20 - row * 25,
                91,
                80,
                24,
                "Slate",
                ("484340", "675b51", "968576")[min(row // 3, 2)],
                2,
            )
        for z in (top - 64, top - 101):
            block(-166, 117, z, 110, 99, 10, "Ashlar")
    else:
        block(-166, 117, top - 147, 86, 76, 274, "Ashlar")
    for z in (top - 25, top):
        block(-166, 117, z, 101, 91, 13, "Granite", bevel=2)
    finish_frontage(0)
    cuts.export(name)


def resume_grain(state, pairs):
    """Advance by the original UV pairs so extra cuts cannot retexture later exports."""
    cuts.rng.setstate(state)
    for _ in range(2 * pairs):
        cuts.rng.random()


def end_grain(sheet, end, centre, level, radius, side, phase):
    # Trace a single saw plane from pith to bark. Widen the drying split
    # towards the rim, sharing its edges with the growth rings.
    x = end + side * 0.24
    pith = (x, centre + 2.1 * cos(phase), level + 1.6 * sin(phase))
    heart = 0.43 + 0.14 * sin(phase)
    bands = (
        (0.07, "885730"),
        (heart * 0.7, "b57e51"),
        (heart * 0.76, "a97446"),
        (heart, "c58b56"),
        (0.61, "ce955d"),
        (0.72 + 0.07 * cos(phase), "d39f69"),
        (0.91, "ebbc83"),
    )

    def face(points, colour):
        sheet.face(points, colour, [(y / 25, z / 25) for _, y, z in points])

    previous: list[tuple[float, float, float]] = []
    previous_gap = 0.0
    for size, pigment in bands:
        ring = []
        gap = max(0, size - 0.36) * 0.065
        for i in range(17):
            angle = phase * 2.7 + side * (gap + (tau - 2 * gap) * i / 16)
            ripple = 0.054 * sin(3 * angle + phase) + 0.032 * cos(5 * angle)
            t = size * (1 + ripple * (1 - size))
            y = pith[1] + t * (centre + radius * cos(angle) - pith[1])
            z = pith[2] + t * (level + radius * sin(angle) - pith[2])
            ring.append((x, y, z))
        for i in range(16):
            if previous:
                face([previous[i], ring[i], ring[i + 1], previous[i + 1]], pigment)
            else:
                face([pith, ring[i], ring[i + 1]], pigment)
        if gap:
            split = [previous[-1], ring[-1], ring[0]]
            if previous_gap:
                split.append(previous[0])
            face(split, "542e1f")
        previous_gap = gap
        previous = ring


def wagon(barrels):
    grain = cuts.rng.getstate()
    # The same hewn shaft runs from a narrow rounded grip to a flat bed
    # bearing. Keep its underside on the axle crown at the centre.
    rails = ((73, 17, "aa7953"), (93, 14, "bf9165"), (112, 16, "d3ad80"))
    for y in (-62, 62):
        wheel(0, y, 45, 43)
        side = y / 62
        sections = (
            (-180, 35, 3.2, 3.2, 1.9),
            (-177, 35, 3.5, 3.5, 2),
            (-174, 35.3, 2.6, 2.6, 1.5),
            (-152, 38, 2.8, 2.8, 1.6),
            (-144, 39.5, 4, 4, 1.6),
            (-84, 53, 5, 4.5, 1),
            (-65, 53, 5, 4.5, 1),
            (0, 54.25, 5, 3.25, 1),
            (81, 53, 5, 4.5, 1),
        )
        points: list[tuple[float, float, float]] = []
        for x, z, w, h, chamfer in sections:
            u_edge, v_edge = w - chamfer, h - chamfer
            for dy, dz in (
                (w, v_edge),
                (u_edge, h),
                (-u_edge, h),
                (-w, v_edge),
                (-w, -v_edge),
                (-u_edge, -h),
                (u_edge, -h),
                (w, -v_edge),
            ):
                points.append((x, side * 38 + dy, z + dz))
        faces = [list(range(8)), list(range(len(points) - 8, len(points)))]
        for start in range(0, len(points) - 8, 8):
            for i in range(8):
                j, k = start + i, start + (i + 1) % 8
                faces.append([j, k, k + 8, j + 8])
        cuts.solid(points, faces, "Timber", 0, 185)
        tint("ad7849", (1, 0, 0))
        for z, height, tone in rails:
            block(0, 45 * side, z, 166, 6, height, rgb=tone)
        for x in (-72, 72):
            block(x, 51 * side, 92, 10, 7, 81, rgb="996644", bevel=1.5)
    for i in range(-3, 4):
        block(0, 13 * i, 61, 155, 12.6, 7)
    for x in (-76, 76):
        for z, height, tone in rails:
            block(x, 0, z, 7, 85, height, rgb=tone)
    shaft((0, -70, 45), (0, 70, 45), 7, "Iron", n=10)
    if barrels:
        wagon_cask(-39, 0, 64, 31, 86)
        wagon_cask(32, 0, 64, 34, 99)
    else:
        # Alternate full courses with logs nested in the hollows. Stagger
        # both saw cuts inside the end boards, especially across the crown.
        load_grain = cuts.rng.getstate()
        ends = Sheet("Paint")
        bark = ("87573c", "ad7853", "795b45", "bd9163", "896348")
        for row, level in enumerate((74.7, 92.3, 109.9, 128.1)):
            for index in range(4 - row % 2):
                centre = (2 * index - 3 + row % 2) * 10.3
                radius = 10.35
                left = -70 + (index * 5 + row) % 8
                right = 70 - (index * 7 + row) % 9
                if row == 3:
                    left, right, radius = (
                        (-60, 71, 11),
                        (-71, 65, 10.9),
                        (-66, 57, 11),
                    )[index]
                tone = bark[(row + 2 * index) % len(bark)]
                shaft(
                    (left, centre, level),
                    (right, centre, level),
                    radius,
                    "Bark",
                    tone,
                    16,
                )
                for side, end in ((-1, left), (1, right)):
                    phase = row * 1.37 + index * 2.04 + side
                    end_grain(ends, end, centre, level, radius, side, phase)
                # Reserve the old cut cylinders' UV draws for bark and cordage.
                for _ in range(16 if row == 3 else 4):
                    cuts.rng.random()
        ends.build()

        # Sweep double rope over the crown and down the tangents into
        # iron sockets bolted to each cap. Twist the three ridges together.
        path = [(0, 140.6), (20.6, 140.6), (23.2, 140.3), (26, 139.4), (46, 129.5)]
        path = [(-centre, level) for centre, level in reversed(path[1:])] + path
        for x in (-41, 38):
            for side in (-1, 1):
                block(x, 45 * side, 124.6, 15, 7.5, 1.6, "Iron", bevel=0.5)
                for delta in (-5.7, 5.7):
                    shaft(
                        (x + delta, 45 * side, 125),
                        (x + delta, 45 * side, 126.2),
                        1.1,
                        "Bronze",
                        n=8,
                    )
                block(x, 45 * side, 127.8, 9.8, 6, 5.7, "Iron", bevel=0.9)
            for dx in (-1.75, 1.75):
                points = []
                distance = 0.0
                for (a, b), (c, d) in zip(path, path[1:], strict=False):
                    length = ((c - a) ** 2 + (d - b) ** 2) ** 0.5
                    steps = round(length / 1.5)
                    for k in range(steps + int(c == 46)):
                        t = k / steps
                        for j in range(12):
                            angle = tau * (j / 12 + (distance + length * t) / 18)
                            r = 1.37 if j % 4 == 0 else 1.83
                            h = r * sin(angle) / length
                            points.append(
                                (
                                    x + dx + r * cos(angle),
                                    a + t * (c - a) - h * (d - b),
                                    b + t * (d - b) + h * (c - a),
                                )
                            )
                    distance += length
                faces = [list(range(12)), list(range(len(points) - 12, len(points)))]
                for start in range(0, len(points) - 12, 12):
                    for i in range(12):
                        p, q = start + i, start + (i + 1) % 12
                        faces.append([p, q, q + 12, p + 12])
                cuts.solid(points, faces, "Timber", 0, 185)
                tint("ffe1a3" if dx > 0 else "e4b979", (0, 1, 0))
        resume_grain(load_grain, LOG_LOAD_UV_PAIRS)
    # Add the brackets after the load to preserve the original grain sequence.
    for side in (-1, 1):
        block(72 * side, 0, 52.8, 11, 108, 10, rgb="895835")
        block(0, 45 * side, 121.8, 167, 8, 4.5, rgb="ddba8a")
        shaft(
            (-149, 38 * side, 38.6),
            (-144, 38 * side, 39.6),
            4.7,
            "Iron",
            n=8,
            tip=5.2,
            bevel=0.4,
        )
        block(-86, 38 * side, 52.7, 6, 11, 10.4, "Iron", bevel=0.8)
        for sign in (-1, 1):
            x = sign * 72
            brace_y = side * 50.5
            shaft(
                (sign * 26, brace_y, 73),
                (sign * 62, brace_y, 112),
                4.2,
                rgb="a77449",
                bevel=0.7,
            )
            for px, z in ((29, 76), (59, 109)):
                shaft(
                    (sign * px, brace_y, z),
                    (sign * px, side * 54.6, z),
                    1.7,
                    "Iron",
                    n=8,
                    bevel=0.4,
                )
            block(x, side * 55, 89, 7, 2, 73, "Iron", bevel=0.6)
            block(x, side * 51, 125, 11, 8.2, 4, "Iron", bevel=0.6)
            for z in (55, 73, 93, 112):
                shaft(
                    (x, side * 55, z),
                    (x, side * 57.5, z),
                    2.2,
                    "Bronze",
                    "daae71",
                    n=8,
                    bevel=0.6,
                )
            for z in (73, 112):
                block(sign * 80, side * 35, z, 2, 15, 6, "Iron", bevel=0.5)
                shaft(
                    (sign * 80, side * 31, z),
                    (sign * 82, side * 31, z),
                    1.7,
                    "Bronze",
                    "daae71",
                    n=8,
                    bevel=0.4,
                )
    finish_frontage(0)
    cuts.export("Wagon" if barrels else "LogCart")
    resume_grain(grain, CASK_WAGON_UV_PAIRS if barrels else LOG_WAGON_UV_PAIRS)


def bench():
    grain = cuts.rng.getstate()
    # Two broad flitches, square on the seam and pared at the outside corners.
    boards = []
    for side, left, right, wood in (
        (-1, -90.5, 89, "d7a673"),
        (1, -89, 90.5, "c99868"),
    ):
        outline = [
            (left, 0.45),
            (right, 0.45),
            (right, 18),
            (right - 6, 23.5),
            (left + 4, 23.5),
            (left, 20),
        ]
        cuts.loft(
            [[(x, side * y, z) for x, y in outline] for z in (46, 54)],
            "Timber",
            1.3,
            185,
        )
        tint(wood, (1, 0, 0))
        boards.append(cuts.parts[-1].data)

    # A through stretcher locks the two trestles above the arched cut-outs.
    block(0, 0, 25, 125, 11, 11, rgb="ae784b")
    for side in (-1, 1):
        x = side * 68
        profile = [
            (21, 8),
            (16, 32),
            (20, 39),
            (-20, 39),
            (-16, 32),
            (-21, 8),
            (-10, 8),
            (-7, 15),
            (-3, 18),
            (3, 18),
            (7, 15),
            (10, 8),
        ]
        cuts.prism(x, 12, profile, "Timber", 1, 185)
        tint("c68e5b", (0, 0, 1))
        block(x, 0, 42.5, 17, 46, 7, rgb="986441")
        block(side * 78, 0, 25, 10, 8, 7, rgb="c79864", bevel=0.7)
        shaft((side * 76, 0, 17), (side * 76.8, 0, 33), 1.9, tip=3, bevel=0.35)

        # Housed knee cut flush to the trestle and the underside of the seat.
        knee = [(62, 30), (62, 38), (53, 46), (30, 46), (48, 39)]
        cuts.loft(
            [[(side * u, y, z) for u, z in knee] for y in (-5, 5)],
            "Timber",
            0.8,
            185,
        )
        tint("bd8552", (-0.8 * side, 0, 0.6))
        for s in (-1, 1):
            block(x, s * 15, 2.5, 22, 18, 12, "Slate", "a8a18c", 2)
            shaft(
                (x, s * 12, 53), (x, s * 12, 54.4), 2, "Iron", n=8, tip=1.5, bevel=0.2
            )
    finish_frontage(0)
    # The wood scan includes lines of bolt heads. Between those lines
    # two clear strips keep the actual seat pins distinct.
    for mesh, start in zip(boards, (0.238, 0.534), strict=True):
        for face in mesh.polygons:
            if face.normal.z > 0.99:
                for i in face.loop_indices:
                    y = mesh.vertices[mesh.loops[i].vertex_index].co.y
                    mesh.uv_layers.active.data[i].uv.x = start + abs(y) * 0.095
    cuts.export("Bench")
    resume_grain(grain, BENCH_UV_PAIRS)


def harvest(x, y, z, radius, height, rgb, bulb=False):
    """Round shoulders and a pinched neck. Preserve one UV draw per piece."""
    rings = [
        (0, 0.38),
        (0.24, 0.87),
        (0.55, 1),
        (0.82, 0.82),
        (0.96, 0.36),
        (0.88, 0.09),
    ]
    if bulb:
        rings = [
            (0, 0.18),
            (0.18, 0.8),
            (0.39, 1),
            (0.6, 0.85),
            (0.82, 0.31),
            (1, 0.15),
        ]
    points = []
    for h, r in rings:
        for i in range(10):
            angle = i * tau / 10
            size = radius * r * (1 + 0.045 * (-1) ** i)
            points.append(
                (x + size * cos(angle) + h, y + size * sin(angle), z + h * height)
            )
    faces = [list(range(10)), list(range(50, 60))]
    for a in range(50):
        b = a + 1 if a % 10 != 9 else a - 9
        faces.append([a, b, b + 10, a + 10])
    cuts.solid(points, faces, "Paint", 0)
    tint(rgb)
    mesh = cuts.parts[-1].data
    for vertex, paint in zip(
        mesh.vertices, mesh.color_attributes["Tint"].data, strict=True
    ):
        h = (vertex.co.z * 100 - z) / height
        paint.color_srgb = colour(rgb, 0.38 + 0.62 * h + vertex.normal.x * 0.12)
    for face in mesh.polygons:
        face.use_smooth = True


def market_stock(greengrocer):
    greens = ("729337", "8ca53e", "556623", "adb247")
    reds = ("97261a", "b83c1f", "c55524", "862018")
    gold = ("bf8027", "bd9930", "d4a643")
    # Six bins with different fill levels. Each upper fruit rests between four below.
    for index, count in enumerate((6, 0, 4, 3, 5, 0)):
        x, spacing, radius = (-28, 16, 8.4) if index < 3 else (24, 10, 6.5)
        y = 82 * (index % 3 - 1) - 27
        palette = gold if index in (2, 4) else greens if greengrocer else reds
        for i in range(12 + count):
            upper = i >= 12
            row, col = divmod(i - 12 if upper else i, 2 if upper else 3)
            # Preserve the village scatter stream's two draws per fruit.
            dx, dy = u(-1, 1), u(-1, 1)
            harvest(
                x + spacing * (col + (0.5 if upper else 0)) + dx,
                y + row * 18 + (9 if upper else 0) + dy,
                104 if upper else 94.5,
                radius + dx * 0.55,
                17 + dy * 2,
                palette[int((dx + 1) * 1.9) % len(palette)],
                index in (1, 5),
            )


def canvas(awning, greengrocer):
    # Cut the cloth to the side spars, with loose folds between the two ends.
    def point(t, k, drop=0):
        y = -143 + t * 26
        sag = sin(tau * t / 22)
        fold = sin(tau * t + 0.35 * k)
        x = -105 + 28 * k + drop * 0.14 * fold
        z = 225 + 10 * k - sag * (11 + 13 * sin(k * tau / 14) + 3 * fold)
        return x, y, z - drop

    for i in range(11):
        c = "c4a46d" if i % 2 else ("16585c" if greengrocer else "892721")
        for j in range(4):
            a = i + j / 4
            b = a + 0.25
            shades = [colour(c, 0.81 + 0.14 * cos(tau * t)) for t in (a, b, b, a)]
            for k in range(7):
                awning.face(
                    [point(a, k), point(b, k), point(b, k + 1), point(a, k + 1)], shades
                )

            def hem(t):
                return point(
                    t, 0, 13 + (11 if greengrocer else 6) * sin(tau * (t - i) / 2)
                )

            awning.face(
                [point(a, 0), point(b, 0), hem(b), hem(a)],
                shades,
                [(0, 0), (1, 0), (1, 1), (0, 1)],
            )


def lantern_panes(x, y, sides):
    # Keep the flat panes inside the guards. A narrow hot wick fades into
    # broader amber light, with dark margins behind the frame and lips.
    divisions = 6
    corners = [
        Vector((cos(a), sin(a)))
        for a in (tau / 4 + tau * (i + 0.5) / sides for i in range(sides))
    ]
    rings = []
    light = []
    for h in range(0, 21, 2):
        radius = 6 + h / 8
        ring = []
        for i, corner in enumerate(corners):
            for j in range(divisions):
                t = j / divisions
                dx, dy = corner.lerp(corners[(i + 1) % sides], t)
                ring.append((x + radius * dx, y + radius * dy, 155 + h))
                across = sin(tau * t / 2)
                halo = across * exp(-(((h - 10) / 6) ** 2))
                wick = across**5 * exp(-(((h - 10) / 3.5) ** 2))
                light.append(
                    (
                        0.1 + 0.6 * halo + 0.3 * wick,
                        0.1 + 0.4 * halo + 0.5 * wick,
                        0.1 + 0.2 * halo + 0.7 * wick,
                        1,
                    )
                )
        rings.append(ring)
    cuts.loft(rings, "LanternPane")
    mesh = cuts.parts[-1].data
    mesh.uv_layers.active.name = "UVMap"
    paint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for sample, rgb in zip(paint.data, light, strict=True):
        sample.color = rgb


def stall(greengrocer):
    grain = cuts.rng.getstate()
    awning = Sheet("Paint")

    def timber(profile, width, point, axis, tone):
        # Extrude the sawn outline, keeping grain parallel to the long edge.
        n = len(profile)
        ends = [list(range(n)), list(range(n, 2 * n))]
        sides = [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)]
        points = [point(u, z, t) for t in (-width / 2, width / 2) for u, z in profile]
        cuts.solid(points, ends + sides, "Timber", 0.8, 185)
        tint(tone, tuple(Vector(axis).normalized()))

    # The canopy sags lowest at mid-span. Raise the ends of the lintel
    # to carry the two lamp eyes without breaking through the cloth.
    crown = [(0, 216), (48, 216), (88, 220), (112, 228), (122, 228)]
    lintel = [(-y, z) for y, z in reversed(crown[1:])] + crown
    timber(
        lintel + [(y, z - 11) for y, z in reversed(lintel)],
        16,
        lambda y, z, t: (-65 + t, y, z),
        (0, 1, 0),
        "a16b42",
    )
    block(63, 0, 251, 12, 244, 12, rgb="945c3b")
    for s in (-1, 1):
        y = s * 128
        for i, tone in enumerate(("825338", "ad7953", "bc8858", "aa734c", "c39265")):
            block(0, y, 8 + i * 17.6, 117, 8, 17.3, rgb=tone)
        block(0, y, 90, 117, 12, 7, rgb="875538")
        for x, top in ((-64, 225), (64, 271)):
            block(x, y, (top + 7) / 2, 13, 13, top - 7, rgb="b58056", bevel=1.6)
            block(x, y, 4, 15, 15, 10, rgb="73472e")
            block(x, y, 10, 14, 14, 4, "Iron", bevel=0.5)
            for z in (89, top - 10):
                shaft(
                    (x, y + s * 5, z),
                    (x, y + s * 8, z),
                    1.9,
                    rgb="e1b581",
                    n=8,
                    bevel=0.3,
                )

        def side(x, z, t, centre=y):
            return x, centre + t, z

        # Plumb ends and a clipped nose on each rafter. Both knee heads
        # are cut to the underside at the same 10 in 28 rise as the canvas.
        def seat(x):
            return 209 + (x + 102) * 10 / 28

        timber(
            [
                (-102, 224),
                (-49, seat(-49) + 13.5),
                (35, seat(35) + 13.5),
                (84, seat(84) + 15),
                (84, seat(84) + 5),
                (79, seat(79)),
                (-96, seat(-96)),
                (-102, 215),
            ],
            13,
            side,
            (28, 0, 10),
            "92603e",
        )
        for sign, heel in ((-1, 163), (1, 190)):
            post, inner, outer = sign * 58, sign * 7, sign * 26
            timber(
                [
                    (post, heel),
                    (sign * 48, heel + 17),
                    (sign * 24, seat(inner) - 11),
                    (inner, seat(inner) + 0.5),
                    (outer, seat(outer) + 0.5),
                    (post, heel + 24),
                ],
                10,
                side,
                (inner - post, 0, seat(inner) - heel),
                "ca9662",
            )

        # Set the knee behind the chain, with a broad bearing under the lintel.
        timber(
            [(122, 169), (111, 185), (97, 196), (73, 208), (94, 211.5), (122, 194)],
            8,
            lambda distance, z, t, sign=s: (-62 + t, sign * distance, z),
            (0, s, 0.8),
            "d29b64",
        )
    resume_grain(grain, STALL_FRAME_UV_PAIRS)
    counter_grain = cuts.rng.getstate()
    # Cross boards bear on both rails. Keep the original stock plane at 94.5.
    for x in (-61, 55):
        block(x, 0, 82, 10, 244, 11, rgb="906446")
    for i in range(15):
        block(
            0,
            16.2 * (i - 7),
            91,
            145,
            16.1,
            7,
            rgb=("dbb480", "cfa473", "c69c6c", "d5a978")[i % 4],
            bevel=0.35,
        )
    for end in (-123.5, 123.5):
        block(0, end, 91, 114, 4, 7, rgb="986337", bevel=0.35)
    # The taller spine separates the two rows. Stop each partition inside
    # the face boards so there are no projecting ends on the serving ledge.
    for x, height in ((-40, 9), (15, 13), (55, 11)):
        block(x, 0, 94.5 + height / 2, 3.6, 248, height, rgb="ac794c", bevel=0.42)
        for y in (-82, 0, 82):
            block(x, y, 95.25 + height, 4.8, 81.7, 1.6, rgb="e0b278", bevel=0.35)
    for y in (-123, -41, 41, 123):
        for centre, span in ((-12.5, 51.6), (35, 36.6)):
            block(centre, y, 100, span, 3.2, 11, rgb="d2a16b", bevel=0.38)
        # Dark straps bind the cap ends over the four divider joints.
        for x, height in ((-40, 9), (55, 11)):
            edge = x + (-1 if x < 0 else 1) * 2
            block(edge, y, 95.5 + height / 2, 1, 4.6, height + 1, "Iron", "8c7660", 0.2)
            block(x, y, 96.2 + height, 5.2, 4.6, 0.7, "Iron", "98826b", 0.18)
            shaft(
                (edge, y, 95 + height / 2),
                (2 * edge - x, y, 95 + height / 2),
                1.2,
                "Iron",
                "cca16d",
                8,
                tip=0.78,
            )
    resume_grain(counter_grain, COUNTER_UV_PAIRS)
    market_stock(greengrocer)
    canvas(awning, greengrocer)
    lamp_grain = cuts.rng.getstate()
    for y in (-108, 108):
        # Socket under the header. Each outer eye is forged into its fitting.
        x = -68
        shaft((x, y, 214), (x, y, 219), 3, "Iron", n=8, tip=5, bevel=0.35)
        shaft((x, y, 213), (x, y, 215), 3.6, "Bronze", n=8, bevel=0.25)
        # Three interlocked ovals. The 2 cm wire closes the gap between
        # crowns. Turn the middle link across the eyes.
        for link, z in enumerate((210, 201, 192)):
            yaw = (0.32 if y > 0 else -0.46) + link * tau / 4
            across = Vector((sin(yaw), cos(yaw), 0))
            normal = Vector((cos(yaw), -sin(yaw), 0))
            points = []
            faces = []
            for i in range(16):
                a = tau * i / 16
                centre = Vector((x, y, z + 5.5 * sin(a))) + across * (3.4 * cos(a))
                radial = (
                    across * (5.5 * cos(a)) + Vector((0, 0, 3.4 * sin(a)))
                ).normalized()
                for j in range(8):
                    b = tau * j / 8
                    points.append(centre + radial * cos(b) + normal * sin(b))
                    p, q = i * 8 + j, i * 8 + (j + 1) % 8
                    faces.append((p, q, (q + 8) % 128, (p + 8) % 128))
            cuts.solid(points, faces, "Iron", 0, 180)
            tint("aca69b")

        # Pressed hood, rolled lips and a stepped oil reservoir. Narrower
        # panes leave daylight between the iron guards and the luminous core.
        sides = 6 if greengrocer else 8
        shaft((x, y, 182), (x, y, 188), 3, "Iron", n=8, bevel=0.4)
        shaft((x, y, 182), (x, y, 184), 4.5, "Bronze", n=8, bevel=0.25)
        shaft((x, y, 175), (x, y, 183), 13, "Bronze", n=sides, tip=4, bevel=0.4)
        shaft((x, y, 174), (x, y, 176), 13.5, "Iron", n=sides, bevel=0.35)
        lantern_panes(x, y, sides)
        shaft((x, y, 150), (x, y, 155), 5, "Bronze", n=sides, tip=10, bevel=0.4)
        shaft((x, y, 154), (x, y, 156), 10.5, "Iron", n=sides, bevel=0.35)
        shaft((x, y, 158), (x, y, 159), 8.5, "Bronze", n=sides, bevel=0.16)
        for i in range(sides):
            angle = tau / 4 + tau * (i + 0.5) / sides
            dx, dy = cos(angle), sin(angle)
            foot = (x + 8 * dx, y + 8 * dy, 155)
            shoulder = (x + 10.5 * dx, y + 10.5 * dy, 175)
            shaft(foot, shoulder, 0.95, "Iron", n=6)
    resume_grain(lamp_grain, STALL_LAMP_UV_PAIRS)
    panel_grain = cuts.rng.getstate()
    # One framed panel per bay. Seat the painted boss on the middle plank.
    for y in (-82, 0, 82):
        for i in range(-2, 3):
            block(
                -65,
                y + i * 15,
                45,
                6,
                14.8,
                62,
                rgb=("ac774c", "bd895b", "98663f")[abs(i)],
                bevel=0.6,
            )
        for z in (10, 80):
            block(-68, y, z, 11, 75.5, 11, rgb="90482c", bevel=0.8)
        for z in (17, 73):
            block(-69, y, z, 5, 75, 3.4, rgb="d5995e", bevel=0.6)
        cuts.lozenge(-69, y, 45, 16, 24, 3, "Timber")
        tint("794426", (0, 0, 1))
        cuts.lozenge(-71, y, 45, 13, 21, 2, "Paint")
        tint("36716b" if greengrocer else "a13629")
        cuts.lozenge(-72, y, 45, 6, 11, 2, "Paint")
        tint("ecbd68")
    for y in (-123, -41, 41, 123):
        block(-68, y, 45, 12, 7, 85, rgb="9f6c45", bevel=0.8)
        for z in (10, 80):
            shaft((-73, y, z), (-74.6, y, z), 1.8, "Timber", "dcad75", 8, tip=1.45)
    resume_grain(panel_grain, STALL_PANEL_UV_PAIRS)
    awning.build()
    if greengrocer:
        strings = [
            (-74, 7, "842f40"),
            (-42, 4, "aa4851"),
            (23, 8, "a16a23"),
            (68, 5, "bf8831"),
        ]
        for y, count, rgb in strings:
            start = 200 - count * 8
            shaft((-66, y, 227), (-66, y, start + 5), 1, "Timber", "dfc592", 6)
            for layer in range(count):
                angle = layer * 2.47 + y
                harvest(
                    -66 + 6 * cos(angle),
                    y + 6 * sin(angle),
                    start + 8 * layer,
                    6.5 + sin(angle),
                    15 + 2 * cos(angle),
                    rgb,
                    True,
                )
    finish_frontage(0)
    cuts.export("Greengrocer" if greengrocer else "Stall")
    resume_grain(grain, GREENS_STALL_UV_PAIRS if greengrocer else WARES_STALL_UV_PAIRS)


def well_masonry():
    # Leave the village palette stream at the original 18 x 4 draws.
    shades = [rng.choice((0, 1, 2)) for _ in range(72)]
    dressing = Random(272)
    vary = dressing.uniform

    def wedge(a, b, inner, outer, low, high, bevel, rgb):
        cuts.solid(
            [
                (r * cos(t), r * sin(t), h)
                for h in (low, high)
                for t, r in ((a, inner), (b, inner), (b, outer), (a, outer))
            ],
            [
                (0, 1, 2, 3),
                (4, 5, 6, 7),
                (0, 4, 5, 1),
                (1, 5, 6, 2),
                (2, 6, 7, 3),
                (3, 7, 4, 0),
            ],
            "Slate",
            bevel,
            98,
        )
        tint(rgb)

    # Centre a broad cap between the posts on each approach. Adjacent
    # stones share the same splay even where their widths differ.
    for course, (bed, crown) in enumerate(
        ((0, 19.8), (20, 40.8), (41, 58.8), (59, 80))
    ):
        coping = course == 3
        count = 12 if coping else 16
        pitch = tau / count
        joints = [
            (i - 0.5 * (course % 2) + vary(-0.075, 0.075)) * pitch for i in range(count)
        ]
        joints.append(joints[0] + tau)
        palette = (
            ("f8e8ca", "e0dad0", "ede2c1") if coping else ("aca89a", "d9c7ac", "b6c0c2")
        )
        for i, a in enumerate(joints[:-1]):
            b = joints[i + 1]
            radius = 89 if coping else (82 if course == 0 else 81)
            wedge(
                a + 0.0015,
                b - 0.0015,
                60 / cos((b - a) / 2),
                radius - vary(0, 0.8 if coping else 1.6),
                bed,
                crown - vary(0, 0.7 if coping else 0.25),
                vary(0.95, 1.55) if coping else vary(0.65, 1.1),
                palette[shades[course * 16 + i]],
            )

    # Recess the mortar behind both faces and below the cap joints.
    for i in range(36):
        a, b = i * tau / 36, (i + 1) * tau / 36
        wedge(a, b, 65, 76, 1, 59.5, 0, "71695b")
        wedge(a, b, 65, 83, 59.5, 77, 0, "827767")


def well():
    grain = cuts.rng.getstate()
    well_masonry()
    resume_grain(grain, WELL_MASONRY_UV_PAIRS)
    shaft((0, 0, 16), (0, 0, 35), 68, "Iron", n=24)
    windlass_grain = cuts.rng.getstate()
    for side in (-1, 1):
        y = side * 91
        # A through tie under both roof slopes, with knees pegged to the post.
        block(0, y, 133, 18, 17, 266, rgb="dbb686", bevel=1.4)
        block(0, y, 211, 156, 15, 12, rgb="ce9964")
        block(0, y, 11, 21, 20, 22, "Slate", "95897a", 1.8)
        for z, height in ((23, 6), (84, 7), (134, 6), (200, 5)):
            block(0, y, z, 20, 19, height, "Iron", bevel=0.45)
            shaft((-11, y, z), (11, y, z), 2, "Bronze", n=8, bevel=0.25)
        for sign in (-1, 1):
            shaft((sign * 5, y, 179), (sign * 54, y, 208), 8, rgb="e3b783", bevel=0.75)
            x = sign * 51
            shaft((x, y - 8, 209), (x, y + 8, 209), 2.1, rgb="845333", n=8)
        # A split hardwood bearing block carries the narrow iron journal.
        for z, height in ((148, 24), (167, 14)):
            block(0, y, z, 32, 21, height, rgb="e6af71", bevel=1.2)
        for x in (-12, 12):
            shaft((x, y, 136), (x, y, 176), 1.7, "Iron", n=8)
            shaft((x, y, 174), (x, y, 177), 2.7, "Bronze", n=6, bevel=0.3)
        for face in (-1, 1):
            edge = y + face * 10
            shaft(
                (0, edge, 160), (0, edge + face * 3, 160), 11, "Bronze", n=16, bevel=0.5
            )
        shaft((0, side * 67, 160), (0, side * 76, 160), 10, "Iron", n=16, bevel=0.5)
        shaft((0, side * 74, 160), (0, side * 79, 160), 8, "Bronze", n=16, bevel=0.4)

    shaft((0, -133, 160), (0, 114, 160), 6, "Iron", n=12, bevel=0.6)
    shaft((0, 106, 160), (0, 112, 160), 9, "Bronze", n=12, bevel=0.6)
    shaft((0, -70, 160), (0, 70, 160), 9.5, rgb="d29960", n=16, bevel=0.6)

    shaft((0, -4, 160), (0, 28, 160), 10.4, rgb="c68d5c", n=16)

    # Paired cheeks with flared hubs and iron tyres contain the winding.
    def on_axis(offset):
        return (0, 12 + offset, 160)

    for side in (-1, 1):
        shaft(on_axis(side * 15), on_axis(side * 22), 17, rgb="ebc589", n=16, bevel=1)
        shaft(on_axis(side * 17), on_axis(side * 20), 17.6, "Iron", n=16, bevel=0.3)
        shaft(
            on_axis(side * 21),
            on_axis(side * 30),
            14,
            rgb="af734c",
            n=12,
            tip=10,
            bevel=0.5,
        )
        shaft(on_axis(side * 28), on_axis(side * 32), 11, "Bronze", n=12, bevel=0.4)

    # Start at the moving line's exact pivot. Wind upwards around the far side.
    rings = []
    for i in range(7 * 24 + 1):
        angle = tau * i / 24
        rings.append(
            [
                (-r * cos(angle), i / 6 + 2 * sin(a), 160 + r * sin(angle))
                for j in range(10)
                for a in [tau * j / 10]
                for r in [12 + 2 * cos(a)]
            ]
        )
    rings.insert(0, [(x, y, 158) for x, y, _ in rings[0]])
    cuts.loft(rings, "Timber", 0, 185)
    tint("efc377")
    resume_grain(windlass_grain, WINDLASS_TO_WATER_UV_PAIRS)
    shaft((0, 0, 35), (0, 0, 36), 61, "Paint", "264d55", 24)

    # Keyed crank and a free wooden grip between two stops.
    shaft((0, -106, 160), (0, -126, 160), 8, rgb="deb17a", n=10, bevel=0.6)
    shaft((0, -129, 160), (24, -129, 134), 8, rgb="e3b171", tip=6, bevel=0.8)
    shaft((0, -124, 160), (0, -134, 160), 10, "Bronze", n=12, bevel=0.6)
    shaft((0, -134, 160), (0, -136, 160), 5, "Iron", bevel=0.4)
    shaft((24, -124, 134), (24, -153, 134), 3, "Iron", n=10)
    for stop in (-131, -151):
        shaft((24, stop, 134), (24, stop - 3, 134), 5.6, "Bronze", n=12, bevel=0.45)
    shaft((24, -134, 134), (24, -151, 134), 4.6, rgb="f2cc89", n=12, bevel=0.8)
    resume_grain(windlass_grain, WINDLASS_TO_ROOF_UV_PAIRS)
    # Across the spindle the roof slopes towards the path.
    before = len(cuts.parts)
    sheathing(111, 128, 206, 73)
    roof(111, 128, 206, 73, "679397")
    for obj in cuts.parts[before:]:
        obj.rotation_euler.z = tau / 4
    cuts.export("Well")
    resume_grain(grain, WELL_UV_PAIRS)
    # Pivot at the point where the line leaves the spindle (-12, 0, 158).
    cask(0, 0, -89, 22, 39, water=True)
    shaft((0, 0, -34), (0, 0, 0), 2, "Timber", "efc377", 8)
    # Raised stave ends contain the water. Leave the shared smithy cask untouched.
    offsets = cuts.rng.getstate()
    for i in range(16):
        a = (i + 0.5) * tau / 16
        b = a + tau / 16 - 0.006
        top = -45 + 0.25 * sin(i * 2.7)
        cuts.solid(
            [
                (r * cos(t), r * sin(t), z)
                for z in (-51, top)
                for t, r in ((a, 16.4), (b, 16.4), (b, 18.9), (a, 18.9))
            ],
            [
                (0, 1, 2, 3),
                (4, 5, 6, 7),
                (0, 1, 5, 4),
                (1, 2, 6, 5),
                (2, 3, 7, 6),
                (3, 0, 4, 7),
            ],
            "Timber",
            0.13,
            185,
        )
        tint(("a07950", "c19861", "926238")[i % 3])
    for side in (-1, 1):
        shaft((0, side * 17, -52), (0, side * 21, -52), 2.6, "Bronze", n=10)
    for height in (-31, -28, -25):
        shaft((0, 0, height), (0, 0, height + 2.9), 3.3, "Timber", "bd965f", 10)
    cuts.rng.setstate(offsets)
    cuts.export("WellBucket")
