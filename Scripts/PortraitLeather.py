"""A cut hide folded grain side out, in metres."""

from math import cos, exp, pi, sin

import bpy


def surface(name, low, high, roughness):
    mat = bpy.data.materials.new(name)
    tree = mat.node_tree
    shader = tree.nodes.get("Principled BSDF")
    shader.inputs["Roughness"].default_value = roughness
    coords = tree.nodes.new("ShaderNodeTexCoord")
    dye = tree.nodes.new("ShaderNodeTexNoise")
    dye.inputs["Scale"].default_value = 19
    dye.inputs["Detail"].default_value = 6
    tree.links.new(coords.outputs["Object"], dye.inputs["Vector"])
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    dark, light = ramp.color_ramp.elements
    dark.position, dark.color = 0.27, (*low, 1)
    light.position, light.color = 0.72, (*high, 1)
    tree.links.new(dye.outputs["Fac"], ramp.inputs["Fac"])
    tree.links.new(ramp.outputs["Color"], shader.inputs["Base Color"])
    pores = tree.nodes.new("ShaderNodeTexVoronoi")
    pores.feature = "DISTANCE_TO_EDGE"
    pores.inputs["Scale"].default_value = 217
    tree.links.new(coords.outputs["Object"], pores.inputs["Vector"])
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Distance"].default_value = 0.001
    tree.links.new(pores.outputs["Distance"], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    return mat


def section(t):
    """Follow the flesh side, rounded turn and loose flap in one strip."""
    lobe = exp(-(((t - 0.82) / 0.13) ** 2)) + exp(-(((t + 0.8) / 0.12) ** 2))
    rough = 0.004 * sin(54 * t) + 0.002 * cos(111 * t)
    base = 0.345 + 0.115 * lobe + 0.023 * sin(7 * t) + rough
    flap = 0.212 + 0.11 * lobe + 0.031 * cos(8 * t) + 0.037 * t - rough
    radius = 0.055 + 0.012 * cos(6 * t)
    for i in range(65):
        u = 1 - i / 64
        yield base * u, 0
    for i in range(1, 33):
        angle = pi * i / 32
        yield -radius * sin(angle), radius * (1 - cos(angle))
    for i in range(1, 65):
        u = i / 64
        yield (
            flap * u,
            2 * radius * (1 - u * u * (3 - 2 * u))
            + (0.035 + 0.013 * cos(11 * t)) * u * u,
        )


def build():
    vertices: list[tuple[float, float, float]] = []
    faces = []
    stride = 65 + 32 + 64  # base, turn and flap samples per row
    for row in range(193):
        t = row / 96 - 1
        for col, (x, z) in enumerate(section(t)):
            y = 0.29 * t + abs(t) ** 5 * (
                0.022 * sin(21 * x + t) + 0.006 * cos(77 * x) + 0.003 * sin(164 * x)
            )
            x += 0.014 * cos(14 * y)
            z += (
                0.009 * cos(32 * x + 9 * y)
                + 0.004 * sin(31 * y - 22 * x)
                + 0.002 * sin(80 * y + 30 * x)
            )
            i = len(vertices)
            vertices.append((x, y, z))
            if row and col:
                faces.append((i - stride - 1, i - stride, i, i - 1))
    mesh = bpy.data.meshes.new("Folded hide")
    mesh.from_pydata(vertices, [], faces)
    hide = bpy.data.objects.new(mesh.name, mesh)
    bpy.context.collection.objects.link(hide)
    mesh.materials.append(
        surface("Chestnut", (0.066, 0.013, 0.005), (0.285, 0.066, 0.014), 0.496)
    )
    mesh.materials.append(
        surface("Suede", (0.22, 0.073, 0.03), (0.42, 0.17, 0.057), 0.83)
    )
    for face in mesh.polygons:
        face.use_smooth = True
    skin = hide.modifiers.new("Cut edge", "SOLIDIFY")
    skin.thickness = 0.009
    skin.material_offset = skin.material_offset_rim = 1
    bevel = hide.modifiers.new("Soft lip", "BEVEL")
    bevel.width, bevel.segments = 0.001, 2
    bpy.context.view_layer.update()
