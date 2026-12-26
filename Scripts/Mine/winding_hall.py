"""The Winding Hall, round the head of the main shaft. World centimetres, as in VaultMineRooms.cpp."""

from math import cos, sin, tau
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

rng = Random(4952)
PIT = (-10110, -588, -9590, -68)
FLOOR = 960
LAMPS = ((-9345, -620, 1140), (-10220, 128, 1140), (-10262, -700, 1140))
DOOR, COUNT = (-478, -178, 960, 1220), (-9900, -9760, 960, 1180)


def rock():
    hall = Shell(
        2,
        (-10300, -828),
        (-9300, 172),
        FLOOR,
        1430,
        gaps={"E": [DOOR], "N": [COUNT]},
        holes=[PIT],
        lamps=LAMPS,
        damp=[(-10300, -250, 60), (-9640, -828, 45), (-10060, 172, 40)],
        relief={"N": 0.5},
        arch=46,
        lode=lambda x, y, z: kit.fade(1 - abs(z - 1250 + 0.4 * (x + y + 10300)) / 16)
        * (x < -9900),
    )
    hall.dig(pools=[(-10180, -240, 90), (-9660, -740, 70)])
    hall.reveal("E", DOOR, 28)
    hall.reveal("N", COUNT)
    kit.export(OUT, "HallRock")
    hall.litter(300, 130)
    # Spoil that was swept into the corners and never taken away.
    wood.mound(rng, (-10240, -775, 958), 70, 34, 60)
    wood.mound(rng, (-10255, -30, 958), (42, 60), 20, 34)
    kit.export(OUT, "HallStone")
    shaft = Shell(
        22,
        PIT[:2],
        PIT[2:],
        600,
        934,
        damp=[(-10110, -250, 70), (-9700, -588, 40)],
        arch=0,
        tone=0.85,
    )
    for side in "EWNS":
        shaft.wall(side)
    kit.export(OUT, "ShaftRock")


def collar():
    """Squared logs round the brink, the staging far below and the stair between them."""
    x0, y0, x1, y1 = PIT
    for y in (y0 - 3, y1 + 3):
        kit.log(rng, (x0 - 34, y, 955), (x1 + 34, y, 955), 10, "7f6a51", taper=1)
    for x in (x0 - 3, x1 + 3):
        kit.log(rng, (x, y0 - 22, 956), (x, y1 + 22, 956), 10, "8a7355", taper=1)
    # Timber rings hold the rock back in the shaft.
    for z in (690, 800, 900):
        for y in (y0 + 2, y1 - 2):
            kit.log(rng, (x0, y, z), (x1, y, z), 9, rng.choice(kit.WORN), taper=1)
        for x in (x0 + 2, x1 - 2):
            kit.log(rng, (x, y0, z), (x, y1, z), 9, rng.choice(kit.WORN), taper=1)
    for part in (
        (x0, y0, x1, -458),
        (x0, -198, x1, y1),
        (x0, -458, -9980, -198),
        (-9720, -458, x1, -198),
    ):
        wood.planks(rng, *part, 600, True, wide=24, gap=1.6)
    for k in range(4):
        wood.step(
            rng, -9785 - 65 * k, y0, -9720 - 65 * k, -458, 630 + 30 * k, 30, False
        )
        wood.step(rng, x0, -458 + 65 * k, -9980, -393 + 65 * k, 750 + 30 * k, 30, True)
        wood.step(
            rng, -9980 + 65 * k, -198, -9915 + 65 * k, y1, 870 + 30 * k, 30, False
        )
    wood.step(rng, x0, y0, -9980, -458, 720, 30, True)
    wood.step(rng, x0, -198, -9980, y1, 840, 30, True)
    wood.step(rng, -9720, -228, x1, y1, 960, 30, False)
    # Legs under the stair, where a player on the staging can see them.
    for x, y, z in (
        (-9980, -460, 716),
        (-9850, -460, 660),
        (-9980, -196, 836),
        (-9978, -330, 776),
        (-9850, -196, 900),
        (-9722, -196, 950),
        (-9722, -90, 950),
    ):
        kit.log(rng, (x, y, 598), (x, y, z - 6), 7, rng.choice(kit.OAK), n=16)
    # The bridge to the cage.
    wood.planks(rng, -9722, -428, -9588, -228, 960, False, 7)
    for y in (-418, -328, -238):
        kit.log(rng, (-9718, y, 947), (-9570, y, 947), 7, "8d7353", n=14)
    kit.export(OUT, "HallShaft")


def rails():
    for y in (-596, -60):
        end = -9582 if y < -100 else -9722
        for z in (1045, 1003):
            kit.log(rng, (-10124, y, z), (end + 5, y, z), 5, rng.choice(kit.OAK), n=14)
    for z in (1045, 1003):
        kit.log(rng, (-10118, -600, z), (-10118, -56, z), 5, rng.choice(kit.OAK), n=14)
    for x, y in (
        (-10118, -596),
        (-10118, -60),
        (-9582, -596),
        (-9850, -596),
        (-9722, -60),
        (-10118, -328),
    ):
        kit.log(rng, (x, y, 954), (x, y, 1056), 6.4, rng.choice(kit.OAK), n=18)
        kit.lashing(x, y, 1043, 6.2)


def headgear():
    """Four legs, two caps and the axle that the wheel hangs from."""
    for x in (-10140, -9560):
        for y in (-628, -28):
            wood.leg(rng, (x, y, 954), (x, y, 1392), 13)
            kit.lashing(x, y, 1330, 13)
        kit.log(rng, (x, -650, 1398), (x, -6, 1398), 14, rng.choice(kit.OAK), taper=1)
        for y, way in ((-628, 1), (-28, -1)):
            # Braces, well over anyone's head.
            kit.log(
                rng,
                (x, y, 1250),
                (x, y + way * 130, 1386),
                7,
                rng.choice(kit.OAK),
                n=16,
            )
    for y in (-628, -28):
        for x, way in ((-10140, 1), (-9560, -1)):
            kit.log(
                rng,
                (x, y, 1240),
                (x + way * 140, y, 1392),
                7,
                rng.choice(kit.OAK),
                n=16,
            )
        kit.log(
            rng, (-10160, y, 1400), (-9540, y, 1400), 11, rng.choice(kit.OAK), taper=1
        )
    kit.bar([(-10158, -328, 1412), (-9542, -328, 1412)], 5, wood.IRON, n=14)
    for x in (-10140, -9560):
        wood.box("Forged", (x, -328, 1410), (34, 26, 20), "6d645d")
    # Beams across the roof.
    for y in (-745, 90):
        kit.log(
            rng,
            (-10316, y, 1424),
            (-9284, y, 1424),
            15,
            rng.choice(kit.OAK),
            taper=0.97,
            step=12,
        )
        wood.wedges(rng, (-9800, y, 1424), 9, (470, 0, 0), 16)
        for x in (-10284, -9316):
            wood.leg(rng, (x, y, 954), (x, y, 1412), 13)


def drum():
    """The winding drum, its rope and its crank."""
    y, z = -740, 1040
    for k in range(20):
        a, b = tau * k / 20, tau * (k + 0.5) / 20
        out = (0, cos(b), sin(b))
        p = (y + 44 * cos(b), z + 44 * sin(b))
        kit.board(
            rng, (-9770, *p), (-9630, *p), 13.6, 5, out, rng.choice(kit.OAK), False
        )
        # Spokes of the two end wheels.
        if k % 4 == 0:
            for x in (-9772, -9628):
                kit.board(
                    rng,
                    (x, y, z),
                    (x, y + 52 * cos(a), z + 52 * sin(a)),
                    9,
                    5,
                    (1, 0, 0),
                    "8d7353",
                )
    for x in (-9775, -9625):
        rim = [
            (x, y + 53 * cos(tau * k / 36), z + 53 * sin(tau * k / 36))
            for k in range(37)
        ]
        kit.bar(rim, 3.4, wood.IRON, caps=False)
    kit.bar([(-9812, y, z), (-9588, y, z)], 4.4, wood.IRON, n=14)
    turns = [
        (
            -9742 + 76 * k / (22 * 15),
            y + 48.6 * cos(tau * k / 22),
            z + 48.6 * sin(tau * k / 22),
        )
        for k in range(22 * 15)
    ]
    wood.rope(turns, 2.5)
    # Up over the wheel.
    wood.rope([(-9666, y + 40, z + 28), (-9750, -560, 1240), (-9846, -372, 1412)], 2.4)
    for x in (-9785, -9615):
        for way in (-1, 1):
            kit.log(
                rng,
                (x, y + way * 34, 956),
                (x, y + way * 3, z + 4),
                7,
                rng.choice(kit.OAK),
                n=16,
            )
        wood.box("Forged", (x, y, z), (16, 20, 20), "6d645d")
        kit.log(rng, (x, y - 50, 963), (x, y + 50, 963), 7, "8d7353", n=16)
    kit.bar(
        [
            (-9588, y, z),
            (-9580, y, z),
            (-9580, y - 8, z - 40),
            (-9576, y - 8, z - 42),
            (-9550, y - 8, z - 42),
        ],
        2.6,
        wood.IRON,
    )


def signals():
    """The board by the drum that says what the knocks mean, with a bell under it."""
    x, y, z = -9500, -822, 1105
    for k in range(4):
        kit.board(
            rng,
            (x - 33.7 + 22.5 * k, y, z - 36),
            (x - 33.7 + 22.5 * k, y, z + 36),
            21.8,
            4,
            (0, 1, 0),
            rng.choice(kit.OAK[:3]),
        )
    for h in (-37, 37):
        kit.board(
            rng,
            (x - 49, y + 2, z + h),
            (x + 49, y + 2, z + h),
            7,
            6,
            (0, 1, 0),
            "8d7353",
        )
    # One stroke, two strokes and three, then two and a long one.
    for row, marks in enumerate(((0,), (0, 1), (0, 1, 2), (0, 1, "long"))):
        for k, mark in enumerate(marks):
            wide = 26 if mark == "long" else 3
            wood.box(
                "MineTimber",
                (
                    x + 30 - 9 * k - (wide / 2 if wide > 3 else 0),
                    y + 2.2,
                    z - 6 - 7.6 * row,
                ),
                (wide, 1.2, 4),
                "4a3a2b",
            )
    for dx in (-52, 52):
        kit.log(
            rng,
            (x + dx, y - 1, 956),
            (x + dx, y - 1, z + 60),
            5.5,
            rng.choice(kit.OAK),
            n=16,
        )


def furniture():
    wood.coil(rng, (-9450, -700, 960), 30)
    wood.coil(rng, (-10215, -640, 960), 24, 4)
    wood.pick(rng, (-10268, -480, 961), (-10288, -472, 1062), (0, 1, 0))
    wood.shovel(rng, (-10262, -430, 961), (-10290, -424, 1085))
    wood.crate(rng, -10275, 60 - 30, -10215, 80, 960, 1004)
    kit.jar((-10255, 50, 1004), 7, "8a5f43")
    for text in (
        (-9830, 166, 1200, -90, "COUNT HOUSE", 18),
        (-9276, -328, 1236, 180, "WAY OUT", 18),
    ):
        wood.signboard(rng, *text)
    # Timber round both doorways.
    wood.timber_set(rng, (-9312, -328, 960), 318, 262)
    for x in (-9908, -9752):
        wood.leg(rng, (x, 168, 954), (x, 168, 1184), 9)
    kit.log(rng, (-9928, 166, 1188), (-9732, 166, 1188), 10, rng.choice(kit.OAK))


rock()
collar()
rails()
headgear()
kit.export(OUT, "HallFrame")
drum()
signals()
furniture()
kit.export(OUT, "HallGear")
