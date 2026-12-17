"""A split pine billet with a sheltered pale face and burnt waist. Units are cm."""

import math
from pathlib import Path
import random
import sys

import bpy

out = Path(sys.argv[-1]) if "--" in sys.argv else Path.cwd() / "Saved"
bpy.ops.wm.read_factory_settings(use_empty=True)
rng = random.Random(15)

# Bark arc, short shoulder and two split planes. The shallow flutes follow
# the fibres. A check opens into the bark at opposite sides of the two ends.
profile = [
    (-1.8, -4.9),
    (0, -5.2),
    (1.4, -4.8),
    (2.5, -4.1),
    (2.7, -3.5),
    (3.1, -3.8),
    (4.4, -2.5),
    (4.9, -1.0),
    (4.7, -0.6),
    (5.2, -0.2),
    (5.0, 1.5),
    (4.5, 2.9),
    (3.8, 3.2),
    (3.9, 3.6),
    (2.1, 4.7),
    (0.8, 5.0),
    (-0.6, 4.6),
    (-1.1, 3.2),
    (-1.25, 2),
    (-1.6, 1.7),
    (-1.7, 0.9),
    (-2.8, -1.8),
    (-2.45, -3.1),
]
n = len(profile)
points = []
for z in (-27, -24, -16, -5, 6, 18, 25, 27):
    for i, (x, y) in enumerate(profile):
        tip = abs(z) == 27
        depth = 0.48 if tip and i == (4 if z < 0 else 12) else 1
        taper = depth * (1 - z * 0.003 + rng.uniform(-0.04, 0.04))
        shear = 0.32 * math.sin(z * 0.13)
        cut = rng.uniform(-0.72, 0.72) + 0.16 * y if tip else 0
        points.append((x * taper + shear, y * taper, z + cut))

faces = []
paint = []
uvs = []


def face(indices, value, coord):
    faces.append(indices)
    for index in indices:
        x, y, z = points[index]
        # The burn boundary breaks across fibres instead of forming a band.
        heat = min(1, max(0, (abs(z) - 3 + 4 * math.sin(index % n * 2)) / 17))
        tint = 0.035 + (value - 0.035) * heat
        paint.append(
            (
                tint,
                tint * (0.84 if value > 0.2 else 1),
                tint * (0.68 if value > 0.2 else 1),
                1,
            )
        )
        uvs.append(coord(index, x, y, z, indices[0] % n))


def strip(index, x, y, z, start):
    return ((n if start == n - 1 and index % n == 0 else index % n) / n, z / 56 + 0.5)


end = len(points) - n
for i in range(n):
    j = (i + 1) % n
    value = rng.uniform(0.09, 0.17) if i < 16 else rng.uniform(0.28, 0.5)
    for row in range(0, end, n):
        face((row + i, row + j, row + j + n, row + i + n), value, strip)


def grain(index, x, y, z, start):
    return (0.5 + x / 42, 0.5 + y / 42)


for start, sign in ((0, -1), (end, 1)):
    centre = len(points)
    points.append((0, 0, sign * 26.8))
    outer = start
    # Dark bark rim and alternating early and late wood around the pith.
    for radius, value in (
        (0.89, 0.08),
        (0.73, 0.48),
        (0.66, 0.27),
        (0.4, 0.42),
        (0.33, 0.23),
    ):
        inner = len(points)
        for x, y, tip_z in points[start : start + n]:
            points.append(
                (x * radius, y * radius, sign * 26.8 + radius * (tip_z - sign * 26.8))
            )
        for i in range(n):
            j = (i + 1) % n
            face((outer + i, outer + j, inner + j, inner + i)[::sign], value, grain)
        outer = inner
    for i in range(n):
        face((outer + i, outer + (i + 1) % n, centre)[::sign], 0.36, grain)

mesh = bpy.data.meshes.new("Billet")
mesh.from_pydata([(x / 100, y / 100, z / 100) for x, y, z in points], [], faces)
uv = mesh.uv_layers.new()
for loop, coord in zip(uv.data, uvs, strict=True):
    loop.uv = coord
dye = mesh.color_attributes.new(name="Scorch", type="BYTE_COLOR", domain="CORNER")
for corner, colour in zip(dye.data, paint, strict=True):
    corner.color = colour
mesh.materials.append(bpy.data.materials.new("pine_bark"))
obj = bpy.data.objects.new("Billet", mesh)
bpy.context.scene.collection.objects.link(obj)
obj.select_set(True)
bpy.context.view_layer.objects.active = obj
bpy.ops.export_scene.fbx(
    filepath=str(out / "Billet.fbx"),
    use_selection=True,
    mesh_smooth_type="FACE",
    axis_forward="Y",
    axis_up="Z",
    bake_space_transform=True,
)
