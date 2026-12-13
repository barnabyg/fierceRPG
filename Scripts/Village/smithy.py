"""Bryn's open forge, facing -Y. Model each usable station separately."""

import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Use the village's timber, tiles and bevelled solids in Blender.
from Village.joinery import block, cuts, roof, shaft, tint  # noqa: E402

rust = "912e22"
ochre = "ffca55"
sides = (-1, 1)


def shelter():
    roof(166, 453, 292, 91, "687892")
    # Timber lining below the slate and an open aisle through to the market.
    for s in sides:
        for i in range(13):
            y = s * (6.5 + i * 13)
            block(0, y, 372 - abs(y) * 0.55, 902, 14, 12, "Timber", "8c5943")
        for x in (-287, 0, 287):
            shaft((x, 0, 366), (x, s * 139, 287), 11)
    for y in (-132, 120):
        block(0, y, 285, 901, 19, 23)
        for x in (-426, 426):
            block(x, y, 144, 22, 22, 288)
            block(x, y, 22, 34, 34, 45, "Ashlar")
            shaft((x, y, 217), (x * 0.84, y, 284), 11)
            for z in (50, 211, 276):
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
        block(213 + i * 16, 95, 99, 11, 11, 163, "Iron")
    block(287, 87, 91, 180, 12, 15)
    # The silhouette projects toward the lane so it reads from the well.
    x = -365
    block(x, -178, 294, 15, 218, 14, "Iron")
    for y in (-256, -156):
        shaft((x, y, 292), (x, y, 268), 2, "Bronze", n=10)
    block(x, -206, 232, 9, 147, 90, "Timber", "492312")
    for face in (-1, 1):
        block(x + 5 * face, -206, 232, 3, 141, 84, "Paint", rust)
        for s in sides:
            block(x + 7 * face, -206, 232 + s * 39, 2, 140, 3, "Paint", ochre)
            block(x + 7 * face, -206 + s * 68, 232, 2, 3, 78, "Paint", ochre)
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
        tint(ochre)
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
    cuts.export("LeatherBench")


def anvil():
    shaft((0, 0, 0), (0, 0, 58), 34, "Timber", n=14, tip=30)
    for z, r in ((8, 34.5), (45, 32)):
        shaft((0, 0, z), (0, 0, z + 6), r, "Iron", n=14)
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
    cuts.export("Anvil")


shelter()
bench()
materials()
anvil()
