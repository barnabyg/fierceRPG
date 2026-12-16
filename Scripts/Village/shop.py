"""Halvar's shop in centimetres, +X facing the square. The sill is at X=360."""

from math import cos, sin, tau
from random import Random
import bpy
from Heraldry import project, relief, roundel
from Village import finishes, pottery
from Village.sallet import display_helm
from Village.drapery import (
    crate_linen,
    grain_sack,
    herb_bundle,
    merchant_banner,
    runner,
)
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


def interior_oak(first):
    # Keep joinery's grain projection and seeded offsets, without the village
    # texture's baked-in board divisions and ironwork.
    finish_frontage(first)
    for part in cuts.parts[first:]:
        mesh = part.data
        if mesh.materials[0].name == "FrontageTimber":
            mesh.materials[0] = cuts.materials["Heartwood"]


def shell():
    # A tight plank floor, warm plaster and a heavy timber collar above the door.
    exterior_seed = cuts.rng.getstate()
    for i in range(-20, 21):
        block(
            0,
            i * 21,
            0,
            712,
            21,
            8,
            "Timber",
            rng.choice(["976749", "a67855", "946747"]) if abs(i) > 4 else "ae805c",
            0.36,
        )
    block(0, 0, 325, 712, 895, 5, "Timber", "3e2418")
    for i in range(-15, 16):
        block(
            i * 23,
            0,
            321,
            23,
            895,
            13,
            "Timber",
            rng.choice(["855333", "955e3d", "9d6640", "8b5a3d"]),
            0.31,
        )
    block(0, 0, 304, 18, 862, 22, "Timber", oak)
    for side in sides:
        # Overlap the jamb and casement reveals behind the existing trim.
        for reveal in (91, 170, 384):
            block(341, side * reveal, 159, 7, 9, 316, "Timber", "573323", 0.35)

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
            beam = {-340: -330, -170: -160, 0: 0, 170: 160, 340: 330}[x]
            shaft((x, 427 * s, 211), (beam, 344 * s, 303), 10, rgb="895539", bevel=0.6)
            shaft((x + 6, 410 * s, 232), (x + 8, 410 * s, 232), 1.9, "Iron", n=10)
        for z in [72, 229, 314]:
            block(0, s * 440, z, 733, 30, 14, "Timber", oak)
            block(-350, s * 265, z, 40, 383, 14, "Timber", oak)
            block(350, s * 265, z, 40, 383, 14, "Timber", oak)
        for x in [160 * s, 330 * s]:
            block(x, 0, 304, 18, 862, 22, "Timber", "75462e")
    interior_oak(0)
    # Preserve the original UV offsets for the gables, sign and exterior trim.
    cuts.rng.setstate(exterior_seed)
    skip_solids(30)
    for s in sides:
        skip_solids(26)
        cuts.prism(350 * s, 20, [(-444, 317), (444, 317), (0, 549)], "Lime", 1, 300)
        tint(cream)
        block(358 * s, 0, 321, 22, 894, 22, "Timber", oak)
        for j in range(-3, 4):
            h = 223 - abs(j) * 54
            block(366 * s, 108 * j, 321 + h / 2, 17, 12, h, "Timber", oak)
        for y in (-415, 415):
            shaft((368 * s, y, 330), (368 * s, 0, 540), 13)
        skip_solids(2)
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


def skip_solids(n):
    # Each old solid consumed two UV offsets. Keep unrelated timber unchanged.
    for _ in range(2 * n):
        cuts.rng.random()


def supplies(x, y, z, row, side, wall):
    # Arrange in lots by use. Offsets run along the shelf from the bay centre.
    jar, bottle, crock = pottery.jar, pottery.bottle, pottery.crock
    honey, russet, ash, toast = "fff0db", "d89475", "9db5b0", "be9779"
    preserves = [
        (-56, 0, jar, 1.36, toast),
        (-26, 7, jar, 0.90, honey),
        (32, -5, crock, 1.22, russet),
        (59, 7, crock, 0.86, russet),
    ]
    oils = [
        (-61, -5, bottle, 1.13, ash),
        (-46, 10, bottle, 0.88, ash),
        (-37, -9, bottle, 1.08, toast),
        (-13, 3, bottle, 0.76, honey),
        (49, 1, jar, 1.26, russet),
    ]
    measures = [
        (-52, 3, crock, 1.42, ash),
        (12, -6, crock, 1.10, honey),
        (36, 6, crock, 0.86, toast),
        (57, 9, crock, 0.61, toast),
    ]
    stores = [
        (-58, -2, jar, 1.32, russet),
        (-22, 2, jar, 1.43, russet),
        (13, -1, jar, 1.28, ash),
    ]
    refills = [
        (-57, 6, bottle, 0.87, honey),
        (-36, 1, bottle, 1.13, toast),
        (18, 2, crock, 0.78, ash),
        (45, -5, jar, 1.32, toast),
    ]
    if wall:
        lots = (refills, measures) if x < 0 else (preserves, oils)
        upper = row == 3
        if side < 0:
            upper = not upper
        lot = lots[0] if upper else lots[1]
    elif abs(y) == 165:
        lots = (stores, oils) if side > 0 else (preserves, measures)
        lot = lots[row]
    else:
        by_row = (
            {0: measures, 1: refills, 3: preserves}
            if side > 0
            else {0: stores, 1: preserves, 3: oils}
        )
        lot = by_row[row]
    spin = Random(x * 10000 + y * 10 + row)
    for offset, depth, form, size, pigment in lot:
        form(
            x + (offset * side if wall else depth),
            y + (depth if wall else offset * side),
            z,
            spin.uniform(-3, 3),
            scale=size,
            tint=pigment,
            count=24,
        )
    # Five former shelf pots per bay, each built of 25 solids plus any lid.
    skip_solids(125 + sum((i + row + side) % 3 == 0 for i in range(5)))


def hanging_lamp(y):
    # A candle stub behind the cage, with a drip tray and a flared smoke hood.
    x = -100
    # The ceiling underside is 314.5 cm above the local origin.
    shaft((x, y, 316), (x, y, 311), 6, "Bronze", n=16, tip=3)
    shaft((x, y, 312), (x, y, 220), 1.15, "Bronze", n=10)
    for z in (307, 227, 222):
        shaft((x, y, z), (x, y, z + 2.8), 2.9, "Bronze", n=12, tip=2.35)

    def corner(index, z):
        a = tau * (index + 0.5) / 8
        return (x + 15 * cos(a), y + 15 * sin(a), z)

    for z in (182, 209):
        for i in range(8):
            shaft(corner(i, z), corner(i + 1, z), 0.85, "Bronze", n=6)
    shaft((x, y, 221), (x, y, 212), 4, "Bronze", n=8, tip=18)
    for z in (180, 211):
        shaft((x, y, z), (x, y, z + 2), 16, "Iron", n=8)
    for a in sides:
        for b in sides:
            shaft(
                (x + 10 * a, y + 10 * b, 182),
                (x + 10 * a, y + 10 * b, 211),
                1,
                "Bronze",
                n=8,
            )
    shaft((x, y, 182), (x, y, 186), 6, "Bronze", n=12, tip=9)
    shaft((x, y, 186), (x, y, 195), 3, "Paint", "daa568", 12)
    shaft((x, y, 195), (x, y, 198), 1, "Glow", n=10, tip=2.4)
    shaft((x, y, 198), (x + 0.8, y, 205), 2.4, "Glow", n=10, tip=0.25)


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


def enamel(sample, colour=(1, 1, 1)):
    project("SunCourt", (1536, 1024), sample, colour, "Tint")


def display_pair(y):
    for side in sides:
        a = y + side * 53
        for z in (154, 195):
            block(-314, a, z, 26, 10, 2, "Timber", oak)
            for end in sides:
                shaft(
                    (-302, a + end * 3, z),
                    (-296, a + end * 3, z),
                    0.58,
                    "Bronze",
                    gold,
                    10,
                )
        # Two silver planes meeting along a raised centre line.
        rows = [(132, 0.1, 0.08), (146, 1.03, 0.52), (196, 2.1, 0.92), (205, 2.38, 1)]
        points = [
            (-298 + d * h, a + w * r, z)
            for z, w, h in rows
            for d, r in [(0, -1), (1, 0), (0, 1), (-1, 0)]
        ]
        faces = [(0, 1, 2, 3), (12, 13, 14, 15)]
        for i in range(0, 12, 4):
            for j in range(4):
                k = (j + 1) % 4
                faces.append((i + j, i + k, i + k + 4, i + j + 4))
        cuts.solid(points, faces, "Iron", 0)
        enamel(
            lambda x, b, z: (289 + (b - a) * 6, 282 + (205 - z) * 8.45), (0.77, 0.91, 1)
        )
        shaft((-298, a, 206), (-298, a, 218), 1.7, "Paint", n=20)
        mesh = cuts.parts[-1].data
        mesh.color_attributes.remove(mesh.color_attributes["Tint"])
        enamel(lambda x, b, z: (289 + (b - a) * 7, 228 - (z - 206) * 8))
        for end in sides:
            outline = [
                (0, 202),
                (1, 204),
                (3, 206),
                (6, 207.1),
                (9, 206.9),
                (11, 205.9),
                (12, 204),
                (11.7, 205.9),
                (10, 207.5),
                (7, 208.5),
                (4, 208.6),
                (1.5, 207.8),
                (0, 207),
            ]
            cuts.prism(-298, 3, [(a + end * b, z) for b, z in outline], "Iron", 0.16)
            enamel(
                lambda x, b, z: (289 + (b - a) * 8.6, 263 - (z - 206) * 6),
                (0.83, 0.93, 1),
            )
        for z, r in [(221, 3.55), (206, 1.72)]:
            relief(
                a,
                z,
                [
                    (-300, 0.04),
                    (-300, r * 0.8),
                    (-299, r),
                    (-296, r),
                    (-295.4, r * 0.85),
                    (-295, 0.04),
                ],
                32,
            )
            enamel(lambda x, b, h: (291 + (b - a) * 30 / r, 97 - (h - z) * 30 / r))


def painted_sun(y):
    block(-313, y, 178, 29, 12, 35, "Timber", oak)

    def decorate():
        enamel(lambda x, b, z: (765 + (b - y) * 9.58, 479 - (z - 178) * 9.58))

    for board in range(-3, 4):
        edge = []
        for i in range(13):
            dy = 9.4 * board + 0.77 * (i - 6)
            edge.append((dy, (33**2 - dy**2) ** 0.5))
        cuts.prism(
            -295,
            3,
            [(y + d, 178 + h) for d, h in edge]
            + [(y + d, 178 - h) for d, h in reversed(edge)],
            "Oak",
            0.08,
        )
        decorate()
    roundel(-293.5, y, 178, 36, decorate, 0.295, 24)


def arms_display(y):
    # Preserve the seeded grain sequence of the surrounding shelves.
    state = cuts.rng.getstate()
    block(-329, y, 178, 6, 151, 96, "Timber", "593326")
    display_pair(y)
    painted_sun(y)
    cuts.rng.setstate(state)
    skip_solids(56)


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
                for dx, c, style, yaw in (
                    (-48, "aa3221", "guard", 0.44),
                    (0, pine, "pine", 0),
                    (48, gold, "comb", -0.48),
                ):
                    if s == 1:
                        state = cuts.rng.getstate()
                        display_helm(x + dx, s, c, style, yaw)
                        cuts.rng.setstate(state)
                        skip_solids(16)
                    else:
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
        pottery.jar(278, 299 * s, 98.5, -1.4 * s, scale=1.21, tint="f7bc94")
        pottery.bottle(281, 325 * s, 98.5, 2.1 * s, scale=0.95, tint="adc9bb")
        pottery.crock(286, 225 * s, 74.5, 1.6 * s, scale=1.47, tint="eabe96")
        skip_solids(24)
        for i in range(3):
            herb_bundle(160, s * (220 + 44 * i), 297, 250 + 7 * i)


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
    paper = Sheet("Linen")

    def point(dx, dy, dz):
        return x + dx, y + dy, z + dz

    def fold(rgb, *corners):
        # Sample the unprinted fibre patch at paper scale.
        uv = [(0.6, 0.1), (0.79, 0.1), (0.79, 0.31), (0.6, 0.31)]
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
        (0, -5, 11.4),
        (-8, -5, 10.7),
        (-10.3, -5, 8),
        (-10, -5, 0.3),
    ]
    for strand in (
        cord,
        [(-2, -5, 11.5), (0, -4, 12.5), (3, 0, 11.8), (7, 4, 10.45)],
        [(1, -5, 11.5), (0, -6, 12.3), (-4, -9, 11.5), (-6, -13, 11)],
    ):
        for start, end in zip(strand, strand[1:]):
            shaft(point(*start), point(*end), 0.31, "Paint", "50280f", 7)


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
        pages = Random(41 + s)
        for layer in range(5):
            block(
                -159,
                -150 + s * 16,
                90.4 + layer * 0.8,
                41 + pages.uniform(-0.4, 0.4),
                30,
                0.8,
                "Paint",
                ("9c7041", "bc9459", "a37a4a", "af8a51", "c29f6d")[layer],
                0.14,
            )
        for i in range(10):
            length = pages.uniform(9, 16)
            for j in range(9):
                block(
                    -175 + i * 3.45 + pages.uniform(-0.35, 0.35),
                    -150 + s * (4 + length * j / 9),
                    94.045,
                    pages.uniform(0.17, 0.48),
                    length / 10,
                    0.09,
                    "Paint",
                    "4a2e22",
                    0,
                )
            block(
                -175 + i * 3.45,
                -150 + s * 26,
                94.05,
                0.39,
                pages.uniform(1, 3),
                0.1,
                "Paint",
                "583325",
                0,
            )
    half_wrapped_order(-147, -96, 88)
    pottery.crock(-165, -205, 88, 1.8, scale=0.58, tint="67797c")
    skip_solids(8)
    # Rest the nib on the glazed floor and the shaft against the rolled rim.
    shaft((-165, -205, 89), (-173.5, -216.35, 138), 1, "Timber", cream, 6)
    shaft((-170.55, -212.4, 121), (-173.7, -216.6, 139), 3, "Paint", "b69460", 6, 0.5)


def counter():
    # The three planks run along the length of the counter.
    for x, depth, stain in (
        (-180, 20, "ba8560"),
        (-160, 20, "cf9e70"),
        (-145, 10, "bf865e"),
    ):
        block(x, 0, 84, depth, 470, 8, "Timber", stain, 0.45)
    block(-160, 0, 43, 54, 461, 76, "Timber", oak)
    for z in (10, 78):
        block(-131, 0, z, 8, 463, 6, "Timber", "895435", 0.6)
    for k in range(-2, 3):
        y = k * 90
        block(-131, y, 44, 6, 80, 63, "Timber", "804827")
        block(-127, y, 44, 4, 67, 52, "Timber", "244334")
        for side in sides:
            block(-124.8, y + side * 33, 44, 2.2, 2.4, 53, "Timber", "996231", 0.3)
            block(-124.8, y, 44 + side * 25, 2.2, 64, 2.4, "Timber", "aa7337", 0.3)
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
        scuffs = Random(k + 123)
        for edge in sides:
            for _ in range(9):
                block(
                    -124.92,
                    y + scuffs.uniform(-30, 30),
                    44 + edge * scuffs.uniform(22.9, 24),
                    0.25,
                    scuffs.uniform(0.4, 4),
                    scuffs.uniform(0.18, 0.72),
                    "Timber",
                    "b78750",
                    0.04,
                )


def counter_edge():
    lip = Sheet("Heartwood")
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
    stain, bare = colour("6a3822"), colour("ae7241")

    # Carry dark fibres round the rolled edge. Use the existing low-relief
    # finish, with colour sampled more closely where the stain has worn thin.
    def grain(distance, y):
        drift = 0.23 * sin(y * 0.09 + distance * 0.4) + 0.08 * cos(y * 0.24)
        phase = distance + drift
        pores = cos(phase * 7.2 + sin(y * 0.17 + distance))
        return 0.99 + 0.056 * sin(phase * 2.9) + 0.039 * pores - 0.14 * pores**8

    samples = []
    for p, q in zip(profile, profile[1:]):
        steps = max(1, round(4 * (q[2] - p[2]))) if 0.5 < p[2] < 16 else 1
        for i in range(steps):
            samples.append(
                tuple(a + (b - a) * i / steps for a, b in zip(p, q, strict=True))
            )
    samples.append(profile[-1])

    def section(y):
        wear = max(0, 1 - abs(y + 6) / 64) * (0.9 + 0.1 * cos(y * 0.22))
        for x, z, distance, weight in samples:
            tone = grain(distance, y)
            rgb = tuple(
                (a + (b - a) * wear * weight) * tone
                for a, b in zip(stain[:3], bare[:3], strict=True)
            )
            yield (
                (x, y, z),
                (*rgb, 1 - 0.48 * wear * weight),
                (distance / 120, -y / 185),
            )

    left = list(section(-235))
    for y in range(-233, 236, 2):
        right = list(section(y))
        for i in range(len(samples) - 1):
            lip.face(*zip(left[i], left[i + 1], right[i + 1], right[i], strict=True))
        left = right
    for side in sides:
        end = [(x, side * 235, z) for x, z, _, _ in profile[::side]]
        lip.face(end, "593620", [(x / 270, z / 270) for x, _, z in end])
    lip.build()


def cabinet_front(y):
    before_boards = cuts.rng.getstate()
    for offset in (-46, 46):
        for row, stain in zip((-1, 0, 1), ("875433", "815032", "8c5936"), strict=True):
            block(-128, y + offset, 47 + row * 23, 4, 79, 22, "Timber", stain, 0.65)
    block(-127, y, 47, 6, 11, 69, "Timber", "865431", 0.65)
    # Keep the original three boards' UV budget for the top and later stock.
    cuts.rng.setstate(before_boards)
    skip_solids(3)


def stock():
    pottery.prepare()
    merchant_banner()
    # Open-backed shelves around the merchant and along the two side walls.
    colours = ("723c29", "1e302b", "273d33", "784923", "3c302a")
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
                    block(x + dy, y, z, w, 51, h, "Timber", "956741")
                else:
                    block(x, y + dy, z, 51, w, h, "Timber", "956741")

            for edge in (-81, 81):
                panel(edge, 124, 9, 245)
            for row, z in enumerate([23, 74, 127, 178, 230]):
                display = not wall and abs(y) == 165
                if display and row == 3:
                    continue
                panel(0, z, 165, 7)
                if not wall:
                    block(-283, y, z, 4, 154, 3, "Timber", "214537", 0.2)
                    for dy in (-67, 0, 67):
                        block(-280, y + dy, z, 2, 9, 4, "Bronze", bevel=0.3)
                    if display and row == 2:
                        arms_display(y)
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
                            tint("9c733f")
                        continue
                if row == 4 or (wall and row in (0, 2)):
                    continue
                supplies(x, y, z + 3.5, row, side, wall)
    # Stained oak counter and a raised seat. Leave the centre clear for the trader's pan.
    block(-260, 0, 17, 160, 191, 34)
    counter()
    pottery.jar(-169, 73, 88)
    grain_sack(-174, 103, 88, 0.65, "bc915b")
    pottery.crock(-173, -73, 88, 1.28, tint="f1cfa6")
    crate_linen()
    for side in sides:
        centre = side * 332
        block(-161, centre, 47, 65, 192, 91, "Timber", "70452d")
        for end in sides:
            block(-127, centre + end * 91, 47, 6, 9, 90, "Timber", "865431")
            block(-127, centre, 47 + end * 39, 6, 174, 9, "Timber", "895235")
        cabinet_front(centre)
        block(-161, centre, 94, 70, 194, 7, "Timber", "90562f")
        hanging_lamp(side * 144)
        if side > 0:
            grain_sack(-165, 279, 97.5, 1.12, "c9ab7b")
            grain_sack(-166, 330, 97.5, 1.37, "b58653")
            grain_sack(-150, 384, 97.5, 0.94, "bd9a68")
            herb_bundle(-160, 281, 296, 244)
            continue
        block(-166, -333, 148, 32, 144, 4, "Timber", "764825", 0.55)
        for i in range(7):
            block(-153, side * (273 + i * 19), 124, 6, 17, 51, "Timber", "9c6847")
        for z in [105, 142]:
            block(-147, side * 330, z, 6, 139, 8)
    dry_goods()
    accounts()
    runner()


def trade_pan():
    """Foot and turned rim around an empty, shallow bowl. The entire object takes E."""
    shaft((0, 0, -6), (0, 0, -4), 14, "Bronze", n=32, tip=12)
    shaft((0, 0, -4), (0, 0, -2), 12, "Iron", n=32)
    shaft((0, 0, -2), (0, 0, 0), 12, "Bronze", n=32, tip=15)
    # Turn one continuous section so the brass highlight crosses the seam.
    # The rolled rim retains the original 22 cm centre and 1.1 cm bead.
    profile = [(14, -0.5), (17, 1.1), (20.9, 4.0), (22, 3.9)]
    for j in range(1, 13):
        angle = tau * j / 16 - tau / 4
        profile.append((22 + 1.1 * cos(angle), 5 + 1.1 * sin(angle)))
    profile.extend([(20.7, 4.7), (17, 2.0), (14, 0)])
    vertices = []
    faces = []
    count = 96
    for j, (r, z) in enumerate(profile):
        for i in range(count):
            angle = tau * i / count
            vertices.append((0.01 * r * cos(angle), -0.008 * r * sin(angle), z / 100))
            left = j * count + i
            right = j * count + (i + 1) % count
            if j:
                faces.append((left - count, left, right, right - count))
    mesh = bpy.data.meshes.new("RolledBrass")
    mesh.from_pydata(vertices, [], faces)
    mesh.polygons.foreach_set("use_smooth", [True] * len(faces))
    uv = mesh.uv_layers.new(name="UVMap")
    for face in mesh.polygons:
        row, col = divmod(face.index, count)
        for index, (u, v) in zip(
            face.loop_indices, ((0, 0), (0, 1), (1, 1), (1, 0)), strict=True
        ):
            uv.data[index].uv = ((col + u) / count, (row + v) / len(profile))
    mesh.materials.append(cuts.materials["Bronze"])
    bowl = bpy.data.objects.new("RolledBrass", mesh)
    bpy.context.collection.objects.link(bowl)
    cuts.parts.append(bowl)
    tint(gold)
    for side in sides:
        block(side * 23, 0, 4, 6, 11, 2, "Bronze", bevel=0.6)
        shaft((side * 24, 0, 5), (side * 24, 0, 6), 1.2, "Iron", n=8)
    finish_frontage(0)
    cuts.export("TradePan")


def build():
    finishes.oak()
    finishes.linen()
    shell()
    finish_frontage(0)
    first = len(cuts.parts)
    stock()
    interior_oak(first)
    counter_edge()
    cuts.export("Provisions")
    trade_pan()
