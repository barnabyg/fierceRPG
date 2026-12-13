"""The two weathered transverse arches around Runa's fire. Units are cm."""

import math
import random
import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path and bytecode setup above until these are installed modules.
import VaultCuts as cut  # noqa: E402
from VaultCuts import box, export, lozenge, prism, solid  # noqa: E402

cut.out = Path(sys.argv[-1])
wear = random.Random(122)


def course(y, bottom, top, width, chip):
    # A broken arris flares towards one bed of the stone. Keep the beds level.
    half = width / 2
    corners = [(-1, -1), (1, -1), (1, 1), (-1, 1)]
    vertices = []
    for z in (bottom, top):
        for i, (a, b) in enumerate(corners):
            cut = wear.uniform(8, 14)
            if i == chip:
                cut += 18 if z == bottom else 4
            pair = ((half - cut, half), (half, half - cut))
            for x, offset in pair if i % 2 == 1 else pair[::-1]:
                vertices.append((a * x, y + b * offset, z))
    faces = [list(range(8)), list(range(8, 16))]
    for i in range(8):
        j = (i + 1) % 8
        faces.append([i, j, j + 8, i + 8])
    solid(vertices, faces, "Granite", wear.uniform(2.5, 3.4))


def pier(side, broken):
    y = side * 410
    course(y, -2, 32, 137, 1 if broken else 0)
    course(y, 32, 52, 122, 3 if broken else 2)
    course(y, 52, 66, 108, None)
    beds = (66, 105, 159, 197, 241, 274) if broken else (66, 124, 173, 232, 274)
    for i, (a, b) in enumerate(zip(beds, beds[1:])):
        course(y, a, b, wear.uniform(90, 94), i if broken else None)
    for z in (68, 270):
        box(0, y, z, 97, 97, 6, "Bronze", 1)
    course(y, 274, 288, 108, None)
    course(y, 288, 306, 122, None)
    course(y, 306, 324, 144, 0 if broken else None)
    for face in (-1, 1):
        lozenge(face * 46, y, 168, 27, 71, 10, "Iron")
        lozenge(face * 51, y, 168, 23, 63, 5, "Bronze")
        lozenge(face * 53, y, 168, 19, 54, 6, "Granite")
        lozenge(face * 56, y, 168, 8, 22, 3, "Iron")


def arch(broken):
    # Keep common radial joint lines, varying reveal, projection and joint width.
    count = 17
    angles = (
        [0]
        + [math.pi * (i + wear.uniform(-0.15, 0.15)) / count for i in range(1, count)]
        + [math.pi]
    )
    for i, (a, b) in enumerate(zip(angles, angles[1:])):
        keystone = i == count // 2
        depth = 150 if keystone else wear.uniform(102, 135)
        inner = 324 if keystone else wear.uniform(339, 355)
        cut = 27 if i in broken else wear.uniform(8, 13)
        points = [
            (r * math.cos(t), 315 + r * math.sin(t))
            for r, t in (
                (inner + cut, a),
                (inner, a + cut / inner),
                (inner, b),
                (455, b),
                (455, a),
            )
        ]
        prism(0, depth, points, "Granite", wear.uniform(2.5, 3.8))
        if keystone:
            for face in (-1, 1):
                lozenge(face * 76, 0, 700, 34, 55, 10, "Iron")
                lozenge(face * 81, 0, 700, 26, 44, 6, "Bronze")
                lozenge(face * 84, 0, 700, 20, 36, 4, "Granite")


for name, side, chips in (
    ("CampRibNear", 1, (2, 5, 13)),
    ("CampRibFar", -1, (1, 10, 14)),
):
    pier(side, True)
    pier(-side, False)
    arch(chips)
    export(name)
