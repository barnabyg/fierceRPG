"""Things in the mine that move or stand in more than one place. Each is made about its own origin."""

from math import cos, sin, tau
import sys
from pathlib import Path
from random import Random

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Mine import carpentry as wood  # noqa: E402
from Mine import kit  # noqa: E402

OUT = Path(sys.argv[-1])

rng = Random(4959)
u = rng.uniform


def lamp_pole():
    """A pole with an iron arm toward +X. A lantern hangs from its end, 188 cm up."""
    kit.log(rng, (0, 0, -8), (-3, 0, 200), 5.4, "97795a", n=18)
    kit.bark(rng, (0, 0, -8), (-3, 0, 200), 5.6, 2.6, 0.8, 0.3, 0.7)
    kit.bar(
        [
            (-7, 0, 168),
            (2, 0, 172),
            (14, 0, 186),
            (22, 0, 191),
            (25, 0, 189),
            (25.5, 0, 186),
        ],
        [1.5, 1.4, 1.2, 1.1, 1, 0.8],
        wood.IRON,
    )
    kit.lashing(-2.6, 0, 170, 5.4)
    for _ in range(9):
        a, r = u(0, tau), u(7, 15)
        kit.stone(
            rng, (r * cos(a), r * sin(a), 2), u(4, 9), rng.choice(kit.SHALE), flat=0.7
        )
    kit.export(OUT, "LampPole")


def lever():
    """The cage lever, in its iron quadrant on a post."""
    kit.log(rng, (0, 0, -6), (0, 0, 172), 8, "9c805d", n=22)
    kit.lashing(0, 0, 120, 7.6)
    kit.lashing(0, 0, 24, 8)
    wood.box("Forged", (-9, 0, 78), (4, 13, 34), "6d645d")
    arc = [
        (-13, 34 * sin(a), 84 + 34 * cos(a))
        for a in (k * 0.16 - 1.28 for k in range(17))
    ]
    kit.bar(arc, 1.8, wood.IRON, flat=0.6)
    kit.bar([(-11, 0, 84), (-14, -4, 98), (-15, -11, 126)], [2.6, 2.2, 1.7], wood.IRON)
    kit.bar(
        [(-15, -11, 124), (-15, -14, 137), (-15, -14.6, 140)],
        [2.4, 2.8, 2],
        "d8b06a",
        finish="Brass",
        n=14,
    )
    for z in (72, 84):
        kit.stone(rng, (-12, 0, z), 2.6, "7d746d", finish="Forged", flat=1)
    # The rod to the brake.
    kit.bar([(-11, 5, 70), (-10, 6, 2)], 1.3, wood.IRON)
    # A name board on each side, so that the post hides neither.
    for y in (-9.5, 9.5):
        kit.board(rng, (-30, y, 156), (30, y, 156), 25, 4, (0, 1, 0), "b39a78")
    kit.export(OUT, "CageLever")


def cage_rope():
    """One metre of rope about its middle. The game stretches it as the cage moves."""
    kit.bar([(0, 0, -50), (0, 0, 50)], 2.6, "a08a5e", finish="Canvas", n=12, caps=False)
    kit.export(OUT, "CageRope")


def cage():
    """The cage, about the middle of its deck. The gaps in the deck and the roof let the light through."""
    half, tall = 120, 240
    for k in range(6):
        y = -100 + 40 * k
        kit.board(
            rng, (-half, y, -5), (half, y, -5), 31, 9, (0, 0, 1), rng.choice(kit.WORN)
        )
        kit.board(
            rng,
            (-half, y, tall - 6),
            (half, y, tall - 6),
            31,
            6,
            (0, 0, 1),
            rng.choice(kit.OAK),
        )
    for x in (-104, 0, 104):
        kit.bar([(x, -half, -12), (x, half, -12)], 4, wood.IRON, flat=0.6)
        kit.bar([(x, -half, tall + 1), (x, half, tall + 1)], 3.4, wood.IRON, flat=0.5)
    for x in (-113, 113):
        for y in (-113, 113):
            kit.bar([(x, y, -14), (x, y, tall)], 5, wood.IRON, n=8)
            for z in (8, 108, 228):
                kit.lashing(x, y, z, 5.6)
    for k in range(3):
        z = 18 + 37 * k
        kit.board(
            rng,
            (-117, -110, z),
            (-117, 110, z),
            33,
            4.4,
            (1, 0, 0),
            rng.choice(kit.OAK),
        )
        for y in (-117, 117):
            kit.board(
                rng, (-110, y, z), (110, y, z), 33, 4.4, (0, 1, 0), rng.choice(kit.OAK)
            )
    # Braces up the open half of each side, as straps too thin to hide anything.
    for y in (-114, 114):
        kit.bar([(-110, y, 112), (110, y, 226)], 1.8, wood.IRON, flat=0.5)
        kit.bar([(110, y, 112), (-110, y, 226)], 1.8, wood.IRON, flat=0.5)
    kit.bar([(-114, -110, 112), (-114, 110, 226)], 1.8, wood.IRON, flat=0.5)
    # The bridle, up to the rope.
    for x in (-104, 104):
        for y in (-104, 104):
            kit.bar(
                [(x, y, tall), (x * 0.05, y * 0.05, tall + 64)], 1.7, wood.IRON, n=8
            )
    kit.bar(
        [
            (0, 7 * cos(tau * k / 16), tall + 69 + 7 * sin(tau * k / 16))
            for k in range(17)
        ],
        1.7,
        wood.IRON,
        caps=False,
    )
    kit.bar([(-96, 60, 0), (-96, 60, 70), (-90, 60, 112)], [3, 2.6, 2], wood.IRON)
    kit.bar([(-92, 60, 108), (-84, 60, 130)], 2.8, "d8b06a", finish="Brass", n=14)
    wood.box("Forged", (-96, 60, 3), (20, 14, 8), "6d645d")
    kit.export(OUT, "Cage")


def hatch():
    """The boarded hatch with the order nailed to it. It faces +X."""
    for k in range(5):
        y = -72 + 36 * k
        kit.board(
            rng,
            (0, y, 1),
            (0, y + u(-0.6, 0.6), 219),
            35,
            8,
            (1, 0, 0),
            rng.choice(kit.OAK),
        )
    for z in (50, 175):
        kit.bar([(6, -89, z), (6, 89, z)], 6, wood.IRON, flat=0.28)
        for y in (-72, -36, 0, 36, 72):
            kit.stone(rng, (8, y, z), 2, "7d746d", finish="Forged", flat=1)
    # Two planks nailed across in a hurry.
    kit.board(rng, (7.5, -92, 78), (7.5, 92, 104), 17, 4, (1, 0, 0), "b39a78")
    paper = [
        [
            (
                8.6 + 1.4 * kit.fractal(i / 3, j / 3, 5) * (j < 8),
                -17 + 3.4 * i,
                106 + 4.4 * j,
            )
            for i in range(11)
        ]
        for j in range(11)
    ]
    ink = [
        [
            kit.shade(
                kit.rgb("dccda8"),
                0.45
                if j in (2, 4, 5, 6, 7, 8) and 0 < i < 10 and (3 * i + j) % 5
                else 0.96,
            )
            for i in range(11)
        ]
        for j in range(11)
    ]
    uv = [[(i / 11, j / 11) for i in range(11)] for j in range(11)]
    kit.surface(
        "Canvas",
        [r[::-1] for r in paper],
        [r[::-1] for r in uv],
        [r[::-1] for r in ink],
    )
    kit.stone(rng, (9.6, 0, 148), 1.7, "7d746d", finish="Forged", flat=1)
    kit.export(OUT, "Hatch")


def satchel():
    """Aud's satchel, dropped on its side with its strap trailing."""
    n, m = 26, 14
    rows, uvs, tones = [], [], []
    for j in range(m + 1):
        t = j / m
        row, tone = [], []
        for i in range(n + 1):
            a = -tau * i / n
            fat = (1 - abs(2 * t - 0.9) ** 3 * 0.55) * (
                1 + 0.06 * kit.fractal(2 * cos(a), 2 * sin(a), 3 * t)
            )
            x = 22 * fat * (abs(cos(a)) ** 0.6) * (1 if cos(a) > 0 else -1)
            y = 12 * fat * (abs(sin(a)) ** 0.7) * (1 if sin(a) > 0 else -1)
            row.append((x, y + 4 * t * t, 30 * t))
            tone.append(
                kit.shade(
                    kit.rgb("7a5136"), 0.7 + 0.35 * kit.fractal(x / 7, y / 7, t * 4)
                )
            )
        rows.append(row)
        tones.append(tone)
        uvs.append([(2 * i / n, t) for i in range(n + 1)])
    kit.surface("Strap", rows, uvs, tones)
    flap = [
        [
            (
                -21 + 4.2 * i,
                -13 - 1.6 * kit.fade(j / 5) + 17 * kit.fade((j - 4) / 5),
                12 + 2.3 * j if j < 8 else 30 + 0.6 * (j - 8),
            )
            for i in range(11)
        ]
        for j in range(12)
    ]
    leather = [
        [
            kit.shade(kit.rgb("6a4229"), 0.8 + 0.3 * kit.fractal(i / 3, j / 3, 8))
            for i in range(11)
        ]
        for j in range(12)
    ]
    kit.surface(
        "Strap",
        flap,
        [[(i / 11, j / 12) for i in range(11)] for j in range(12)],
        leather,
    )
    kit.surface(
        "Strap",
        [r[::-1] for r in flap],
        [[(i / 11, j / 12) for i in range(11)] for j in range(12)],
        leather,
    )
    for x in (-11, 11):
        kit.bar(
            [(x, -15.2, 22), (x, -15.6, 9)], 1.7, "4f3322", finish="Strap", flat=0.3
        )
        wood.box("Brass", (x, -16, 13), (4.4, 1.2, 4.4), "d8b06a")
    kit.bar(
        [
            (-20, 2, 24),
            (-34, 6, 12),
            (-44, -4, 1.4),
            (-38, -26, 1.2),
            (-14, -34, 1.2),
            (16, -30, 1.2),
            (30, -14, 3),
            (21, 0, 22),
        ],
        1.9,
        "5a3b27",
        finish="Strap",
        flat=0.35,
    )
    kit.export(OUT, "Satchel")


lamp_pole()
lever()
cage()
cage_rope()
hatch()
satchel()
