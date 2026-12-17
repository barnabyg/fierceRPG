"""Close-up of Bryn's clipped stock for the pack. Dimensions in metres."""

from math import cos, pi, sin

import bpy


def iron(name, low, high, roughness):
    mat = bpy.data.materials.new(name)
    tree = mat.node_tree
    shader = tree.nodes.get("Principled BSDF")
    shader.inputs["Metallic"].default_value = 0.91
    shader.inputs["Roughness"].default_value = roughness
    coords = tree.nodes.new("ShaderNodeTexCoord")
    scale = tree.nodes.new("ShaderNodeTexNoise")
    scale.inputs["Scale"].default_value = 85
    scale.inputs["Detail"].default_value = 5
    tree.links.new(coords.outputs["Object"], scale.inputs["Vector"])
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    dark, light = ramp.color_ramp.elements
    dark.position, dark.color = 0.31, (*low, 1)
    light.position, light.color = 0.68, (*high, 1)
    tree.links.new(scale.outputs["Fac"], ramp.inputs["Fac"])
    tree.links.new(ramp.outputs["Color"], shader.inputs["Base Color"])
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Distance"].default_value = 0.00085
    tree.links.new(scale.outputs["Fac"], bump.inputs["Height"])
    tree.links.new(bump.outputs["Normal"], shader.inputs["Normal"])
    return mat


def build():
    # Match Village/smithy.py stock, including the shallow flare above the foot.
    vertices: list[tuple[float, float, float]] = []
    faces = [list(reversed(range(8)))]
    for x, y, z in (
        (0.228, 0.073, 0),
        (0.235, 0.078, 0.014),
        (0.220, 0.066, 0.096),
        (0.208, 0.055, 0.110),
    ):
        start = len(vertices)
        vertices.extend(
            (a, b, z)
            for a, b in (
                (-x + 0.02, -y),
                (x - 0.02, -y),
                (x, -y + 0.015),
                (x, y - 0.015),
                (x - 0.02, y),
                (-x + 0.02, y),
                (-x, y - 0.015),
                (-x, -y + 0.015),
            )
        )
        if start:
            for i in range(8):
                a, b = start + i, start + (i + 1) % 8
                faces.append([a - 8, b - 8, b, a])
    faces.append(list(range(start, start + 8)))
    mesh = bpy.data.meshes.new("Cast iron")
    mesh.from_pydata(vertices, [], faces)
    bar = bpy.data.objects.new(mesh.name, mesh)
    bpy.context.collection.objects.link(bar)
    mesh.materials.append(iron("Scale", (0.09, 0.12, 0.15), (0.24, 0.29, 0.34), 0.36))
    mesh.materials.append(iron("Burnish", (0.23, 0.26, 0.30), (0.58, 0.64, 0.68), 0.26))
    for face in mesh.polygons[17:25]:
        face.material_index = 1

    # Sink a four-point watch stamp into the crown.
    outline = [
        (r * cos(i * pi / 4), r * sin(i * pi / 4))
        for i, r in enumerate([0.044, 0.018] * 4)
    ]
    stamp = bpy.data.meshes.new("Punch")
    stamp.from_pydata(
        [(x + 0.115, y, z) for z in (0.101, 0.12) for x, y in outline],
        [],
        [list(reversed(range(8))), list(range(8, 16))]
        + [[i, (i + 1) % 8, (i + 1) % 8 + 8, i + 8] for i in range(8)],
    )
    punch = bpy.data.objects.new(stamp.name, stamp)
    bpy.context.collection.objects.link(punch)
    cut = bar.modifiers.new("Stamp", "BOOLEAN")
    cut.object = punch
    cut.operation = "DIFFERENCE"
    bpy.context.view_layer.objects.active = bar
    bpy.ops.object.modifier_apply(modifier=cut.name)
    bpy.data.objects.remove(punch, do_unlink=True)
    bevel = bar.modifiers.new("Worked edges", "BEVEL")
    bevel.width, bevel.segments, bevel.material = 0.0024, 3, 1
    bpy.context.view_layer.update()
