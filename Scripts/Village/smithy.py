"""Bryn's open forge, facing -Y. Model each usable station separately."""

import sys
from math import cos, sin, tau
from pathlib import Path

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Use the village's timber, tiles and bevelled solids in Blender.
from Village.joinery import (  # noqa: E402
    Sheet,
    block,
    cask,
    colour,
    cuts,
    finish_frontage,
    roof,
    shaft,
    tint,
    worn_border,
)

rust = "912e22"
ochre = "ffca55"
sides = (-1, 1)


def tool_wall():
    # Peg rail behind the leather bench, with mallets and pairs of tongs.
    for x in (-401, -289):
        block(x, 111, 139, 11, 12, 278)
    for z in (137, 202):
        block(-345, 101, z, 140, 9, 12, "Timber", "774125")
        for x in (-401, -289):
            shaft((x, 95, z), (x, 99, z), 3, "Bronze", n=8)
    for x in (-394, -361, -328, -295):
        for s in sides:
            shaft((x + s * 6, 97, 202), (x + s * 6, 74, 202), 2, "Bronze", n=8)
        if x < -340:
            shaft((x, 85, 153), (x, 85, 214), 3, n=10)
            block(x, 85, 211, 28, 13, 13, "Iron" if x == -394 else "Timber", bevel=2)
        else:
            for s in sides:
                shaft(
                    (x + s * 9, 85 + s * 1.6, 147),
                    (x - s * 8, 85 + s * 1.6, 209),
                    2,
                    "Iron",
                    n=8,
                )
                shaft(
                    (x - s * 8, 85 + s * 1.6, 209),
                    (x - s * 3, 85 + s * 1.6, 220),
                    2,
                    "Iron",
                    n=8,
                )
            shaft((x, 80, 180), (x, 90, 180), 3, "Bronze", n=8)
    # Stone wheel in a forked oak stand with a side crank.
    for y in (57, 97):
        for s in sides:
            shaft((-345 + s * 39, y, 0), (-345, y, 79), 9)
        block(-345, y, 73, 48, 12, 15)
    shaft((-345, 66, 76), (-345, 88, 76), 46, "Slate", "bab5a1", 32)
    shaft((-345, 46, 76), (-345, 109, 76), 7, "Iron", n=12)
    shaft((-345, 45, 76), (-319, 45, 63), 5, "Iron")
    shaft((-319, 41, 63), (-319, 51, 63), 4, "Bronze", n=8)


def hearth():
    # The reused armoury forge sits at (-170,64), with its plate at 88.5 cm.
    # Keep the village firebox and embers here so the dungeon stays unchanged.
    for row in range(4):
        for col in range(5):
            block(
                -222 + 26 * col,
                109,
                101 + 24 * row,
                25.5,
                19,
                23.5,
                "Slate",
                "64453a",
                1.2,
            )
    for side in sides:
        block(-170 + side * 41, 46, 93, 6, 74, 10, "Iron")
    block(-170, 10, 93, 88, 6, 10, "Iron")
    for i in range(8):
        for j in range(7):
            x, y = -201 + i * 9, 19 + j * 10
            heat = (i * 7 + j * 11) % 5
            shaft(
                (x, y, 88),
                (x + 1, y + 2, 95 + heat),
                7,
                "Paint",
                ("321b18", "60251b", "c33e14", "fa721a", "ffc646")[heat],
                6,
                4,
            )
            if heat % 2 == 0:
                shaft((x, y, 94), (x - 2, y, 100 + heat), 6, "Slate", "352724", 6, 3)


def chimney():
    # Corbel the fireback out over the coals. The existing smoke rises at
    # (-170, 104), so keep the opening centred on it.
    for i in range(4):
        block(-170, 102 - 9 * i, 190 + 12 * i, 138, 32 + 18 * i, 13, "Slate", "705950")
    block(-170, 74, 237, 145, 98, 12, "Iron")
    for i in range(10):
        z = 256 + 27 * i
        joint = 14 if i % 2 else -14
        for a, b in ((-49, joint), (joint, 49)):
            block(-170 + (a + b) / 2, 104, z, b - a, 73, 27, "Ashlar", bevel=1.3)
    for z, width in ((484, 107), (514, 121)):
        block(-170, 104, z, width, width - 26, 12, "Slate", "847772")
    for s in sides:
        block(-170 + 45 * s, 104, 531, 16, 80, 24, "Ashlar")
        block(-170, 104 + 32 * s, 531, 76, 16, 24, "Ashlar")


def shelter():
    hearth()
    tool_wall()
    first = len(cuts.parts)
    chimney()
    roof(166, 453, 292, 91, "687892")
    # Timber lining below the slate and an open aisle through to the market.
    for s in sides:
        for i in range(13):
            y = s * (6.5 + i * 13)
            block(0, y, 372 - abs(y) * 0.55, 902, 14, 12, "Timber", "8c5943")
        block(0, s * 158, 280, 920, 15, 18, rgb="784d36")
        for x in range(-426, 427, 142):
            shaft((x, 0, 366), (x, s * 180, 267), 11, bevel=1)
            block(x, s * 172, 271, 19, 7, 20, "Iron")
            shaft((x, s * 174, 271), (x, s * 181, 271), 3, "Bronze", n=8)
    for y in (-132, 120):
        block(0, y, 285, 901, 19, 23)
        block(0, y, 300, 898, 13, 14, rgb="784d36")
        if y < 0:
            for z in (277, 293):
                block(0, y - 10, z, 893, 3, 3, "Paint", ochre, 0.4)
            for x in range(-400, 401, 40):
                shaft((x, y - 12, 285), (x, y - 8, 285), 6, "Bronze", n=8)
        for x in (-426, 426):
            block(x, y, 144, 22, 22, 288)
            # Raise the post shoe without widening the collision footprint.
            block(x, y, 34, 32, 32, 70, "Ashlar", bevel=2)
            block(x, y, 74, 34, 34, 12, "Slate", "968379", bevel=1.6)
            shaft((x, y, 217), (x * 0.84, y, 284), 11, bevel=1.3)
            shaft((x, y, 223), (x, y * 0.45, 336), 10, bevel=1)
            for z in (85, 211, 276):
                block(x, y, z, 26, 26, 9, "Iron")
    # Short boarded windbreak behind the seated smith and the stock.
    for i in (*range(-2, 2), *range(7, 15)):
        block(i * 27, 121, 88, 26, 8, 176, "Timber", "9f7054")
    for z in (41, 137, 174):
        block(-13, 114, z, 110, 11, 12)
        block(284, 114, z, 216, 11, 12)
    for x in (38, 360):
        shaft((x, 108, 0), (x, 108, 292), 15)
    # Alternate flat bar with tied bundles of round stock behind the table.
    for i in range(6):
        x = 215 + i * 24
        h = 148 + (i * 29) % 52
        if i % 2:
            block(x, 98, h / 2, 15, 8, h, "Iron", bevel=1.5)
        else:
            for j in range(3):
                a = x + 6 * (j - 1)
                shaft((a, 98, 0), (a, 98, h - (i + j * 13) % 19), 3, "Iron", n=12)
            for level in (h - 28, h - 32):
                block(x, 98, level, 19, 8, 3, "Bronze", bevel=0.6)
    block(287, 87, 91, 180, 12, 15)
    # The silhouette projects toward the lane so it reads from the well.
    x = -365
    block(x, -178, 294, 15, 218, 14, "Iron")
    for y in (-256, -156):
        shaft((x, y, 292), (x, y, 268), 2, "Bronze", n=10)
    block(x, -206, 232, 9, 147, 90, "Timber", "492312")
    for face in (-1, 1):
        block(x + 5 * face, -206, 232, 3, 141, 84, "Paint", rust)
        worn_border(x + 7 * face, -206, 232, 68, 39, ochre)
        contour = [
            (-55, 28),
            (42, 28),
            (42, 15),
            (24, 10),
            (14, 0),
            (14, -13),
            (30, -18),
            (34, -27),
            (-27, -27),
            (-22, -18),
            (-8, -13),
            (-8, 0),
            (-17, 9),
            (-38, 13),
        ]
        cuts.prism(
            x + 8 * face, 3, [(y - 206, z + 232) for y, z in contour], "Paint", 0.65
        )
        tint(ochre, (0, 1, 0))
    finish_frontage(first)
    cuts.export("Smithy")


def dress_station(hide_dye="bb6436"):
    # Cast swatches accept separate dyes for tanned hide, brass and steel.
    # Keep their relief near garment scale on small tools and coarser on plate.
    dyes = {
        "Hide": ("Leather", hide_dye, 28),
        "Silver": ("Brass", "bec8cd", 36),
        "Bronze": ("Brass", "df9c4c", 22),
        "Iron": ("Brass", "62616a", 32),
        "FrontageIron": ("Brass", "828996", 34),
    }
    for part in cuts.parts:
        mesh = part.data
        label = mesh.materials[0].name
        if label not in dyes:
            continue
        finish, dye, scale = dyes[label]
        mesh.materials[0] = cuts.materials[finish]
        for loop in mesh.uv_layers.active.data:
            loop.uv *= 200 / scale
        for vertex, paint in zip(
            mesh.vertices, mesh.color_attributes["Tint"].data, strict=True
        ):
            # Darken undercuts. Catch the upper bevels with a lighter edge.
            nz = vertex.normal.z
            paint.color_srgb = colour(dye, 0.83 + 0.17 * nz + 0.24 * (0.1 < nz < 0.9))


def table(width):
    for s in sides:
        x = s * (width / 2 - 13)
        for y in (-23, 23):
            block(x, y, 42, 12, 12, 84)
            block(x, y, 8, 14, 14, 10, "Iron")
        shaft((x, 0, 16), (x * 0.48, 0, 82), 8)
        block(0, s * 25, 68, width - 9, 9, 20, "Timber", "9a6547")
        for z in (62, 75):
            shaft((x, -32, z), (x, -27, z), 2, "Bronze", n=8)
    for y in (-24, 0, 24):
        block(0, y, 84, width, 24, 8)


def forged(sections, metal, bevel):
    # Stack rectangular cross sections, specified by centre and half extents.
    points = [
        (x + dx * a, y + dy * b, z)
        for x, y, z, a, b in sections
        for dx, dy in ((-1, -1), (1, -1), (1, 1), (-1, 1))
    ]
    loft(points, 4, metal, bevel)


def loft(points, width, metal, bevel, colour="999999"):
    end = len(points) - width
    faces = [list(range(width)), list(range(end, end + width))]
    for base in range(0, end, width):
        for i in range(width):
            a, b = base + i, base + (i + 1) % width
            faces.append([a, b, b + width, a + width])
    cuts.solid(points, faces, metal, bevel)
    tint(colour)
    finish_frontage(len(cuts.parts) - 1)


def rolled_hide(x, y, h, phase, dye):
    # Wind one thick sheet around a hollow core. The last turn opens at the seam.
    hide = Sheet("Leather")
    edge = "e19854"
    previous = None
    for i in range(85):
        angle = phase + (i - 84) * tau / 28
        radius = 2.3 + i * 0.09 + max(0, i - 80) * 0.26
        top = (
            88
            + h
            + 1.1 * sin(angle * 2 + phase)
            + 0.5 * cos(i * 1.7)
            - max(0, i - 79) * 0.8
        )
        section = [
            (x + r * cos(angle), y + r * sin(angle), z)
            for r, z in (
                (radius, 88),
                (radius, top),
                (radius - 1.25, top),
                (radius - 1.25, 88),
            )
        ]
        if previous is None:
            hide.face(section, edge)
        else:
            for j, colour in enumerate((dye, edge, "421c12", "562516")):
                k = (j + 1) % 4
                hide.face(
                    (previous[j], section[j], section[k], previous[k]),
                    colour,
                    [
                        (i / 28, 0),
                        ((i + 1) / 28, 0),
                        ((i + 1) / 28, h / 28),
                        (i / 28, h / 28),
                    ],
                )
        previous = section
    hide.face(section[::-1], edge)
    hide.build()
    # Two narrow turns of waxed cord follow the changing radius of the hide.
    for level in (88 + h * 0.3, 88 + h * 0.68):
        for dz in (0, 1.45):
            cord = []
            for i in range(29):
                a = phase + tau * i / 28
                # Bridge the lip at the overlap and meet the knot on both ends.
                r = 7.8 + i * 0.09 + max(0, i - 24) * 0.22 + max(0, 4 - i) * 0.85
                z = level + dz + 0.45 * sin(a + phase)
                for j in range(6):
                    t = tau * j / 6
                    outer = r + 0.79 * cos(t)
                    cord.append(
                        (x + outer * cos(a), y + outer * sin(a), z + 0.79 * sin(t))
                    )
            loft(cord, 6, "Paint", 0, "b77532")
        a, b = x + 11 * cos(phase), y + 11 * sin(phase)
        shaft((a, b, level - 0.8), (a, b, level + 2.5), 1.9, "Bronze", n=8)
        for sign in sides:
            shaft(
                (a, b, level),
                (a + sign * 2.6, b - 1, level - 4 + sign),
                0.7,
                "Paint",
                "e0aa64",
                6,
            )


def ingot(x, y, z, angle):
    # Clipped corners, a flared foot and a narrow polished bevel above the cast skin.
    def point(u, v, w):
        return (
            x + u * cos(angle) - v * sin(angle),
            y + u * sin(angle) + v * cos(angle),
            z + w,
        )

    def rim(length, width, height):
        return [
            point(u, v, height)
            for u, v in (
                (-length + 2, -width),
                (length - 2, -width),
                (length, -width + 1.5),
                (length, width - 1.5),
                (length - 2, width),
                (-length + 2, width),
                (-length, width - 1.5),
                (-length, -width + 1.5),
            )
        ]

    shoulder = rim(22, 6.6, 9.6)
    loft(rim(22.8, 7.3, 0) + rim(23.5, 7.8, 1.4) + shoulder, 8, "Iron", 0.35)
    loft(shoulder + rim(20.8, 5.5, 11), 8, "Silver", 0.22)


def bullion_scale():
    # Keep the pans above the stock and the feet behind the ingots.
    shaft((7, 28, 88), (7, 28, 94), 8, "Iron", n=16, tip=5)
    shaft((7, 28, 93), (7, 28, 165), 2, "Bronze", n=12)
    for z in (95, 119, 157, 164):
        shaft((7, 28, z), (7, 28, z + 3), 3.5, "Bronze", n=12)
    shaft((7, 28, 166), (7, 28, 174), 4, "Bronze", n=6, tip=0.5)
    block(7, 24, 159, 82, 4, 3, "Iron")
    shaft((7, 20, 159), (7, 28, 159), 5, "Bronze", n=8)
    shaft((7, 19, 159), (7, 21, 159), 2.5, "Iron", n=4)
    for s in sides:
        x = 7 + s * 38
        shaft((7, 24, 153), (x, 24, 159), 1.2, "Bronze", n=8)
        shaft((x, 24, 156), (x, 24, 163), 2.5, "Bronze", n=8)
        for dx, dy in ((-11, -6), (11, -6), (0, 12)):
            shaft((x, 24, 157), (x + dx, 24 + dy, 136), 0.55, "Bronze", n=6)
        shaft((x, 24, 131), (x, 24, 136), 6, "Bronze", n=24, tip=13)
        shaft((x, 24, 136), (x, 24, 136.4), 11.5, "Iron", n=24)
        for dx, h in ((-4, 5), (4, 8)):
            shaft((x + dx, 24, 136), (x + dx, 24, 136 + h), 3.6, "Bronze", n=8, tip=2)


def materials():
    table(165)
    bullion_scale()
    block(0, -31, 57, 143, 7, 52, "Timber", "773e32")
    block(0, -35, 57, 139, 2, 47, "Paint", rust)
    for z in (36, 78):
        block(0, -37, z, 137, 2, 2, "Paint", ochre)
    # Cross-stack the upper bars to show both long faces and cast ends.
    for i, offset in enumerate((-3, 0, -5, -2)):
        ingot(-20 + i * 16, offset, 88, tau / 4)
    for i in range(3):
        ingot(4 + (i % 2) * 3, -19 + i * 16, 99, 0)
    ingot(2, -6, 110, -0.15)
    for roll in (
        (-65, 6, 40, -1, "a0431c"),
        (-43, 10, 34, -2, "ba6626"),
        (-53, -12, 27, -1.7, "75321e"),
        (60, 10, 39, -2.1, "632619"),
        (58, -14, 30, -1.1, "913913"),
    ):
        rolled_hide(*roll)
    for x in (-62, 62):
        block(x, -37, 57, 2, 2, 41, "Paint", ochre, 0.3)
        shaft((x, -37, 57), (x, -39, 57), 7, "Bronze", n=4)
        shaft((x, -39, 57), (x, -40, 57), 4, "Iron", n=4)
        for z in (42, 72):
            shaft((x, -39, z), (x, -35, z), 4, "Bronze", n=8)
            shaft((x, -40, z), (x, -39, z), 2, "Iron", n=8)
    for i in range(3):
        block(0, -17 + i * 18, 22, 133, 17, 6)
        for j in range(5):
            block(-42 + j * 21, -17 + i * 18, 30, 20, 16, 10, "Iron", bevel=1.5)
    dress_station()
    cuts.export("Materials")


def fitting_stand(x):
    block(x, 10, 92, 36, 24, 4, bevel=1.5)
    shaft((x, 10, 94), (x, 10, 157), 5, n=12)
    shaft((x, 10, 149), (x, 10, 155), 10, "Timber", "d29a62", 16, 8)
    # Curved leather panels over the form, with flared overlapping waist bands.
    for z, top, r, end, material in (
        (101, 110, 20, 17, "Hide"),
        (109, 117, 19, 16, "Hide"),
        (116, 124, 17, 18, "Paint"),
        (124, 140, 18, 23, "Hide"),
        (140, 146, 23, 21, "Hide"),
        (146, 151, 21, 11, "Paint"),
    ):
        shaft((x, 10, z), (x, 10, top), r, material, "65230e", 24, end)
        shaft((x, 10, z), (x, 10, z + 1), r + 0.45, "Paint", "b16125", 24)
    for s in sides:
        shaft((x + s * 13, -9, 140), (x + s * 12, -6, 148), 3, "Bronze", n=4)
        shaft((x + s * 13, -10, 143), (x + s * 13, -12, 143), 1.3, "Paint", ochre, 8)
        for i in range(3):
            a, z = x + s * (23 - i * 2), 132 + i * 5
            shaft((a, 10, z), (a, 10, z + 8), 10, "Hide", n=16, tip=7)
            shaft((a, 10, z), (a, 10, z + 1.2), 10.3, "Bronze", n=16)
            shaft((a, 1, z + 3), (a, -1, z + 3), 1.2, "Bronze", n=8)
        for i in range(4):
            eyelet = 125 + i * 3.5
            y = -8 - i * 1.1
            shaft(
                (x + s * 4, y + 1, eyelet),
                (x + s * 4, y - 1, eyelet),
                1.2,
                "Bronze",
                n=8,
            )
            shaft(
                (x + s * 4, y - 1, eyelet),
                (x - s * 4, y - 2.1, eyelet + 3.5),
                0.55,
                "Paint",
                "ffdb97",
                6,
            )
        shaft((x + s * 4, -11, 139), (x + s * 4, -14, 139), 1.2, "Bronze", n=8)
    for i in range(-4, 5):
        a = i * 0.31
        shaft(
            (x + 16 * sin(a), 10 - 16 * cos(a), 120),
            (x + 18 * sin(a), 10 - 18 * cos(a), 120),
            1.2,
            "Bronze",
            n=8,
        )


def rolled_edge(x, z):
    # A cut edge spirals out of the dark core to the unbound lip.
    def point(step, inset):
        angle = step * tau / 28 + x
        r = 1.35 + 0.082 * step - inset
        return (x + r * cos(angle), -12.15, z + r * sin(angle))

    curl = Sheet("Leather")
    for i in range(80):
        curl.face(
            [point(i, 0), point(i + 1, 0), point(i + 1, 1.35), point(i, 1.35)],
            "edac69",
            [(i / 30, 0), ((i + 1) / 30, 0), ((i + 1) / 30, 0.06), (i / 30, 0.06)],
        )
    curl.build()


def bench():
    table(131)
    block(4, 0, 89, 105, 66, 2, "Hide")
    block(4, -34, 69, 105, 3, 42, "Hide")
    for x in range(-44, 55, 5):
        block(x, -36, 53, 3, 1, 1, "Paint", "dbb578", 0.15)
    fitting_stand(12)
    for x, z in ((-54, 98), (-37, 98), (-46, 112)):
        shaft((x, -12, z), (x, 30, z), 8, "Hide", n=20)
        for y in (-7.0, 19.0):
            shaft((x, y, z), (x, y + 3, z), 8.5, "Timber", "eab574", 20)
        # Waxed cord wound twice at one end, three times at the other.
        # Keep the same five solids per roll so later wood UV offsets stay put.
        for y in (-6.8, -5.3, 19.2, 20.2, 21.2):
            shaft((x, y, z), (x, y + 0.7, z), 8.85, "Paint", "c08048", 20)
        rolled_edge(x, z)
    for x in (-34, 11):
        shaft((x, -20, 94), (x + 15, -20, 94), 4, "Timber", n=10)
        shaft((x + 13, -20, 94), (x + 16, -20, 94), 3.6, "Bronze", n=12)
        shaft((x + 15, -20, 94), (x + 30, -20, 94), 1.8, "Silver", n=8, tip=0.3)
    # Waxed thread, brass bobbins and a buckled strap across the hanging hide.
    for y, c in ((-17, "eac595"), (0, "ad4125"), (17, "476361")):
        shaft((54, y, 90), (54, y, 109), 5, "Paint", c, 12)
        for z in (90, 107):
            shaft((54, y, z), (54, y, z + 2), 7, "Bronze", n=12)
        for z in range(93, 107, 3):
            shaft((54, y, z), (54, y, z + 1), 5.5, "Paint", c, 12)
    block(1, -36, 71, 97, 2, 12, "Timber", "602c1c", 0.4)
    for x in range(-40, 0, 7):
        shaft((x, -38, 71), (x, -36, 71), 1.3, "Iron", n=8)
    for s in sides:
        block(12 + s * 9, -38, 71, 2, 3, 17, "Bronze", bevel=0.4)
        block(12, -38, 71 + s * 8, 19, 3, 2, "Bronze", bevel=0.4)
    block(9, -39, 71, 12, 2, 2, "Bronze", bevel=0.4)
    dress_station(hide_dye="cb8458")
    cuts.export("LeatherBench")


def anvil():
    cask(73, 13, 0, 29, 61, water=True)
    # Cool the quench tub reflection without changing the village casks.
    for part in cuts.parts:
        if part.data.materials[0].name == "Paint":
            part.data.materials[0] = cuts.materials["Brass"]
    shaft((0, 0, 0), (0, 0, 58), 34, "Timber", n=14, tip=30)
    for z, r in ((8, 34.5), (45, 32)):
        shaft((0, 0, z), (0, 0, z + 6), r, "Iron", n=14)
        for x in (-18, 0, 18):
            y = -((r * r - x * x) ** 0.5)
            shaft((x, y + 2, z + 3), (x, y - 2, z + 3), 2, "Bronze", n=8)
    for s in sides:
        for x in (-22, 22):
            block(x, s * 18, 59, 6, 6, 19, "Iron")
            shaft((x, s * 18, 67), (x, s * 18, 71), 4, "Bronze", n=6)
    # Broad feet sweep into a pinched waist and flare under the steel face.
    forged(
        [
            (0, 0, 58, 27, 19),
            (0, 0, 62, 26, 18),
            (0, 0, 65, 20, 15),
            (0, 0, 69, 15, 12),
            (0, 0, 74, 13, 10),
            (0, 0, 78, 13.5, 10),
            (0, 0, 82, 17, 11),
            (0, 0, 86, 24, 12),
            (0, 0, 89, 32, 13),
            (0, 0, 95, 33, 13),
        ],
        "Iron",
        0.75,
    )
    # Flatten the top of the horn as it narrows towards the tip.
    rings = [
        (-24, 86, 12, 9),
        (-33, 86, 12, 9),
        (-39, 87, 11, 7),
        (-48, 89, 8, 5),
        (-57, 91, 4, 3),
        (-65, 93, 0.9, 0.8),
    ]
    points = [
        (x, r * cos(tau * i / 24), z + h * sin(tau * i / 24))
        for x, z, r, h in rings
        for i in range(24)
    ]
    loft(points, 24, "Iron", 0)
    # Return the polished face down into a recessed square socket.
    forged(
        [
            (0, 0, 94.5, 34, 14),
            (0, 0, 97.5, 34, 14),
            (26, 5, 97.5, 3, 3),
            (26, 5, 94.8, 3, 3),
        ],
        "Silver",
        0.45,
    )
    for s in sides:
        shaft((0, s * 9, 75), (0, s * 10.6, 75), 4.5, "Bronze", n=8)
        shaft((0, s * 10.5, 75), (0, s * 11, 75), 3.3, "Iron", n=4)
        shaft((0, s * 11, 75), (0, s * 11.4, 75), 1.6, "Bronze", n=10)
    shaft((21, -6, 101), (-11, 4, 101), 2.4, "Timber", n=10)
    block(-10, 4, 102, 9, 18, 9, "Iron", bevel=1.55)
    for s in sides:
        block(-10, 4 + s * 9, 102, 8, 2, 8, "Silver", bevel=0.6)
    for i in range(6):
        shaft(
            (9 + i * 2, -2 - i * 0.625, 101),
            (10.6 + i * 2, -2.5 - i * 0.625, 101),
            2.8,
            "Hide",
            n=10,
        )
    shaft((21, -6, 101), (23, -6.625, 101), 3, "Bronze", n=10)
    dress_station()
    cuts.export("Anvil")


for finish in ("Leather", "Brass"):
    cuts.materials[finish] = bpy.data.materials.new(finish)

shelter()
bench()
materials()
anvil()
