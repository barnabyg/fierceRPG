"""Round oak shield with a riveted bronze rim, iron boss and wrapped rear grip."""

from math import acos, ceil, cos, pi, sin
from pathlib import Path
import sys

from mathutils import Matrix

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from ArmouryDye import paint  # noqa: E402
from Heraldry import project, roundel  # noqa: E402
from VaultCuts import box, export, lozenge, parts, prism  # noqa: E402


def decorate():
    project("StarOak", (1312, 1199), lambda x, y, z: (670 + y * 20.8, 535 - z * 21.2))


# Cut matching arcs on the ends of each plank and leave the seams visible.
radius = 24.5
for i in range(7):
    left = max(-radius, (i - 3.5) * 7 + 0.12)
    right = min(radius, (i - 2.5) * 7 - 0.12)
    a, b = acos(left / radius), acos(right / radius)
    steps = ceil((a - b) / 0.12)
    edge = [
        (radius * cos(t), radius * sin(t))
        for t in (a + (b - a) * j / steps for j in range(steps + 1))
    ]
    prism(5, 2.8, edge + [(y, -z) for y, z in reversed(edge)], "Oak", 0.12)

    # Sample narrow strips of the same ash used for the find next to it.
    def grain(x, y, z, board=i):
        across = (y - (board - 3) * 7) * 8
        along = z * 5.6 + board * 4
        return 475 + along * 0.37 + across, 425 - along + across * 0.37

    project("NightWatch", (1199, 1312), grain, (0.6, 0.65, 0.73))

    # Separate painted facing leaves plain wood visible inside.
    prism(6.45, 0.3, edge + [(y, -z) for y, z in reversed(edge)], "Oak", 0.04)
    decorate()


def trim():
    # A strip of hammered metal between studs near the top of the source.
    project("StarOak", (1312, 1199), lambda x, y, z: (610 + y * 1.8, 60 - z * 0.89))


roundel(6.6, 0, 0, 25.3, decorate, 0.35, 20, trim=trim)
for z in (-12, 12):
    box(3.3, 0, z, 1.4, 38, 3.3, "Iron", 0.22)
for y in (-7, 7):
    box(2, y, 0, 4.8, 2, 4, "Bronze", 0.3)
box(0, 0, 0, 2.2, 15, 3.2, "Hide", 0.55)
for y in (-5, -3, -1, 1, 3, 5):
    box(0, y, 0, 2.5, 0.7, 3.5, "Hide", 0.3)

for z in (-12, 12):
    for y in (-16, -8, 0, 8, 16):
        lozenge(2.56, y, z, 1, 1, 0.64, "Bronze")
paint()

# The same mesh tilts on the rack and turns outward on the wrist.
face_up = Matrix.Rotation(-pi / 2, 4, "Y")
for part in parts:
    part.data.transform(face_up)
export("RoundShield")
