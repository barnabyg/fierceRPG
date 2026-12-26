"""The Deep Heading, the drain that leads to it and the Refuge beside it. World centimetres."""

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

rng = Random(4958)
u = rng.uniform
DRAIN, REFUGE = (-9690, -9530, 0, 210), (-3230, -3080, 0, 200)
LAMPS = ((-10575, -3100, 180), (-9900, -3870, 180), (-9225, -2650, 180))
COPPER = kit.rgb("7fc0a0")


def down(_, y):
    return 120 + (max(-2500, min(-1930, y)) + 1930) * 120 / 570


def drain():
    """An old water cut, clawed wider by the Delvers. No timber, no tool marks, wet all the way."""
    way = Shell(
        8,
        (-9690, -2500),
        (-9530, -1930),
        down,
        lambda x, y: down(x, y) + 210,
        open="NS",
        mouths="NS",
        damp=[(-9690, -2100, 90), (-9530, -2320, 80), (-9690, -2440, 50)],
        arch=34,
        swell=26,
        step=5,
        tone=0.86,
    )
    way.dig(pools=[(-9610, y, 70) for y in range(-2480, -1930, 90)])
    kit.export(OUT, "DrainRock")
    way.litter(190, 120)
    # Heaps of claw-cut dirt, and roots of old timber that they were after.
    for y in (-2080, -2260, -2400):
        side = rng.choice((-1, 1))
        wood.mound(
            rng, (-9610 + side * 78, y, down(0, y) - 3), (24, 46), 20, 34, (3, 9)
        )
    kit.export(OUT, "DrainStone")


def vein(x, y, z):
    """The rich seam across the south wall, which runs out over the roof and down both sides."""
    line = 230 + 0.2126 * (x + 9900) + 13 * kit.fractal(x / 45, y / 45, z / 60)
    along = 1.5 * kit.fade(1 - abs(z - line) / 48) * (y < -3860)
    sides = 1.1 * kit.fade(1 - abs(z - line - 0.12 * (y + 3900)) / 30)
    return max(along, sides * (abs(x + 9900) > 680))


def rock():
    hall = Shell(
        9,
        (-10600, -3900),
        (-9200, -2530),
        0,
        450,
        gaps={"E": [REFUGE], "N": [DRAIN]},
        lamps=LAMPS,
        lode=vein,
        vein=COPPER,
        swell=44,
        relief={"E": 0.7},
        arch=60,
        bank=20,
        step=7.5,
        damp=[(-10600, -2700, 90), (-10000, -2530, 120), (-9200, -3600, 70)],
    )
    hall.dig(pools=[(-9600, -2600, 90), (-10450, -2750, 120), (-10200, -3600, 60)])
    hall.reveal("E", REFUGE)
    hall.reveal("N", DRAIN)
    kit.export(OUT, "DeepRock")
    hall.litter(620, 420)
    for x, y, reach, high in (
        (-10540, -2590, (90, 70), 60),
        (-9250, -3850, (80, 60), 54),
        (-10560, -3480, (50, 100), 40),
    ):
        wood.mound(rng, (x, y, -6), reach, high, 150, (5, 18), (*kit.SHALE, "6f9f86"))
    kit.export(OUT, "DeepStone")
    # The other side of the choke, where the nine dug from within.
    for x, y, z, size in (
        (-9960, -2540, 72, 164),
        (-9860, -2552, 52, 120),
        (-9910, -2536, 196, 140),
        (-9980, -2528, 312, 104),
        (-9840, -2526, 320, 92),
        (-9915, -2524, 400, 90),
        (-10090, -2536, 60, 84),
        (-10060, -2662, 14, 34),
        (-9890, -2676, 12, 30),
        (-9800, -2640, 12, 26),
    ):
        wood.boulder(rng, (x, y, z), size)
    wood.mound(rng, (-9950, -2560, -8), (200, 130), 96, 340, (5, 22))
    kit.log(rng, (-9990, -2550, 190), (-10040, -2690, 270), 11, "8d7353", n=22)
    kit.board(
        rng,
        (-9880, -2560, 240),
        (-9850, -2700, 200),
        18,
        4,
        (0.2, -0.3, 1),
        "9c805d",
        True,
    )
    kit.export(OUT, "DeepChoke")
    # Ore in the seam itself, breaking out of the wall.
    skin, _ = hall.skin("S")
    for _ in range(330):
        east = u(-10540, -9260)
        up = 230 + 0.2126 * (east + 9900) + rng.gauss(0, 17)
        copper = rng.random() < 0.4
        (_, face, _), _, _ = skin(east, up)
        kit.stone(
            rng,
            (east, face - 0.5, up),
            u(1.6, 5) if copper else u(4, 11),
            rng.choice(("b9794c", "c98a5a"))
            if copper
            else rng.choice(("7fa595", "6f9384", "78807f")),
            finish="Copper" if copper else "MineRock",
            flat=u(0.5, 0.9),
            fine=not copper,
        )
    kit.export(OUT, "DeepVein")
    return skin


def props():
    for x, y in (
        (-10340, -2850),
        (-10340, -3560),
        (-9900, -3700),
        (-9460, -3560),
        (-9460, -2850),
        (-10120, -3180),
    ):
        wood.prop(rng, (x, y, 0), 450, 16)
        for _ in range(7):
            a = u(0, kit.tau)
            kit.stone(
                rng,
                (x + 24 * kit.cos(a), y + 24 * kit.sin(a), 2),
                u(4, 10),
                rng.choice(kit.SHALE),
                flat=0.7,
            )
    # Beams from wall to wall above them.
    for y in (-2850, -3560):
        kit.log(
            rng,
            (-10636, y, 470),
            (-9170, y, 470),
            17,
            rng.choice(kit.OAK),
            taper=0.97,
            step=14,
        )
    for y in (REFUGE[0] - 7, REFUGE[1] + 7):
        wood.leg(rng, (-9205, y, -6), (-9205, y, 204), 9)
    kit.log(
        rng,
        (-9206, REFUGE[0] - 34, 211),
        (-9206, REFUGE[1] + 34, 211),
        11,
        rng.choice(kit.OAK),
    )
    kit.export(OUT, "DeepTimber")


def nine(skin):
    """Nine picks stand together by the wall that they were cutting. Eight miners never come out."""
    for k in range(9):
        x = -10470 + 26 * k
        wood.pick(
            rng,
            (x + u(-4, 4), -3852 + u(-5, 5), 1),
            (x + u(-6, 6), -3884, 98 + u(-5, 4)),
            (1, u(-0.3, 0.3), 0),
        )
    wood.crate(rng, -10568, -3794, -10512, -3726, -2, 50)
    # A drill steel left in the seam.
    (_, y, _), _, _ = skin(-9716, 142)
    kit.bar([(-9716, y - 6, 142), (-9716, y + 62, 147)], 1.7, "7d746d", n=8)
    kit.stone(rng, (-9716, y + 0.6, 142), 3.6, "4a4846", flat=1)
    wood.hammer(rng, (-9690, -3820, 2), (-9640, -3806, 4), (0.2, 1, 0))
    for x, y in ((-9330, -3820), (-9350, -3790), (-9300, -3786)):
        kit.jar((x, y, 0), u(8, 12), rng.choice(("8a5f43", "76553f")))
    wood.coil(rng, (-10520, -3250, 0), 30)
    wood.signboard(rng, -9204, -3155, 225, 180, "REFUGE", 18)
    kit.export(OUT, "DeepGear")


def refuge():
    """Where nine people waited for six days."""
    room = Shell(
        10,
        (-9170, -3300),
        (-8820, -2950),
        0,
        220,
        gaps={"W": [REFUGE]},
        arch=26,
        relief={"W": 0.7},
        tone=1.04,
        lamps=[(-8850, -2980, 40)],
        bank=6,
    )
    room.dig()
    room.litter(60, 40)
    kit.export(OUT, "RefugeRock")
    wood.crate(rng, -9000, -3300, -8830, -3250, -2, 40)
    # Blankets side by side, closer than anyone would choose to sleep.
    for k, tint in enumerate(("6d6250", "565b52", "77654a", "5d4a40")):
        wood.spread(rng, -9120 + 62 * k, -3066, -9064 + 62 * k, -2962, 1, tint, 2.4)
    for k in range(9):
        a = kit.tau * k / 9
        x, y = -8960 + 26 * kit.cos(a), -3170 + 26 * kit.sin(a)
        wood.bowl((x, y, 0.4), 7.5, rng.choice(kit.OAK))
    kit.jar((-8960, -3170, 0), 9, "8a5f43")
    wood.cloth(rng, (-8990, -2954, 150), 50, 90, (0, -1, 0), "6d6250", 4)
    # Six strokes. The last stops short.
    skin, _ = room.skin("E")
    for k in range(6):
        y, long = -3118 + 11 * k + u(-1, 1), (28 if k < 5 else 12)
        top = 138 + u(-2, 2)
        line = [
            skin(y + 1.6 * kit.sin(t * 5 + k), top - long * t)[0]
            for t in (0, 0.25, 0.5, 0.75, 1)
        ]
        kit.bar(
            [(x - 0.3, a, b) for x, a, b in line],
            [0.4, 1.1, 1.3, 1.0, 0.3],
            "d5d0c2",
            finish="MineRock",
            n=6,
        )
    kit.export(OUT, "RefugeGear")


drain()
wall = rock()
props()
nine(wall)
refuge()
