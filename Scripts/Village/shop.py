"""Halvar's shop in centimetres, +X facing the square. The sill is at X=360."""

from math import cos, sin, tau
from random import Random
from Village import pottery
from Village.joinery import (
    Sheet,
    block,
    cask,
    colour,
    cuts,
    finish_frontage,
    flower_box,
    roof,
    shaft,
    tint,
    worn_border,
)

rng = Random(95)
sides = (-1, 1)
oak = "935d42"
gold = "eba947"
pine = "165455"
cream = "ffdfa8"


def lantern(x, y, z):
    for end in (-16, 16):
        block(x, y, z + end, 26, 26, 4, "Iron")
    for a in sides:
        for b in sides:
            block(x + 10 * a, y + 10 * b, z, 3, 3, 32, "Iron")
    block(x, y, z, 19, 19, 29, "Glow")
    shaft((x, y, z + 17), (x, y, z + 24), 18, "Bronze", n=8, tip=4)


def casement(y):
    # The two faces share a single sheet in the middle of the 20 cm wall.
    for side in sides:
        block(350, y + 50 * side, 149, 30, 9, 142, "Timber", oak)
        block(350, y, 149 + 67 * side, 30, 100, 9, "Timber", oak)
    for k in range(-2, 3):
        block(350, y + 23 * k, 149, 6, 3, 127, "Iron")
        block(350, y, 149 + 31 * k, 6, 96, 3, "Iron")
    glass = Sheet("Casement")
    panes = Random(y + 500)
    for row in range(4):
        for col in range(4):
            # Slightly uneven hand-blown panes catch different highlights.
            tilt = panes.uniform(-1.1, 1.1)
            glass.face(
                [
                    (350 + tilt * j, y + (col + i - 2) * 23, 87 + (row + j) * 31)
                    for i, j in ((0, 0), (1, 0), (1, 1), (0, 1))
                ],
                panes.choice(("4c636b", "748581", "605d51", "976f42")),
                [(0, 0), (1, 0), (1, 1), (0, 1)],
            )
    glass.build()


def canopy():
    # A 1.6 m pent roof on knee braces. Keep the original sign and door clear.
    block(368, 0, 417, 30, 412, 23, rgb=oak)
    block(486, 0, 357, 18, 432, 20, rgb=oak)
    for s in sides:
        y = s * 188
        block(366, y, 325, 23, 21, 194, rgb=oak)
        shaft((368, y, 252), (486, y, 357), 12, bevel=1.4)
        for x, pin_z in ((368, 257), (484, 357)):
            shaft((x, y - 13, pin_z), (x, y + 13, pin_z), 4, "Bronze", n=8)
    for y in (-188, -96, 0, 96, 188):
        shaft((357, y, 420), (514, y, 362), 11, bevel=1)
    for i in range(8):
        x = 366 + 20 * i
        z = 428 - i * 7.4
        block(x, 0, z, 21, 429, 10, rgb="b68c67")
        block(x + 4, 0, z + 8, 23, 447, 6, "Slate", "728b9e" if i % 3 else "65778a")
    block(519, 0, 368, 8, 454, 15, "Paint", pine)
    block(524, 0, 371, 3, 449, 2, "Paint", gold, 0.4)


def frontage():
    canopy()
    block(427, 0, 365, 15, 391, 14)
    for side in sides:
        y = 151 * side
        block(427, y, 382, 14, 13, 40)
        shaft((427, y, 364), (427, y, 306), 2.3, "Iron", n=8)
        block(388, y, 222, 95, 10, 10)
        shaft((422, y, 222), (422, y, 204), 2, "Iron", n=8)
        lantern(422, y, 180)
        flower_box(385, side * 277, 55, 1)
    block(427, 0, 291, 10, 354, 76, "Timber", oak)
    block(433, 0, 291, 3, 341, 64, "Paint", pine)
    worn_border(435, 0, 291, 168, 30, gold)
    for s in sides:
        cuts.lozenge(436, 148 * s, 291, 9, 19, 3, "Paint")
        tint(gold, (0, 1, 0))
        for y in (223, 331):
            casement(s * y)
        for x in (368, 332):
            block(x, 277 * s, 74, 36, 236, 14)
        for y in [143 * s, 410 * s]:
            for k in (-1, 0, 1):
                block(365, y + 15 * k, 149, 9, 14, 143, "Timber", "719683")
            for z in (102, 195):
                block(372, y, z, 8, 46, 9)
        for y in [108 * s, 276 * s, 440 * s]:
            block(350, y, 169, 36, 15, 338, "Timber", oak)


def shell():
    # A tight plank floor, warm plaster and a heavy timber collar above the door.
    for i in range(-13, 14):
        block(
            0,
            i * 33,
            0,
            712,
            33,
            8,
            "Timber",
            rng.choice(["b58464", "c49776", "ca936a"]),
        )
    block(0, 0, 321, 707, 895, 13, "Timber", "b57656")
    block(-350, 0, 160, 20, 890, 320, "Lime", cream)
    block(350, 0, 279, 20, 179, 86, "Lime", cream)
    for s in sides:
        # Return the plaster around a real opening from Y=170 to 384.
        for y, w in ((128.5, 83), (414.5, 61)):
            block(350, s * y, 160, 20, w, 320, "Lime", cream)
        for z, h in ((39, 78), (270, 100)):
            block(350, s * 277, z, 20, 214, h, "Lime", cream)
        block(0, s * 440, 160, 722, 20, 320, "Lime", cream)
        block(0, s * 440, 32, 748, 40, 78, "Slate", "8d8981")
        block(350, s * 266, 32, 30, 358, 78, "Slate", "99928b")
        for x in range(-340, 341, 170):
            block(x, 440 * s, 160, 18, 37, 320, "Timber", oak)
            shaft((x, 420 * s, 211), (x, 344 * s, 303), 9)
        for z in [72, 229, 314]:
            block(0, s * 440, z, 733, 30, 14, "Timber", oak)
            block(-350, s * 265, z, 40, 383, 14, "Timber", oak)
            block(350, s * 265, z, 40, 383, 14, "Timber", oak)
        cuts.prism(350 * s, 20, [(-444, 317), (444, 317), (0, 549)], "Lime", 1, 300)
        tint(cream)
        block(358 * s, 0, 321, 22, 894, 22, "Timber", oak)
        for j in range(-3, 4):
            h = 223 - abs(j) * 54
            block(366 * s, 108 * j, 321 + h / 2, 17, 12, h, "Timber", oak)
        for y in (-415, 415):
            shaft((368 * s, y, 330), (368 * s, 0, 540), 13)
        for x in [160 * s, 330 * s]:
            block(x, 0, 304, 18, 862, 22, "Timber", oak)
    # A boarded soffit closes the daylight gap between plaster and rake.
    for s in sides:
        cuts.prism(
            0, 790, [(0, 556), (462 * s, 315), (462 * s, 296), (0, 537)], "Timber", 1
        )
        tint(oak, (1, 0, 0))
        shaft((395, 0, 541), (395, 462 * s, 300), 9, rgb="cb9964", bevel=1)
    roof(461, 394, 318, 241, "68879b")
    # Turned ridge finial in the shop colours.
    shaft((394, 0, 535), (394, 0, 610), 13, "Paint", pine, n=8, tip=8)
    for z in (579, 608):
        shaft((394, 0, z), (394, 0, z + 6), 15, "Bronze", n=8)
    shaft((394, 0, 614), (394, 0, 644), 12, "Bronze", n=8, tip=1)
    frontage()


def pot(x, y, z, r, h, c):
    # Tapered body and shoulder, contrasting lip, cork and paper band.
    def turn(base, top, lower, upper, colour):
        shaft(
            (x, y, z + h * base),
            (x, y, z + h * top),
            lower * r,
            "Paint",
            colour,
            16,
            upper * r,
        )

    turn(0, 0.64, 0.79, 1, c)
    turn(0.64, 0.8, 1, 0.5, c)
    turn(0.8, 0.95, 0.5, 0.47, c)
    turn(0.9, 0.96, 0.56, 0.56, gold)
    turn(0.96, 1, 0.41, 0.5, "c78f5b")
    turn(0.24, 0.52, 0.89, 0.98, "f5dfae")
    for level, radius in ((0.23, 0.88), (0.52, 0.97)):
        turn(level, level + 0.035, radius + 0.014, radius + 0.024, "a26e36")


def stoneware(x, y, z, r, h, glaze, style):
    # A foot ring and rounded belly, then either a wide lid or a narrow neck.
    neck = (0.63, 0.34, 0.45)[style]
    profile = [
        (0, 0.66),
        (0.06, 0.71),
        (0.1, 0.68),
        (0.22, 0.86),
        (0.38, 0.98),
        (0.53, 1),
        (0.63, 0.96),
        (0.71, 0.83),
        (0.8, neck),
        (0.88, neck),
    ]
    for i, ((a, ra), (b, rb)) in enumerate(zip(profile, profile[1:])):
        pigment = "af6537" if i == 0 else cream if i == 4 else glaze
        shaft(
            (x, y, z + a * h), (x, y, z + b * h), r * ra, "Paint", pigment, 24, r * rb
        )
    for level, width in ((0.38, 1), (0.53, 1.02), (0.85, neck + 0.1)):
        shaft(
            (x, y, z + h * level),
            (x, y, z + h * level + 0.8),
            r * width,
            "Paint",
            gold,
            24,
        )
    for i in range(12):
        angle = tau * i / 12
        shaft(
            (x + 0.94 * r * cos(angle), y + 0.94 * r * sin(angle), z + h * 0.46),
            (x + 1.02 * r * cos(angle), y + 1.02 * r * sin(angle), z + h * 0.46),
            min(h * 0.05, r * 0.16),
            "Paint",
            glaze,
            4,
        )
    if style == 0:
        shaft(
            (x, y, z + h * 0.88),
            (x, y, z + h * 0.95),
            r * 0.75,
            "Paint",
            glaze,
            24,
            r * 0.38,
        )
        shaft(
            (x, y, z + h * 0.95), (x, y, z + h), r * 0.17, "Bronze", n=12, tip=r * 0.22
        )
    else:
        shaft(
            (x, y, z + h * 0.88),
            (x, y, z + h),
            r * neck * 0.84,
            "Timber",
            "dca86a",
            14,
            r * neck,
        )


def helm(x, side, colour):
    # Domed sallet on a turned stand, visor facing the aisle.
    y = side * 395
    for z, top, radius, end, metal in (
        (130.5, 134, 15, 11, "Timber"),
        (134, 146, 5, 6, "Timber"),
        (142, 154, 16, 16, "Iron"),
        (154, 161, 16, 14, "Iron"),
        (161, 166, 14, 9, "Iron"),
        (166, 168, 9, 3, "Iron"),
        (153, 155, 16.8, 16.8, "Bronze"),
    ):
        shaft((x, y, z), (x, y, top), radius, metal, oak, 20, end)
    block(x, side * 380, 150, 20, 3, 4, "Paint", "20151a", 0.6)
    block(x, side * 378, 147, 3, 3, 15, "Bronze")
    for s in sides:
        block(x + s * 11, side * 383, 143, 7, 5, 15, "Iron", bevel=2)
        shaft(
            (x + s * 11, side * 382, 148),
            (x + s * 11, side * 379, 148),
            1.7,
            "Bronze",
            n=8,
        )
    shaft((x, y, 167), (x, y, 171), 4, "Bronze", n=10, tip=2)
    shaft((x, y, 170), (x, y + side * 10, 173), 2, "Paint", colour, 10, 4)
    shaft((x, y + side * 10, 173), (x, y + side * 19, 161), 4, "Paint", colour, 10, 1)


def arms_display(y, colour):
    # A double-height bay with a sun shield between two upright swords.
    block(-329, y, 178, 6, 151, 96, "Timber", "593326")
    for s in sides:
        a = y + s * 53
        block(-313, a, 139, 29, 15, 4, "Timber", oak)
        block(-313, a, 190, 29, 15, 4, "Timber", oak)
        cuts.prism(
            -298,
            4,
            [(a, 131), (a - 5, 146), (a - 6, 198), (a + 6, 198), (a + 5, 146)],
            "Iron",
            0.8,
        )
        tint("cccccc")
        block(-296, a, 173, 1, 2, 48, "Paint", "b8c8cf", 0.3)
        block(-298, a, 198, 7, 32, 4, "Bronze")
        for end in sides:
            shaft(
                (-298, a + end * 12, 198), (-298, a + end * 18, 194), 2.6, "Bronze", n=8
            )
        shaft((-298, a, 200), (-298, a, 218), 3, "Paint", colour, 12)
        for z in (201, 207, 213, 217):
            shaft((-298, a, z), (-298, a, z + 1), 3.3, "Bronze", n=12)
        cuts.lozenge(-298, a, 220, 5, 5, 7, "Bronze")
        tint(gold)
    block(-313, y, 162, 31, 18, 62, "Timber", oak)
    for x, r, mat, c in (
        (-298, 36, "Bronze", gold),
        (-295, 33, "Paint", colour),
        (-292, 13, "Bronze", gold),
        (-289, 9, "Iron", cream),
    ):
        shaft((x - 3, y, 176), (x + 1, y, 176), r, mat, c, 32)
    for i in range(12):
        angle = tau * i / 12

        def radial(r, delta=0):
            return (y + r * cos(angle + delta), 176 + r * sin(angle + delta))

        cuts.prism(
            -293,
            2,
            [radial(12, -0.19), radial(29 if i % 2 else 23), radial(12, 0.19)],
            "Paint",
            0.2,
        )
        tint(gold)
        a, b = radial(34.5)
        shaft((-296, a, b), (-294, a, b), 1.4, "Iron", n=8)


def dry_goods():
    # Apothecary drawers and folded lengths of dyed wool on the side shelves.
    for s in sides:
        for x in (-22, 150):
            for dx in (-56, -19, 19, 56):
                for z in (37, 58):
                    block(x + dx, s * 396, z, 36, 47, 20, "Timber", oak)
                    block(x + dx, s * 372, z, 28, 2, 14, "Paint", pine, 0.4)
                    block(x + dx, s * 370, z, 14, 2, 7, "Bronze", bevel=0.4)
                    shaft(
                        (x + dx, s * 370, z),
                        (x + dx, s * 366, z),
                        2,
                        "Bronze",
                        n=8,
                        tip=3,
                    )
            if x == -22:
                for dx, c in zip((-48, 0, 48), ("aa3221", pine, gold), strict=True):
                    helm(x + dx, s, c)
                continue
            for i, c in enumerate(("974138", "cf953e", pine)):
                a = x + 49 * (i - 1)
                for j in range(3 + i):
                    block(a + j % 2, s * 396, 134 + 8 * j, 44, 43, 8, "Paint", c, 3)
                    for edge in (-15, 15):
                        block(
                            a + j % 2 + edge,
                            s * 374,
                            134 + 8 * j,
                            3,
                            2,
                            6,
                            "Paint",
                            cream,
                            0.5,
                        )
        cask(278, 310 * s, 4, 38, 94)
        cask(286, 225 * s, 4, 29, 70)
        # A window display on the cask lids, clear of the door swing.
        pot(278, 299 * s, 98.5, 14, 42 + 6 * s, "bd672c")
        pot(281, 325 * s, 98.5, 10, 32, "337971")
        pot(286, 225 * s, 74.5, 17, 54 - 7 * s, "c59742")
        # Hanging bunches under the ceiling beam.
        for i in range(5):
            y = s * (206 + 26 * i)
            z = 246 + 8 * (i % 3)
            shaft((160, y, 297), (160, y, z), 1, "Timber", cream, 6)
            for j in range(-2, 3):
                end = (160 + 5 * (j % 2), y + 5 * j, z - 26 + abs(j) * 4)
                shaft((160, y, z + 5), end, 1, "Paint", "819045", 6, 4)
                shaft(
                    end,
                    (end[0], end[1], end[2] - 9),
                    4,
                    "Paint",
                    ("ac3621", "e8bf60", "817193")[i % 3],
                    7,
                    1,
                )
            shaft((160, y, z - 2), (160, y, z + 3), 4, "Timber", cream, 8)


def half_wrapped_order(x, y, z):
    """One folded length of the shop's striped wool, open towards the pan."""
    for i in range(2):
        block(x, y, z + 2.65 + 4.7 * i, 18, 28, 4.8, "Paint", "235752", 1.8)
        for dx in (-5, 5):
            block(
                x + dx,
                y + 13.85,
                z + 2.65 + 4.7 * i,
                1.8,
                0.55,
                3,
                "Paint",
                "e4bc80",
                0.25,
            )

    # Crease the paper around the bundle. Leave one corner loose on the wood.
    paper = Sheet("Paint")

    def point(dx, dy, dz):
        return x + dx, y + dy, z + dz

    def fold(rgb, *corners):
        # Paint uses vertex colour. Give each facet a UV patch so vertical
        # creases also have a full tangent basis on import.
        uv = [(0, 0), (1, 0), (1, 1), (0, 1)]
        paper.face([point(*p) for p in corners], rgb, uv[: len(corners)])

    block(x, y - 4, z + 0.12, 20, 22, 0.24, "Paint", "bc884e", 0.05)
    fold("cf9c61", (-10, -15, 0), (10, -15, 0), (9, -15, 9), (-9, -15, 9))
    fold("dca967", (-9, -15, 9), (9, -15, 9), (0, -6, 10.3))
    for s in (-1, 1):
        a = (s * 10, -15, 0)
        b = (s * 10, 7, 0)
        c = (s * 10, 5 + s, 8)
        d = (s * 10, -12, 9)
        e = (s * 8, -14, 10.5)
        f = (s * 8, 4 + s, 10.3)
        fold("c18b50", a, b, c, d)
        fold("b07a44", a, d, e, (s * 9, -15, 9))
        fold("eabf80", d, c, f, e)
        fold(
            "e1ac68", e, f, (-s * 3, -1, 10.9 + s * 0.3), (-s * 4, -10, 10.9 + s * 0.3)
        )
        g = (s * 13, 12, 0.2)
        fold("d7a364", b, g, c)
        fold("ebbe7e", c, g, (s * 11, 19, 1.4), (s * 10, 11, 4))
    paper.build()

    # A single turn of dark flax with two ends left to tie.
    cord = [
        (10, -5, 0.3),
        (10.3, -5, 8),
        (8, -5, 10.7),
        (0, -5, 11.6),
        (-8, -5, 10.7),
        (-10.3, -5, 8),
        (-10, -5, 0.3),
    ]
    for strand in (
        cord,
        [(-2, -5, 11.5), (0, -4, 12.5), (3, 0, 11.8), (7, 4, 10.7)],
        [(1, -5, 11.5), (0, -6, 12.3), (-4, -9, 11.5), (-6, -13, 11)],
    ):
        for start, end in zip(strand, strand[1:]):
            shaft(point(*start), point(*end), 0.42, "Paint", "693716", 7)


def accounts():
    # Brass balance on one end, an open daybook and ink on the other.
    x, y = -158, 167
    shaft((x, y, 88), (x, y, 94), 17, "Bronze", n=16, tip=10)
    shaft((x, y, 94), (x, y, 156), 3, "Bronze", n=10, tip=2)
    shaft((x, y, 155), (x, y, 166), 6, "Bronze", n=8, tip=1)
    block(x, y, 148, 4, 84, 4, "Bronze")
    for s in sides:
        a = y + s * 38
        for dx, dy in ((12, 0), (-6, 10), (-6, -10)):
            shaft((x, a, 148), (x + dx, a + dy, 111), 0.65, "Bronze", n=6)
        shaft((x, a, 107), (x, a, 112), 6, "Bronze", n=16, tip=14)
        shaft((x, a, 112), (x, a, 113), 12, "Iron", n=16)
        block(-159, -150 + s * 16, 89, 44, 32, 2, "Paint", "48241a", 0.4)
        block(-159, -150 + s * 16, 92, 41, 30, 4, "Paint", cream, 0.7)
        for i in range(7):
            block(
                -174 + 5 * i,
                -150 + s * 16,
                94.2,
                0.85,
                22 - i % 3 * 3,
                0.4,
                "Paint",
                "78442a",
                0,
            )
    half_wrapped_order(-147, -96, 88)
    pot(-165, -205, 88, 8, 16, pine)
    shaft((-165, -205, 103), (-174, -217, 138), 1, "Timber", cream, 6)
    shaft((-170, -212, 121), (-174, -217, 139), 4, "Paint", cream, 6, 0.5)


def merchant_banner():
    shaft((-320, -72, 281), (-320, 72, 281), 4, "Bronze", n=10)
    for s in sides:
        block(-330, s * 60, 281, 24, 6, 7, "Iron")
        block(-320, s * 50, 272, 5, 10, 22, "Paint", gold)
    cuts.prism(
        -320, 4, [(-56, 265), (56, 265), (56, 191), (0, 165), (-56, 191)], "Paint", 0.5
    )
    tint(pine)
    for s in sides:
        block(-317, s * 51, 228, 2, 3, 72, "Paint", gold, 0.2)
        shaft((-317, s * 52, 193), (-317, 0, 169), 2, "Paint", gold)
    for x, r, c in ((-316, 34, gold), (-314, 28, "85342a"), (-312, 18, cream)):
        cuts.lozenge(x, 0, 221, r, r, 2, "Paint")
        tint(c)
    for y in (-38, 38):
        cuts.lozenge(-316, y, 221, 6, 11, 2, "Paint")
        tint(cream)


def counter():
    # Keep the original solid count so later stock keeps its seeded UV offsets.
    first = len(cuts.parts)
    for x, depth, stain in (
        (-180, 20, "ba8560"),
        (-160, 20, "cf9e70"),
        (-145, 10, "bf865e"),
    ):
        block(x, 0, 84, depth, 470, 8, "Timber", stain, 0.45)
    finish_frontage(first)
    # Open up the grain across each plank so fewer dark knots interrupt the top.
    for board in cuts.parts[first:]:
        for uv in board.data.uv_layers.active.data:
            uv.uv.x *= 0.45

    block(-160, 0, 43, 54, 461, 76, "Timber", oak)
    for z in (10, 78):
        block(-131, 0, z, 8, 463, 6, "Timber", "895435", 0.6)
    for k in range(-2, 3):
        y = k * 90
        block(-131, y, 44, 6, 80, 63, "Timber", "a76a47")
        block(-127, y, 44, 4, 67, 52, "Timber", "315b4b")
        for side in sides:
            for z in (20, 68):
                shaft(
                    (-129, y + side * 37, z),
                    (-127.6, y + side * 37, z),
                    1.2,
                    "Timber",
                    "74442a",
                    10,
                )
        cuts.lozenge(-124.7, y, 44, 10, 15, 1.6, "Timber")
        tint("ca9143", (0, 0, 1))
        cuts.lozenge(-124, y, 44, 7, 11, 1.2, "Timber")
        tint("365645", (0, 0, 1))


def counter_edge():
    # Wrap the grain over one eased nosing. Paint uses the same wood maps with
    # less relief and lower roughness, like the smoother finish on handled wood.
    lip = Sheet("FrontagePaint")
    # X, height, distance around the profile, fraction of stain rubbed away.
    profile = [
        (-140, 87.6, 0, 0),
        (-139.6, 88, 0.6, 0),
        (-136, 88, 4.2, 0.18),
        (-131, 88, 9.2, 0.7),
        (-129.8, 87.7, 10.4, 0.95),
        (-129, 86.9, 11.6, 1),
        (-128.7, 85.7, 12.8, 0.8),
        (-128.7, 82, 16.5, 0.12),
        (-130, 80, 19, 0),
        (-140, 80, 29, 0),
    ]
    stain, bare = colour("714129"), colour("c18c57")

    def section(y):
        wear = max(0, 1 - abs(y + 6) / 64) * (0.9 + 0.1 * cos(y * 0.22))
        return [
            (
                (x, y, z),
                tuple(
                    a + (b - a) * wear * weight
                    for a, b in zip(stain, bare, strict=True)
                ),
                (distance / 270, -y / 270),
            )
            for x, z, distance, weight in profile
        ]

    left = section(-235)
    for y in range(-230, 236, 5):
        right = section(y)
        for i in range(len(profile) - 1):
            lip.face(*zip(left[i], left[i + 1], right[i + 1], right[i], strict=True))
        left = right
    for side in sides:
        end = [(x, side * 235, z) for x, z, _, _ in profile[::side]]
        lip.face(end, "593620", [(x / 270, z / 270) for x, _, z in end])
    lip.build()


def stock():
    pottery.prepare()
    merchant_banner()
    # Open-backed shelves around the merchant and along the two side walls.
    colours = ("a84527", "18454c", "306d63", "d18f28", "506391")
    for side in sides:
        for x, y in [
            (-310, side * 165),
            (-310, side * 338),
            (-22, side * 396),
            (150, side * 396),
        ]:
            wall = x != -310

            def panel(dy, z, w, h):
                if wall:
                    block(x + dy, y, z, w, 51, h)
                else:
                    block(x, y + dy, z, 51, w, h)

            for edge in (-81, 81):
                panel(edge, 124, 9, 245)
            for row, z in enumerate([23, 74, 127, 178, 230]):
                display = not wall and abs(y) == 165
                if display and row == 3:
                    continue
                panel(0, z, 165, 7)
                if not wall:
                    block(-283, y, z, 4, 154, 3, "Paint", pine, 0.2)
                    for dy in (-67, 0, 67):
                        block(-280, y + dy, z, 2, 9, 4, "Bronze", bevel=0.3)
                    if display and row == 2:
                        arms_display(y, pine if side > 0 else "9e3022")
                        continue
                    if row == 2 and abs(y) == 338:
                        for i in range(12):
                            h = 26 + (i * 7 + side * 3) % 16
                            a = y - 66 + i * 12
                            bottom = z + 3.5
                            depth = -289 + i % 3
                            leather = colours[(i // 3 + side) % 5]
                            block(
                                depth - 15,
                                a,
                                bottom + h / 2,
                                28,
                                9,
                                h - 2,
                                "Paint",
                                "dfbb84",
                            )
                            for edge in (-5, 5):
                                block(
                                    depth - 15,
                                    a + edge,
                                    bottom + h / 2,
                                    31,
                                    1,
                                    h,
                                    "Paint",
                                    leather,
                                    0.3,
                                )
                            block(
                                depth, a, bottom + h / 2, 5, 11, h, "Paint", leather, 2
                            )
                            for dz in (3, 6, h - 4):
                                block(
                                    depth + 2.5,
                                    a,
                                    bottom + dz,
                                    1,
                                    9,
                                    1,
                                    "Paint",
                                    gold,
                                    0.3,
                                )
                            cuts.lozenge(
                                depth + 2, a, bottom + h * 0.6, 3, 4, 2, "Paint"
                            )
                            tint(cream)
                        continue
                if row == 4 or (wall and row in (0, 2)):
                    continue
                # Mix small flasks and matching pairs of storage jars in each bay.
                batch = rng.randrange(len(colours))
                for i, offset in enumerate((-59, -34, -6, 26, 56)):
                    style = (i + row + side) % 3
                    inset = rng.uniform(-7, 6)
                    stoneware(
                        x + (offset if wall else inset),
                        y + (inset if wall else offset),
                        z + 3.5,
                        (10, 12, 14, 15, 12)[i],
                        rng.uniform(26, 33) if style == 0 else rng.uniform(34, 42),
                        colours[(batch + i // 2) % len(colours)],
                        style,
                    )
    # Walnut counter and a raised seat. Leave the centre clear for the trader's pan.
    block(-260, 0, 17, 160, 191, 34)
    counter()
    forms = {73: pottery.jar, 104: pottery.bottle, -73: pottery.crock}
    for side in sides:
        block(-161, side * 332, 47, 65, 192, 91, "Timber", oak)
        block(-161, side * 332, 94, 70, 194, 7)
        for i in range(7):
            block(-153, side * (273 + i * 19), 124, 6, 17, 51, "Timber", "d3ab82")
        for z in [105, 142]:
            block(-147, side * 330, z, 6, 139, 8)
        for i in range(2):
            args = (
                -170 + rng.randint(-9, 9),
                side * (73 + i * 31),
                88,
                rng.randint(8, 14),
                rng.randint(21, 36),
                rng.choice(colours),
            )
            if args[1] in forms:
                forms[args[1]](*args[:3])
                # Eight replaced pot solids drew two UV offsets each.
                for _ in range(16):
                    cuts.rng.random()
            else:
                pot(*args)
        shaft((-100, side * 144, 308), (-100, side * 144, 221), 2, "Iron", n=8)
        lantern(-100, side * 144, 197)
    dry_goods()
    accounts()
    # A runner leads from the threshold to the counter.
    block(85, 0, 4.6, 373, 173, 1, "Paint", "932f24", 0)
    for x in range(-59, 230, 72):
        for radius, c, layer in (
            (34, gold, 5.2),
            (29, pine, 5.4),
            (17, cream, 5.6),
            (11, "a43829", 5.8),
        ):
            shaft((x, 0, layer), (x, 0, layer + 0.2), radius, "Paint", c, 8)
        for s in sides:
            block(x, s * 45, 5.4, 11, 11, 0.6, "Paint", cream, 0)
    for y in range(-81, 82, 6):
        for x in (-105, 275):
            block(x, y, 4.7, 10, 3, 1, "Paint", cream, 0)
    for s in sides:
        for y in (71, 80):
            block(85, s * y, 5.3, 366, 3, 0.7, "Paint", gold, 0)
        for i in range(-5, 6):
            block(85 + 32 * i, s * 63, 5.4, 10, 6, 0.8, "Paint", "eaba79", 0)


def trade_pan():
    """Foot and turned rim around an empty, shallow bowl. The entire object takes E."""
    shaft((0, 0, -6), (0, 0, -4), 14, "Bronze", n=32, tip=12)
    shaft((0, 0, -4), (0, 0, -2), 12, "Iron", n=32)
    shaft((0, 0, -2), (0, 0, 0), 12, "Bronze", n=32, tip=15)
    for i in range(32):
        a, b = i * tau / 32, (i + 1) * tau / 32

        def ring(t, r, z):
            return (r * cos(t), r * 0.8 * sin(t), z)

        cuts.solid(
            [
                ring(t, r, z)
                for t in (a, b)
                for r, z in ((14, -0.5), (22, 5), (21, 5), (14, 0))
            ],
            [
                (0, 1, 2, 3),
                (4, 5, 6, 7),
                (0, 1, 5, 4),
                (1, 2, 6, 5),
                (2, 3, 7, 6),
                (3, 0, 4, 7),
            ],
            "Bronze",
            0,
        )
        tint(gold)
        shaft(ring(a, 22, 5), ring(b, 22, 5), 1.1, "Bronze", n=8)
    for side in sides:
        block(side * 23, 0, 4, 6, 11, 2, "Bronze", bevel=0.6)
        shaft((side * 24, 0, 5), (side * 24, 0, 6), 1.2, "Iron", n=8)
    finish_frontage(0)
    cuts.export("TradePan")


def build():
    shell()
    stock()
    finish_frontage(0)
    counter_edge()
    cuts.export("Provisions")
    trade_pan()
