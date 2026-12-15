"""Round oak shield with a riveted bronze rim, iron boss and wrapped rear grip."""

from math import acos, ceil, cos, pi, sin
from pathlib import Path
import sys

from mathutils import Matrix

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from ArmouryDye import paint  # noqa: E402
from Heraldry import project, roundel  # noqa: E402
from VaultCuts import box, export, parts, prism  # noqa: E402


def decorate():
    project("StarOak", (1312, 1199), lambda x, y, z: (670 + y * 20.8, 535 - z * 21.2))


def reverse():
    # On the wrist Y runs across the rows and Z along the joints.
    project("WornOak", (1, 1), lambda x, y, z: (0.5 + z / 50, 0.5 + y / 50))


# Cut matching arcs on the ends of each plank and leave the seams visible.
radius = 24.5
for i in range(6):
    left = max(-radius, (i - 3) * radius / 3 + 0.045)
    right = min(radius, (i - 2) * radius / 3 - 0.045)
    a, b = acos(left / radius), acos(right / radius)
    steps = ceil((a - b) / 0.12)
    edge = [
        (radius * cos(t), radius * sin(t))
        for t in (a + (b - a) * j / steps for j in range(steps + 1))
    ]
    prism(5, 2.8, edge + [(y, -z) for y, z in reversed(edge)], "Oak", 0.12)

    reverse()

    # Independently painted front, with the same seams.
    prism(6.45, 0.3, edge + [(y, -z) for y, z in reversed(edge)], "Oak", 0.04)
    decorate()


def trim():
    # A strip of hammered metal between studs near the top of the source.
    project("StarOak", (1312, 1199), lambda x, y, z: (610 + y * 1.8, 60 - z * 0.89))


roundel(6.6, 0, 0, 25.3, decorate, 0.35, 20, trim=trim)
for z in (-12.85, 12.85):
    box(3.25, 0, z, 1, 40.8, 2.8, "Iron", 0.15)
    reverse()
for y in (-7, 7):
    box(3.4, y, 0, 0.8, 4.8, 5.7, "Iron", 0.3)
    trim()

    box(2, y, 0, 4.8, 2, 4, "Bronze", 0.3)
box(0, 0, 0, 2.2, 15, 3.2, "Hide", 0.55)
for y in (-5, -3, -1, 1, 3, 5):
    box(0, y, 0, 2.5, 0.7, 3.5, "Hide", 0.3)

paint()

# The same mesh tilts on the rack and turns outward on the wrist.
face_up = Matrix.Rotation(-pi / 2, 4, "Y")
for part in parts:
    part.data.transform(face_up)
export("RoundShield")
