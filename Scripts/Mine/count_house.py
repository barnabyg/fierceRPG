"""The Count House, the one room in the mine that somebody tried to make comfortable."""

import sys
from pathlib import Path
from random import Random

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402
from Mine.shell import Shell  # noqa: E402

OUT = Path(sys.argv[-1])

rng = Random(4953)
u = rng.uniform
X0, Y0, X1, Y1, Z = -10300, 202, -9700, 702, 963
DOOR, HATCH = (-9900, -9760, 960, 1180), (480, 660, 960, 1180)
INKS = ("58392c", "43453a", "6b5a43", "3d4145", "4c3030", "4f3f30")


def rock():
    room = Shell(
        3,
        (X0, Y0),
        (X1, Y1),
        960,
        1240,
        gaps={"S": [DOOR], "W": [HATCH]},
        relief={"S": 0.3, "W": 0.3, "N": 0.6, "E": 0.6},
        behind=8,
        lamps=[(-10086, 400, 1080), (-9736, 262, 1140)],
        damp=[(-10190, 702, 26)],
        arch=8,
        tone=1.08,
    )
    for side in "EWNS":
        room.wall(side)
    room.over()
    # Earth under the boards shows in the gaps.
    room.floor = lambda x, y: Z - 9
    room.ground()
    room.reveal("W", HATCH)
    kit.export(OUT, "CountRock")


def boards():
    """A plank floor, boarded walls to shoulder height and beams overhead."""
    wood.planks(rng, X0 - 14, Y0 - 32, X1 + 14, Y1 + 14, Z, True, 5, kit.OAK, 24)
    # Boarding. It stops at the openings and has gone from one corner.
    spans = (
        ((X0, Y0 - 4), (DOOR[0], Y0 - 4), (0, -1, 0)),
        ((DOOR[1], Y0 - 4), (X1, Y0 - 4), (0, -1, 0)),
        ((X1 + 4, Y0), (X1 + 4, Y1), (1, 0, 0)),
        ((X0 + 130, Y1 + 4), (X1, Y1 + 4), (0, 1, 0)),
        ((X0 - 4, Y0), (X0 - 4, HATCH[0]), (-1, 0, 0)),
    )
    for a, b, out in spans:
        wood.lagging(rng, (*a, Z), (*b, Z), out, 4, 138, 0.97, kit.OAK)
        rail = [(p[0] - out[0] * 3, p[1] - out[1] * 3, Z + 146) for p in (a, b)]
        kit.board(rng, rail[0], rail[1], 9, 6, tuple(-k for k in out), "8d7353")
    for x in (-10200, -10060, -9920):
        wood.leg(rng, (x, 694, Z - 4), (x, 694, 1236), 9.5, 1)
    for x in (-10200, -10060, -9920, -9745):
        kit.log(
            rng,
            (x, Y0 - 12, 1238),
            (x, Y1 + 12, 1238),
            11,
            rng.choice(kit.OAK),
            taper=0.97,
        )
    for x in (X0 + 8, X1 - 8):
        for y in (Y0 + 8, Y1 - 8):
            wood.leg(rng, (x, y, Z - 4), (x, y, 1236), 9, 1)
    for x in (-9909, -9751):
        kit.log(rng, (x, Y0 + 2, Z - 4), (x, Y0 + 2, 1186), 8, rng.choice(kit.OAK))
    kit.log(rng, (-9930, Y0 + 2, 1190), (-9730, Y0 + 2, 1190), 9, rng.choice(kit.OAK))
    for y in (HATCH[0] - 7, HATCH[1] + 7):
        kit.log(rng, (X0 + 1, y, Z - 4), (X0 + 1, y, 1186), 8, rng.choice(kit.OAK))
    kit.log(
        rng,
        (X0 + 1, HATCH[0] - 26, 1190),
        (X0 + 1, HATCH[1] + 26, 1190),
        9,
        rng.choice(kit.OAK),
    )
    wood.signboard(rng, -10292, 570, 1200, 0, "TO THE STOPE", 15)
    kit.export(OUT, "CountTimber")


def desk():
    x0, y0, x1, y1, top = -10130, 380, -10060, 580, 1044
    wood.planks(rng, x0 - 1, y0 - 3, x1 + 1, y1 + 3, top, False, 5, kit.OAK, 24)
    for y in (392, 568):
        for x in (x0 + 7, x1 - 7):
            kit.log(rng, (x, y, Z - 1), (x, y, top - 5), 5, "8d7353", n=16)
        for h in (14, 62):
            kit.board(
                rng, (x0 + 6, y, Z + h), (x1 - 6, y, Z + h), 11, 4, (0, 1, 0), "9c805d"
            )
    kit.board(
        rng, (x0 + 7, 392, Z + 63), (x0 + 7, 568, Z + 63), 14, 4, (-1, 0, 0), "9c805d"
    )
    kit.board(
        rng, (x1 - 7, 392, Z + 63), (x1 - 7, 568, Z + 63), 14, 4, (1, 0, 0), "9c805d"
    )
    # The open ledger of the barrow watch, a pen, a pot of ink and the brass scales.
    lx, ly = -10096, 510
    wood.box("Strap", (lx, ly, top + 0.9), (36, 50, 1.6), INKS[0])
    for side in (-1, 1):
        rows = [
            [
                (
                    lx + 16 * (1 - 2 * j / 8),
                    ly + side * (0.4 + 22 * i / 12),
                    top + 1.8 + 3.0 * kit.fade(1 - abs(i / 12 - 0.25) * 1.4),
                )
                for i in range(13)
            ]
            for j in range(9)
        ]
        lines = [
            [
                kit.shade(
                    kit.rgb("d8c9a4"),
                    0.62
                    if j in (2, 3, 5, 6) and 2 < i < 11 and (i * 7 + j * 5) % 4
                    else 0.95,
                )
                for i in range(13)
            ]
            for j in range(9)
        ]
        uv = [[(i / 14, j / 10) for i in range(13)] for j in range(9)]
        if side < 0:
            rows = [r[::-1] for r in rows]
            lines = [r[::-1] for r in lines]
            uv = [r[::-1] for r in uv]
        rows = [r[::-1] for r in rows]
        lines = [r[::-1] for r in lines]
        uv = [r[::-1] for r in uv]
        kit.surface("Canvas", rows, uv, lines)
    kit.bar(
        [
            (lx - 22, ly + 30, top + 0.8),
            (lx - 8, ly + 36, top + 1.2),
            (lx + 2, ly + 41, top + 3),
        ],
        [0.3, 0.6, 1.6],
        "d9d0ba",
        finish="Canvas",
        flat=0.4,
    )
    kit.jar((-10116, 548, top), 3.6, "3f4650")
    scales(-10092, 445, top)
    for k in range(4):
        wood.box(
            "Strap",
            (-10114, 473, top + 2.4 + 4.6 * k),
            (17, 24, 4.4),
            INKS[k],
            u(-0.2, 0.2),
        )
    # A stool, pushed back as somebody got up.
    seat = (-10186, 462, Z + 46)
    kit.log(rng, (seat[0], seat[1], seat[2] - 5), seat, 17, "9c805d", n=26, step=5)
    for k in range(3):
        a = 2.1 * k
        from_, to = (
            kit.Vector((9 * kit.cos(a), 9 * kit.sin(a), -4)),
            kit.Vector((17 * kit.cos(a), 17 * kit.sin(a), -47)),
        )
        kit.log(
            rng,
            tuple(kit.Vector(seat) + from_),
            tuple(kit.Vector(seat) + to),
            2.6,
            "8d7353",
            n=12,
        )


def scales(x, y, z):
    """For weighing ore samples."""
    wood.box("MineTimber", (x, y, z + 2), (15, 30, 4), "7f6a51")
    kit.bar([(x, y, z + 3), (x, y, z + 32)], [1.5, 0.9], "d8b06a", finish="Brass")
    kit.bar(
        [
            (x, y - 17, z + 29),
            (x, y - 8, z + 31.5),
            (x, y, z + 32),
            (x, y + 8, z + 32.5),
            (x, y + 17, z + 35),
        ],
        0.7,
        "d8b06a",
        finish="Brass",
    )
    for side, high in ((-1, 29), (1, 35)):
        c = y + side * 17
        for k in range(3):
            a = 2.1 * k
            kit.bar(
                [
                    (x, c, z + high),
                    (x + 6.4 * kit.cos(a), c + 6.4 * kit.sin(a), z + high - 20),
                ],
                0.18,
                "b7965a",
                finish="Brass",
                n=5,
            )
        for r, h in ((6.6, 20), (4.6, 21.4), (2.2, 22)):
            kit.bar(
                [(x, c, z + high - h - 0.5), (x, c, z + high - h + 0.3)],
                r,
                "d8b06a",
                finish="Brass",
                n=20,
            )
    kit.stone(rng, (x, y - 17, z + 11), 3.6, "6f9f86", flat=0.8)


def shelves():
    """Ledgers for every year that the mine was worked."""
    for h in (1010, 1060, 1110, 1158):
        kit.board(
            rng,
            (-9716, 326, h + 2.5),
            (-9716, 644, h + 2.5),
            30,
            4,
            (0, 0, 1),
            "9c805d",
        )
    for y in (328, 485, 642):
        kit.board(rng, (-9716, y, Z), (-9716, y, 1172), 30, 4, (0, 1, 0), "8d7353")
    for shelf in (1014.5, 1064.5, 1114.5):
        for a, b in ((334, 480), (491, 636)):
            spine = a + u(2, 20)
            while spine < b - 8:
                thick, tall = u(3.5, 8), u(24, 38)
                if rng.random() < 0.13:
                    spine += u(10, 30)
                    continue
                deep = u(20, 26)
                wood.box(
                    "Strap",
                    (-9717, spine + thick / 2, shelf + tall / 2),
                    (deep, thick, tall),
                    rng.choice(INKS),
                )
                # The pages, seen from above.
                wood.box(
                    "Canvas",
                    (-9715, spine + thick / 2, shelf + tall / 2 + 0.3),
                    (deep - 6, thick * 0.7, tall),
                    "b8a988",
                )
                spine += thick + 0.5
    for y in (360, 402, 560):
        kit.jar((-9716, y, 966), u(8, 11), rng.choice(("8a5f43", "9b7352", "76553f")))
    kit.export(OUT, "CountShelves")


def belongings():
    # Nine coats would have hung here. Two were left, and the rest went down.
    kit.board(
        rng,
        (-10290, Y0 + 2.5, 1132),
        (-9940, Y0 + 2.5, 1132),
        12,
        4,
        (0, 1, 0),
        "8d7353",
    )
    for k in range(9):
        x = -10270 + 39 * k
        kit.bar(
            [(x, Y0 + 3, 1132), (x, Y0 + 13, 1133), (x, Y0 + 17, 1137)],
            1.3,
            "bca283",
            finish="MineTimber",
            n=9,
        )
    wood.cloth(rng, (-10231, Y0 + 12, 1136), 56, 104, (0, 1, 0), "6d6250")
    wood.cloth(rng, (-10036, Y0 + 12, 1136), 50, 92, (0, 1, 0), "565b52", 4)
    # The pay chest, empty and open.
    wood.crate(rng, -9812, 640, -9740, 688, Z, 1002, lid=False)
    kit.board(rng, (-9814, 690, 1018), (-9738, 690, 1018), 44, 4, (0, -1, 0), "9c805d")
    for x in (-9798, -9754):
        kit.bar([(x, 639, Z + 2), (x, 638, 1000)], 2.6, wood.IRON, flat=0.3)
        kit.bar([(x, 687, 998), (x, 687, 1036)], 2.6, wood.IRON, flat=0.3)
    # A map of the workings, pinned over the boards.
    wide = [(-9990 + 9 * i) for i in range(11)]
    rows = [
        [(x, 693 - 1.2 * kit.fractal(x / 20, j, 3), 1060 + 9 * j) for x in wide[::-1]]
        for j in range(8)
    ]
    ink = [
        [
            kit.shade(
                kit.rgb("d2c094"),
                0.5 if (i + 2 * j) % 7 == 0 or abs(i - j) == 1 else 0.92,
            )
            for i in range(11)
        ]
        for j in range(8)
    ]
    uv = [[(i / 11, j / 8) for i in range(11)] for j in range(8)]
    kit.surface("Canvas", [r[::-1] for r in rows], uv, ink)


rock()
boards()
shelves()
desk()
belongings()
kit.export(OUT, "CountGear")
