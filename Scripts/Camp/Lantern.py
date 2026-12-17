"""Protect the lantern panes with iron guards and graduate the candle glow."""

from math import cos, sin, tau

import bmesh
from mathutils import Vector

mesh = globals()["obj"].data
bm = bmesh.new()
bm.from_mesh(mesh)
uv = bm.loops.layers.uv.active

# Keep the bent wire and its eyes. Expand the free span uniformly across
# UV seams, tapering back to the scanned gauge at the fastenings.
normals: dict[tuple, Vector] = {}
for v in bm.verts:
    if v.co.z > 0.45:
        point = tuple(v.co)
        normals[point] = normals.get(point, Vector()) + v.normal
for v in bm.verts:
    if v.co.z > 0.45:
        extra = min(0.002, (v.co.z - 0.45) * 0.1)
        v.co += normals[tuple(v.co)].normalized() * extra
        v.co.z -= extra  # Keep the original crown height.

# Each broad pane surface is two triangles with a shared diagonal.
glass = [f for f in bm.faces if f.material_index == 1 and f.calc_area() > 0.005]
panes = bmesh.ops.join_triangles(
    bm, faces=glass, angle_face_threshold=0.1, angle_shape_threshold=3.14
)["faces"]
if len(panes) != 8:
    raise ValueError("Expected four panes with two broad faces apiece")
bmesh.ops.subdivide_edges(
    bm, edges=[e for f in panes for e in f.edges], cuts=11, use_grid_fill=True
)


def fitting(start, end, profile):
    """Turn a fitting about its axis, dimensions in mm, using the wire UV strip."""
    axis = (end - start).normalized()
    across = axis.orthogonal().normalized()
    up = axis.cross(across)
    rings = []
    for distance, radius in profile:
        centre = start + axis * distance
        rings.append(
            [
                bm.verts.new(
                    (
                        centre
                        + radius * (cos(a * tau / 8) * across + sin(a * tau / 8) * up)
                    )
                    / 1000
                )
                for a in range(8)
            ]
        )
    for ring in (rings[0][::-1], rings[-1]):
        for a, loop in enumerate(bm.faces.new(ring).loops):
            loop[uv].uv = (
                0.65 + 0.003 * cos(a * tau / 8),
                0.887 + 0.003 * sin(a * tau / 8),
            )
    for i, (lower, upper) in enumerate(zip(rings, rings[1:])):
        for j in range(8):
            k = (j + 1) % 8
            face = bm.faces.new((lower[j], lower[k], upper[k], upper[j]))
            for loop, level, side in zip(
                face.loops, (i, i, i + 1, i + 1), (j, j + 1, j + 1, j)
            ):
                loop[uv].uv = (0.57 + 0.001 * profile[level][0], 0.883 + 0.001 * side)


# The opening on the hinged door is narrower. Each bar runs into a
# flanged pin on the stile and a second pin on the head or sill.
for nx, ny, depth, offset, width in [
    (0, -1, 103, 0, 53),
    (0, 1, 115, 0, 86),
    (-1, 0, 107, 7, 86),
    (1, 0, 109, 7, 86),
]:
    normal = Vector((nx, ny, 0))
    tangent = Vector((ny, nx, 0))
    centre = normal * depth + tangent * offset + Vector((0, 0, 206))
    # Raise the door's side pins clear of the latch ring.
    waist = centre + Vector((0, 0, 28 if ny < 0 else 0))
    mounts = [
        waist + tangent * width,
        centre + Vector((0, 0, 139)),
        waist - tangent * width,
        centre - Vector((0, 0, 139)),
    ]
    for a, b in zip(mounts, mounts[1:] + mounts[:1]):
        fitting(a, b, [(0, 3.7), ((b - a).length, 3.7)])
        fitting(
            a - normal * 17, a, [(0, 5), (12, 5), (13, 8), (20, 8), (22, 6), (23, 3)]
        )

bm.to_mesh(mesh)
bm.free()
mesh.update()

# Leave the frame untouched. Keep the brightest lobe low, over the wick.
colour = mesh.color_attributes.new(name="Light", type="FLOAT_COLOR", domain="POINT")
for sample in colour.data:
    sample.color = (1, 1, 1, 1)
for face in mesh.polygons:
    if face.material_index == 1:
        for index in face.vertices:
            x, y, z = mesh.vertices[index].co
            lateral = (
                (y - 0.007) / 0.082 if abs(x) > 0.09 else x / (0.044 if y < 0 else 0.08)
            )
            height = (z - 0.19) / 0.142
            light = max(0, 1 - 0.8 * lateral**2) * max(0, 1 - height**2)
            colour.data[index].color = (
                0.16 + 0.84 * light,
                0.055 + 0.945 * light,
                0.025 + 0.975 * light,
                1,
            )
