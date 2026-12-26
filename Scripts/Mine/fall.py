"""The Fall: the slope down from the Ox Road, the choke and the foot of the shaft. World centimetres."""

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

rng = Random(4957)
u = rng.uniform
SLOPE, DROP = (-1880, -1630, 120, 380), (-1380, -1200, 560, 780)
BREAK, DRAIN = (-10290, -9460, 120, 570), (-9690, -9530, 120, 330)
LAMPS = ((-9545, -160, 300), (-10222, -720, 300), (-9528, -1480, 300))


def down(x, _):
    return 440 + (max(-11800, min(-10280, x)) + 11800) * -320 / 1520


def slope():
    way = Shell(
        7,
        (-11800, -1880),
        (-10280, -1630),
        down,
        lambda x, y: down(x, y) + 260,
        open="EW",
        mouths="EW",
        lamps=[(-11172, -1640, 470), (-10822, -1870, 396)],
        damp=[(-11050, -1880, 46), (-10900, -1630, 40), (-10420, -1880, 70)],
        arch=40,
        step=5,
    )
    way.dig(
        worn=lambda x, y: kit.fade(1.3 - abs(y + 1755) / 60),
        pools=[(-10380, -1760, 110)],
    )
    kit.export(OUT, "SlopeRock")
    way.litter(300, 160)
    # The hill moved here. Every set leans, and the last has snapped.
    for k, x in enumerate((-11500, -11150, -10800, -10450)):
        wood.timber_set(rng, (x, -1755, down(x, 0)), 248, 256, False, k == 1)
    wood.lamp_hook(-11152, -1647, 490, 1)
    wood.lamp_hook(-10802, -1863, 416, -1)
    stops = (-11796, -11500, -11150, -10800, -10450, -10284)
    for k, (a, b) in enumerate(zip(stops, stops[1:])):
        for y, out in ((-1884, -1), (-1626, 1)):
            wood.lagging(
                rng,
                (a + 12, y, down(a, 0)),
                (b - 12, y, down(b, 0)),
                (0, out, 0),
                8,
                190 - 34 * k,
                0.8 - 0.13 * k,
            )
        beam = -1850.0
        while beam < -1660:
            if rng.random() < 0.8 - 0.1 * k:
                kit.log(
                    rng,
                    (a + u(4, 20), beam, down(a, 0) + 268),
                    (b - u(4, 20), beam + u(-8, 8), down(b, 0) + 268),
                    u(4.6, 6.4),
                    rng.choice(kit.OAK),
                    n=12,
                    step=14,
                )
            beam += u(20, 34)
    kit.export(OUT, "SlopeTimber")


def rock():
    settings = {
        "lamps": LAMPS,
        "swell": 40,
        "arch": 56,
        "bank": 22,
        "tone": 0.92,
        "damp": [
            (-9500, -900, 120),
            (-10250, -420, 100),
            (-9850, -60, 90),
            (-10250, -1100, 60),
            (-9500, -1750, 60),
            (-9700, -1900, 40),
        ],
    }
    south = Shell(
        71,
        (-10250, -1900),
        (-9500, -700),
        120,
        800,
        gaps={"W": [SLOPE, DROP], "N": [BREAK], "S": [DRAIN]},
        step=7.5,
        **settings,
    )
    north = Shell(
        72,
        (-10250, -700),
        (-9500, -60),
        120,
        570,
        open="S",
        roof_holes=[(-9980, -458, -9720, -198)],
        step=7.5,
        **settings,
    )
    pools = [
        (-9780, -420, 190),
        (-9620, -900, 150),
        (-10040, -1240, 120),
        (-9640, -1820, 80),
    ]
    south.open = "N"
    south.ground(pools=pools)
    south.open = ""
    for side in "EWNS":
        south.wall(side)
    south.over()
    north.dig("EWN", pools=pools)
    south.reveal("W", SLOPE)
    # The way out of the shaft, through the rock over it.
    neck = Shell(73, (-9980, -458), (-9720, -198), 566, 604, arch=0)
    for side in "EWNS":
        neck.wall(side)
    kit.export(OUT, "FallRock")
    clear = [(-10250, -1900, -9700, -1760)]
    south.litter(420, 260, clear=clear)
    north.litter(260, 160)


def choke():
    """The hill came in here. The biggest blocks cover the solid heaps of VaultMineRooms.cpp."""
    for x, y, z, size in (
        (-9960, -1880, 190, 168),
        (-9850, -1850, 160, 126),
        (-9900, -1890, 330, 146),
        (-9985, -1905, 450, 118),
        (-9815, -1905, 460, 108),
        (-10100, -1896, 170, 92),
        (-10130, -1902, 300, 84),
        (-10060, -1900, 560, 96),
        (-9900, -1910, 600, 110),
        (-9760, -1908, 610, 80),
        (-9990, -1915, 720, 100),
        (-9850, -1915, 740, 90),
        (-10180, -1905, 420, 70),
        (-9740, -1905, 380, 58),
        (-10040, -1760, 132, 44),
        (-9955, -1742, 128, 30),
        (-10130, -1790, 136, 40),
        (-9800, -1762, 128, 28),
    ):
        wood.boulder(rng, (x, y, z), size)
    wood.mound(rng, (-9960, -1880, 112), (230, 150), 120, 420, (5, 24))
    # Snapped sets stick out of the stone. The nearest is the one that the solid pole stands for.
    kit.log(rng, (-9840, -1905, 170), (-9740, -1650, 350), 13, "8d7353", n=26)
    for a, b in (
        ((-10070, -1890, 260), (-10110, -1720, 340)),
        ((-9930, -1880, 420), (-9900, -1730, 520)),
        ((-10010, -1900, 520), (-10050, -1770, 470)),
    ):
        kit.log(rng, a, b, u(9, 12), rng.choice(kit.OAK), n=22)
    for a, b in (
        ((-9880, -1860, 300), (-9850, -1720, 350)),
        ((-10050, -1860, 200), (-10010, -1716, 210)),
        ((-9960, -1880, 480), (-10010, -1740, 420)),
    ):
        kit.board(rng, a, b, u(15, 21), 4, (0.2, 0.3, 1), rng.choice(kit.OAK), True)
    kit.export(OUT, "FallChoke")


def digging():
    """What Aud has moved by hand, stone by stone, set in a neat row away from the face."""
    for k in range(3):
        for i in range(13 - 3 * k):
            kit.stone(
                rng,
                (-10170 + 17 * i + 8 * k + u(-3, 3), -1560 + u(-6, 6), 126 + 12 * k),
                u(8, 11),
                rng.choice(kit.SHALE),
                flat=0.75,
            )
    wood.mound(rng, (-10180, -1050, 114), 78, 62, 130, (5, 18))
    wood.boulder(rng, (-10186, -1056, 138), 44)
    # A pick with a snapped handle, and the shovel that she turned to.
    wood.pick(rng, (-9954, -1604, 122), (-9918, -1590, 126), (0.3, 1, 0))
    wood.shovel(rng, (-9868, -1736, 124), (-9862, -1752, 246))
    kit.jar((-10024, -1618, 121), 6.5, "8a5f43")
    # The floor of the shaft, planked where the cage lands.
    wood.planks(rng, -9990, -468, -9710, -188, 121.4, True, 5)
    for x in (-9994, -9706):
        # Guides for the cage, up the walls of the shaft.
        for y in (-470, -186):
            kit.log(rng, (x, y, 114), (x, y, 590), 9, rng.choice(kit.WORN), n=18)
    wood.crate(rng, -9558, -1624, -9502, -1556, 118, 180)
    wood.signboard(rng, -9610, -1896, 352, 90, "DRAIN", 20)
    wood.coil(rng, (-9560, -330, 120), 28)
    for y in (-560, -585, -608):
        kit.log(
            rng,
            (-10236, y, 128),
            (-10060, y + u(-10, 10), 128),
            u(7, 10),
            rng.choice(kit.OAK),
            n=18,
        )
    # Timber round the drain and at the foot of the slope.
    for x in (DRAIN[0] - 8, DRAIN[1] + 8):
        wood.leg(rng, (x, -1893, 114), (x, -1893, 334), 9.5)
    kit.log(
        rng,
        (DRAIN[0] - 34, -1892, 341),
        (DRAIN[1] + 34, -1892, 341),
        11,
        rng.choice(kit.OAK),
    )
    for y in (SLOPE[0] + 2, SLOPE[1] + 6):
        wood.leg(rng, (-10246, y, 114), (-10246, y, 384), 10)
    kit.log(
        rng,
        (-10244, SLOPE[0] - 16, 391),
        (-10244, SLOPE[1] + 32, 391),
        11,
        rng.choice(kit.OAK),
    )
    # Posts hold up the roof over the open floor.
    for x, y in ((-10230, -930), (-9520, -720), (-10230, -1450)):
        wood.leg(rng, (x, y, 112), (x, y, 560 if y > -800 else 700), 13, 3)
    kit.export(OUT, "FallGear")


slope()
rock()
kit.export(OUT, "FallStone")
choke()
digging()
