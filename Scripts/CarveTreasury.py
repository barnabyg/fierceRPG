"""Blender 5.2. Centimetres, facing local -X."""

import math
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
import VaultCuts as cut  # noqa: E402
from VaultCuts import box, export, lozenge, prism, ring  # noqa: E402

if "--" in sys.argv:
    cut.out = Path(sys.argv[sys.argv.index("--") + 1])


def rays(x, z, inner, outer, count, depth, metal, bevel=True):
    for i in range(count):
        angle = math.tau * i / count
        tip = outer if i % 2 == 0 else (outer + inner) / 2
        points = [
            (r * math.cos(angle + a), z + r * math.sin(angle + a))
            for r, a in [
                (inner, 0),
                (inner * 1.15, 2 / count),
                (tip, 0),
                (inner * 1.15, -2 / count),
            ]
        ]
        prism(x, depth, points, metal, depth / 9 if bevel else 0)


# The hand-sized memorial stands on a narrow foot. The notches around
# its rim echo the strokes of the names on the larger shrine.
for z, width, height, mat in [
    (1, 19, 2, "Iron"),
    (2.4, 17, 1, "Bronze"),
    (4, 12, 2.5, "Iron"),
    (5.4, 11, 1, "Bronze"),
]:
    box(0, 0, z, width * 0.5, width, height, mat, 0.18)
lozenge(0, 0, 9, 5, 6, 4, "Bronze")
ring(0, 22, 11, 4, 3, 32, "Iron", True, 0.14)
for radius in (10.7, 14.7):
    ring(0, 22, radius, 0.7, 3.7, 32, "Bronze", True, 0.09)
rays(0, 22, 4.4, 15, 16, 2, "Bronze")
rays(-1.6, 22, 12, 14, 48, 0.25, "Silver")
lozenge(0, 0, 22, 6, 10, 4, "Bronze")
lozenge(0, 0, 22, 4.3, 8, 5, "Ice")
export("Namesake")


def sun_seat():
    # The first nine pieces keep the wheel's UV offsets. Bring the emblem
    # back onto the shaft and centre the offering plate under the pickup.
    for z, width, height, mat in [
        (9, 104, 18, "Granite"),
        (21, 92, 6, "Bronze"),
        (57, 80, 66, "Granite"),
        (91, 88, 3, "Bronze"),
        (99, 108, 13, "Granite"),
    ]:
        box(18, 0, z, width * 0.8, width, height, mat, min(height / 5, 2))
    box(0, 0, 106, 29, 46, 1, "Iron", 0.3)
    lozenge(-15, 0, 56, 26, 32, 3, "Bronze")
    lozenge(-17, 0, 56, 21, 27, 2, "Iron")
    lozenge(-18, 0, 56, 6, 16, 2, "Bronze")
    ring(47, 169, 48, 19, 15, 32, "Granite", True, 1)
    ring(39, 169, 48, 1.6, 3, 32, "Bronze", True, 0.3)
    ring(39, 169, 64, 3, 4, 32, "Iron", True, 0.4)

    # Leave the bottom arc bare behind the relic. Short rays on either
    # flank keep the tips clear of the pier on the gate side.
    lengths = (105, 81, 99, 79, 90, 76, 80, 72, 75, 72, 75)
    for i in range(-10, 11):
        angle = math.tau * i / 32
        tip = lengths[abs(i)]
        crown_ray(angle, tip)

    # The 19 × 9.5 cm foot lifts out between four raised corner stops.
    for side in (-1, 1):
        box(0, 21 * side, 106.7, 27, 1.6, 1, "Bronze", 0.3)
        box(0, 15 * side, 107, 17, 8, 1.8, "Bronze", 0.6)
        box(0, 15 * side, 107.8, 13, 5, 1, "Iron", 0.4)
        for end in (-1, 1):
            box(end * 6.5, side * 9, 107.3, 2.6, 5, 2.2, "Iron", 0.5)
            box(end * 5, side * 11, 107.4, 5, 2, 2.4, "Bronze", 0.4)

        # Each fork grips the front and back of the wheel, with the
        # heel bedded directly over a corbel under the cap.
        box(47, side * 32, 107, 27, 26, 4, "Iron", 0.8)
        box(47, side * 32, 109, 25, 23, 1.8, "Bronze", 0.4)
        prism(
            47,
            19,
            [(side * y, z) for y, z in [(22, 109), (43, 109), (41, 122), (26, 116)]],
            "Iron",
            0.8,
        )
        for x, direction in ((37, -1), (56, 1)):
            cheek = [
                (21, 109),
                (43, 109),
                (38, 115),
                (40, 129),
                (34, 134),
                (28, 128),
                (28, 116),
            ]
            prism(x, 6, [(side * y, z) for y, z in cheek], "Iron", 0.7)
            lozenge(x + direction * 3, side * 34, 125, 5, 7, 2, "Bronze")
            lozenge(x + direction * 4, side * 34, 125, 2.4, 3.5, 2, "Iron")

        # Splayed shoulders carry the projecting cap past the shaft.
        cut.loft(
            [
                [
                    (18 + x * d, side * (36 + y * w), z)
                    for x, y in [(-1, -1), (-1, 1), (1, 1), (1, -1)]
                ]
                for z, d, w in [(72, 31, 5), (84, 34, 10), (89.8, 37, 12)]
            ],
            "Granite",
            1,
        )
        box(18, side * 45, 91, 75, 7, 3.4, "Iron", 0.6)
    export("SunSeat")


def crown_ray(angle, tip):
    # A narrow bronze spine on a dark blade follows the gate's lance motif.
    s, c = math.sin(angle), math.cos(angle)
    for x, depth, width, root, reach, metal in [
        (38, 5, 5, 52, tip, "Iron"),
        (35.4, 1, 2, 57, tip - 3, "Bronze"),
    ]:
        profile = [(root, 0), (65, width), (reach, 0), (65, -width)]
        prism(
            x,
            depth,
            [(r * s + t * c, 169 + r * c - t * s) for r, t in profile],
            metal,
            depth / 7,
        )


state = cut.rng.getstate()
sun_seat()
cut.rng.setstate(state)
# Two UV draws for each of the original 185 pieces before the standards.
for _ in range(185 * 2):
    cut.rng.random()

# Twin funeral standards flank the processional aisle. The stepped stone
# counterweights support a pierced bronze finial above the tapered enamel field.
for z, w, h in [(14, 97, 28), (37, 76, 19), (78, 64, 63), (118, 79, 17)]:
    box(0, 0, z, w, w, h, "Granite", 2)
for z in (29, 109, 127):
    box(0, 0, z, 80, 80, 3, "Bronze", 0.6)
box(0, 0, 236, 14, 14, 220, "Bronze", 1)
for side in (-1, 1):
    prism(
        side * 10,
        6,
        [(-49, 302), (49, 302), (44, 190), (0, 138), (-44, 190)],
        "Bronze",
        1,
    )
    prism(
        side * 14,
        3,
        [(-44, 297), (44, 297), (39, 193), (0, 146), (-39, 193)],
        "Hide",
        0.6,
    )
    for z in (192, 233, 274):
        lozenge(side * 16, 0, z, 19, 30, 3, "Bronze")
        lozenge(side * 18, 0, z, 13, 23, 2, "Iron")
        lozenge(side * 20, 0, z, 4, 13, 2, "Ice")
ring(0, 351, 34, 8, 10, 24, "Bronze", True, 0.6)
rays(0, 351, 9, 43, 16, 5, "Bronze", bevel=False)
lozenge(0, 0, 351, 8, 17, 9, "Ice")
export("Standard")
