"""Intake joinery in centimetres, relative to the centre of the winding axle at floor level."""

from math import cos, sin, tau
from pathlib import Path
from random import Random
import sys

from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# The Blender host needs the scripts directory on its path.
import VaultCuts as cuts  # noqa: E402
from Ferry import weather  # noqa: E402

cuts.out = Path(sys.argv[-1])


def loft(rows, finish):
    size = len(rows[0])
    last = size * (len(rows) - 1)
    ends = [list(range(size)), list(range(last, last + size))]
    sides = []
    for i in range(last):
        j = i + 1 if (i + 1) % size else i + 1 - size
        sides.append([i, j, j + size, i + size])
    cuts.solid([p for rim in rows for p in rim], ends + sides, finish, 0)


def timber(start, end, depth, width, stain, joints):
    """Clip each arris by a different amount where the wood enters a metal shoe."""
    axis = Vector(end) - Vector(start)
    run = axis.normalized()
    across = Vector((run.z, 0, -run.x)) if not run.y else Vector((1, 0, 0))
    lateral = Vector((0, 1, 0)) if not run.y else Vector((0, 0, -1))
    rows = []
    for distance, wear in joints:
        origin = Vector(start) + distance * run
        ring = []
        for i, (a, b) in enumerate(((1, 1), (-1, 1), (-1, -1), (1, -1))):
            cut = rng.uniform(0.8, 1.7) + wear * rng.uniform(0.4, 1.9)
            corners = [(depth / 2, width / 2 - cut), (depth / 2 - cut, width / 2)]
            for d, w in reversed(corners) if i % 2 else corners:
                ring.append(tuple(origin + across * (a * d) + lateral * (b * w)))
        rows.append(ring)
    loft(rows, "Heartwood")

    def damp(x, y, z):
        distance = (Vector((x, y, z)) - Vector(start)).dot(run)
        return min(joints, key=lambda joint: abs(joint[0] - distance))[1]

    weather(axis, stain, damp)


def bolt(x, y, z, radius, length, face, *, rail=False):
    def point(u, v, dz):
        return (x + v, y + u, z + dz) if rail else (x + u, y + v, z + dz)

    # A clipped washer and a shallow domed copper head, facing across the frame.
    for size, positions, metal in (
        (radius, ((-1, 1), (0.7, 1), (1, 0.86)), "Iron"),
        (radius * 0.65, ((0.6, 1), (1.5, 0.93), (2.1, 0.56)), "Bronze"),
    ):
        loft(
            [
                [
                    point(
                        size * r * cos(tau * i / 10),
                        face * (length + d),
                        size * r * sin(tau * i / 10),
                    )
                    for i in range(10)
                ]
                for d, r in positions
            ],
            metal,
        )


def frame(stain):
    timber(
        (-236, 0, 287),
        (273, 0, 287),
        20,
        18,
        (187, 147, 114),
        [
            (0, 0.61),
            (23, 0.43),
            (92, 0.06),
            (204, 0.18),
            (236, 0.62),
            (268, 0.21),
            (412, 0.08),
            (488, 0.42),
            (509, 0.56),
        ],
    )
    for x, direction in ((-224, 1), (261, -1)):
        timber(
            (x, 0, 0),
            (x, 0, 279),
            22,
            16,
            stain,
            [
                (0, 0.88),
                (24, 0.37),
                (81, 0.14),
                (181, 0.08),
                (201, 0.71),
                (218, 0.16),
                (268, 0.14),
                (279, 0.6),
            ],
        )
        timber(
            (x, 0, 198),
            (x + 82 * direction, 0, 280),
            15,
            15,
            (193, 150, 107),
            [(0, 0.7), (23, 0.11), (66, 0), (101, 0.06), (82 * 2**0.5, 0.62)],
        )
        cuts.box(x, 0, 201, 30, 22, 17, "Iron", 1.25)
        cuts.box(x, 0, 12, 24, 18, 24, "Iron", 1)
        for face in (-1, 1):
            bolt(x, 0, 201, 5.3, 11, face)
            bolt(x + 70 * direction, 0, 268, 3.3, 7.5, face)
            bolt(x, 0, 14, 3.4, 9, face)
            bolt(x, 0, 287, 4, 9, face)


def rail_post(y):
    timber(
        (0, y, -145),
        (0, y, 168),
        20,
        13,
        (161, 130, 99),
        [
            (0, 1),
            (148, 0.74),
            (181, 0.35),
            (205, 0.21),
            (225, 0.04),
            (253, 0.47),
            (291, 0.13),
            (313, 0.68),
        ],
    )
    # The turned-down ends of the iron saddle leave only a narrow rubbed edge.
    rim = [
        (-17, 164),
        (-11, 170),
        (11, 170),
        (17, 164),
        (17, 156),
        (10, 151),
        (7, 144),
        (-7, 144),
        (-10, 151),
        (-17, 156),
    ]
    cuts.prism(0, 23, [(y + dy, z) for dy, z in rim], "Iron", 0.8)
    cuts.box(0, y, 170, 23.4, 21, 1.4, "Bronze", 0.44)
    for face in (-1, 1):
        bolt(0, y, 160, 5.4, 11.5, face, rail=True)
        for dz in (-1, 1):
            bolt(0, y + dz * 12.5, 160, 1.65, 11.5, face, rail=True)
        for z in (60, 108):
            bolt(0, y, z, 3.5, 10, face, rail=True)


def rail():
    # Shorten both ends at the raised gate. Leave the gauge visible below the low bar.
    for start, end, posts in (
        (-790, -576, [-770.5, -594]),
        (-284, 810, [-266, 116.5, 456.5, 786.5]),
    ):
        for y in posts:
            rail_post(y)
        cuts.box(-2.5, (start + end) / 2, 60, 11, end - start, 5, "Iron", 0.9)
        cuts.box(-2.5, (start + end) / 2, 108, 13, end - start, 8, "Iron", 1.2)
        joints: list[tuple[float, float]] = [(0, 0.6), (end - start, 0.6)]
        for y in posts:
            joints.append((y - start, 0.4))
        for a, b in zip(posts, posts[1:]):
            joints.extend([(a - start + 39, 0.09), (b - start - 46, 0.05)])
        timber(
            (-2.5, start, 161),
            (-2.5, end, 161),
            15,
            10,
            (166, 134, 102),
            sorted(joints),
        )


for seed, name, stain in (
    (201, "LockIntake", (176, 138, 106)),
    (1201, "LockReturn", (192, 149, 116)),
):
    rng = Random(seed)
    cuts.rng.seed(seed)
    frame(stain)
    cuts.export(name)

rng = Random(2201)
cuts.rng.seed(2201)
rail()
cuts.export("LockRail")
