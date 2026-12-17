"""Original camp props. Run Blender from the repository root. Dimensions in cm."""

import math
import runpy
import sys
from pathlib import Path

import bpy
import bmesh

bpy.ops.wm.read_factory_settings(use_empty=True)
materials = {}
# Scenery passes an isolated destination. The dagger recipe writes to the
# repository's Saved directory and only belongs in a full export.
staged = "--" in sys.argv
output = Path(sys.argv[sys.argv.index("--") + 1]) if staged else Path.cwd() / "Saved"


def finish(material, bevel):
    obj = bpy.context.object
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    mesh = obj.data
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    if bevel:
        bmesh.ops.bevel(
            bm,
            geom=list(bm.edges),
            offset=bevel / 100,
            segments=2,
            affect="EDGES",
            clamp_overlap=True,
        )
    bm.normal_update()
    scale = 1.4
    uv = bm.loops.layers.uv.verify()
    for face in bm.faces:
        axis = max(range(3), key=lambda i: abs(face.normal[i]))
        for loop in face.loops:
            x, y, z = loop.vert.co
            u, v = [(y, z), (x, z), (x, y)][axis]
            loop[uv].uv = (v / scale + 0.23, u / scale + 0.41)
    bmesh.ops.triangulate(bm, faces=list(bm.faces))
    bm.to_mesh(mesh)
    bm.free()
    # Blender joins UV layers by name. Keep generated and primitive faces on UV0.
    mesh.uv_layers.active.name = "UVMap"
    if material not in materials:
        materials[material] = bpy.data.materials.new(material)
    mesh.materials.append(materials[material])


def box(x, y, z, a, b, c, mat, bevel=0.16, angle=0):
    bpy.ops.mesh.primitive_cube_add(
        size=1,
        location=(x / 100, -y / 100, z / 100),
        rotation=(0, 0, math.radians(angle)),
    )
    bpy.context.object.dimensions = (a / 100, b / 100, c / 100)
    finish(mat, min(bevel, 0.35 * min(a, b, c)))


def turn(profile, mat, along=False, sides=32):
    if along:
        sides = 16
    verts, faces = [], []
    for d, r in profile:
        for i in range(sides):
            t = math.tau * i / sides
            a, b = r * math.cos(t), r * math.sin(t)
            xyz = (d, a, b + 2.7) if along else (a, b, d)
            verts.append(tuple(n / 100 for n in xyz))
    faces.append(tuple(range(sides)))
    for j in range(len(profile) - 1):
        for i in range(sides):
            a, b = j * sides + i, j * sides + (i + 1) % sides
            faces.append((a, b, b + sides, a + sides))
    faces.append(tuple(range(len(verts) - sides, len(verts))))
    mesh = bpy.data.meshes.new("Turned")
    mesh.from_pydata(verts, [], faces)
    obj = bpy.data.objects.new("Turned", mesh)
    bpy.context.collection.objects.link(obj)
    bpy.context.view_layer.objects.active = obj
    finish(mat, 0)


def export(name, keep=False):
    bpy.ops.object.select_all(action="SELECT")
    if len(bpy.context.selected_objects) > 1:
        bpy.ops.object.join()
    bpy.context.object.name = name
    bpy.ops.export_scene.fbx(
        filepath=str(output / (name + ".fbx")),
        use_selection=True,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    if not keep:
        bpy.ops.object.delete()


def timber(x, y, z, width, depth, height, stain, bevel=0.6):
    """Run Heartwood grain along each member. Lighten handled arrises."""
    box(x, y, z, width, depth, height, "Heartwood", bevel)
    mesh = bpy.context.object.data
    sizes = (width, depth, height)
    axis = sizes.index(max(sizes))
    uv = mesh.uv_layers.active.data
    tint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for vertex, color in zip(mesh.vertices, tint.data, strict=True):
        p = vertex.co
        wear = 1.12 if z == 75 and (abs(p.y) > 0.34 or abs(p.x) > 0.78) else 1
        color.color_srgb = (*(c * wear / 255 for c in stain), 1 / wear)
    for face in mesh.polygons:
        normal = max(range(3), key=lambda i: abs(face.normal[i]))
        # Compress the cross-cut faces so long streaks stop at the joint.
        u, v = [i for i in range(3) if i != normal]
        if u == axis:
            u, v = v, u
        for index in face.loop_indices:
            p = mesh.vertices[mesh.loops[index].vertex_index].co
            uv[index].uv = (
                p[u] / 1.6 + 0.012 * (x + y + z),
                p[v] / (0.37 if normal == axis else 1.6) + 0.01 * (y - x),
            )


def trestle():
    frame = (148, 99, 64)
    ends = (168, 120, 82)
    # Keep seams away from the flask and the centre of the practice shield.
    for low, high, stain in (
        (-36, -22, (180, 133, 90)),
        (-22, -4, (165, 120, 81)),
        (-4, 23, (188, 145, 105)),
        (23, 36, (174, 124, 86)),
    ):
        timber(0, (low + high) / 2, 75, 137.8, high - low - 0.1, 6, stain, 0.48)
    for side in (-1, 1):
        x = side * 61
        timber(side * 74.5, 0, 75, 11, 71.9, 6, ends, 0.85)
        timber(x, 0, 66, 14, 66, 12, frame, 1.2)
        timber(x, 0, 19, 9, 49, 11, frame)
        # A transverse key locks the stretcher through the lower rail.
        timber(side * 67.5, 0, 19, 3.5, 4.5, 18, ends)
        for y in (-24, 24):
            timber(x, y, 34, 10, 10, 56, frame, 1.1)
            timber(x, y, 4, 12, 12, 8, ends, 0.85)
            box(x, y, 8, 11.5, 11.5, 3, "Iron", 0.55)
            timber(x, y, 56, 12, 12, 10, ends, 0.95)
            box(side * 67, y, 56, 0.9, 2.5, 2.5, "Iron", 0.3)
            box(side * 74, y, 77.7, 2.3, 2.3, 0.68, "Iron", 0.28)
        timber(0, side * 26, 65, 110, 5, 13, frame)
    timber(0, 0, 19, 144, 7.5, 8, ends, 0.8)
    export("Trestle")


trestle()

x: float
y: float


def field_book():
    for z in (0.45, 4.55):
        box(0, 0, z, 22, 29, 0.9, "Hide", 0.35)

    # Stagger the folded sections under the overhanging boards.
    for i, inset in enumerate((0.13, 0, 0.08, 0.18, 0.03, 0.1)):
        box(0, 0, 1.17 + i * 0.53, 20.6 - inset, 27.8 - inset, 0.54, "Paper", 0.09)

    # Rounded back and raised bands return onto the boards.
    box(9.9, 0, 2.5, 2.9, 29, 4.96, "Hide", 1)
    for y in (-11.0, -6, 6, 11):
        box(9.52, y, 2.6, 4, 1.25, 5.2, "Bronze", 0.43)
        box(9.77, y, 2.65, 3.66, 0.53, 5.29, "Paper", 0.18)

    # Parchment panel with a dark lozenge under the original ruby.
    box(0, 0, 5, 16.2, 24, 0.12, "Paper", 0.04)
    for x in (-8.1, 8.1):
        box(x, 0, 5, 0.52, 24, 0.24, "Bronze", 0.08)
        for y in (-12, 12):
            box(x, y, 5.08, 3.4, 3.4, 0.28, "Bronze", 0.08, 45)
            box(x, y, 5.22, 1.1, 1.1, 0.24, "Silver", 0.08, 45)
    for y in (-12, 12):
        box(0, y, 5, 16.2, 0.52, 0.24, "Bronze", 0.08)
    for size, mat, z in [
        (9, "Bronze", 5.07),
        (7.5, "Hide", 5.15),
        (4, "Bronze", 5.22),
        (2.5, "Ruby", 5.3),
    ]:
        box(0, 0, z, size, size, 0.15, mat, 0.04, 45)

    # Leather strap folded over the fore edge with a pinned catch.
    box(-11.03, 0, 2.6, 1.8, 3.6, 5.2, "Hide", 0.38)
    box(-9.4, 0, 5.09, 4.6, 3.6, 0.26, "Hide", 0.09)
    box(-8.1, 0, 5.22, 2.6, 4.2, 0.22, "Bronze", 0.07)
    box(-8.1, 0, 5.35, 1.35, 1.35, 0.2, "Silver", 0.07, 45)
    for y in (-1.32, 1.32):
        box(-11.56, y, 2.67, 0.88, 0.4, 5.12, "Paper", 0.13)
    export("FieldBook")


field_book()

turn(
    [(0, 4), (1, 5), (4, 6.6), (8, 7), (11, 6.4), (14, 4), (15, 2.6), (19, 2.6)], "Ruby"
)
for z, r, h in [(0, 5, 0.95), (7, 7.12, 1), (15, 3, 0.8), (17.5, 3.35, 1.6)]:
    turn([(z, r), (z + h, r)], "Bronze")
turn([(19, 2.1), (22, 2.35)], "Oak")
box(0, 7.1, 7.5, 3, 0.4, 3, "Bronze", 0.1, 0)
export("Flask")


def cleat():
    # Sweep across the supports. A shallow V dies away as the horns turn up.
    # Distance along X, half width, underside, crest, depth of chase (cm).
    half = [
        (0, 1.72, 5.95, 7.85, 0.32),
        (2.4, 1.94, 5.8, 7.95, 0.32),
        (4.1, 2.15, 5.25, 8.08, 0.32),
        (5.35, 2, 5.4, 8, 0.24),
        (6.9, 1.54, 5.88, 7.81, 0.08),
        (8.7, 1.28, 6.38, 7.98, 0),
        (10.5, 1.12, 6.86, 8.25, 0),
        (11.2, 0.89, 7.04, 8.19, 0),
        (11.6, 0.48, 7.32, 7.94, 0),
    ]
    sections = [(-x, *shape) for x, *shape in half[:0:-1]] + half
    verts: list[tuple[float, float, float]] = []
    faces: list[tuple[int, ...]] = []
    for x, width, bottom, top, chase in sections:
        height = top - bottom
        flank = [
            (0.23, top),
            (0.68, top - height * 0.07),
            (0.9, top - height * 0.21),
            (1, top - height * 0.45),
            (0.92, bottom + height * 0.28),
            (0.64, bottom + height * 0.08),
        ]
        ring = [(0, top - chase), *flank, (0, bottom)]
        ring.extend((-y, z) for y, z in reversed(flank))
        start, count = len(verts), len(ring)
        verts.extend((x / 100, y * width / 100, z / 100) for y, z in ring)
        if start:
            for index in range(count):
                a, b = start + index, start + (index + 1) % count
                faces.append((a - count, b - count, b, a))
        else:
            faces.append(tuple(range(count)))
    faces.append(tuple(range(start, start + count)))
    mesh = bpy.data.meshes.new("Horns")
    mesh.from_pydata(verts, [], faces)
    casting = bpy.data.objects.new("Horns", mesh)
    bpy.context.collection.objects.link(casting)
    bpy.context.view_layer.objects.active = casting
    finish("Bronze", 0)


# A recovered mooring cleat, still riveted to a scrap of deck timber.
box(0, 0, 0.7, 23, 9, 1.4, "Oak", 0.35, 4)
box(0, 0, 1.9, 18, 7.5, 1.0, "Bronze", 0.3)
for side in (-1, 1):
    box(side * 7.6, 0, 2.7, 2, 2, 0.8, "Iron", 0.3, 45)
    box(side * 4.1, 0, 2.65, 3.7, 4.3, 0.7, "Bronze", 0.24)
    box(side * 4.1, 0, 4.5, 2.55, 3.05, 4.2, "Bronze", 0.82)
cleat()
export("FerryFitting")


def passenger_roll():
    # One continuous sheet. Slightly stagger the end grain on each winding.
    # The lap lifts towards the reader except where pinned under the bindings.
    verts, faces = [], []
    stations = [-16.3, -14, -11, -10, -8, -6, 0, 5, 7.5, 9.5, 11, 14, 16]
    stride = 2 * len(stations)
    for step in range(73):
        winding = step / 24
        angle = math.tau * winding + 0.67
        for x in stations:
            slack = min(1, max(0, (min(abs(x + 9), abs(x - 8.5)) - 1) / 2))
            radius = 1.68 + 0.51 * winding
            radius += slack * (0.09 + 0.32 * max(0, 1 - (72 - step) / 3) ** 2)
            theta = angle + 0.06 * math.sin(x * 0.52)
            edge = x + 0.25 * math.cos(2 * winding + x) + 0.08 * math.sin(3 * angle)
            for r in (radius - 0.46, radius):
                verts.append(
                    (
                        edge / 100,
                        r * math.cos(theta) / 100,
                        (2.7 + r * math.sin(theta)) / 100,
                    )
                )

        base = step * stride
        for i in range(base, base + stride - 2, 2):
            if step in (0, 72):
                faces.append((i, i + 1, i + 3, i + 2))
            if step:
                for j in (i, i + 1):
                    faces.append((j - stride, j, j + 2, j + 2 - stride))
        if step:
            for j in (base, base + stride - 2):
                faces.append((j - stride, j, j + 1, j + 1 - stride))

    mesh = bpy.data.meshes.new("Winding")
    mesh.from_pydata(verts, [], faces)
    sheet = bpy.data.objects.new("Winding", mesh)
    bpy.context.collection.objects.link(sheet)
    bpy.context.view_layer.objects.active = sheet
    finish("Paper", 0)

    shoulder = [(16.6, 1.46), (17.1, 1.46), (17.35, 2.05), (18.55, 2.05), (19, 1.55)]
    turn([(-x, r) for x, r in reversed(shoulder)] + shoulder, "Oak", True)
    for x in (-9, 8.5):
        # Raised folded hems and a return tab tucked through a bronze keeper.
        profile = [
            (-1.3, 3.12),
            (-1.16, 3.7),
            (-0.92, 3.8),
            (-0.72, 3.62),
            (0.8, 3.55),
            (1.06, 3.73),
            (1.22, 3.63),
            (1.27, 3.1),
        ]
        turn([(x + d, r) for d, r in profile], "Hide", True)
        box(x, -2.45, 5.4, 3.1, 1.25, 1.35, "Hide", 0.28)
        box(x, -2.5, 5.55, 1.14, 1.58, 1.61, "Bronze", 0.22)
        box(x + 1.62, -2.58, 5.51, 2.1, 1.14, 0.53, "Hide", 0.14, -12)


passenger_roll()
export("PassengerRoll")

# Chapel pilgrims wore their narrow, hexagonal phials on a cord.
turn([(0, 4.2), (2, 6.1), (14, 6.1), (18, 3.2), (22, 2.7)], "Glaze", sides=6)
for h, radius in [(0.3, 5.0), (3, 6.35), (13, 6.35), (20.5, 3.1)]:
    turn([(h, radius), (h + 1.15, radius)], "Silver", sides=6)
turn([(22, 2.3), (24.5, 3.1)], "Oak", sides=6)
for angle in range(0, 360, 60):
    theta = math.radians(angle)
    box(6.1 * math.cos(theta), 6.1 * math.sin(theta), 8.6, 0.9, 0.9, 9, "Silver")
export("RootPhial")

if not staged:
    runpy.run_path(str(Path(__file__).with_name("Hands") / "dagger.py"))
