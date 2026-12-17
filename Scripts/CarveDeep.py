"""Original non-blocking details for the adventure. Same world cm and cuts as the rooms."""

from math import cos, pi, sin, tau
from pathlib import Path
import random
import sys
from types import SimpleNamespace

from mathutils import Vector
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the local kit on its module path.
import VaultCuts as cut  # noqa: E402
from VaultCuts import box, export, prism, solid  # noqa: E402
from Humans.textures import save, wrapped_noise  # noqa: E402

cut.out = Path(sys.argv[-1])
rng = random.Random(131)


def sweep(rows, finish="Oak", sides=9):
    """Follow the centre line of a branch, rope or bent iron, tapering at the knots."""
    axis = Vector((1, 0, 0))
    points = [Vector(row[:3]) for row in rows]
    verts = []
    for i, p in enumerate(points):
        tangent = (
            points[min(i + 1, len(points) - 1)] - points[max(0, i - 1)]
        ).normalized()
        if abs(tangent.dot(axis)) > 0.98:
            axis = Vector((0, 1, 0))
        cross = tangent.cross(axis).normalized()
        axis = cross.cross(tangent)
        for j in range(sides):
            t = tau * j / sides
            verts.append(tuple(p + rows[i][3] * (axis * cos(t) + cross * sin(t))))
    length = len(verts)
    faces = [list(range(sides)), list(range(length - sides, length))]
    for i in range(length - sides):
        j = i + 1 if (i + 1) % sides else i + 1 - sides
        faces.append([i, j, j + sides, i + sides])
    solid(verts, faces, finish, 0, 87)


def chips(x, y, z, spread, count, material):
    """A small fall of spalled stone, half buried in the supporting surface."""
    for _ in range(count):
        a = rng.uniform(0, tau)
        r = rng.random() ** 0.65
        cx, cy = x + spread[0] * r * cos(a), y + spread[1] * r * sin(a)
        size = rng.uniform(1.4, 7) * (1 - 0.64 * r)
        vertices = []
        for i in range(5):
            angle = a + i * tau / 5
            vertices.append(
                (cx + size * cos(angle), cy + size * 0.64 * sin(angle), z - 0.4)
            )
        vertices.append((cx + 0.26 * size, cy, z + size * rng.uniform(0.34, 0.84)))
        solid(
            vertices,
            [[0, 1, 2, 3, 4]] + [[i, (i + 1) % 5, 5] for i in range(5)],
            material,
            0.12,
            64,
        )


def cistern():
    # The old ring drain follows the surviving submerged course. A cast lip,
    # battered joint stones and open iron grates break where each spoke begins.
    def point(r, t, z):
        return 4000 + r * cos(t), r * sin(t), z

    def grate(t, repair):
        # A pair of stone cheeks carries the rack down to the submerged sill.
        # Fold the bars above the r751 step instead of through its corner.
        def plate(offset, width, profile, finish, bevel):
            cut.loft(
                [
                    [point(r, t + side / 740, z) for r, z in profile]
                    for side in (offset - width / 2, offset + width / 2)
                ],
                finish,
                bevel,
                100,
            )

        for side in (-48, 48):
            plate(
                side,
                13,
                [
                    (674, -80),
                    (674, -68),
                    (698, -36),
                    (730, -36),
                    (748, -19),
                    (784, -19),
                    (784, -39),
                    (742, -56),
                    (707, -59),
                    (705, -80),
                ],
                "Granite",
                1.6,
            )
        for k in range(-4, 5):
            # On repaired racks the heavy centre flat moves beneath the patch.
            plate(
                k * 9.3,
                7 if k == repair else 4.6,
                [
                    (680, -74),
                    (700, -35),
                    (730, -35),
                    (747, -18),
                    (781, -18),
                    (781, -24),
                    (750, -24),
                    (733, -41),
                    (704, -41),
                    (686, -74),
                ],
                "Iron",
                0.8,
            )

        def tie(r, depth, bottom, top, finish):
            plate(
                0,
                105,
                [(r, bottom), (r, top), (r + depth, top), (r + depth, bottom)],
                finish,
                0.9,
            )

        tie(675, 17, -80, -71, "Bronze" if repair else "Iron")
        tie(771, 13, -28, -15, "Bronze")

        # The two cheeks, nine bars and two ties use the original thirteen
        # UV offsets. Keep fastenings local to preserve later mesh exports.
        state = cut.rng.getstate()
        tie(702, 9, -39, -32, "Iron" if repair else "Bronze")
        if repair:
            plate(
                9.3 * repair,
                12,
                [
                    (673, -73),
                    (673, -67),
                    (696, -30),
                    (714, -30),
                    (714, -34),
                    (700, -34),
                    (679, -73),
                ],
                "Bronze",
                0.9,
            )
        for r, top in ((706, -32), (777, -15)):
            for side in (-47, 47):
                a = t + side / 740
                sweep(
                    [
                        (*point(r, a, top + z), radius)
                        for z, radius in ((-2, 3), (1, 3), (2, 1.8))
                    ],
                    "Bronze" if repair and r == 706 else "Iron",
                    8,
                )
        cut.rng.setstate(state)

    for quadrant in range(4):
        for i in range(3, 15):
            angle = quadrant * pi / 2 + i * pi / 36
            a, b = angle + 0.001, angle + pi / 36 - 0.001
            for r, w, z, finish in ((704, 21, -48, "Moss"), (726, 23, -46, "Granite")):
                top = z + rng.uniform(-2, 2)
                vertices = [
                    point(s, t, h)
                    for h in (-71, top)
                    for s, t in ((r, a), (r + w, a), (r + w, b), (r, b))
                ]
                solid(
                    vertices,
                    [[0, 1, 2, 3], [4, 5, 6, 7]]
                    + [[j, (j + 1) % 4, 4 + (j + 1) % 4, j + 4] for j in range(4)],
                    finish,
                    1.2,
                )
        for j in range(2):
            t = quadrant * pi / 2 + (0.57 if j else 1.05)
            grate(t, ((0, -2), (3, 0), (0, 2), (-3, 0))[quadrant][j])
            x, y, _ = point(845, t, 0)
            chips(x, y, 0, (25, 30), 17, "Moss")
    export("SluiceRing")


def armoury():
    # A cracked apron and heat-warped straps where the flue meets the vault.
    for j in range(5):
        x = 4640 + j * 73
        for row in range(4):
            box(x, 2004, 72 + row * 99, 72, 26 + rng.uniform(0, 7), 97, "Granite", 3)

    # Pitch the throat towards the forge light below (4790, 1890, 135).
    # Apply the same rake to the stone, shoes and heads so they seat flush.
    def throat(y, z):
        return y + 0.75 * (195 - z)

    # Follow the corbels of Armoury/Forge at (4790, 1935). Each binding
    # retains three original UV draws. Extra detailing has its own UV stream.
    for side in (-1, 1):
        foot = 4790 + side * 49
        neck = 4790 + side * 26
        cut.loft(
            [
                [(x - w, y, z), (x + w, y, z), (x + w, y + 8, z), (x - w, y + 8, z)]
                for x, y, z, w in (
                    (foot, throat(1884, 182), 182, 11),
                    (foot, throat(1884, 208), 208, 11),
                    (foot - side * 6, 1897, 228, 9),
                    (neck, 1934, 258, 8),
                    (neck, 1933, 274, 8),
                    (neck + side * 2, 1936, 324, 7),
                    (neck, 1932, 368, 8),
                    (neck, 1935, 418, 9),
                )
            ],
            "Iron",
            1,
            95,
        )
        prism(
            foot,
            47,
            [
                (throat(y, z), z)
                for y, z in ((1879, 186), (1894, 186), (1894, 204), (1879, 204))
            ],
            "Iron",
            1.4,
            95,
        )
        box(neck, 1938, 395, 25, 20, 32, "Iron", 1.4, 95)

    mapping = cut.rng.getstate()
    # Two open fractures run behind the cramps. Recess the chipped inner
    # edges to leave a dark reveal over the fire.
    for side in (-1, 1):

        def edge(distance, z):
            return (4790 + side * distance, z)

        split = [edge(d, z) for d, z in ((35, 180), (42, 190), (39, 193), (46, 208))]
        for shape in (
            [edge(1, 186), edge(23, 185), edge(29, 180), *split, edge(1, 208)],
            [
                edge(d, z)
                for d, z in (
                    (38, 180),
                    (45, 190),
                    (42, 193),
                    (48, 208),
                    (103, 208),
                    (103, 180),
                )
            ],
        ):
            cut.loft(
                [[(x, throat(y, z), z) for x, z in shape] for y in (1891, 1926)],
                "Granite",
                1.1,
                125,
            )
        # Shoulder tapers back into the chimney on the existing stepped hood.
        cut.loft(
            [
                [
                    (4790 + side * d, y + dy, z)
                    for d, dy in ((1, 0), (width, 0), (width, 28), (1, 28))
                ]
                for y, z, width in (
                    (throat(1890, 207), 207, 99),
                    (1903, 228, 80),
                    (1940, 258, 39),
                )
            ],
            "Ashlar",
            1.2,
            135,
        )
        # These corbels run back into the two existing piers at y=1944.
        prism(
            4790 + side * 85,
            31,
            [
                (1903, 181),
                (1903, 172),
                (1931, 151),
                (1931, 140),
                (1956, 140),
                (1956, 181),
            ],
            "Granite",
            1.8,
            115,
        )
        # Heat-scaled backing just inside the fractured lip.
        box(4790 + side * 32, 1921, 183, 63, 36, 7, "Iron", 1, 78)
        for x, y, z in (
            (4790 + side * 32, 1880, 195),
            (4790 + side * 64, 1880, 195),
            (4790 + side * 26, 1934, 275),
            (4790 + side * 26, 1928, 396),
        ):
            box(x, y + 10, z, 5, 20, 5, "Iron", 0.4, 65)
            rake = 0.75 if z == 195 else 0
            cut.loft(
                [
                    [
                        (
                            x + r * cos(i * pi / 3),
                            y + offset - rake * r * sin(i * pi / 3),
                            z + r * sin(i * pi / 3),
                        )
                        for i in range(6)
                    ]
                    for offset, r in ((2, 5), (-3, 5), (-5, 3))
                ],
                "Iron",
                0.45,
                65,
            )
    cut.rng.setstate(mapping)
    for i in range(4):
        box(4760, 1955, 413 + i * 9, 156 + i * 19, 110 + i * 11, 10, "Granite", 1.5)
    chips(4660, 1862, 0, (88, 41), 60, "Iron")
    chips(4840, 1850, 0, (56, 25), 33, "Granite")
    # Stepped wall courses reveal the split in the wall opposite the hearth.
    for row in range(7):
        for j in range(4):
            x = 4465 + 115 * j + row % 2 * 42
            box(x, 1454, 31 + 61 * row, 114, rng.uniform(19, 32), 60, "Ashlar", 1.6)
    export("Flue")


def chapel():
    box(5392, 1740, 559, 24, 380, 246, "Ashlar", 1)
    # Smaller roots follow gaps in the rear wall. Fork onto the steps at the east wall.
    for row in range(10):
        for j in range(9):
            x = 5510.0 + j * 158 + row % 2 * 72
            if abs(x - 6040 - 105 * sin(row * 0.75)) < 120:
                continue
            box(
                x,
                2012,
                33 + 66 * row,
                156,
                rng.uniform(24, 51),
                65,
                "Moss" if row < 2 else "Ashlar",
                2,
            )

    def root(*knots):
        # Ease the turns into the forks, keeping the ends buried.
        path = [Vector(p) for p in knots]
        rows = [path[0]]
        for a, b, c in zip(path, path[1:], path[2:]):
            rows.extend((b.lerp(a, 0.22), b.lerp(c, 0.22)))
        rows.append(path[-1])

        # Carry a fluted section around the bends without spinning the grain.
        sides = 12
        axis = Vector((1, 0, 0))
        rings = []
        lengths = [0.0]
        for i, row in enumerate(rows):
            p = row.xyz
            if i:
                lengths.append(lengths[-1] + (p - rows[i - 1].xyz).length)
            tangent = (
                rows[min(i + 1, len(rows) - 1)].xyz - rows[max(i - 1, 0)].xyz
            ).normalized()
            cross = tangent.cross(axis).normalized()
            axis = cross.cross(tangent)
            ring = []
            for j in range(sides):
                angle = tau * j / sides
                twist = lengths[-1] * 0.006
                radius = row.w * (
                    1 + 0.13 * cos(3 * angle + twist) + 0.07 * sin(5 * angle - twist)
                )
                ring.append(
                    tuple(p + radius * (axis * cos(angle) + cross * sin(angle)))
                )
            rings.append(ring)
        cut.loft(rings, "Oak")

        # Unwrap the bark once around each limb. Leave buried caps planar.
        mesh = cut.parts[-1].data
        uv = mesh.uv_layers.active.data
        for face in mesh.polygons:
            sections = [divmod(v, sides) for v in face.vertices]
            if len({i for i, j in sections}) == 1:
                continue
            face.use_smooth = True
            seam = any(j == sides - 1 for i, j in sections)
            for loop, (i, j) in zip(face.loop_indices, sections):
                u = 1.0 if seam and j == 0 else j / sides
                uv[loop].uv = (u, lengths[i] / 160 + knots[0][0] / 100)

    state = cut.rng.getstate()
    # Follow the opening between the staggered ashlar courses. A widening
    # saddle feeds two unequal feet, with smaller spurs entering mortar beds.
    root(
        (5988, 1990, 725, 54),
        (6037, 1979, 626, 43),
        (6134, 1976, 550, 36),
        (6150, 1971, 490, 42),
        (6090, 1978, 408, 32),
        (5990, 1977, 346, 30),
        (5948, 1966, 282, 39),
        (5959, 1978, 222, 26),
        (5910, 1983, 153, 23),
        (5894, 1979, 75, 29),
        (5868, 1958, 23, 20),
        (5810, 1932, 6, 11),
        (5750, 1926, -5, 2),
    )
    root(
        (5967, 1970, 323, 24),
        (5940, 1957, 256, 24),
        (5967, 1953, 208, 20),
        (6023, 1972, 167, 19),
        (6060, 1986, 91, 14),
        (6124, 1986, 66, 10),
        (6190, 1996, 66, 6),
        (6215, 2016, 66, 1),
    )
    root(
        (6140, 1974, 537, 27),
        (6184, 1962, 481, 23),
        (6187, 1980, 416, 18),
        (6146, 1983, 348, 12),
        (6158, 1986, 275, 14),
        (6212, 1992, 263, 8),
        (6266, 1989, 245, 5),
        (6298, 2015, 198, 1),
    )
    root(
        (6159, 1980, 282, 8),
        (6146, 1980, 232, 7),
        (6107, 1993, 204, 5),
        (6053, 2015, 198, 1),
    )
    root(
        (6036, 1970, 623, 22),
        (6006, 1976, 569, 18),
        (6002, 1985, 515, 12),
        (5968, 1987, 468, 9),
        (5900, 1993, 462, 5),
        (5872, 2016, 462, 1),
    )
    root(
        (6067, 1970, 394, 16),
        (5973, 1961, 358, 17),
        (5908, 1986, 348, 12),
        (5844, 1984, 294, 11),
        (5826, 1993, 264, 8),
        (5757, 1994, 264, 4),
        (5712, 2016, 264, 1),
    )
    root(
        (5848, 1985, 299, 8),
        (5777, 1983, 247, 9),
        (5725, 1987, 172, 6),
        (5732, 1994, 132, 4),
        (5692, 2016, 132, 1),
    )
    root(
        (5903, 1977, 144, 15),
        (5864, 1971, 113, 14),
        (5819, 1980, 103, 10),
        (5788, 1981, 61, 7),
        (5788, 1986, 16, 5),
        (5764, 1975, -4, 1),
    )
    root(
        (6038, 1983, 139, 10),
        (6033, 1970, 85, 9),
        (6068, 1966, 34, 8),
        (6070, 1930, 5, 6),
        (6114, 1899, 2, 4),
        (6149, 1890, -4, 1),
    )

    # East wall. Curl over the nosings at y=1275 and 1300, losing
    # thickness on each descent. Keep the wisp landing and fan clear.
    root(
        (6990, 1202, 725, 41),
        (6986, 1268, 583, 33),
        (6991, 1278, 489, 27),
        (6989, 1232, 394, 29),
        (6986, 1223, 330, 24),
        (6993, 1251, 235, 17),
        (6984, 1264, 164, 20),
        (6961, 1262, 129, 13),
        (6928, 1268, 125, 10),
        (6916, 1278, 122, 9),
        (6908, 1282, 105, 7),
        (6865, 1287, 102, 5),
        (6853, 1303, 101, 4),
        (6846, 1305, 82, 3),
        (6807, 1309, 77, 1),
    )
    root(
        (6989, 1235, 410, 18),
        (6977, 1188, 354, 16),
        (6993, 1164, 295, 12),
        (6992, 1160, 219, 16),
        (6967, 1159, 201, 10),
        (6910, 1168, 203, 6),
        (6883, 1178, 201, 5),
        (6880, 1182, 184, 4),
        (6838, 1189, 177, 1),
    )
    root(
        (6989, 1167, 306, 10),
        (6988, 1128, 273, 9),
        (6994, 1109, 242, 6),
        (6968, 1106, 241, 4),
        (6930, 1111, 238, 1),
    )
    root(
        (6988, 1273, 516, 19),
        (6988, 1315, 447, 15),
        (6993, 1314, 378, 12),
        (6994, 1350, 294, 14),
        (6994, 1340, 214, 11),
        (6988, 1374, 149, 10),
        (6994, 1385, 62, 12),
        (6982, 1409, 11, 9),
        (6947, 1415, 4, 6),
        (6905, 1408, -3, 1),
    )
    root(
        (6992, 1341, 232, 8),
        (6995, 1315, 181, 7),
        (6996, 1313, 112, 6),
        (6982, 1310, 82, 5),
        (6931, 1307, 78, 1),
    )
    root(
        (6987, 1258, 176, 12),
        (6981, 1239, 151, 10),
        (6967, 1233, 143, 8),
        (6919, 1237, 143, 5),
        (6898, 1223, 140, 1),
    )
    cut.restore_uv_stream(state, 28)
    for i in range(8):
        y = (1109, 1131, 1163, 1190, 1259, 1292, 1335, 1409)[i]
        level = 20 * (16 - (y - 1000) // 25) if y < 1400 else 0
        cut.restore_uv_stream(cut.rng.getstate(), 1)  # Original stair limb
        chips(6930, y, level, (46, 6), 14, "Moss")
    chips(5940, 1940, 0, (156, 47), 62, "Granite")
    export("RootFall")


cistern()
armoury()
chapel()


def deposits():
    # Coarse, polished scuffs from foot traffic. Chalking at a former water level.
    target = SimpleNamespace(output=cut.out)
    v, u = np.mgrid[:512, :512] / 512
    noise = wrapped_noise(u, v, 131)
    grain = 0.13 * noise(14) + 0.10 * noise(37) + 0.07 * noise(140) + 0.06 * noise(460)
    feather = np.clip((1 - np.hypot(2 * u - 1, 2 * v - 1)) * 6, 0, 1)
    # Consume the original cross-grain draw so Scale keeps its exact field.
    noise(65, 8)
    # UE decals map U along local Z, the long axis of the path and desk.
    # Overlapping sweeps broaden in the middle of a stroke, then lift away.
    rub = wrapped_noise(u, v, 297)
    across = v + 0.022 * rub(5, 4) + 0.006 * rub(19, 41)
    pressure = np.zeros_like(u)
    for x, y, reach, width, turn in (
        (0.19, 0.40, 0.22, 0.095, 0.24),
        (0.27, 0.61, 0.14, 0.080, -0.34),
        (0.41, 0.52, 0.28, 0.110, 0.19),
        (0.51, 0.32, 0.14, 0.048, -0.20),
        (0.64, 0.65, 0.21, 0.092, -0.29),
        (0.73, 0.44, 0.19, 0.073, 0.36),
        (0.88, 0.52, 0.13, 0.098, -0.07),
    ):
        dx = u - x
        distance = (dx / reach) ** 2 + ((across - y - turn * dx) / width) ** 2
        pressure += np.exp(-distance)

    # Fine grit dragged through softer polish. Keep breaks down to the stone.
    sweep_v = v + 0.013 * rub(4, 6) + 0.004 * rub(8, 10)
    grit = wrapped_noise(u, sweep_v % 1, 298)
    drag = grit(11, 74) + 0.45 * grit(23, 188)
    polish = np.clip(pressure * (0.62 + 0.26 * drag + grain) - 0.07, 0, 0.76)
    trail = polish * np.clip(np.minimum(u, 1 - u) * 9, 0, 1) * feather
    chalk = 0.42 + 0.09 * drag + 0.20 * grain
    save(target, "Wear", np.stack((chalk, chalk * 0.84, chalk * 0.63, trail), axis=-1))
    # On these upright decals U is local Z. The centre meets high water
    # at the lock. Leave a broken shelf above it with silt washing down.
    scale = wrapped_noise(u, v, 298)
    bank = scale(4, 15)
    flakes = 0.47 * scale(16, 96) + 0.29 * scale(51, 290) + grain
    # The causeway treads sample constant U at 0.337 and 0.602.
    # Confine sharp lime deposits to the risers between those flat runs.
    upper = np.clip((0.075 - abs(u - 0.727)) * 39, 0, 1)
    height = u - 0.77 + 0.013 * scale(3, 24) + 0.018 * flakes
    thickness = np.clip(0.072 + 0.035 * bank + 0.044 * flakes, 0.01, 0.12)
    crust = upper * np.clip(0.5 - height * 75, 0, 1)
    crust *= np.clip(0.5 + (height + thickness) * 48, 0, 1)
    crust *= np.clip(0.75 + 0.68 * bank + flakes, 0, 1)

    lower = np.clip((0.066 - abs(u - 0.47)) * 34, 0, 1)
    lower *= np.clip(1 - abs(u - 0.47 + 0.025 * flakes) * 17, 0, 1)
    crust += lower * np.clip(0.45 - 0.54 * bank + flakes, 0, 0.78)

    # A broad wash carries down across the steps without stretching flakes.
    silt = np.clip(0.15 + 0.05 * bank, 0, 0.19)
    silt *= np.clip((0.78 - u) * 9, 0, 1) * np.clip((u - 0.12) * 4, 0, 1)
    coverage = feather * np.clip(silt + 0.74 * crust, 0, 0.83)
    coverage[-1, :] = 0  # The last V sample falls just inside the feather.
    lime = crust * np.clip(0.4 + 0.15 * flakes, 0.23, 0.53)
    save(
        target,
        "Scale",
        np.stack((0.06 + lime, 0.05 + lime, 0.029 + 0.86 * lime, coverage), axis=-1),
    )


deposits()


def span():
    # Seal interstitial holes above the western arch and under the two landings.
    box(5008, 0, 594, 20, 560, 183, "Ashlar", 1)
    box(5100, -649, -338, 208, 19, 420, "Moss", 1)
    box(6250, 706, -128, 272, 18, 792, "Moss", 1)
    # The surviving cornices vary in depth. Missing ones expose fractured tablets,
    # with the cut surface running into the adjacent surviving letters.
    for side in (-1, 1):
        for bay in range(1, 11):
            if side > 0 and 5 <= bay <= 7:
                continue
            x = 5100.0 + 200 * bay
            if (side + bay) % 4 == 0:
                # Follow the broken Ashlar crest in CarveBridge. Leave a shoulder
                # for the surviving moulding, then split down through the face.
                uv_state = cut.rng.getstate()
                relief = [rng.uniform(0, 26) for _ in range(6)]
                shoulder, peaks = {
                    1: (-67, (205, 211, 195, 202, 176, 170)),
                    3: (-44, (213, 194, 206, 193, 181, 190)),
                    5: (-53, (216, 207, 191, 201, 165, 178)),
                    9: (-79, (199, 193, 214, 210, 172, 168)),
                }[bay]
                rings = []
                for i, (u, bed, crown) in enumerate(
                    [
                        (-97, 186, 219),
                        (shoulder, 186, 219),
                        (shoulder + 13, 186, peaks[0]),
                        (-19, 186, peaks[1]),
                        (9, 186, peaks[2]),
                        (27, 186, peaks[3]),
                        (59, 155, peaks[4]),
                        (96, 162, peaks[5]),
                    ]
                ):
                    split = relief[i - 2] if i >= 2 else 0
                    lip = min(crown - bed - 2, 5 + split * 0.55) if i >= 2 else 2
                    rings.append(
                        [
                            (x + u, side * y, z)
                            for y, z in (
                                (266, bed - 10),
                                (266, crown - lip),
                                (270 + split * 0.45, crown - lip * 0.23),
                                (285 + split * 0.3, crown),
                                (302, max(bed + 2, crown - 1 - split * 0.44)),
                                (302, bed - 10),
                            )
                        ]
                    )
                cut.loft(rings, "Granite", 0.8)

                # Match the intact coping courses. The exposed ends shear
                # obliquely, leaving a shorter length of each higher course.
                for level, height, width, loss, stone in (
                    (222, 8, 43, 0, "Granite"),
                    (229, 6, 36, 6, "Moss"),
                ):
                    if bay == 9 or (bay == 1 and loss):
                        continue
                    end = shoulder - loss
                    cut.loft(
                        [
                            [
                                (x + u, side * (285 + d), level + h)
                                for u, h in (
                                    (-97, -height / 2),
                                    (end + rake, -height / 2),
                                    (end + rake - 6, height / 2),
                                    (-97, height / 2),
                                )
                            ]
                            for d, rake in ((-width / 2, -3), (width / 2, 7))
                        ],
                        stone,
                        0.9,
                    )
                cut.restore_uv_stream(uv_state, original_piece_count=5)
                chips(x + 81, side * 248, 122, (24, 20), 31, "Granite")
            else:
                for d in (-79, 79):
                    box(x + d, side * 267, 176, 16, 15, 107, "Granite", 1.8)
                    box(x + d, side * 264, 213, 23, 24, 12, "Moss", 1.1)
                if bay % 3:
                    box(x, side * 285, 236, 181, 34, 10, "Moss", 1.4)
    for i in range(25):
        x = 5202.5 + 25 * i
        z = 60 - (i + 1) * 22.4
        box(x + 8, -388, z - 5.2, 9, 169, 12, "Granite", 1)
        if i % 4 == 2:
            chips(x, -465, z, (10, 20), 11, "Moss")
    for i in range(8):
        for x in (5025 + i * 50, 7375 - i * 50):
            for y in (211, -210):
                chips(x, y, 17 + 15 * i, (19, 31), 9, "Granite")
    export("BrokenTablets")


def procession():
    # Keep the crown behind the suspended sun. The gate slides at X 8800.
    state = cut.rng.getstate()
    for side in (-1, 1):
        y = side * 153

        def course(bottom, top, projection, spread, finish, bevel):
            # Wrap both returns and break the front corners around the shaft.
            outline = [
                (8710, -spread),
                (8710, spread),
                (8686 - projection, spread),
                (8686 - projection, 21),
                (8677 - projection, 12),
                (8677 - projection, -12),
                (8686 - projection, -21),
                (8686 - projection, -spread),
            ]
            cut.loft(
                [[(x, y + offset, z) for x, offset in outline] for z in (bottom, top)],
                finish,
                bevel,
            )

        course(0, 32, 6, 36, "Granite", 2)
        course(32, 44, 3, 35, "Granite", 1.4)
        for bottom, top in ((53, 113), (113, 181), (181, 241)):
            course(bottom, top, 0, 33, "Granite", 1.5)
            # A pair of narrow rolls catches light even behind the antlers.
            for offset in (-26, 26):
                sweep([(8686, y + offset, z, 4.8) for z in (bottom, top)], "Granite", 8)

        course(250, 264, 2, 34, "Granite", 1.2)
        course(264, 281, 5, 36, "Granite", 1.5)
        course(290, 300, 6, 36, "Granite", 1.2)
        for z, projection in ((48.5, 5), (245.5, 5), (285.5, 7)):
            course(z - 4.5, z + 4.5, projection, 36, "Iron", 0.8)
            for offset in (-27, 27):
                cut.lozenge(8685 - projection, y + offset, z, 3, 3, 4, "Iron")
            cut.lozenge(8676 - projection, y, z, 9, 15, 4, "Iron")
            cut.lozenge(8674 - projection, y, z, 4, 7, 3, "Bronze")

        # Long tapered drops echo the iron and bronze on the shared gate.
        cut.lozenge(8676, y, 166, 10, 60, 4, "Iron")
        cut.lozenge(8674, y, 166, 6, 41, 3, "Granite")
        cut.lozenge(8672, y, 166, 3, 9, 3, "Bronze")

    # Stagger the beds of the two orders. Carry the raised shaft around the curve.
    cut.ring(8698, 300, 120, 22, 24, 13, "Granite", False, 1.2)
    cut.ring(8698, 300, 142, 44, 24, 17, "Granite", False, 1.8)
    cut.ring(8686, 300, 146, 20, 15, 17, "Granite", False, 1.6)

    # Preserve the old 18 jamb pieces and 15 wedges' UV draws for the aisle.
    cut.restore_uv_stream(state, original_piece_count=33)
    export("EclipseFacing")
    # Two courses of seven pairs. Bed the outer arris against the bay
    # stones at 135.5 cm. Keep broken corners on the traffic side.
    uv_state = cut.rng.getstate()
    wear = random.Random(260)

    def paving(x, side, outline, top, finish, bevel):
        cut.loft(
            [[(x + dx, side * y, z) for dx, y in outline] for z in (-4, top)],
            finish,
            bevel,
        )

    for side in (-1, 1):
        for pair in range(7):
            x = 75 + pair * 150
            # Open the joint around a diamond clasp every other pair.
            clasp = pair % 2 == 1
            for direction in (-1, 1):
                chip = wear.uniform(3, 12)
                depth = wear.uniform(1.5, 6)
                outline = [
                    (0.45, 87),
                    (74.55 - chip, 87),
                    (74.55, 87 + depth),
                    (74.55, 125),
                ]
                if clasp:
                    outline.extend([(22, 125), (0.45, 112)])
                else:
                    outline.append((0.45, 125))
                paving(
                    x,
                    side,
                    [(direction * dx, y) for dx, y in outline],
                    wear.uniform(0.85, 1.15),
                    "Granite",
                    0.65,
                )
            box(x, side * 130.25, -1.6, 149.4, 10.2, 4.2, "Iron", 0.4)
            # Bronze fillet flares into a lozenge at selected joints.
            run = [(74.7, 128.0), (74.7, 132.0)]
            if clasp:
                run.extend(
                    [
                        (0, 134),
                        (-74.7, 132),
                        (-74.7, 128),
                        (-26, 128),
                        (0, 112.7),
                        (26, 128),
                    ]
                )
            else:
                run.extend([(-74.7, 132), (-74.7, 128)])
            paving(x, side, run, 0.96, "Bronze", 0.22)
            if clasp:
                paving(
                    x,
                    side,
                    [(-14, 125), (0, 117), (14, 125), (0, 131)],
                    1.22,
                    "Iron",
                    0.2,
                )
                paving(
                    x,
                    side,
                    [(-7, 125), (0, 121), (7, 125), (0, 128)],
                    1.48,
                    "Bronze",
                    0.18,
                )

    # Preserve both streams after the original 26 two-draw flags.
    cut.restore_uv_stream(uv_state, original_piece_count=26)
    for _ in range(26 * 2):
        rng.random()
    export("ProcessionalWay")


def tally():
    # Keep the original 42 projected offsets ahead of the doorway and later rooms.
    state = cut.rng.getstate()

    def upright():
        # Vault oak runs across X on the front. Turn it up the stiles and fields.
        mesh = cut.parts[-1].data
        for loop in mesh.uv_layers.active.data:
            u, v = loop.uv
            loop.uv = (-v, u)

    # The outer posts lap the two supporting legs in VaultRoutes.
    for x in range(4156, 4457, 60):
        box(x, -1473, 40, 12, 15, 72, "Oak", 0.7, 170)
        upright()
        box(x, -1477, 4, 18, 30, 8, "Oak", 1.2)
        box(x, -1474, 9, 15, 20, 4, "Iron", 0.55)
        box(x, -1474, 66, 15, 20, 6, "Oak", 0.9)
        for z in (15, 65):
            sweep(
                [(x, -1469, z, 1.7), (x, -1463, z, 1.6), (x, -1462, z, 1.1)],
                "Bronze",
                8,
            )

    box(4306, -1475, 72, 314, 18, 8, "Oak", 0.65)
    box(4306, -1476, 15, 310, 17, 9, "Oak", 0.8)
    for x in range(4186, 4450, 60):
        box(x, -1478, 43, 49, 7, 52, "Oak", 0.5, 175)
        upright()
        # A canted edge runs up the jambs and over the crown of each field.
        rings = []
        for y, r in ((-1476, 23), (-1473, 23), (-1469, 19), (-1468, 19)):
            outline: list[tuple[float, float]] = [(-r, 44 - r), (r, 44 - r)]
            outline.extend(
                (r * cos(i * pi / 10), 44 + r * sin(i * pi / 10)) for i in range(11)
            )
            rings.append([(x + dx, y, z) for dx, z in outline])
        cut.loft(rings, "Oak", 0.35, 160)
        upright()

    # The ledger rests on the 88 cm slab. Roll the spine around the signatures.
    for cover in (88.8, 95.2):
        box(4350, -1491, cover, 42, 31, 1.6, "Oak", 0.45, 120)
    for i in range(6):
        box(4350, -1491 + i % 2 * 0.18, 90 + i * 0.8, 40, 29, 0.8, "Flagstone", 0.11)
    sweep(
        [
            (4330, y, 92, r)
            for y, r in ((-1506.5, 3.6), (-1506, 4), (-1476, 4), (-1475.5, 3.6))
        ],
        "Oak",
        16,
    )
    for y in (-1501, -1491, -1481):
        sweep(
            [
                (4330, y + d, 92, r)
                for d, r in ((-1, 3.9), (-0.5, 4.35), (0.5, 4.35), (1, 3.9))
            ],
            "Iron",
            16,
        )
    for y in (-1503, -1479):
        box(4368, y, 95.7, 6.6, 6.8, 1.4, "Iron", 0.4)
        sweep([(4368, y, 96, 0.85), (4368, y, 96.7, 0.7)], "Bronze", 8)
    box(4355, -1491, 96, 4, 32, 0.9, "Iron", 0.22)
    box(4355, -1475.5, 92.3, 4, 1.4, 8, "Iron", 0.25)
    box(4355, -1474.7, 92, 6, 1.5, 4, "Bronze", 0.38)

    cut.restore_uv_stream(state, original_piece_count=42)
    for x in (3809, 4191):
        for row in range(6):
            box(x, -1020, 24 + 48 * row, 41, 18, 47, "Granite", 2)
    for row in range(3):
        box(4000, -1020, 301 + row * 16, 448 + row * 26, 26, 15, "Oak", 1)
    export("CountingDesk")


def registry():
    # Dressed pilasters between the older sailings, with progressively deeper
    # edges on the entries nearest the last, still empty, panel.
    for index in range(5):
        y = -2335 - 290 * index
        if index == 0:
            y -= 18
        if index == 4:
            y += 16
        for row in range(6):
            box(4057, y, 26 + 51 * row, 41 + index * 3, 42, 50, "Granite", 2)
        for z in (16, 186, 308):
            box(4064, y, z, 56, 59, 11, "Moss", 1)
    for j in range(4):
        y = -2480 - j * 290
        depth = 26 + 7 * j
        for side in (-1, 1):
            box(4060, y + side * 82, 122, depth, 12, 174, "Granite", 1)
        if j != 1:
            for a in range(9):
                u, v = pi * a / 9 + 0.009, pi * (a + 1) / 9 - 0.009
                prism(
                    4060,
                    depth,
                    [
                        (y + r * cos(t), 210 + r * sin(t))
                        for t, r in ((u, 91), (v, 91), (v, 113), (u, 113))
                    ],
                    "Granite",
                    1.4,
                )
        box(4064, y, 48, depth + 20, 202, 15, "Granite", 1.4)
        if j == 2:
            chips(4101, y, 0, (38, 65), 28, "Granite")
    # The uncut tablet bears at z102. Keep its twelve rules and the sign open.
    stream = cut.rng.getstate()
    posts = (4128, 4374, 4555, 4723)
    # Brackets taper back into the wall below a continuous, weathered bed.
    for x in posts:
        prism(
            x,
            29,
            [(-3564, 42), (-3548, 42), (-3522, 68), (-3522, 75), (-3564, 75)],
            "Granite",
            1.5,
        )
    box(4426, -3542, 80, 634, 46, 10, "Moss", 1)
    prism(
        4426,
        638,
        [
            (-3565, 85),
            (-3520, 85),
            (-3511, 92),
            (-3511, 98),
            (-3515, 102),
            (-3565, 102),
        ],
        "Granite",
        1,
    )

    for x in (4470, 4640):
        box(x, -3548, 103.5, 137, 30, 3, "Granite", 0.5)

    for x in posts:
        # Stop the chamfers short of the bed joints. Only the missing entry
        # gets full-height jambs, with wider shoulders beside the lettering.
        tall = x < 4400
        width, front, head = (16, -3524, 210) if tall else (12, -3530, 196)

        def section(z, half, face, chamfer):
            return [
                (x - half, -3564, z),
                (x - half, face - chamfer, z),
                (x - half + chamfer, face, z),
                (x + half - chamfer, face, z),
                (x + half, face - chamfer, z),
                (x + half, -3564, z),
            ]

        cut.loft(
            [
                section(102, width + 3, front + 6, 3),
                section(114, width + 3, front + 6, 3),
                section(121, width, front, 3),
            ],
            "Granite",
            1,
        )
        cut.loft(
            [
                section(121, width, front, 3),
                section(132, width, front, 8),
                section(head - 11, width, front, 8),
                section(head, width, front, 3),
            ],
            "Granite",
            0.9,
        )
        cut.loft(
            [
                section(head, width, front, 3),
                section(head + 10, width + 5, front + 8, 5),
                section(head + 16, width + 5, front + 8, 5),
            ],
            "Granite",
            1,
        )
        box(
            x, (front - 3554) / 2, head + 20, 2 * width + 12, front + 3574, 8, "Moss", 1
        )
    cut.restore_uv_stream(stream, 13)  # Four three-block posts and one sill.
    for row in range(6):
        for k in range(4):
            x = 4805 + 123 * k
            box(
                x,
                -2331,
                390 + 58 * row,
                122,
                19,
                57,
                "Moss" if row < 2 else "Granite",
                1.6,
            )
    for i in range(5):
        box(5248, -2407 - 142 * i, 541, 23, 17, 364, "Oak", 1.1)
    export("LedgerStone")


def wreck():
    # Corroded flood boards and mouldings behind the upper and lower lock marks.
    for y in range(-3810, -2420, 129):
        if -3735 < y < -3330:
            continue
        for row in range(4):
            box(
                2981,
                y,
                -111 + row * 64,
                rng.uniform(18, 39),
                128,
                63,
                "Moss" if row < 3 else "Granite",
                1.6,
            )
        box(3002, y, 37, 16, 16, 228, "Oak", 1.4)
        for z in (-46, 66):
            box(3008, y, z, 19, 24, 12, "Iron", 0.8)
    for y in (-3688, -3372):
        for z in (-54, 9, 72, 135, 198):
            box(2985, y, z, 41, 32, 62, "Granite", 1.6)
    box(2980, -3530, 198, 52, 353, 29, "Granite", 1.2)

    # Below the old water line, wet strakes and a broken winding of mooring line.
    def seam(t):
        return 177 - 0.00065 * t * t

    for side in (-1, 1):
        for j in range(11):
            y0 = -460 + j * 84
            sweep(
                [
                    (
                        2250 + side * (seam(t) + 11),
                        -3100 + t,
                        -45 + 0.00009 * t * t,
                        2.2,
                    )
                    for t in (y0, y0 + 38, y0 + 83)
                ],
                "Moss",
            )
        chips(2250 + side * 219, -3170, -80, (30, 249), 65, "Moss")
        for j in range(7):
            y = -3610 + j * 131
            span = 182 - 17 * abs(j - 3)
            box(2250 + side * span, y, -36, 21, 19, 7, "Iron", 0.8)
    # A loose spiral beside the hull. Ease the last turn into an S across the silt.
    line = []
    for i in range(321):
        turn = 3.5 * i / 320
        a = tau * turn
        r = 17 + 7.6 * turn + 2 * sin(3 * a + turn * 0.55)
        line.append(Vector((2510 + r * cos(a), -3090 + 0.89 * r * sin(a))))
    start = line[-1]
    for i in range(1, 61):
        t = i / 60
        line.append(start + Vector((64 * t**2 * (3 - 2 * t) - 18 * t, -132 * t)))

    # Three strands with a constant lay along the bends. Let the broken ends
    # unwind and fall separately onto the floor at -80 cm.
    strands: list[list[tuple[float, float, float, float]]] = [[], [], []]
    distance = 0.0
    for i, point in enumerate(line):
        if i:
            distance += (point - line[i - 1]).length
        tangent = (line[min(i + 1, len(line) - 1)] - line[max(i - 1, 0)]).normalized()
        across = Vector((-tangent.y, tangent.x))
        for j, strand in enumerate(strands):
            phase = tau * (distance / 31 + j / 3)
            x, y = point + across * (1.35 * cos(phase))
            strand.append((x, y, -77.8 + 1.35 * sin(phase), 1.36))

    # Keep the original single sweep's UV draw for the wall and later exports.
    for strand, spread, length in zip(strands, (8, -7, 2), (16, 12, 23)):
        end_x, end_y, end_z, _ = strand[-1]
        for step in range(1, 9):
            t = step / 8
            strand.append(
                (
                    end_x + spread * t + 1.4 * sin(tau * t),
                    end_y - length * t,
                    end_z + (-79.6 - end_z) * t,
                    1.36 - 1.1 * t**3,
                )
            )
        sweep(strand, sides=7)
        if strand is strands[0]:
            wall_state = cut.rng.getstate()
    cut.rng.setstate(wall_state)
    for i in range(6):
        box(1760 + 188 * i, -3889, -24, 186, 24, 111, "Moss", 1.6)
    export("Mooring")


def belfry():
    # Bell cradle above the bronze pull. Shallow painted stones pick out the
    # memorial tablets without competing with the pulse on the floor.
    for i in range(12):
        y = -2200 + i * 98
        box(6236, y, 171, 41, 64, 17, "Granite", 1.3)
        for side in (-1, 1):
            box(6234, y + side * 28, 250, 23, 10, 145, "Granite", 0.9)
        prism(6238, 35, [(y - 34, 325), (y, 367), (y + 34, 325)], "Granite", 1.5)
        box(6230, y, 322, 39, 75, 11, "Iron", 1)
    for y in (-1850, -1650):
        box(6114, y, 456, 281, 37, 53, "Oak", 2)
        for x in (6014, 6145):
            box(x, y, 456, 14, 43, 59, "Iron", 1.3)
        sweep([(6238, y, 327, 15), (6180, y, 371, 17), (6120, y, 438, 20)])
    # Seat two mitred stones against each side of the four 108 cm feet.
    # Preserve the cladding UV offsets that followed the ten old granite flags.
    uv_state = cut.rng.getstate()
    wear = random.Random(258)

    def flag(plan, material, top, bevel):
        cut.loft(
            [[(x, y, z) for x, y in plan] for z in (-7, top)],
            material,
            bevel,
            wear.uniform(180, 265),
        )

    for x in (5100, 5550):
        for y in (-1940, -1480):
            for dx, dy in ((1, 0), (0, 1), (-1, 0), (0, -1)):
                for side in (-1, 1):
                    plan = [
                        (x + dx * r - dy * side * t, y + dy * r + dx * side * t)
                        for r, t in ((52, 0.5), (52, 51), (91.5, 90.5), (91.5, 0.5))
                    ]
                    flag(plan, "Granite", 1.4, 0.9)

    # Clip the aisle flags in pairs to receive diamond keys. Traffic rounds
    # the middle course more deeply, especially beneath the bell pull.
    joints = (4830, 4962, 5086, 5228, 5346, 5458, 5596, 5720, 5834, 5960, 6090, 6248)
    for left, right in zip(joints, joints[1:]):
        a, b = left + 0.5, right - 0.5
        for side in (-1, 1):
            y = -1710 + side * 123
            box((a + b) / 2, y, -3, b - a, 29, 8, "Granite", 0.8)
        for row in (-1, 0, 1):
            y = -1710 + row * 72
            lo, hi = y - 35.5, y + 35.5
            near = 16 if row >= 0 else wear.uniform(2, 8)
            far = 16 if row <= 0 else wear.uniform(2, 8)
            plan = [
                (a + near, lo),
                (b - near, lo),
                (b, lo + near),
                (b, hi - far),
                (b - far, hi),
                (a + far, hi),
                (a, hi - far),
                (a, lo + near),
            ]
            if row:
                flag(plan, "Flagstone", wear.uniform(1, 1.4), 1.2)
            else:
                flag(
                    plan,
                    "Flagstone",
                    0.7 if left >= 5720 else 0.9,
                    wear.uniform(1.8, 2.6),
                )
    for x in joints[1:-1]:
        for y in (-1746, -1674):
            flag(
                [(x - 16, y), (x, y - 16), (x + 16, y), (x, y + 16)],
                "Granite",
                1.1,
                0.8,
            )

    cut.restore_uv_stream(uv_state, original_piece_count=10)

    for x in (5100, 5550):
        for y in (-1940, -1480):
            for side in (-1, 1):
                for h in (71, 140, 209):
                    box(x + side * 47, y, h, 11, 98, 68, "Granite", 1.5)
                box(x, y + side * 47, 86, 97, 13, 94, "Granite", 2)
    export("TollingFloor")


span()
procession()
tally()
registry()
wreck()
belfry()
