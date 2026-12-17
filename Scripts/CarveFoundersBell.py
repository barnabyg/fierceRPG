"""Cast the cistern bell with its forged suspension. Dimensions in cm."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts as cuts  # noqa: E402
from VaultCuts import box, export, parts, solid  # noqa: E402


def polar(radius, angle, z):
    radians = math.radians(angle)
    return (radius * math.cos(radians), radius * math.sin(radians), z)


def lathe(profile, material, sides=72):
    verts = []
    for r, z in profile:
        for i in range(sides):
            t = math.tau * i / sides
            verts.append((r * math.cos(t), r * math.sin(t), z))
    faces = [
        (
            row * sides + i,
            row * sides + (i + 1) % sides,
            (row + 1) * sides + (i + 1) % sides,
            (row + 1) * sides + i,
        )
        for row in range(len(profile) - 1)
        for i in range(sides)
    ]
    solid(verts, faces, material, 0)
    if material in ("Iron", "Bronze"):
        for polygon in parts[-1].data.polygons:
            polygon.use_smooth = True


def link(x, z, radius, rise, tube, angle, metal):
    # Round ends and straight shanks. Rotate the plane about Z at each joint.
    verts = []
    for sign in (1, -1):
        for i in range(13):
            a = math.pi * (i / 12 + (sign < 0))
            for j in range(10):
                b = math.tau * j / 10
                r = radius + tube * math.cos(b)
                u, v = r * math.cos(a), tube * math.sin(b)
                verts.append(
                    (
                        x + u * math.cos(angle) - v * math.sin(angle),
                        u * math.sin(angle) + v * math.cos(angle),
                        z + sign * rise + r * math.sin(a),
                    )
                )
    faces = []
    for i in range(26):
        start, end = 10 * i, 10 * ((i + 1) % 26)
        for j in range(10):
            k = (j + 1) % 10
            faces.append((start + j, end + j, end + k, start + k))
    solid(verts, faces, metal, 0)


def carve_bell():
    # Local oak grain placement must agree between the kit and standalone exports.
    state = cuts.rng.getstate()
    cuts.rng.seed(229)
    # Turn wires and rebates directly into the sound bow and shoulder.
    lathe(
        [
            (2, 418),
            (42, 418),
            (51, 415),
            (57, 409),
            (58, 405),
            (61, 404),
            (62, 402),
            (61, 400),
            (59, 399),
            (60, 395),
            (63, 394),
            (64, 392),
            (63, 390),
            (61, 389),
            (65, 362),
            (68, 361),
            (69, 358),
            (68, 356),
            (66, 355),
            (73, 332),
            (85, 310),
            (99, 294),
            (103, 291),
            (107, 291),
            (110, 289),
            (110, 287),
            (109, 286),
            (113, 283),
            (117, 283),
            (121, 281),
            (123, 278),
            (122, 276),
            (120, 275),
            (123, 274),
            (126, 272),
            (126, 268),
            (124, 265),
            (121, 263),
            (114, 263),
            (112, 264),
            (111, 267),
            (108, 268),
            (105, 273),
            (87, 288),
            (66, 318),
            (54, 351),
            (48, 382),
            (2, 391),
        ],
        "Bronze",
        108,
    )
    for i in range(18):
        # Lozenge frieze following the slope of the sound bow.
        t = 360 * i / 18
        solid(
            [
                polar(r, a + t, z)
                for r, a, z in (
                    (76, 0, 331),
                    (84, -3, 318),
                    (98, 0, 300),
                    (84, 3, 318),
                    (89, 0, 317),
                )
            ],
            [(0, 1, 4), (1, 2, 4), (2, 3, 4), (3, 0, 4)],
            "Bronze",
            0.15,
        )
    lathe(
        [
            (4, 407),
            (5, 388),
            (5, 284),
            (14, 270),
            (17, 258),
            (13, 247),
            (7, 243),
            (6, 226),
            (2, 224),
        ],
        "Iron",
        32,
    )

    # Twin cast canons enter the oak beneath its bolted iron straps.
    for x in (-25, 25):
        link(x, 421, 12, 5, 5.5, math.pi / 2, "Bronze")
        box(x, 0, 444, 12, 33, 29, "Iron", 1.5)
        for y in (-17, 17):
            box(x, y, 444, 7, 4, 7, "Iron", 1)
    box(0, 0, 444, 97, 28, 24, "Oak", 3)
    # At 34 cm pitch, the inner ends touch at 17 cm from each centre.
    for i in range(10):
        link(0, 470 + 34 * i, 11, 10.5, 4.5, math.radians(29 + 90 * i), "Iron")
    box(0, 0, 786, 196, 42, 35, "Oak", 3)
    for x in (-77, 77):
        box(x, 0, 786, 10, 46, 40, "Iron", 1)
    export("FoundersBell")
    cuts.rng.setstate(state)


if __name__ == "__main__":
    cuts.out = Path(sys.argv[sys.argv.index("--") + 1])
    carve_bell()
