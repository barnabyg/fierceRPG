"""The Ox Road, the long passage that the tubs ran along. World centimetres, as in VaultMineRooms.cpp."""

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

rng = Random(4955)
u = rng.uniform
FLOOR, ROOF = 440, 760
FALL, OLD, STOPE = (
    (-1880, -1630, 440, 700),
    (-1080, -920, 440, 740),
    (380, 600, 440, 680),
)
STALLS = ((-160, 110, 440, 680), (150, 420, 440, 680))
LAMPS = (
    (-11856, 330, 620),
    (-12306, -400, 620),
    (-11856, -1300, 620),
    (-12560, 412, 590),
)
SETS = (-1500, -1180, -560, -240, 240)


def rock():
    road = Shell(
        5,
        (-12330, -1900),
        (-11830, 620),
        FLOOR,
        ROOF,
        gaps={"E": [FALL, OLD, STOPE], "W": list(STALLS)},
        lamps=LAMPS,
        relief={"E": 0.5, "W": 0.5},
        damp=[
            (-12330, -700, 90),
            (-11830, -1450, 60),
            (-12330, -1700, 70),
            (-11830, 120, 40),
        ],
        arch=52,
        lode=lambda x, y, z: 0.9
        * kit.fade(1 - abs(z - 610 - 0.21 * (y + 700)) / 14)
        * (abs(y + 700) < 520),
    )
    # Hooves have worn a hollow between the rails.
    road.dig(
        worn=lambda x, y: kit.fade(1.4 - abs(x + 12080) / 26),
        pools=[(-12210, -720, 100), (-11930, -1460, 90), (-12240, -1690, 90)],
    )
    for gap in (OLD, FALL):
        road.reveal("E", gap)
    kit.export(OUT, "RoadRock")
    stalls = []
    for k, gap in enumerate(STALLS):
        stall = Shell(
            55 + k,
            (-12630, gap[0]),
            (-12360, gap[1]),
            FLOOR,
            680,
            open="E",
            mouths="E",
            relief={"N": 0.5, "S": 0.5},
            tone=0.92,
        )
        stall.dig()
        road.reveal("W", gap)
        stalls.append(stall)
    kit.export(OUT, "StallRock")
    road.litter(520, 260, clear=[(-12160, -1900, -12000, 620)])
    for stall in stalls:
        stall.litter(60)
    fallen()
    kit.export(OUT, "RoadStone")


def fallen():
    """Where the roof came down round one prop."""
    wood.mound(rng, (-11846, -704, 434), (88, 150), 150, 260, (6, 22))
    for x, y, z, size in (
        (-11848, -762, 462, 56),
        (-11842, -640, 458, 52),
        (-11850, -700, 520, 44),
        (-11902, -800, 446, 26),
        (-11896, -596, 446, 24),
        (-11836, -826, 470, 34),
        (-11832, -588, 476, 32),
    ):
        wood.boulder(rng, (x, y, z), size)
    # Splintered roof poles stick out of it.
    kit.log(rng, (-11850, -790, 470), (-11900, -850, 598), 7, "8d7353", n=16)
    kit.board(
        rng,
        (-11846, -650, 520),
        (-11906, -560, 588),
        17,
        4,
        (0.5, 0.3, 1),
        "9c805d",
        True,
    )
    # The hole that it left overhead, shored with poles.
    for y in (-760, -700, -640):
        kit.log(
            rng,
            (-12010, y, 768),
            (-11826, y + u(-8, 8), 764),
            7,
            rng.choice(kit.OAK),
            n=16,
        )


def timbering():
    for k, y in enumerate(SETS):
        wood.timber_set(rng, (-12080, y, FLOOR), 498, 318, True, k in (1, 3))
    # Poles over the caps, thicker by the stalls, where people waited about.
    stops = [-1890, *SETS, 612]
    for a, b in zip(stops, stops[1:]):
        x = -12290.0
        while x < -11870:
            if rng.random() < 0.62:
                kit.log(
                    rng,
                    (x, a + u(4, 26), 772),
                    (x + u(-8, 8), b - u(4, 26), 772),
                    u(4.6, 6.6),
                    rng.choice(kit.OAK),
                    n=12,
                    step=14,
                )
            x += u(24, 46)
    for a, b, x, out, high in (
        (-1870, -1500, -12334, -1, 150),
        (-560, -240, -12334, -1, 170),
        (-560, -240, -11826, 1, 170),
        (-900, -1180, -12334, -1, 120),
        (-1590, -1500, -11826, 1, 150),
        (-240, 240, -11826, 1, 170),
    ):
        a, b = min(a, b), max(a, b)
        wood.lagging(
            rng, (x, a + 12, FLOOR), (x, b - 12, FLOOR), (out, 0, 0), 8, high, 0.72
        )
    wood.prop(rng, (-11946, -700, FLOOR), 320)
    wood.prop(rng, (-12200, -1040, FLOOR), 320)
    for y, high in (
        (FALL[0] - 6, 704),
        (FALL[1] + 6, 704),
        (OLD[0] - 6, 744),
        (OLD[1] + 6, 744),
        (STOPE[0] - 7, 684),
        (STOPE[1] + 7, 684),
    ):
        wood.leg(rng, (-11835, y, FLOOR - 6), (-11835, y, high), 9.5)
    for gap in (FALL, OLD, STOPE):
        kit.log(
            rng,
            (-11836, gap[0] - 30, gap[3] + 9),
            (-11836, gap[1] + 30, gap[3] + 9),
            11,
            rng.choice(kit.OAK),
        )
    for gap in STALLS:
        for y in (gap[0] - 6, gap[1] + 6):
            wood.leg(rng, (-12325, y, FLOOR - 6), (-12325, y, 688), 9.5)
        kit.log(
            rng,
            (-12325, gap[0] - 16, 692),
            (-12325, gap[1] + 16, 692),
            11,
            rng.choice(kit.OAK),
        )
    kit.export(OUT, "RoadTimber")


def tubs():
    wood.track(rng, -12080, -1840, 560, FLOOR)
    # Buffers, where the road ends.
    for y in (-1852, 572):
        kit.log(rng, (-12150, y, 468), (-12010, y, 468), 12, "8d7353")
        for x in (-12124, -12036):
            kit.log(rng, (x, y, FLOOR - 6), (x, y, 482), 9, "9c805d", n=18)
    kit.export(OUT, "RoadTrack")
    for y in (-1420, 330):
        wood.tub(rng, -12080, y, FLOOR)
    kit.export(OUT, "RoadTubs")


def stalls():
    """Brand and Koll. One manger is still full."""
    for k, y in enumerate((-25, 285)):
        x0, x1 = -12630, -12580
        wood.crate(rng, x0, y - 80, x1, y + 80, 452, 520, lid=False)
        for dy in (-70, 70):
            kit.log(
                rng,
                (x1 - 6, y + dy, FLOOR - 4),
                (x1 - 6, y + dy, 526),
                6,
                "8d7353",
                n=16,
            )
        if k:
            wood.straw(rng, x0 + 4, y - 76, x1 - 4, y + 76, 505, 500)
        wood.straw(rng, -12575, y - 120, -12380, y + 120, FLOOR + 2, 1500)
        # A tether ring and its chain.
        z = 566
        kit.bar([(-12634, y, z), (-12622, y, z)], 2.4, wood.IRON)
        kit.bar(
            [
                (-12620, y + 5 * kit.cos(a), z - 5 + 5 * kit.sin(a))
                for a in (kit.tau * t / 16 for t in range(17))
            ],
            0.9,
            wood.IRON,
            caps=False,
        )
        kit.jar((-12600, y + (108 if k else -112), FLOOR + 3), 13, "76553f")
        # Each has a name board. The posts are rubbed smooth where they leaned.
        wood.signboard(rng, -12309, (-25, 285)[k], 681, 0, ("BRAND", "KOLL")[k], 22)
    # A partition, a yoke on its pegs, and a hay fork.
    for y in (-130,):
        kit.bar([(-12500, y - 28, 600), (-12500, y - 14, 601)], 1.6, wood.IRON)
        kit.bar([(-12420, y - 28, 600), (-12420, y - 14, 601)], 1.6, wood.IRON)
        yoke = [
            (-12530 + 14 * i, y - 14, 606 + 6 * kit.cos(i * 0.9)) for i in range(11)
        ]
        kit.bar(
            yoke,
            [4, 6, 7, 7, 6, 6.4, 6, 7, 7, 6, 4],
            "8a6a48",
            finish="MineTimber",
            n=14,
        )


def lamp():
    """An arm in the back of Koll's stall."""
    kit.log(rng, (-12540, 414, 434), (-12540, 414, 676), 7, "9c805d", n=18)
    wood.lamp_hook(-12540, 406, 620, 1)


def driver():
    """The driver's corner: a box, a coat and a whip that he never used."""
    wood.crate(rng, -12318, 496, -12262, 564, 438, 500)
    wood.crate(rng, -11908, -1594, -11852, -1526, 438, 490)
    wood.signboard(rng, -12326, 530, 560, 0, "DRIVER", 14)
    kit.bar(
        [(-12326, 592, 604), (-12314, 592, 606), (-12311, 592, 610)], 1.3, wood.IRON
    )
    wood.cloth(rng, (-12318, 592, 606), 46, 100, (1, 0, 0), "6d6250", 4)
    for text in (
        (-11834, -1000, 752, 180, "OLD WORKINGS", 16),
        (-11834, -1755, 715, 180, "THE FALL", 22),
    ):
        wood.signboard(rng, *text)
    wood.shovel(rng, (-12310, -1230, 442), (-12326, -1222, 566))
    wood.pick(rng, (-12306, -1280, 442), (-12324, -1290, 542), (0, 1, 0))
    for y in (-1330, -1360, -1388):
        kit.log(
            rng,
            (-12312, y, 446),
            (-12200 + u(-20, 20), y + u(-10, 10), 446),
            u(6, 9),
            rng.choice(kit.OAK),
            n=16,
        )
    wood.coil(rng, (-11880, -300, FLOOR), 26, 4)


rock()
timbering()
tubs()
stalls()
lamp()
driver()
kit.export(OUT, "RoadGear")
