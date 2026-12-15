"""Model the forge watch's bearded hand axe, in centimetres."""

from math import cos, sin, tau
from pathlib import Path
import sys

from mathutils import Matrix

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from ArmouryDye import paint  # noqa: E402
from Heraldry import project  # noqa: E402
from VaultCuts import export, parts, prism, solid  # noqa: E402


def haft(rows, material):
    n = 12
    vertices = [
        (rx * cos(i * tau / n), y + ry * sin(i * tau / n), z)
        for z, y, rx, ry in rows
        for i in range(n)
    ]
    cap = (len(rows) - 1) * n
    faces = [list(range(n)), list(range(cap, cap + n))]
    for a in range(0, cap, n):
        for i in range(n):
            p, q = a + i, a + (i + 1) % n
            faces.append([p, q, q + n, p + n])
    solid(vertices, faces, material, 0.09, 38)


def axe():
    # Oval ash haft with a flared heel, leather binding and bronze end rings.
    haft(
        [
            (-13, -1, 1.6, 2.7),
            (-11, -1, 1.8, 2.8),
            (-8, 0, 1.5, 2.2),
            (7, 0, 1.5, 2.2),
            (18, 1.2, 1.4, 2.0),
            (32, 0, 1.6, 2.3),
            (41, 0, 1.6, 2.1),
        ],
        "Oak",
    )
    project(
        "NightWatch",
        (1199, 1312),
        lambda x, y, z: (573 + (z - 34) * 6.9 - y * 17, 201 + (34 - z) * 16 - y * 6),
    )
    # Separate worn leather and end cap islands keep the heel clear of
    # the study background when the camera looks up from below.
    haft([(-13.3, -1, 1.7, 2.8), (-11, -1, 1.93, 2.95), (-9, 0, 1.74, 2.53)], "Bronze")
    project(
        "NightWatch",
        (1199, 1312),
        lambda x, y, z: (162 + 9 * (z + 11) - 16 * y, 1104 - 20 * (z + 11) - 6 * y),
    )
    for z in range(-8, 8, 2):
        haft([(z, 0, 1.61, 2.32), (z + 1.65, 0, 1.67, 2.4)], "Hide")
        project(
            "NightWatch",
            (1199, 1312),
            lambda x, y, h: (267 + 9 * h - 18 * y, 868 - 22 * h - 7 * y),
        )
    for z in [-9, 8, 30, 33]:
        haft([(z, 0, 1.82, 2.55), (z + 1.05, 0, 1.82, 2.55)], "Bronze")

    # Trace the study in pixel space so the scroll follows the curved outline.
    outline = [
        (568, 39),
        (672, 64),
        (735, 104),
        (825, 139),
        (926, 160),
        (984, 153),
        (1030, 129),
        (1067, 82),
        (1073, 11),
        (1118, 62),
        (1161, 137),
        (1183, 210),
        (1186, 288),
        (1171, 361),
        (1140, 431),
        (1095, 494),
        (1041, 552),
        (975, 603),
        (894, 647),
        (812, 685),
        (728, 716),
        (793, 627),
        (845, 536),
        (875, 448),
        (879, 380),
        (862, 328),
        (831, 287),
        (790, 263),
        (735, 242),
        (688, 241),
        (650, 258),
        (626, 283),
        (500, 213),
    ]

    def local(u, v):
        return (
            (0.93 * (594 - u) + 0.37 * (141 - v)) / 27,
            36 + (0.37 * (u - 594) + 0.93 * (141 - v)) / 27,
        )

    def ornament(x, y, z):
        return 594 + 27 * (-0.93 * y + 0.37 * (z - 36)), 141 - 27 * (
            0.37 * y + 0.93 * (z - 36)
        )

    prism(0, 3.5, [local(u, v) for u, v in outline], "Iron", 0.22)
    project("NightWatch", (1199, 1312), ornament)
    # Keep the thin return on solid steel inside the study, away from the
    # fabric around the silhouette. Use the local edge tangent along the strip.
    head = parts[-1].data
    for face in head.polygons:
        n = face.normal
        if abs(n.x) > 0.95:
            continue
        silver = face.center.y > 0.155
        for index in face.loop_indices:
            x, y, z = head.vertices[head.loops[index].vertex_index].co
            along = (y - face.center.y) * n.z - (z - face.center.z) * n.y
            u, v = (1155, 256) if silver else (995, 352)
            head.uv_layers.active.data[index].uv = (
                (u + x * 640) / 1199,
                1 - (v + along * 480) / 1312,
            )
    haft(
        [
            (31, 0, 2.05, 2.52),
            (32, 0, 2.47, 2.82),
            (40, 0, 2.4, 2.7),
            (41, 0, 1.85, 2.2),
        ],
        "Iron",
    )
    project("NightWatch", (1199, 1312), ornament)
    for band in (31, 39.7):
        haft([(band, 0, 2.54, 2.93), (band + 0.48, 0, 2.54, 2.93)], "Bronze")
    paint()


axe()
export("HeldAxe")
axe()
# Lay the broad face on the bench, haft running along the width of the rack.
rack_pose = Matrix.Rotation(tau / 4, 4, "Y")
for part in parts:
    part.data.transform(rack_pose)
    for vertex in part.data.vertices:
        vertex.co.z += 0.026
export("HandAxe")
