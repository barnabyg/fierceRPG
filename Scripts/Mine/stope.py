"""The Stope, the slanting hole that the ore came out of. World centimetres, as in VaultMineRooms.cpp."""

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

rng = Random(4954)
u = rng.uniform
DOOR, ROAD = (480, 660, 960, 1180), (380, 600, 440, 680)
LAMPS = ((-10560, 872, 940), (-11130, 128, 870), (-11680, 872, 640))


def floor(x, _):
    for a, b, high, low in ((-10730, -11050, 760, 600), (-11450, -11770, 600, 440)):
        if x > a:
            return high
        if x > b:
            return high + (low - high) * (a - x) / (a - b)
    return 440


def roof(x, _):
    return 1240 + (x + 10300) * 380 / 1530


def lode(x, y, z):
    """The seam that they followed down. It dips west, as the roof does."""
    away = abs(
        z - (roof(x, y) - 96) + 0.22 * (y - 500) + 26 * kit.fractal(x / 90, y / 90, 4)
    )
    return 1.25 * kit.fade(1 - away / 44)


def rock():
    room = Shell(
        4,
        (-11800, 100),
        (-10330, 900),
        floor,
        roof,
        gaps={"E": [DOOR], "W": [ROAD]},
        lamps=LAMPS,
        lode=lode,
        relief={"E": 0.5, "W": 0.5},
        swell=34,
        arch=44,
        bank=20,
        damp=[(-10900, 900, 60), (-11300, 100, 40), (-10330, 250, 46)],
    )
    room.dig(pools=[(-11600, 700, 120), (-10850, 800, 80)])
    room.reveal("W", ROAD)
    kit.export(OUT, "StopeRock")
    under_steps = [(-10800, 470, -10300, 670), (-11800, 120, -11450, 340)]
    room.litter(380, 220, clear=under_steps)
    # Broken ore lies on the slopes, where the Delver runs under it.
    for x, y, reach, high in (
        (-10870, 610, (110, 150), 9),
        (-11560, 700, (120, 130), 10),
        (-11240, 560, (120, 130), 6),
        (-10950, 420, (90, 90), 7),
    ):
        for _ in range(90):
            px, py = rng.gauss(x, reach[0] * 0.5), rng.gauss(y, reach[1] * 0.5)
            if room.inside(under_steps)(px, py) or not 360 < py < 880:
                continue
            green = rng.random() < 0.22
            kit.stone(
                rng,
                (px, py, floor(px, py) + high * 0.1),
                u(2, 8),
                "6f9f86" if green else rng.choice(kit.SHALE),
                flat=0.6,
                fine=False,
            )
    for x, y, broad, tall in ((-11380, 830, 84, 80), (-10820, 850, 94, 92)):
        wood.mound(
            rng,
            (x, y, floor(x, y) - 14),
            broad,
            tall,
            150,
            (5, 19),
            (*kit.SHALE, "6f9f86"),
        )
        for k in range(3):
            wood.boulder(
                rng,
                (x + u(-40, 40), y + u(-16, 26), floor(x, y) + 12 + 14 * k),
                u(24, 38),
            )
    kit.export(OUT, "StopeStone")
    # The wall is not level, so its heights are fractions.
    place, heights = room.skin("S")

    def at(x, z):
        low, high = heights(x)
        return place(x, (z - low) / (high - low))

    return at


def way_down():
    """The steps from the Count House, with a rail on the open side."""
    wood.planks(rng, -10392, 480, -10328, 660, 960, False, 7)
    for k in range(7):
        x = -10440 - 50 * k
        wood.step(rng, x, 480, x + 50, 660, 935 - 25 * k, 25, False)
    for y in (484, 656):
        for x, top in ((-10392, 954), (-10540, 878), (-10690, 803)):
            kit.log(rng, (x, y, 752), (x, y, top - 6), 7, rng.choice(kit.OAK), n=16)
        # A stringer under the ends of the treads.
        kit.log(
            rng, (-10386, y, 934), (-10744, y, 756), 8, rng.choice(kit.WORN), taper=1
        )
    y = 474
    for x, foot in ((-10372, 960), (-10530, 885), (-10700, 800)):
        kit.log(
            rng, (x, y, foot - 40), (x, y, foot + 96), 5.5, rng.choice(kit.OAK), n=16
        )
        kit.lashing(x, y, foot + 84, 5.2)
    kit.log(rng, (-10340, y, 1062), (-10716, y, 880), 5, rng.choice(kit.OAK), n=14)


def stages():
    """The timber stages over the spoil along the south wall."""
    wood.planks(rng, -11452, 130, -10866, 330, 690, False, 7)
    for y in (142, 230, 318):
        kit.log(
            rng,
            (-11456, y, 674),
            (-10860, y, 674),
            9,
            rng.choice(kit.OAK),
            taper=0.97,
            step=10,
        )
    for x in (-10950, -11150, -11350, -11440):
        for y in (140, 320):
            wood.leg(rng, (x, y, floor(x, y) - 10), (x, y, 668), 9.5, 1)
        kit.log(
            rng, (x, 142, floor(x, 0) + 6), (x, 318, 662), 5, rng.choice(kit.OAK), n=14
        )
    for k in range(6):
        x = -11500 - 50 * k
        wood.step(rng, x, 130, x + 50, 330, 652 - 38 * k, 38, False)
    kit.export(OUT, "StopeStages")


def stulls():
    """Great logs wedged between the floor and the hanging wall."""
    for x, y in ((-10800, 760), (-11120, 790), (-11520, 760)):
        # VaultMineRooms.cpp leans each by 14 degrees about its middle, which is at 800.
        lean = 0.2493
        low, high = floor(x, y) - 10, roof(x, y) + 16
        a = (x + (800 - low) * lean, y, low)
        b = (x - (high - 800) * lean, y, high)
        kit.log(rng, a, b, 16.5, rng.choice(kit.OAK), taper=0.95, n=34)
        for _ in range(3):
            at = u(0.1, 0.6)
            kit.bark(rng, a, b, 16.4, u(0, 6.2), u(0.5, 0.9), at, at + 0.25)
        for k in (-1, 1):
            kit.board(
                rng,
                (b[0] - 26, y + 9 * k, high - 12),
                (b[0] + 26, y + 9 * k, high - 4),
                16,
                6,
                (0, 0, 1),
                "8d7353",
            )
        for k in range(5):
            kit.stone(
                rng,
                (a[0] + u(-26, 26), y + u(-24, 24), low + 12),
                u(7, 14),
                rng.choice(kit.SHALE),
            )


def left_in_mid_shift(face):
    """Tools dropped where they were being used, and a face that is half drilled."""
    wood.crate(rng, -10668, 136, -10612, 204, 758, 800)
    # A face half drilled, with the steels still in it.
    for x, z, tip in ((-11046, 812, 46), (-11082, 782, 24)):
        (_, y, _), _, _ = face(x, z)
        kit.bar([(x, y - 6, z), (x, y + tip, z + 5)], 1.6, "7d746d", n=8)
        kit.stone(rng, (x, y + 0.6, z), 3.4, "4a4846", flat=1)
    wood.hammer(rng, (-11000, 200, 692.5), (-11052, 214, 694), (0.3, 1, 0))
    wood.pick(rng, (-10460, 142, 762), (-10452, 112, 862))
    wood.shovel(rng, (-10520, 150, 762), (-10510, 114, 890))
    wood.pick(rng, (-11330, 700, 604), (-11268, 728, 612), (0.3, 1, 0.1))
    # A basket of ore that nobody carried up.
    basket(-10910, 282, 690)
    basket(-10700, 390, 760)
    wood.coil(rng, (-11210, 170, 690), 24, 4)
    kit.jar((-10980, 160, 690), 7, "8a5f43")
    # Timber round the doorway to the Ox Road.
    for y in (372, 608):
        wood.leg(rng, (-11794, y, 434), (-11794, y, 684), 10)
    kit.log(rng, (-11792, 346, 690), (-11792, 634, 690), 11, rng.choice(kit.OAK))


def basket(x, y, z):
    """Woven ash, 36 cm across, heaped with ore."""
    n = 40
    for row in range(9):
        r = 14.5 + 0.5 * row
        line = [
            (
                x
                + (r + (1.1 if (k // 2 + row) % 2 else -0.5))
                * kit.cos(kit.tau * k / n),
                y
                + (r + (1.1 if (k // 2 + row) % 2 else -0.5))
                * kit.sin(kit.tau * k / n),
                z + 2 + 3.1 * row,
            )
            for k in range(n + 1)
        ]
        kit.bar(line, 1.7, "a98a5c", finish="Canvas", n=6, caps=False)
    for side in (-1, 1):
        loop = [
            (x + side * 19, y + 6 * kit.cos(a), z + 26 + 8 * kit.sin(a))
            for a in (kit.pi * k / 8 for k in range(9))
        ]
        kit.bar(loop, 1.3, "8d6f45", finish="Canvas", n=7)
    for _ in range(34):
        a, r = u(0, kit.tau), 15 * rng.random() ** 0.5
        kit.stone(
            rng,
            (x + r * kit.cos(a), y + r * kit.sin(a), z + 27 - 0.02 * r * r),
            u(3, 6),
            rng.choice(("6f9f86", "7fae92", *kit.SHALE)),
            flat=0.8,
        )


wall = rock()
way_down()
stages()
stulls()
left_in_mid_shift(wall)
kit.export(OUT, "StopeGear")
