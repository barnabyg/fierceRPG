"""Bryn's open forge, facing -Y. Model each usable station separately."""

import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Use the village's timber, tiles and bevelled solids in Blender.
from Village.joinery import (  # noqa: E402
    block,
    cask,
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
    for i in range(10):
        h = 131 + (i * 29) % 72
        block(213 + i * 16, 95, h / 2, 11, 11, h, "Iron")
        block(213 + i * 16, 95, h - 14, 12, 12, 6, "Bronze")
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


def materials():
    table(165)
    block(0, -31, 57, 143, 7, 52, "Timber", "773e32")
    block(0, -35, 57, 139, 2, 47, "Paint", rust)
    for z in (36, 78):
        block(0, -37, z, 137, 2, 2, "Paint", ochre)
    for row in range(3):
        for col in range(4 - row):
            x = -14 + col * 16 + row * 8
            block(x, 0, 94 + row * 12, 15, 47, 12, "Silver", bevel=1.6)
            block(x, -24, 94 + row * 12, 7, 1, 3, "Bronze", bevel=0.25)
    for x in (-62, -43, 60):
        shaft((x, 0, 88), (x, 0, 124), 9, "Hide", n=12)
        shaft((x, 0, 102), (x, 0, 106), 9.5, "Bronze", n=12)
        for r, c in ((7, "4d271f"), (5, "c68253"), (3, "38201a")):
            shaft((x, 0, 124), (x, 0, 125 - r * 0.1), r, "Paint", c, 12)
    for x in (-62, 62):
        for z in (42, 72):
            shaft((x, -39, z), (x, -35, z), 2, "Bronze", n=8)
    for i in range(3):
        block(0, -17 + i * 18, 22, 133, 17, 6)
        for j in range(5):
            block(-42 + j * 21, -17 + i * 18, 30, 20, 16, 10, "Iron", bevel=1.5)
    cuts.export("Materials")


def bench():
    table(131)
    block(4, 0, 89, 105, 66, 2, "Hide")
    block(4, -34, 69, 105, 3, 42, "Hide")
    for x in range(-44, 55, 5):
        block(x, -36, 53, 3, 1, 1, "Paint", "dbb578", 0.15)
    for y, z in ((18, 98), (1, 98), (10, 112)):
        shaft((-51, y, z), (43, y, z), 8, "Hide", n=18)
        for x in (-35, 25):
            shaft((x, y, z), (x + 4, y, z), 8.5, "Timber", "eab574", n=16)
        shaft((42, y, z), (44, y, z), 4, "Timber", "38201a", n=16)
    for x in (-34, 11):
        shaft((x, -20, 94), (x + 15, -20, 94), 4, "Timber", n=10)
        shaft((x + 15, -20, 94), (x + 30, -20, 94), 1.8, "Iron", n=8, tip=0.3)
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
    cuts.export("LeatherBench")


def anvil():
    cask(73, 13, 0, 29, 61, water=True)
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
    block(0, 0, 62, 53, 38, 9, "Iron")
    block(0, 0, 73, 26, 22, 19, "Iron")
    for s in sides:
        shaft((s * 19, 0, 63), (s * 9, 0, 74), 11, "Iron")
        shaft((s * 10, 0, 76), (s * 20, 0, 86), 12, "Iron")
    block(0, 0, 88, 67, 27, 14, "Iron")
    shaft((-33, 0, 86), (-64, 0, 92), 10, "Iron", n=14, tip=1)
    block(0, 0, 96, 68, 28, 3, "Silver")
    shaft((21, -6, 101), (-11, 4, 101), 2.4, "Timber", n=10)
    block(-10, 4, 102, 9, 18, 9, "Iron")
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
    block(27, 6, 97.6, 6, 6, 0.4, "Iron", bevel=0)
    cuts.export("Anvil")


shelter()
bench()
materials()
anvil()
