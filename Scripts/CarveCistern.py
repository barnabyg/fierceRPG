"""Carve the bell cistern kit in Blender from the project root, in centimetres."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts  # noqa: E402
from VaultCuts import box, export, lozenge, prism, ring, solid, rng  # noqa: E402

from CarveFoundersBell import carve_bell, lathe, polar  # noqa: E402

if "--" in sys.argv:
    VaultCuts.out = Path(sys.argv[sys.argv.index("--") + 1])

QUAD = [
    (0, 1, 2, 3),
    (4, 7, 6, 5),
    (0, 4, 5, 1),
    (1, 5, 6, 2),
    (2, 6, 7, 3),
    (3, 7, 4, 0),
]


def voussoir(inner, outer, start, end, low, high, thick, material, bevel=1):
    # The two elevations follow the slope from inner to outer radius.
    face = [
        (inner, start, low),
        (outer, start, high),
        (outer, end, high),
        (inner, end, low),
    ]
    solid(
        [polar(r, a, z + dz) for dz in (0, thick) for r, a, z in face],
        QUAD,
        material,
        bevel,
        260,
    )


# One twelfth of the drum. Joints in the dome run across neighboring radial courses.
for index in range(8):
    r0 = 30 + 125 * index
    r1 = r0 + 125

    def soffit(r):
        return 800 - 285 * (r / 1030) ** 1.8

    for start in range(-15, 15, 6):
        voussoir(r0, r1, start, start + 6, soffit(r0), soffit(r1), 36, "Ashlar", 0.75)
    for width, drop, stone in (
        (40, 3, "Granite"),
        (21, 14, "Granite"),
        (7, 22, "Granite"),
    ):
        verts = [
            (r, side * width / 2, soffit(r) - drop + dz)
            for dz in (0, 35)
            for r, side in ((r0, -1), (r1, -1), (r1, 1), (r0, 1))
        ]
        solid(verts, QUAD, stone, 1.4, 240)

# Walkway, bath coping and submerged courses. A continuous bed closes the joints.
for start in range(-15, 15, 5):
    voussoir(110, 1038, start, start + 5, -100, -100, 21, "Moss", 0)
    for inner, outer, z, stone in (
        (110, 270, -78, "Moss"),
        (270, 530, -78, "Moss"),
        (530, 707, -78, "Moss"),
        (707, 751, -53, "Granite"),
        (751, 792, -26, "Granite"),
        (792, 830, 0, "Granite"),
        (830, 942, 0, "Flagstone"),
        (942, 1038, 0, "Flagstone"),
    ):
        voussoir(inner, outer, start, start + 5, -101, -101, 101 + z, stone, 0.8)
    voussoir(813, 817, start, start + 5, 0, 0, 0.5, "Bronze", 0.1)

# An open, moulded arcade with recessed spandrels. Separate rear masonry closes blind bays.
for sign in (-1, 1):
    for z, height, width, depth in (
        (17, 34, 95, 86),
        (43, 18, 82, 74),
        (133, 162, 64, 59),
        (222, 16, 77, 77),
        (239, 18, 91, 88),
    ):
        box(974, sign * 218, z, depth, width, height, "Granite", 2)
    for y in (194, 235):
        box(941, sign * y, 137, 14, 12, 150, "Granite", 3)
    for row in range(5):
        box(992, sign * 249, 26 + 52 * row, 60, 33, 52, "Ashlar", 1.3)
    for i in range(6):
        t0, t1 = (math.pi / 2 * a / 6 for a in (i, i + 1))
        y0, y1 = (sign * 211 * math.cos(t) for t in (t0, t1))
        z0, z1 = (244 + 211 * math.sin(t) for t in (t0, t1))
        prism(989, 53, [(y0, z0), (y1, z1), (y1, 550), (y0, 550)], "Ashlar", 0.6)
    box(991, sign * 239, 393, 55, 55, 301, "Ashlar", 1)
ring(971, 244, 174, 43, 75, 17, "Granite", False, 1.6)
ring(947, 244, 187, 10, 38, 17, "Granite", False, 1.0)
ring(955, 244, 215, 10, 48, 17, "Granite", False, 1.0)
prism(930, 27, [(-18, 411), (18, 411), (25, 479), (-25, 479)], "Granite", 2)
lozenge(915, 0, 446, 9, 16, 4, "Bronze")
for z, height, d in ((475, 16, 81), (492, 17, 95), (511, 21, 106)):
    box(981, 0, z, d, 519, height, "Granite", 1.4)
export("DrumBay")

for row in range(9):
    cuts = [-274, -129, 32, 164, 274] if row % 2 else [-274, -199, -45, 83, 227, 274]
    for a, b in zip(cuts, cuts[1:]):
        box(
            1022,
            (a + b) / 2,
            29 + 58 * row,
            45,
            b - a,
            58,
            "Moss" if row < 3 else "Ashlar",
            1.3,
            310,
        )
# Recessed drainage inlet and iron bars at the base of each wall.
prism(
    997, 8, [(-66, 6), (66, 6), (66, 72), (38, 108), (-38, 108), (-66, 72)], "Iron", 1
)
for y in range(-52, 53, 13):
    box(990, y, 45, 9, 4, 76 if abs(y) > 40 else 94, "Granite", 1)
export("BlindWall")

# A half causeway is reused at the three spokes. Joints follow an alternating running bond.
box(472, 0, -43, 644, 212, 83, "Moss", 0)
for side in (-1, 1):
    for i in range(7):
        x = 196 + i * 92
        box(x, side * 94, -39, 92, 23, 78, "Granite", 1.2)
        box(x, side * 124, -53, 92, 37, 54, "Granite", 1)
        box(x, side * 163, -66, 92, 41, 28, "Granite", 1)
    for i in range(6):
        box(204 + i * 106, side * 80, -1.5, 103, 4, 3, "Bronze", 0.4)
for row in range(3):
    cuts = [150] + list(range(210 if row % 2 else 262, 794, 112)) + [794]
    for a, b in zip(cuts, cuts[1:]):
        box((a + b) / 2, (row - 1) * 54, -8, b - a, 54, 16, "Flagstone", 1, 270)
export("Causeway")


carve_bell()
# Preserve the UV offsets of the pieces after the original 42-part bell.
VaultCuts.restore_uv_stream(rng.getstate(), original_piece_count=42)


# A votive lectern holds the weapon on the entrance rim.
def clipped(z, x, y, cut, centre=0):
    """Octagonal section with long straight sides and four mitres."""
    return [
        (centre + a, b, z)
        for a, b in (
            (-x + cut, -y),
            (x - cut, -y),
            (x, -y + cut),
            (x, y - cut),
            (x - cut, y),
            (-x + cut, y),
            (-x, y - cut),
            (-x, -y + cut),
        )
    ]


def blade_rest():
    # Flare the foot and the shoulder in opposite directions.
    for sections in (
        [(0, 44, 29.5, 6), (8, 44, 29.5, 6), (12, 40, 25.5, 5)],
        [(12, 38, 24, 5), (16, 38, 24, 5), (24, 32, 19, 5)],
        [(24, 31, 18, 6), (62, 31, 18, 6)],
        [(62, 32, 19, 5), (69, 39, 25, 6)],
    ):
        VaultCuts.loft([clipped(*s) for s in sections], "Granite", 0.85)
    for side in (-1, 1):
        lozenge(side * 31, 0, 43, 9, 16, 3, "Iron")
        lozenge(side * 32, 0, 43, 7, 13, 3, "Bronze")
        lozenge(side * 33, 0, 43, 4, 8, 2.5, "Iron")

    VaultCuts.loft([clipped(z, 38, 24, 6) for z in (69, 71)], "Bronze", 0.35)
    # Turn the stone down into the socket. Leave the cleat shoulder at z=78.
    VaultCuts.loft(
        [
            clipped(71, 41, 26, 6),
            clipped(73, 43, 28, 7),
            clipped(76, 43, 28, 7),
            clipped(78, 41.5, 26.5, 6),
            clipped(78, 38, 9.8, 5, 1.5),
            clipped(76, 37, 8.8, 4, 1.5),
        ],
        "Granite",
        0.32,
        145,
    )
    VaultCuts.loft(
        [clipped(z, 37.5, 9.3, 4.6, 1.5) for z in (75.8, 77.55)], "Bronze", 0.18
    )
    VaultCuts.loft([clipped(z, 36.45, 8.25, 4, 1.5) for z in (77, 77.7)], "Iron", 0.16)

    # The pommel and blade have different low points (Hands/dagger.py).
    for x, seat, half_width in ((-8, 78.54, 1.3), (13, 79.87, 2.65)):
        cheek = [
            (half_width, seat),
            (half_width + 1, seat + 0.95),
            (4.8, seat + 0.95),
            (5.9, 77.5),
        ]
        profile = [(-y, z) for y, z in reversed(cheek)] + cheek
        prism(x, 3.2, profile, "Bronze", 0.19)

    # A small inlaid sun balances the unoccupied end behind the pommel.
    for i in range(8):
        ray = [(1.4, 0), (3.3, -15), (6.6 if i % 2 == 0 else 5, 0), (3.3, 15)]
        solid(
            [
                (
                    -24 + r * math.cos(math.radians(45 * i + a)),
                    r * math.sin(math.radians(45 * i + a)),
                    z,
                )
                for z in (77.4, 77.82)
                for r, a in ray
            ],
            QUAD,
            "Bronze",
            0.06,
        )
    export("BladeRest")


state = rng.getstate()
blade_rest()
# Preserve the UV stream after the original five stones and two lozenges.
VaultCuts.restore_uv_stream(state, original_piece_count=7)


def crossing():
    # Keep the drum below the spoke flags. The hard bed shows through the joints.
    box(0, 0, -10, 20, 20, 18, "Granite", 0)
    lathe([(2, -81), (192, -81), (192, -4), (184, -1), (2, -1)], "Flagstone")

    def pave(points, stone="Flagstone", bevel=0.46):
        VaultCuts.loft(
            [[(x, y, z) for x, y in points] for z in (-4, 0)],
            stone,
            bevel,
            270 if stone == "Flagstone" else 215,
        )

    # The points and their infill share cut lines right down to the bedding.
    def point(r, angle):
        return polar(r, angle, 0)[:2]

    pave([point(27, 22.5 * i) for i in range(16)], "Granite")
    for i in range(16):
        a = 22.5 * i
        b = a + 22.5
        tip = 120 if i % 2 == 0 else 89
        next_tip = 89 if i % 2 == 0 else 120
        pave(
            [point(27, a), point(62, a - 8), point(tip, a), point(62, a + 8)],
            "Granite",
            0.32,
        )
        pave(
            [
                point(27, a),
                point(62, a + 8),
                point(tip, a),
                point(120, (a + b) / 2),
                point(next_tip, b),
                point(62, b - 8),
                point(27, b),
            ]
        )

    # Sweep the paired causeway trims around each pool, with a mitred join.
    for octant in range(8):

        def fit(points, stone="Flagstone", bevel=0.46):
            if octant % 2:
                points = [(y, x) for x, y in points]
            for _ in range(octant // 2):
                points = [(-y, x) for x, y in points]
            pave(points, stone, bevel)

        fit([point(120, 0), (150, 0), (150, 27), point(120, 11.25)])
        fit([point(120, 11.25), (150, 27), (150, 78), (114, 78), point(89, 22.5)])
        fit(
            [
                point(89, 22.5),
                (114, 78),
                (96, 96),
                point(120, 45),
                point(120, 33.75),
            ]
        )
        fit([(150, 78), (150, 82), (116, 82), (114, 78)], "Bronze", 0.38)
        fit([(114, 78), (116, 82), (99, 99), (96, 96)], "Bronze", 0.38)
        fit(
            [(150, 82), (150, 106), (130, 130), (99, 99), (116, 82)],
            "Granite",
            0.95,
        )


state = rng.getstate()
crossing()
# Original centre plug, two rings and sixteen rays preceded the suspension.
VaultCuts.restore_uv_stream(state, original_piece_count=19)
box(0, 0, 811, 62, 62, 36, "Granite", 2)
lathe([(2, 787), (37, 787), (44, 791), (44, 799), (37, 804), (2, 804)], "Granite")
export("Crossing")

# Still water lies 10 cm above the basin paving; the steps remain dry.
vertices = [polar(709, 5 * i, -68) for i in range(72)]
solid(vertices, [list(range(72))], "Iron", 0)
export("BasinWater")
