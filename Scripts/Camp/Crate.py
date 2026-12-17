"""Fit chest boards around the camp scan. Dimensions below are millimetres."""

from random import Random
import bmesh
from mathutils import Matrix, Vector

mesh = globals()["obj"].data
bm = bmesh.new()
bm.from_mesh(mesh)
grain = bm.loops.layers.uv.active
colour = bm.loops.layers.color.new("Colour")
rng = Random(280)

# Leave the end grips, original UVs and latch in place. Rebate the long
# walls under the facing boards and take the cord up over the new lid.
for v in bm.verts:
    x, y, z = v.co * 1000
    if z < 268 and abs(x) > 22 and abs(y - 7) > 135:
        v.co.y -= 0.023 if y > 7 else -0.023
    if abs(x) < 15 and z > 284:
        v.co.z += min(6, (305.02 - z) * 0.52) / 1000

for f in bm.faces:
    # Shadow in the reveals between boards.
    shade = (
        0.31
        if abs(f.calc_center_median().x) < 0.29
        and f.calc_area() > 0.001
        and (f.normal.z > 0.8 or abs(f.normal.y) > 0.8)
        else 1
    )
    for loop in f.loops:
        loop[colour] = (shade, shade, shade, 1)


def timber(center, size, tone, bevel=3):
    """Chamfer each piece separately. Map along grain from either lid UV island."""
    transform = Matrix.Translation(Vector(center) / 1000) @ Matrix.Diagonal(
        Vector((*[n / 1000 for n in size], 1))
    )
    verts = bmesh.ops.create_cube(bm, size=1, matrix=transform)["verts"]
    bm.edges.index_update()
    edges = {edge for v in verts for edge in v.link_edges}
    result = bmesh.ops.bevel(
        bm,
        geom=sorted(edges, key=lambda e: e.index) + verts,
        offset=bevel / 1000,
        segments=1,
    )
    faces = set(result["faces"]) | {
        face for v in result["verts"] for face in v.link_faces
    }
    bm.normal_update()
    axis = size.index(max(size))
    origin = rng.choice((0.732, 0.896)) + rng.uniform(-0.008, 0.008)
    # Keep the long boards within the scanned plank, including bevels.
    shift = rng.uniform(-0.024, 0.024) if size[axis] < 400 else 0
    repeat = min(0.49, 250 / size[axis])
    for face in faces:
        projection = max(range(3), key=lambda i: abs(face.normal[i]))
        along = axis if axis != projection else (axis + 1) % 3
        cross = 3 - projection - along
        shade = tone if abs(face.normal[axis]) < 0.95 else tone * 0.64
        for loop in face.loops:
            p = loop.vert.co - transform.translation
            loop[grain].uv = origin + p[cross] * 0.40, 0.157 + shift + p[along] * repeat
            loop[colour] = (shade, shade * 0.95, shade * 0.87, 1)


# Two nailed courses on each face. The outer cleats cover the ends and
# return around each corner, leaving the original rope grips free.
for side in (-1, 1):
    for low, high, depth, tone in [(1, 121, 13, 0.62), (130, 266, 14, 1)]:
        timber((0, 7 + side * 152, (low + high) / 2), (612, depth, high - low), tone)
    # Pick up the fire on a projecting lip, leaving a recessed handhold
    # beneath the lid rather than a solid dark side in the reverse view.
    timber((0, 7 + side * 164, 249), (488, 14, 24), 1, 4)
    for end in (-1, 1):
        timber((end * 206, 7 + side * 164, 205), (74, 11, 65), 0.85)
        timber((end * 206, 7 + side * 170, 205), (16, 5, 16), 0.10, 1.5)
    for end in (-1, 1):
        timber((end * 282, 7 + side * 163, 133), (53, 12, 266), 0.98)
        timber((end * 315, 7 + side * 135, 133), (25, 70, 266), 0.82)
        for h in (32, 102, 161, 234):
            timber(
                (
                    end * 282 + rng.uniform(-3, 3),
                    7 + side * 168.2,
                    h + rng.uniform(-2, 2),
                ),
                (13, 6, 12),
                0.115,
                2,
            )
            timber((end * 327, 7 + side * 135, h), (6, 11, 12), 0.14, 2)

# A flat bearing at 300 mm under the lantern, with cross battens flush
# to avoid tipping its square foot. Keep the lower scan as backing.
for low, high, tone in [(-163, -58, 0.83), (-55, 57, 1), (60, 177, 0.74)]:
    timber((0, (low + high) / 2, 294), (506, high - low, 12), tone, 2.7)
for end in (-1, 1):
    timber((end * 316, 7, 279), (22, 339, 22), 0.85)
    timber((end * 291, 7, 294), (72, 340, 12), 0.96)
    for y in (-125, 143):
        timber((end * 293 + rng.uniform(-4, 4), y, 300), (12, 12, 4), 0.16, 1.6)

bm.normal_update()
bm.to_mesh(mesh)
bm.free()
mesh.update()
