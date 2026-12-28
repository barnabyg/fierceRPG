"""The rooms of Orm's House. Blender runs it with a folder and the name of one room."""

import sys
from math import cos, pi, sin
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from House import build as b  # noqa: E402
from House.build import CHAR, OAK, Room, chair, cobweb, cupboard, table  # noqa: E402
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402

OUT, ROOM = Path(sys.argv[-2]), sys.argv[-1]
UP, DOWN = 360, -320
DOOR = 215


def paper(x, y, z, size=(24, 32), yaw=0.0, tint="cbbd99"):
    wood.box("Canvas", (x, y, z + 0.35), (*size, 0.7), tint, yaw)


def notice(room, side, along, z, wide, high):
    inward = tuple(-k for k in b.OUT[side]) + (0,)
    p = room.at(side, along, z, -3)
    kit.board(
        room.rng,
        (p[0], p[1], z - high / 2),
        (p[0], p[1], z + high / 2),
        wide,
        3.4,
        inward,
        "8a7250",
    )
    q = room.at(side, along, z, -5.2)
    size = (
        (0.6, wide - 16, high - 14) if b.OUT[side][0] else (wide - 16, 0.6, high - 14)
    )
    wood.box("Canvas", q, size, "c4b48c")
    for k in range(7):
        line = room.at(
            side, along + (3 if k == 6 else 0), z + high / 2 - 18 - 9 * k, -5.7
        )
        wide_ = (wide - 30) * (0.55 if k == 6 else 0.8 + 0.2 * kit.cell(k, 3))
        ink = (0.3, wide_, 2) if b.OUT[side][0] else (wide_, 0.3, 2)
        wood.box("Strap", line, ink, "2a221b")


def hall():
    x: float
    y0: float
    z: float
    room = Room(
        51,
        (0, 0, 0),
        (900, 1170, 720),
        {
            "E": [(300, 420, 0, DOOR), (880, 1000, UP, UP + 210)],
            "W": [(880, 1000, UP, UP + 210)],
            "N": [(160, 290, UP, UP + 210)],
        },
        burned=[(40, 420, 150, 300), (120, 640, 380, 190)],
    )
    for side in "EWNS":
        room.wall(side)
    room.flags()
    room.ceiling(every=146, depth=24)
    # All the rooms stand in this.
    b.night((-990, -60, -400), (1780, 2880, 800))
    b.export(OUT, "HallStone")

    rng = room.rng
    for side in "EWNS":
        room.panelling(side)
    room.frame("E", room.gaps["E"][0])
    for side in "EWN":
        room.frame(side, room.gaps[side][-1])
    # The gallery: boards, joists, the beam at its edge, two posts and a rail.
    room.boards(True, (0, 800, 900, 1170), UP)
    for k in range(9):
        x = 14 + 109 * k
        kit.board(
            rng,
            (x, 806, UP - 14),
            (x, 1174, UP - 14),
            11,
            17,
            (0, 0, -1),
            room.tint((x, 850, UP)),
        )
    kit.board(
        rng, (-4, 806, UP - 16), (904, 806, UP - 16), 24, 13, (0, -1, 0), "523e2d"
    )
    for x in (300, 620):
        kit.board(rng, (x, 820, 0), (x, 820, UP - 27), 22, 22, (0, -1, 0), "5e4732")
        for z in (14, UP - 44):
            kit.board(
                rng, (x - 17, 820, z), (x + 17, 820, z), 26, 32, (0, -1, 0), "523e2d"
            )
        for way in (-1, 1):
            kit.board(
                rng,
                (x + way * 12, 820, UP - 96),
                (x + way * 66, 820, UP - 32),
                13,
                11,
                (0, -1, 0),
                "523e2d",
            )
    posts = (146, 330, 520, 710, 890)
    for x in posts:
        b.turned(rng, (x, 806, UP), 112, 6.2, room.tint((x, 806, UP)))
        kit.stone(rng, (x, 806, UP + 117), 7, "523e2d", finish="MineTimber", flat=1)
    kit.board(
        rng, (142, 806, UP + 100), (896, 806, UP + 100), 11, 6, (0, 0, 1), "5e4732"
    )
    kit.board(rng, (142, 806, UP + 12), (896, 806, UP + 12), 7, 5, (0, 0, 1), "5e4732")
    for k in range(48):
        x = 160 + 15.5 * k
        if (
            min(abs(x - p) for p in posts) > 7
            and (x > 210 or k % 3)
            and k not in (20, 21, 33)
        ):
            b.turned(rng, (x, 806, UP + 13), 85, 2.5, room.tint((x, 806, UP)))
    # Burned ends of the rail where the stair came up.
    kit.board(
        rng,
        (142, 806, UP + 98),
        (104, 800, UP + 84),
        9,
        5,
        (0, 0, 1),
        CHAR[0],
        broken=True,
        splinter=10,
    )

    # The main stair. Five steps are left of it, then the burned strings and what fell.
    for k in range(5):
        y0, z = 100 + 30 * k, 18.0 * (k + 1)
        wood.step(rng, 14, y0, 150, y0 + 34, z, 20, True, "ES")
    for x in (16, 148):
        kit.board(
            rng,
            (x, 92, 8),
            (x, 262 + (40 if x > 100 else 90), 118 if x > 100 else 148),
            24,
            6,
            (1, 0, 0),
            CHAR[1],
            broken=True,
            splinter=10,
        )
        # The marks of the rest go on up the wall.
    kit.board(
        rng,
        (5, 330, 178),
        (5, 560, 318),
        22,
        5,
        (1, 0, 0),
        CHAR[1],
        broken=True,
        splinter=10,
    )
    b.turned(rng, (152, 96, 0), 118, 7.5, "523e2d")
    kit.stone(rng, (152, 96, 124), 9, "523e2d", finish="MineTimber", flat=1)
    for k in range(3):
        b.turned(
            rng,
            (151, 122 + 34 * k, 20 + 20 * k),
            78 - 12 * k,
            2.6,
            room.tint((151, 122 + 60 * k, 60)),
        )
    for _ in range(34):
        x, y, a = rng.uniform(18, 170), rng.uniform(270, 600), rng.uniform(0, pi)
        long = rng.uniform(22, 78)
        z = 5 + 26 * max(0, 1 - abs(y - 430) / 150) * rng.random()
        tilt = rng.uniform(-14, 16)
        kit.board(
            rng,
            (x - long / 2 * cos(a), y - long / 2 * sin(a), z - tilt),
            (x + long / 2 * cos(a), y + long / 2 * sin(a), z + tilt),
            rng.uniform(7, 15),
            rng.uniform(2.5, 6),
            (0.2, 0.1, 1),
            rng.choice(CHAR),
            broken=True,
            splinter=10,
        )
    wood.mound(
        rng,
        (84, 420, 0),
        (80, 170),
        20,
        60,
        sizes=(3, 11),
        tints=("2a2725", "3b3734", "1f1c1a"),
        dirt=False,
    )

    def ash(x, y):
        far = ((x - 84) / 84) ** 2 + ((y - 420) / 178) ** 2
        z = 17 * kit.fade(1 - far) - 3 + 3 * kit.fractal(x / 13, y / 13, 7)
        return (
            (x, y, z),
            (x / 150, y / 150),
            (
                *kit.shade(
                    kit.rgb("3b3734"), 0.7 + 0.4 * kit.fractal(x / 22, y / 22, 3)
                ),
                0.9,
            ),
        )

    b.sheet(
        "MineGround", b.grid(4, 166, step=6), b.grid(244, 596, step=6), ash, (0, 0, 1)
    )
    b.export(OUT, "HallTimber")

    # The inside of the front door.
    for k in range(6):
        x = 392 + 23.4 * k
        kit.board(rng, (x, 4, 2), (x, 4, 222), 22.6, 5, (0, 1, 0), OAK[k % 3])
    for z in (40, 112, 186):
        kit.board(rng, (384, 8, z), (516, 8, z), 15, 4, (0, 1, 0), "523e2d")
        kit.bar([(384, 11, z), (500, 11, z)], 2.6, wood.IRON, flat=0.3)
    for x in (376, 524):
        kit.board(rng, (x, 5, 0), (x, 5, 236), 16, 12, (0, 1, 0), "523e2d")
    kit.board(rng, (366, 6, 240), (534, 6, 240), 22, 14, (0, 1, 0), "523e2d")
    kit.bar(b.circle((497, 14, 108), 5, 14), 0.9, "7d746d")
    room.window("S", 170, 430, 100, 170)
    room.window("S", 730, 430, 100, 170)
    room.window("S", 730, 128, 92, 120, hanging=False)
    notice(room, "E", 560, 150, 74, 84)
    # A long case clock that stopped, a bench and a pair of boots by the door.
    kit.board(rng, (882, 700, 0), (882, 700, 188), 44, 30, (-1, 0, 0), "5e4732")
    kit.board(rng, (880, 700, 188), (880, 700, 226), 54, 36, (-1, 0, 0), "523e2d")
    wood.box("Canvas", (861, 700, 206), (1, 28, 28), "b5a98a")
    for a, long in ((0.4, 10), (2.0, 7)):
        kit.bar(
            [(860, 700, 206), (860, 700 + long * sin(a), 206 + long * cos(a))],
            0.5,
            "1f1b18",
        )
    wood.box("Brass", (866, 700, 90), (2, 15, 15), "a88a52")
    table(rng, (610, 1140, 0), (170, 40), 47)
    for x in (560, 578):
        kit.bar(
            [(x, 40, 0), (x, 42, 13), (x, 42, 34)],
            [5, 5, 5.6],
            "34271f",
            finish="Strap",
            n=12,
        )
        kit.bar([(x, 42, 4), (x, 62, 4)], [5.2, 4.2], "34271f", finish="Strap", n=12)
    # The portrait of the two of them, on the wall of the gallery.
    x, z = 620, UP + 150
    for dx in (-52, 52):
        kit.board(
            rng,
            (x + dx, 1165, z - 64),
            (x + dx, 1165, z + 64),
            11,
            6,
            (0, -1, 0),
            "8f713a",
        )
    for dz in (-62, 62):
        kit.board(
            rng,
            (x - 57, 1164, z + dz),
            (x + 57, 1164, z + dz),
            11,
            7,
            (0, -1, 0),
            "8f713a",
        )

    def picture(u, v):
        s, t = (u - x) / 46, (v - z) / 56
        ground = kit.mix(
            kit.rgb("2b2a22"),
            kit.rgb("50442c"),
            kit.fade(0.7 - (s * s + (t - 0.2) ** 2)),
        )
        colour = ground
        # Orm behind, in black. Eira in front with the candle.
        if abs(s + 0.24) < 0.42 - 0.24 * kit.fade((t + 0.05) * 2.4) and t < 0.42:
            colour = kit.rgb("17161a")
        if ((s + 0.24) / 0.15) ** 2 + ((t - 0.55) / 0.17) ** 2 < 1:
            colour = kit.rgb("b08a6a")
        if ((s + 0.24) / 0.17) ** 2 + ((t - 0.66) / 0.12) ** 2 < 1 and t > 0.62:
            colour = kit.rgb("2c211a")
        if abs(s - 0.3) < 0.3 - 0.2 * kit.fade((t + 0.55) * 1.9) and t < 0.02:
            colour = kit.rgb("7d8896")
        if ((s - 0.3) / 0.15) ** 2 + ((t - 0.12) / 0.17) ** 2 < 1:
            colour = kit.rgb("cfa585")
        if ((s - 0.3) / 0.18) ** 2 + ((t - 0.2) / 0.15) ** 2 < 1 and t > 0.17:
            colour = kit.rgb("c9a45e")
        if abs(s - 0.62) < 0.035 and -0.16 < t < 0.1:
            colour = kit.rgb("ded3b6")
        glow = kit.fade(1 - ((s - 0.62) ** 2 + (t - 0.17) ** 2) * 26)
        colour = kit.mix(colour, (1, 0.86, 0.5), glow)
        crack = 0.88 + 0.12 * kit.fractal(u / 3, v / 3, 4)
        return (
            (u, 1165, v),
            ((u - x) / 90, (v - z) / 90),
            (*kit.shade(colour, 1.9 * crack), 0.6),
        )

    b.sheet(
        "Canvas",
        b.grid(x - 47, x + 47, step=1.5),
        b.grid(z - 57, z + 57, step=1.5),
        picture,
        (0, -1, 0),
    )
    wood.box("Brass", (x, 1160, z - 72), (34, 1.4, 7), "a88a52")
    for x_, y_, way in ((896, 6, -1), (4, 1166, 1)):
        for z_ in (716,):
            cobweb(rng, (x_, y_, z_), (way, 0, 0), (0, 0, -1), 110)
    cobweb(rng, (896, 1160, 324), (-1, 0, 0), (0, 0, -1), 80)
    cobweb(rng, (312, 812, 330), (1, 0, 0), (0, 0, -1), 60)
    b.export(OUT, "HallThings")


def dining():
    y: float
    room = Room(
        61,
        (930, 0, 0),
        (1700, 800, 300),
        {"W": [(300, 420, 0, DOOR)], "N": [(1200, 1320, 0, DOOR)]},
        tone=0.95,
    )
    for side in "EWNS":
        room.wall(side)
    room.ceiling()
    b.export(OUT, "DiningStone")
    rng = room.rng
    room.boards(True)
    for side in "EWNS":
        room.panelling(side, 118)
    room.frame("W", room.gaps["W"][0], False)
    room.frame("N", room.gaps["N"][0])
    b.export(OUT, "DiningTimber")

    table(rng, (1315, 330, 0), (360, 110), 78)
    cloth = "9c968a"
    wood.spread(rng, 1140, 282, 1490, 378, 78, cloth, 0.7)
    for y, way in ((276, -1), (384, 1)):
        wood.cloth(rng, (1315, y - way * 2, 80), 352, 24, (0, way, 0), cloth, 9)
    # Two places are laid, both with care. The small cup is Eira's.
    for x, y, a in ((1455, 330, 0), (1380, 300, pi / 2)):
        kit.bar(
            [(x, y, 79), (x, y, 80.6)], [11, 13], "b9b4a4", finish="MineGround", n=26
        )
        kit.bar(
            [(x, y, 80.7), (x, y, 81)], [8.6, 8.8], "8f8a7d", finish="MineGround", n=26
        )
        for hand in (-1, 1):
            dx, dy = hand * 17 * sin(a), hand * 17 * cos(a)
            c, s = cos(a), sin(a)
            kit.bar(
                [
                    (x + dx + 10 * c, y + dy - 10 * s, 79.6),
                    (x + dx - 10 * c, y + dy + 10 * s, 79.6),
                ],
                [0.5, 1.1],
                "b5b1a8",
                flat=0.4,
                n=8,
            )
    kit.bar(
        [(1428, 358, 79), (1428, 358, 80), (1428, 358, 88), (1428, 358, 97)],
        [4, 1.2, 1.4, 4.6],
        "a9a69c",
        n=16,
    )
    kit.bar([(1358, 318, 79), (1358, 318, 86)], [2.8, 3.4], "a9a69c", n=16)
    for x, y, yaw, fallen in (
        (1525, 330, pi, False),
        (1380, 236, pi / 2, False),
        (1210, 238, pi / 2, False),
        (1300, 426, -pi / 2, False),
        (1160, 470, 0.6, True),
        (1090, 330, 0.15, False),
    ):
        chair(rng, (x, y, 0), yaw, fallen=fallen)
    # The sideboard against the east wall.
    kit.board(rng, (1632, 418, 93), (1632, 642, 93), 78, 5, (0, 0, 1), "523e2d")
    for y in (424, 530, 636):
        kit.board(rng, (1630, y, 0), (1630, y, 91), 68, 5, (0, 1, 0), "5e4732")
    for y0, y1 in ((426, 528), (532, 634)):
        for k in range(4):
            y = y0 + (y1 - y0) * (k + 0.5) / 4
            kit.board(
                rng,
                (1597, y, 5),
                (1597, y, 88),
                (y1 - y0) / 4 - 0.6,
                3,
                (-1, 0, 0),
                OAK[k % 3],
            )
        kit.stone(
            rng, (1594, (y0 + y1) / 2 + 6, 52), 2, "8f713a", finish="Brass", flat=1
        )
    for y in (448, 470, 588):
        kit.jar((1642, y, 95.5), 8, "7c6f5e")
    # A cold fireplace, swept clean.
    for y in (120, 260):
        kit.board(rng, (1692, y, 0), (1692, y, 150), 26, 30, (-1, 0, 0), "807a70")
    kit.board(rng, (1690, 96, 158), (1690, 284, 158), 24, 38, (0, 0, 1), "523e2d")
    wood.box("Strap", (1697, 190, 72), (4, 116, 144), "0f0e0d")
    room.window("S", 1130, 112, 100, 140)
    room.window("S", 1450, 112, 100, 140)
    cobweb(rng, (1696, 794, 296), (0, -1, 0), (0, 0, -1), 90)
    cobweb(rng, (934, 6, 296), (0, 1, 0), (0, 0, -1), 90)
    cobweb(rng, (1230, 384, 77), (1, 0, 0), (0, 0, -1), 40)
    b.export(OUT, "DiningThings")


def kitchen():
    y: float
    room = Room(
        71,
        (930, 830, 0),
        (1700, 1500, 300),
        {
            "S": [(1200, 1320, 0, DOOR)],
            "W": [(1200, 1350, 0, DOOR)],
            "N": [(1500, 1640, 0, DOOR)],
        },
        burned=[(1700, 1165, 190, 26)],
        tone=0.92,
    )
    for side in "EWNS":
        room.wall(side)
    room.flags(size=(62, 62))
    room.ceiling(along_x=False)
    # The chimney breast, over a deep hearth.
    rng = room.rng
    breast = Room(72, (1610, 1060, 0), (1700, 1270, 300))
    for y0, y1, z0, z1 in (
        (1060, 1100, 0, 300),
        (1230, 1270, 0, 300),
        (1100, 1230, 170, 300),
    ):

        def place(u, v):
            lump = 1.4 * kit.fractal(u / 14, v / 14, 6)
            dark = kit.fade((v - 130) / 60) * kit.fade(1 - abs(u - 1165) / 90)
            tone = kit.mix(
                kit.shade(
                    kit.rgb("9b9184"), 0.8 + 0.2 * kit.fractal(u / 30, v / 30, 2)
                ),
                kit.rgb("191613"),
                0.8 * dark,
            )
            return (1610 + lump, u, v), (u / 120, v / 120), tone

        b.sheet(
            "Block", b.grid(y0, y1, step=6), b.grid(z0, z1, step=6), place, (-1, 0, 0)
        )
    for y, way in ((1060, -1), (1270, 1), (1100, 1), (1230, -1)):

        def side_(u, v, y=y):
            tone = kit.shade(
                kit.rgb("8b8275" if y in (1060, 1270) else "2c2825"),
                0.8 + 0.2 * kit.fractal(u / 30, v / 30, 2),
            )
            return (u, y + kit.fractal(u / 14, v / 14, 6), v), (u / 120, v / 120), tone

        b.sheet(
            "Block",
            b.grid(1610, 1700, step=8),
            b.grid(0, 300, step=8),
            side_,
            (0, way, 0),
        )
    b.sheet(
        "Block",
        b.grid(1610, 1700, step=10),
        b.grid(1100, 1230, step=10),
        lambda u, v: ((u, v, 171), (u / 100, v / 100), kit.rgb("1a1715")),
        (0, 0, -1),
    )
    del breast
    kit.board(rng, (1606, 1052, 178), (1606, 1278, 178), 22, 14, (-1, 0, 0), "3a2e24")
    b.export(OUT, "KitchenStone")

    for gap, side in (
        (room.gaps["S"][0], "S"),
        (room.gaps["W"][0], "W"),
        (room.gaps["N"][0], "N"),
    ):
        room.frame(side, gap, side != "S")
    b.export(OUT, "KitchenTimber")

    # The table that the cook wrote at.
    table(rng, (1065, 980, 0), (110, 200), 80, "86704f")
    chair(rng, (1150, 985, 0), pi * 0.94, "755a40")
    wood.box("Strap", (1065, 1000, 81), (32, 44, 1.4), "3b2527", 0.12)
    for hand in (-1, 1):
        for k in range(4):
            wood.box(
                "Canvas",
                (1065, 1000 + hand * 10.5, 82 + 0.5 * k),
                (28 - k * 0.6, 19 - k * 0.6, 0.6),
                "cdbf9b",
                0.12,
            )
    for hand in (-1, 1):
        for k in range(8 if hand < 0 else 4):
            wood.box(
                "Strap",
                (1054 + 2.9 * k, 1000 + hand * 10.5, 84),
                (0.7, 13, 0.1),
                "4a4032",
                0.12,
            )
    kit.jar((1086, 1030, 80), 3.2, "2e3338")
    # Raw turnips, which was the last dinner.
    wood.bowl((1050, 928, 80), 15, "8d7353")
    for dx, dy, dz in ((-5, 0, 6), (5, 3, 6), (0, -5, 7), (1, 2, 12)):
        kit.stone(
            rng,
            (1050 + dx, 928 + dy, 80 + dz),
            5.4,
            "a08f8a",
            finish="MineGround",
            flat=0.9,
        )
    cupboard(rng, (1150, 1458, 0), (1400, 1499, 200), "S", rows=4, fill=b.crockery(rng))
    # Pans over the hearth, a stock of wood that nobody was allowed to burn, and a bucket gone dry.
    kit.bar([(1602, 1080, 226), (1602, 1250, 226)], 1.4, wood.IRON)
    for k, y in enumerate((1096, 1130, 1168, 1204, 1236)):
        r = (9, 11, 13, 10, 8)[k]
        kit.bar(
            [(1600, y, 226), (1598, y, 222), (1598, y, 212 - r)], 0.9, wood.IRON, n=8
        )
        kit.bar(
            [(1599, y, 206 - 2 * r), (1593, y, 206 - 2 * r)],
            [r, r * 0.92],
            ("9a6a4a", "4d4742")[k % 2],
            finish=("Copper", "Forged")[k % 2],
            n=22,
        )
    for row, count in ((0, 6), (1, 5), (2, 4)):
        for k in range(count):
            y = 1300 + 15 * k + 7.5 * row
            kit.log(
                rng,
                (1640 + rng.uniform(-6, 4), y, 8 + 13 * row),
                (1696, y, 8 + 13 * row),
                7.2,
                "77664f",
                n=14,
            )
    # Flour, long since eaten.
    for x in (1440, 1508):
        barrel(rng, x, 868, 0, 30, 86)
    kit.board(rng, (1418, 868, 89), (1462, 868, 89), 50, 3, (0, 0, 1), "86704f")
    for k in range(5):
        x = 990 + 26 * k
        kit.bar(
            [(x, 1492, 210), (x, 1488, 196), (x + 1, 1486, 176)],
            [0.7, 0.7, 4.6 - 0.4 * k],
            ("6a6b48", "7a6a45", "5e5a3e")[k % 3],
            finish="Canvas",
            n=9,
        )
    kit.bar([(976, 1495, 211), (1110, 1495, 211)], 1.2, wood.IRON)
    room.window("E", 940, 118, 80, 110, hanging=False)
    cobweb(rng, (934, 836, 296), (0, 1, 0), (0, 0, -1), 90)
    cobweb(rng, (1694, 1494, 296), (-1, 0, 0), (0, 0, -1), 80)
    b.export(OUT, "KitchenThings")


def stair():
    room = Room(
        81,
        (150, 1200, 0),
        (900, 1350, 600),
        {"E": [(1200, 1350, 0, DOOR)], "S": [(160, 290, UP, UP + 210)]},
        tone=0.85,
    )
    for side in "EWNS":
        room.wall(side)
    room.flags((840, 1200, 900, 1350))
    room.ceiling(every=75, along_x=False, depth=14)
    b.export(OUT, "StairStone")
    rng = room.rng
    count = 20
    for k in range(count):
        x1 = 860 - 28 * k
        z = UP * (k + 1) / count
        wood.step(rng, x1 - 31, 1201, x1, 1349, z, UP / count + 3, False, "E")
    room.boards(True, (150, 1200, 302, 1350), UP)
    # A rope to hold on by.
    line = [
        (850 - 55 * k, 1342 - 2 * (k % 2), 92 + UP * (10 + 55 * k) / 560 - 6 * (k % 2))
        for k in range(11)
    ]
    wood.rope(line, 1.8)
    for p in line[::2]:
        kit.bar([(p[0], 1349, p[2] + 2), (p[0], 1341, p[2] + 1)], 1.3, wood.IRON, n=8)
    room.frame("S", room.gaps["S"][0], False)
    kit.board(rng, (892, 1194, 222), (892, 1356, 222), 18, 6, (-1, 0, 0), "523e2d")
    b.export(OUT, "StairTimber")


def eira():
    x: float
    room = Room(
        91,
        (930, 500, UP),
        (1600, 1170, 700),
        {"W": [(880, 1000, UP, UP + 210)]},
        burned=[(1190, 500, UP + 80, 210)],
    )
    for side in "EWNS":
        room.wall(side)
    room.ceiling()
    b.export(OUT, "EiraStone")
    rng = room.rng
    room.boards(True)
    for side in "EWNS":
        room.panelling(side, 88)
    room.frame("W", room.gaps["W"][0])
    b.export(OUT, "EiraTimber")

    # Her window. The panes went in the fire, and what is left of one curtain hangs by it.
    room.window("S", 1250, UP + 96, 110, 140, shut=False, hanging=False)
    kit.board(
        rng, (1186, 492, UP + 95), (1316, 492, UP + 95), 26, 5, (0, 0, 1), CHAR[2]
    )
    kit.bar([(1160, 510, UP + 258), (1340, 510, UP + 258)], 1.3, "2a2624")
    wood.cloth(rng, (1172, 508, UP + 256), 30, 74, (0, 1, 0), "1c1817", 3)
    wood.cloth(rng, (1322, 508, UP + 256), 34, 168, (0, 1, 0), "6e5a58", 3)
    # The bed, made.
    x0, y0, x1, y1 = 1474, 944, 1596, 1158
    for y in (y0, y1):
        for x in (x0 + 5, x1 - 5):
            b.turned(rng, (x, y, UP), 78 if y == y0 else 112, 4.6, "755a40")
        kit.board(
            rng,
            (x0 + 4, y, UP + (52 if y == y0 else 74)),
            (x1 - 4, y, UP + (52 if y == y0 else 74)),
            34 if y == y0 else 58,
            4,
            (0, 1, 0),
            "755a40",
        )
    for x in (x0 + 4, x1 - 4):
        kit.board(rng, (x, y0, UP + 32), (x, y1, UP + 32), 18, 4, (1, 0, 0), "755a40")
    wood.box("Canvas", (1535, 1050, UP + 44), (110, 206, 16), "b3a994")
    wood.spread(rng, 1470, 946, 1600, 1100, UP + 52, "7a8496", 3)
    wood.spread(rng, 1500, 1112, 1572, 1150, UP + 54, "c8c0ae", 7)
    # A chest, a shelf of toys, a small chair, and a row of candle ends.
    wood.crate(rng, 1300, 1112, 1400, 1166, UP, UP + 46)
    kit.board(
        rng, (1010, 1163, UP + 140), (1180, 1163, UP + 140), 20, 4, (0, 0, 1), "755a40"
    )
    for k, (x, tint) in enumerate(
        ((1030, "8a5f43"), (1062, "5b6a72"), (1150, "7c6f5e"))
    ):
        kit.jar((x, 1160, UP + 142), 6 - k * 0.6, tint)
    wood.box("MineTimber", (1106, 1160, UP + 152), (20, 8, 9), "a98d69")
    for dx in (-7, 7):
        for dz in (-6,):
            wood.box(
                "MineTimber",
                (1106 + dx, 1160, UP + 146 + dz * 0.2),
                (2.4, 7, 8),
                "8d7353",
            )
    kit.bar(
        [(1115, 1160, UP + 156), (1119, 1160, UP + 165), (1124, 1160, UP + 163)],
        [2.6, 2.4, 1.6],
        "a98d69",
        finish="MineTimber",
        n=9,
    )
    for k in range(13):
        x = 1200 + 8 * (k % 7) + rng.uniform(-2, 2)
        if 1240 < x < 1270:
            continue
        kit.bar(
            [
                (x, 487 + 5 * (k // 7), UP + 97.5),
                (x, 487 + 5 * (k // 7), UP + 99.5 + 2.4 * rng.random()),
            ],
            [1.9, 1.4],
            "d6c9a6",
            finish="Canvas",
            n=10,
        )
    # The stool that she sits on is part of her. A drawing is pinned over the bed.
    paper_z = UP + 165
    wood.box("Canvas", (1596.5, 1040, paper_z), (0.6, 40, 30), "d8cba6")
    for p in (
        ((-12, -10), (-12, 4)),
        ((-12, 4), (-4, 11)),
        ((-4, 11), (4, 4)),
        ((4, 4), (4, -10)),
        ((-12, -10), (4, -10)),
        ((10, -10), (10, 0)),
        ((14, -10), (14, -3)),
    ):
        kit.bar(
            [(1595.6, 1040 + q[0], paper_z + q[1]) for q in p],
            0.45,
            "3a2f25",
            finish="Strap",
            n=5,
        )
    b.export(OUT, "EiraThings")


def study():
    room = Room(
        101,
        (-930, 300, UP),
        (-30, 1200, 700),
        {"E": [(880, 1000, UP, UP + 210)]},
        tone=0.86,
    )
    for side in "EWNS":
        room.wall(side)
    room.ceiling(depth=24)
    b.export(OUT, "StudyStone")
    rng = room.rng
    room.boards(True)
    for side in "EWNS":
        room.panelling(side, 128)
    room.frame("E", room.gaps["E"][0], False)
    # A threadbare carpet where he walks.
    n = 40

    def rug(u, v):
        s, t = (u + 480) / 260, (v - 770) / 190
        edge = max(abs(s), abs(t))
        band = 0.8 < edge < 0.9
        wear = kit.fade(1 - abs((s * s + t * t) ** 0.5 - 0.55) * 4) * 0.6
        colour = kit.rgb("8a6f45") if band else kit.rgb("4a2a2a")
        if not band and (int((s + 2) * 9) + int((t + 2) * 7)) % 4 == 0 and edge < 0.78:
            colour = kit.rgb("5a4a3a")
        colour = kit.mix(colour, kit.rgb("77695a"), wear)
        high = 0.7 + 0.5 * kit.fractal(u / 30, v / 30, 3)
        return (
            (u, v, UP + high),
            (u / 24, v / 24),
            kit.shade(colour, 0.85 + 0.2 * kit.fractal(u / 9, v / 9, 1)),
        )

    b.sheet(
        "Canvas",
        b.grid(-740, -220, step=520 / (3 * n)),
        b.grid(580, 960, step=380 / (2 * n)),
        rug,
        (0, 0, 1),
    )
    b.export(OUT, "StudyTimber")

    table(rng, (-480, 385, UP), (220, 90), 78, "4a3626")
    chair(rng, (-480, 470, UP), -pi / 2, "4a3626")
    wood.box("Strap", (-470, 385, UP + 79.5), (60, 42, 1.6), "2f3830")
    paper(-484, 384, UP + 80, yaw=0.2)
    paper(-462, 390, UP + 80.6, yaw=-0.3)
    for k in range(4):
        wood.box(
            "Strap", (-556, 380, UP + 81 + 5 * k), (28, 20, 4.6), b.INKS[k], 0.1 * k
        )
    # A lamp without oil, pushed away to the edge, and a comb with a child's ribbon.
    kit.bar(
        [
            (-392, 372, UP + 79),
            (-392, 372, UP + 81),
            (-392, 372, UP + 92),
            (-392, 372, UP + 96),
        ],
        [7, 6, 2, 5.4],
        "6d5c3c",
        finish="Brass",
        n=18,
    )
    kit.bar(
        [
            (-436, 412, UP + 79.5),
            (-424, 416, UP + 80),
            (-414, 409, UP + 79.6),
            (-405, 415, UP + 79.6),
        ],
        0.9,
        "6d7f9c",
        finish="Canvas",
        flat=0.3,
        n=6,
    )
    cupboard(
        rng, (-929, 522, UP), (-892, 750, UP + 250), "E", "4a3626", 6, b.books(rng)
    )
    cupboard(
        rng, (-929, 750, UP), (-892, 978, UP + 250), "E", "4a3626", 6, b.books(rng)
    )
    cupboard(
        rng, (-698, 1163, UP), (-480, 1199, UP + 250), "S", "4a3626", 6, b.books(rng)
    )
    cupboard(
        rng, (-480, 1163, UP), (-262, 1199, UP + 250), "S", "4a3626", 6, b.books(rng)
    )
    for _ in range(9):
        x, y = rng.uniform(-880, -760), rng.uniform(560, 960)
        wood.box(
            "Strap",
            (x, y, UP + 3),
            (26, 19, 4.4),
            rng.choice(b.INKS),
            rng.uniform(0, 3),
        )
    room.window("S", -760, UP + 100, 100, 150)
    room.window("S", -200, UP + 100, 100, 150)
    cobweb(rng, (-926, 1196, 696), (1, 0, 0), (0, 0, -1), 110)
    cobweb(rng, (-34, 304, 696), (-1, 0, 0), (0, 0, -1), 100)
    b.export(OUT, "StudyThings")


def cellar():
    y0: float
    z: float
    gap = (1500, 1640, DOWN, DOWN + DOOR)
    room = Room(111, (900, 2090, DOWN), (1700, 2800, -60), {"S": [gap]}, tone=0.8)
    for side in "EWNS":
        room.wall(side, "Block")
    room.flags(size=(58, 44))
    room.ceiling(every=110, depth=22, along_x=False)
    # The way down, closed in with stone.
    for x, way in ((1500, 1), (1640, -1)):

        def side_(u, v, x=x):
            tone = kit.shade(
                kit.rgb("8b8275"), 0.75 + 0.22 * kit.fractal(u / 40, v / 40, 2)
            )
            return (
                (x - way * (1 + kit.fractal(u / 14, v / 14, 6)), u, v),
                (u / 150, v / 150),
                tone,
            )

        b.sheet(
            "Block",
            b.grid(1496, 2094, step=9),
            b.grid(DOWN - 4, 240, step=9),
            side_,
            (way, 0, 0),
        )
    for y0, y1, z in ((1500, 1780, 215), (1780, 2090, 60)):
        b.sheet(
            "Plaster",
            b.grid(1498, 1642, step=14),
            b.grid(y0, y1, step=14),
            lambda u, v, z=z: (
                (u, v, z),
                (u / 150, v / 150),
                kit.shade(kit.rgb(b.LIME), 0.5),
            ),
            (0, 0, -1),
        )
    b.sheet(
        "Plaster",
        b.grid(1498, 1642, step=12),
        b.grid(60, 215, step=12),
        lambda u, v: (
            (u, 1780, v),
            (u / 150, v / 150),
            kit.shade(kit.rgb(b.LIME), 0.55),
        ),
        (0, -1, 0),
    )
    b.sheet(
        "Block",
        b.grid(1498, 1642, step=12),
        b.grid(DOWN + DOOR, 60, step=12),
        lambda u, v: (
            (u, 2060, v),
            (u / 150, v / 150),
            kit.shade(kit.rgb("8b8275"), 0.7),
        ),
        (0, -1, 0),
    )
    b.export(OUT, "CellarStone")

    rng = room.rng
    count = 19
    for k in range(count):
        y0 = 1530 + 530 / count * k
        z = -320 * (k + 1) / count
        wood.step(rng, 1501, y0, 1639, y0 + 31, z + 320 / count * 0.45, 20, True, "N")
    room.frame("S", gap, False)
    # A rack along the west wall, and one down the middle.
    for x0, x1, y0, y1 in ((901, 948, 2200, 2620), (1271, 1329, 2330, 2640)):
        for y in (y0 + 5, (y0 + y1) / 2, y1 - 5):
            for x in (x0 + 5, x1 - 5):
                kit.board(
                    rng, (x, y, DOWN), (x, y, DOWN + 190), 9, 9, (1, 0, 0), "6b5844"
                )
        for z in (28, 107, 184):
            wood.planks(
                rng, x0, y0, x1, y1, DOWN + z + 3, False, 4, ("74604a", "6b5844"), 20
            )
    b.export(OUT, "CellarTimber")

    for x, y, z in (
        (1300, 2360, 31),
        (1300, 2480, 31),
        (1300, 2560, 31),
        (922, 2240, 31),
        (922, 2330, 31),
        (922, 2550, 31),
    ):
        barrel(rng, x, y, DOWN + z, 19, 58)
    for x in (922, 1300):
        for k in range(9):
            y = (2222 if x < 1000 else 2352) + 28 * k
            if (x < 1000 and 2340 < y < 2480) or (x > 1000 and y > 2570):
                continue
            kit.jar(
                (x + rng.uniform(-6, 6), y, DOWN + 110),
                rng.uniform(8, 12),
                rng.choice(("7c6f5e", "6e4b38", "4b5348")),
            )
    for x, y in ((1660, 2330), (1655, 2400), (960, 2150)):
        barrel(rng, x, y, DOWN, 30, 88)
    # Sacks of turnips.
    for x, y in ((1660, 2480), (1636, 2530), (1668, 2560)):
        kit.stone(rng, (x, y, DOWN + 22), 25, "7a6c51", finish="Canvas", flat=0.95)
        kit.bar(
            [(x, y, DOWN + 38), (x + 1, y, DOWN + 47), (x + 4, y + 2, DOWN + 56)],
            [9, 4, 8],
            "7a6c51",
            finish="Canvas",
            n=12,
        )
    # Eira's toys were put away down here. The lid is off.
    wood.crate(rng, 1604, 2676, 1676, 2764, DOWN, DOWN + 44, lid=False)
    kit.board(
        rng,
        (1600, 2660, DOWN + 4),
        (1600, 2775, DOWN + 78),
        66,
        4,
        (-1, 0, 0.1),
        "8d7353",
    )
    wood.spread(rng, 1610, 2682, 1670, 2758, DOWN + 34, "7a8496", 5)
    kit.stone(rng, (1630, 2706, DOWN + 46), 7, "b39a78", finish="Canvas", flat=1)
    kit.bar(
        [(1630, 2712, DOWN + 45), (1634, 2732, DOWN + 43)],
        [6, 8],
        "8a5a5a",
        finish="Canvas",
        n=10,
    )
    paper(1646, 2742, DOWN + 43, (15, 20), 0.4, "e0d3ae")
    cobweb(rng, (904, 2794, -64), (1, 0, 0), (0, 0, -1), 110)
    cobweb(rng, (1696, 2096, -64), (-1, 0, 0), (0, 0, -1), 90)
    b.export(OUT, "CellarThings")


def barrel(rng, x, y, z, radius, high):
    steps = [0, 0.02, 0.18, 0.5, 0.82, 0.98, 1]
    swell = [0.8, 0.84, 0.94, 1, 0.94, 0.84, 0.8]
    n = 18
    for k in range(n):
        a = 2 * pi * (k + 0.5) / n
        line = [
            (x + radius * s * cos(a), y + radius * s * sin(a), z + high * t)
            for t, s in zip(steps, swell)
        ]
        for p, q in zip(line, line[1:]):
            if q[2] - p[2] > 3:
                kit.board(
                    rng,
                    p,
                    q,
                    2 * pi * radius / n * 0.97,
                    3,
                    (cos(a), sin(a), 0),
                    ("6b5844", "74604a", "5d4b39")[k % 3],
                )
    for t, s in ((0.12, 0.9), (0.3, 0.985), (0.7, 0.985), (0.88, 0.9)):
        kit.bar(
            b.circle((x, y, z + high * t), radius * s + 2, 22),
            1.8,
            wood.IRON,
            flat=0.35,
            n=6,
            caps=False,
        )
    kit.bar(
        [(x, y, z + high * 0.93), (x, y, z + high * 0.95)],
        radius * 0.82,
        "6b5844",
        finish="MineTimber",
        n=22,
    )


{
    "hall": hall,
    "dining": dining,
    "kitchen": kitchen,
    "stair": stair,
    "eira": eira,
    "study": study,
    "cellar": cellar,
}[ROOM]()
