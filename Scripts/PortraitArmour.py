"""Stitched cuirass for the pack studio. Pattern dimensions in centimetres."""

from math import cos, sin, pi

import bpy
from mathutils import Vector


def material(name, colour, metal=False):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    nodes = mat.node_tree.nodes
    link = mat.node_tree.links.new
    shader = nodes.get("Principled BSDF")
    shader.inputs["Base Color"].default_value = (*colour, 1)
    shader.inputs["Metallic"].default_value = float(metal)
    shader.inputs["Roughness"].default_value = 0.32 if metal else 0.53
    if not metal:
        grain = nodes.new("ShaderNodeTexNoise")
        grain.inputs["Scale"].default_value = 195
        link(nodes.new("ShaderNodeTexCoord").outputs["Object"], grain.inputs["Vector"])
        bump = nodes.new("ShaderNodeBump")
        bump.inputs["Distance"].default_value = 0.0006
        link(grain.outputs["Fac"], bump.inputs["Height"])
        link(bump.outputs["Normal"], shader.inputs["Normal"])
        colour_ramp = nodes.new("ShaderNodeValToRGB")
        for element, factor in zip(colour_ramp.color_ramp.elements, (0.15, 2)):
            element.color = (*(c * factor for c in colour), 1)
        link(grain.outputs["Fac"], colour_ramp.inputs["Fac"])
        link(colour_ramp.outputs["Color"], shader.inputs["Base Color"])
    return mat


def panel(mat, point, thickness=0.85):
    mesh = bpy.data.meshes.new(mat.name)
    width = 65
    verts = [
        Vector(point(i / 32 - 1, j / 24)) * 0.01
        for j in range(25)
        for i in range(width)
    ]
    faces = [
        (k, k + 1, k + width + 1, k + width)
        for k in range(width * 24)
        if k % width < width - 1
    ]
    mesh.from_pydata(verts, [], faces)
    mesh.materials.append(mat)
    obj = bpy.data.objects.new(mat.name, mesh)
    bpy.context.collection.objects.link(obj)
    solid = obj.modifiers.new("Hide thickness", "SOLIDIFY")
    solid.thickness = thickness * 0.01
    solid.offset = 0
    bevel = obj.modifiers.new("Burnish", "BEVEL")
    bevel.width = 0.0025
    bevel.segments = 3


def trim(mat, points, radius, dashed=False):
    curve = bpy.data.curves.new(mat.name, "CURVE")
    curve.dimensions = "3D"
    curve.bevel_depth = radius * 0.01
    curve.bevel_resolution = 2
    curve.materials.append(mat)
    for path in (
        [points[i : i + 2] for i in range(0, len(points) - 1, 2)]
        if dashed
        else [points]
    ):
        line = curve.splines.new("POLY")
        line.points.add(len(path) - 1)
        for p, v in zip(line.points, path):
            p.co = (*(Vector(v) * 0.01), 1)
    obj = bpy.data.objects.new(mat.name, curve)
    bpy.context.collection.objects.link(obj)
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    bpy.ops.object.convert(target="MESH")
    bpy.ops.object.select_all(action="DESELECT")


def build():
    saddle = material("Chestnut", (0.215, 0.057, 0.018))
    russet = material("Russet", (0.104, 0.023, 0.008))
    edge = material("Binding", (0.051, 0.013, 0.006))
    thread = material("Flax", (0.81, 0.49, 0.20))
    brass = material("Old brass", (0.76, 0.39, 0.10), True)

    def stud(p):
        bpy.ops.mesh.primitive_uv_sphere_add(
            segments=16, ring_count=8, radius=0.008, location=Vector(p) * 0.01
        )
        bpy.context.object.data.materials.append(brass)

    def wrap(angle, r, z):
        return (r * sin(angle), -0.72 * r * cos(angle), z)

    for i in range(4):

        def band(u, v, d=0):
            r = (18.7, 17.8, 18.9, 20.6)[i] + (1 - v) * 2.3 + d
            return wrap(pi * u, r, 7 * i + 10 * v + 4 * abs(sin(pi * u)))

        panel((russet, saddle, russet, saddle)[i], band)
        trim(edge, [band(k / 64, 0) for k in range(-64, 65)], 0.54)
        trim(thread, [band(k / 96, 0.16, 0.59) for k in range(-96, 97)], 0.24, True)
        for s in (-1, 1):
            stud(band(0.145 * s, 0.24, 0.6))

    for side in (1, -1):

        def plate(u, v, d=0):
            a = u * (1.58 - 0.71 * v**0.46)
            z = (
                28
                + 5 * abs(u)
                + v
                * (
                    (17 if side == 1 else 27)
                    + (9 if side == 1 else 0) * min(1, (abs(u) * 1.7) ** 2)
                )
            )
            x, y, _ = wrap(a, 23 + 1.6 * sin(pi * v) - 2 * v + d, z)
            return x, side * y * (1 - 0.15 * v * v), z

        panel(saddle, plate, 1.25)
        if side == 1:
            for width, radius, mat in [(0.18, 0.54, edge), (0.135, 0.25, brass)]:
                trim(
                    mat,
                    [
                        plate(
                            width * sin(k * pi / 32) ** 3,
                            0.50 + width * 1.5 * cos(k * pi / 32),
                            1.2,
                        )
                        for k in range(65)
                    ],
                    radius,
                )
            stud(plate(0, 0.50, 1))
        for v in (0.0, 1.0):
            trim(edge, [plate(k / 48, v) for k in range(-48, 49)], 0.86)
            trim(
                thread,
                [plate(k / 42, 0.1 + 0.80 * v, 1.10) for k in range(-42, 43)],
                0.26,
                True,
            )
        for s in (-1, 1):
            trim(edge, [plate(s, k / 40) for k in range(41)], 0.8)
            for v in (0.18, 0.47):
                stud(plate(0.86 * s, v, 1))

    for s in (-1, 1):

        def strap(u, v, d=0):
            a = -0.54 + v * (pi + 0.54)
            return (
                s * (12.6 + 3.6 * u),
                -(14.5 + d) * cos(a) - 2 * max(0, -sin(a)),
                52 + (10 + d) * sin(a) - u,
            )

        panel(edge, strap, 1.1)
        for u in (-0.77, 0.77):
            trim(thread, [strap(u, k / 58, 0.64) for k in range(59)], 0.22, True)
        stud((s * 12.6, -14.84, 48.6))
        trim(
            brass,
            [
                (s * (12.6 + x), -15.2, 52 + z - 0.26 * x)
                for x, z in [(-4, -2), (4, -2), (4, 2), (-4, 2), (-4, -2)]
            ],
            0.51,
        )
        trim(brass, [(s * 12.6, -15.5, z) for z in (50, 53)], 0.42)
    # Centre the camera on the silhouette independently of the number of rivets.
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.convert(target="MESH")
    bpy.ops.object.join()
    bpy.context.view_layer.update()
