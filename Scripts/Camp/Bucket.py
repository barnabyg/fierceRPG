"""Loose bucket. Dimensions and atlas coordinates fitted to wooden_bucket_01 1k."""

from bisect import bisect
from math import atan2, cos, degrees, radians, sin, tau

import bmesh
from mathutils import Matrix, Vector

mesh = globals()["obj"].data
bm = bmesh.new()
bm.from_mesh(mesh)
uv = bm.loops.layers.uv.active
tint = bm.loops.layers.float_color.new("Tint")

# Original two joined meshes. Keep the split UV seams and the bent ends
# of the bail passing through the raised ears.
bm.verts.index_update()
assert len(bm.verts) == 3991
hinge = Vector((0, 0.0006, 0.333))
tilt = Matrix.Rotation(radians(19), 3, "X")
for v in bm.verts:
    if v.index >= 3606:
        delta = v.co - hinge
        delta.y *= 1.6
        v.co = hinge + tilt @ delta
    elif v.co.z > 0.31:
        # Widen the wooden lip on the inside without moving the hoops.
        radius = v.co.xy.length
        if radius < 0.166:
            v.co.xy *= 1 - 0.036 * min(1, (v.co.z - 0.31) / 0.014)

# Boundaries measured around the original asymmetric rim. Distinguish
# neighbouring boards and deepen the narrow return faces of their joints.
boards = [
    (-163.5, 0.76),
    (-151, 0.95),
    (-123.6, 0.64),
    (-100, 1),
    (-86, 0.79),
    (-59, 0.59),
    (-35, 0.91),
    (-15, 0.68),
    (16, 1),
    (33, 0.73),
    (56, 0.98),
    (79, 0.63),
    (93, 0.95),
    (120, 0.74),
    (144, 1),
    (164, 0.65),
]
joins, values = zip(*boards, strict=True)
bm.normal_update()
for face in bm.faces:
    center = face.calc_center_median()
    level = 1.0
    # The two hoop bands, rivets and bail keep their scanned metal.
    if (
        center.z > 0.05
        and not 0.252 < center.z < 0.278
        and center.z < 0.362
        and face.verts[0].index < 3606
    ):
        radial = center.xy.normalized()
        angle = degrees(atan2(radial.y, radial.x))
        if face.normal.z > 0.55 and center.z > 0.32:
            level = 1.0
        elif abs(face.normal.xy.dot(radial)) < 0.60:
            level = 0.27
        else:
            level = values[bisect(joins, angle) - 1]
    for loop in face.loops:
        loop[tint] = (level, level, level, 1)


def turned(profile, origin, rotation, metal=False):
    """Revolve a closed axial section in mm. Sample wood along an outer
    stave or iron along the middle of the bail on the existing atlas."""
    count = 16
    rings = []
    for x, r in profile:
        ring = []
        for i in range(count):
            a = tau * i / count
            point = Vector((x, r * cos(a), r * sin(a))) * 0.001
            if not metal:
                # Curve the wood and bore together to follow the rod.
                point.z -= 7 * point.x**2
            ring.append(bm.verts.new(origin + rotation @ point))
        rings.append(ring)
    for k, ring in enumerate(rings):
        previous = rings[k - 1]
        for i in range(count):
            face = bm.faces.new([previous[i - 1], previous[i], ring[i], ring[i - 1]])
            for loop, j, sector in zip(
                face.loops, [k - 1, k - 1, k, k], [i - 1, i, i, i - 1], strict=True
            ):
                x, r = profile[j]
                # Include radius so end grain and shoulders have UV area.
                u = (sector + 1) / count
                if metal:
                    loop[uv].uv = (0.30 + x * 0.001 + r * 0.0003, 0.736 + 0.011 * u)
                else:
                    loop[uv].uv = (0.468 + 0.05 * u, 0.15 + x * 0.001 + r * 0.00045)
                level = 0.46 if r < 10 else 1.0
                loop[tint] = (level, level, level, 1)


# Hollow grip with flared shoulders follows the bow of the forged rod.
half = [(0, 18), (28, 17), (41, 16), (45, 19), (50, 19), (54, 16), (54, 8), (0, 8)]
grip = half + [(-x, r) for x, r in reversed(half[1:-1])]
turned(grip, hinge + tilt @ Vector((0, 0, 0.231)), tilt)

# Rolled iron washers reinforce both faces of each pierced stave.
washer = [(-6, 8), (-6, 18), (1, 19), (3, 17), (3, 11), (2, 8)]
for side in [-1, 1]:
    for x, normal in [(0.178, side), (0.154, -side)]:
        turned(
            washer,
            Vector((side * x, hinge.y, hinge.z)),
            Matrix.Diagonal((normal, normal, 1)),
            metal=True,
        )

bm.to_mesh(mesh)
bm.free()
mesh.color_attributes.active_color_index = 0
mesh.update()
