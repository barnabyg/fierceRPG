"""The Old Workings, low galleries round the air shaft. World centimetres, as in VaultMineRooms.cpp."""

import sys
from pathlib import Path
from random import Random

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402
from Mine.shell import Shell, pillar  # noqa: E402

OUT = Path(sys.argv[-1])

rng = Random(4956)
u = rng.uniform
FLOOR, ROOF = 560, 780
WAY_IN, DROP = (-1080, -920, 560, 780), (-1380, -1200, 560, 780)
AIR = (-10980, -1080, -10820, -920)
LAMPS = (
    (-11425, -850, 740),
    (-11100, -1462, 740),
    (-10376, -650, 740),
    (-10372, -1160, 740),
)
PILLARS = [(x, y, x + 200, y + 180) for x in (-11250, -10750) for y in (-1280, -900)]


def rock():
    room = Shell(
        6,
        (-11450, -1480),
        (-10350, -520),
        FLOOR,
        ROOF,
        gaps={"W": [WAY_IN], "E": [DROP]},
        roof_holes=[AIR],
        lamps=LAMPS,
        damp=[
            (-10900, -1000, 90),
            (-11450, -640, 60),
            (-10700, -520, 60),
            (-10560, -1480, 50),
        ],
        arch=26,
        tone=0.94,
        lode=lambda x, y, z: 0.5
        * kit.fade(
            1
            - abs(z - 690 + 0.1 * (x + 10900) + 14 * kit.fractal(x / 60, y / 60, 2))
            / 12
        ),
    )
    # Water drips down the air shaft and stands below it.
    room.dig(pools=[(-10930, -1010, 70), (-10560, -1420, 60)])
    room.reveal("E", DROP, 100)
    for x0, y0, x1, y1 in PILLARS:
        pillar(room, x0, y0, x1, y1, FLOOR, ROOF)
    kit.export(OUT, "OldRock")
    room.litter(320, 260)
    for x0, y0, x1, y1 in PILLARS:
        for _ in range(34):
            side = rng.choice(
                ((x0, u(y0, y1)), (x1, u(y0, y1)), (u(x0, x1), y0), (u(x0, x1), y1))
            )
            kit.stone(
                rng,
                (side[0] + u(-7, 7), side[1] + u(-7, 7), FLOOR + 1),
                u(2, 8),
                rng.choice(kit.SHALE),
                flat=0.6,
            )
    # Waste packed into the far corners, once the ore was gone from them.
    wood.mound(rng, (-11330, -1440, 556), (90, 44), 80, 130, (5, 17))
    wood.mound(rng, (-10480, -545, 556), (60, 30), 34, 60, (4, 11))
    wood.mound(rng, (-10960, -550, 556), (120, 34), 60, 120, (5, 15))
    # What fell with her down the air shaft.
    wood.mound(rng, (-10950, -1055, 556), (34, 26), 12, 40, (3, 9))
    kit.export(OUT, "OldStone")
    air = Shell(
        66,
        AIR[:2],
        AIR[2:],
        806,
        1400,
        arch=0,
        damp=[(-10980, -1000, 60), (-10860, -1080, 40)],
    )
    for way in "EWNS":
        air.wall(way)
    kit.export(OUT, "AirRock")
    passage = Shell(
        67,
        (-11800, -1080),
        (-11480, -920),
        FLOOR - 120,
        790,
        gaps={"W": [(-1110, -890, 440, 740)], "E": [(-1110, -890, 560, 780)]},
        relief={"W": 0.3},
    )
    passage.dig()
    room.reveal("W", WAY_IN)
    kit.export(OUT, "OldPassage")


def steps():
    for k in range(6):
        x = -11750 + 45 * k
        wood.step(rng, x, -1080, x + 46, -920, 460 + 20 * k, 20, False, "W")
    wood.planks(rng, -11480, -1080, -11448, -920, 560, False)


def timbering():
    """Old props, thin and leaning, and a cap here and there."""
    for x, y in (
        (-11380, -1090),
        (-11380, -910),
        (-11010, -1300),
        (-11020, -880),
        (-10790, -700),
        (-10520, -900),
        (-10520, -1110),
        (-11020, -690),
    ):
        if abs(x + 11380) < 1:
            # These two stand against the walls of the way in.
            y += -60 if y < -1000 else 60
        wood.leg(rng, (x, y, 554), (x + u(-5, 5), y + u(-5, 5), 772), u(8, 10))
        kit.board(
            rng,
            (x - 26, y, 776),
            (x + 26, y, 778),
            22,
            5,
            (0, 0, 1),
            rng.choice(kit.WORN),
        )
    wood.timber_set(rng, (-10420, -1290, 560), 180, 219)
    # A square of logs keeps the mouth of the air shaft open.
    x0, y0, x1, y1 = AIR
    for y in (y0 - 6, y1 + 6):
        kit.log(rng, (x0 - 26, y, 776), (x1 + 26, y, 776), 9, rng.choice(kit.WORN))
    for x in (x0 - 6, x1 + 6):
        kit.log(rng, (x, y0 - 26, 783), (x, y1 + 26, 783), 9, rng.choice(kit.WORN))
    kit.export(OUT, "OldTimber")


def rope_and_ladder():
    """The rope parted. The ladder had rotted long before, so she trusted the rope."""
    x, y = -10900, -1000
    line = [
        (x + 2 * kit.fractal(z / 60, 1, 1), y + 2 * kit.fractal(z / 60, 4, 1), z)
        for z in range(804, 1404, 12)
    ]
    wood.rope(line, 1.7)
    for k in range(7):
        a = kit.tau * k / 7
        wood.rope(
            [
                (x, y, 806),
                (x + 2.4 * kit.cos(a), y + 2.4 * kit.sin(a), 796),
                (x + 4 * kit.cos(a), y + 4 * kit.sin(a), 788 - u(0, 5)),
            ],
            0.5,
        )
    wood.coil(rng, (-10860, -960, 560), 30, 5, 1.8)
    wood.rope(
        [
            (-10832, -950, 563),
            (-10800, -930, 562),
            (-10780, -950, 562),
            (-10772, -978, 562),
        ],
        1.8,
    )
    side = -10972
    for dy in (-24, 24):
        kit.log(
            rng,
            (side, -1000 + dy, 830),
            (side - 3, -1000 + dy, 1400),
            4.2,
            "74604a",
            n=14,
        )
    for z in range(850, 1400, 34):
        if z in (884, 918, 1020):
            # Rungs that gave way.
            kit.log(
                rng, (side, -1026, z), (side + 2, -1011, z - 5), 2.4, "6b5844", n=10
            )
            continue
        kit.log(rng, (side, -1026, z), (side, -974, z), 2.6, "7f6a51", n=10)
    for dy in (-24, 24):
        kit.log(
            rng,
            (-10940 + u(-6, 6), -1100 + dy, 563),
            (-10770, -1095 + dy * 0.8, 563),
            4.2,
            "74604a",
            n=14,
        )


def gear():
    wood.crate(rng, -10468, -624, -10412, -556, 558, 620)
    wood.signboard(rng, -10356, -1290, 762, 180, "DROP. NO WAY BACK UP.", 12)
    wood.pick(rng, (-11070, -1272, 562), (-11046, -1262, 660), (0, 1, 0))
    for y in (-1400, -1420):
        kit.log(
            rng,
            (-10800, y, 567),
            (-10640, y + u(-9, 9), 567),
            7,
            rng.choice(kit.WORN),
            n=16,
        )
    kit.jar((-10394, -640, 560), 8, "76553f")
    # Pale roots have found their way in from the hill.
    for _ in range(26):
        x, across = rng.choice((AIR[0] + 2, AIR[2] - 2)), u(AIR[1], AIR[3])
        z = u(850, 1300)
        way = 1 if x < -10900 else -1
        line = [
            (
                x + way * (2 + 5 * kit.fade(k / 5) + u(-1, 1)),
                across + u(-3, 3),
                z - 13 * k,
            )
            for k in range(6)
        ]
        kit.bar(line, [1.3, 1.1, 0.9, 0.7, 0.5, 0.2], "8f7f68", finish="MineBark", n=6)


rock()
steps()
timbering()
rope_and_ladder()
gear()
kit.export(OUT, "OldGear")
