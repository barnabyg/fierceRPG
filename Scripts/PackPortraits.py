"""Render the camp and treasury FBX props as transparent inventory portraits."""

import math
import sys
from pathlib import Path

import bpy
from mathutils import Vector

out = Path.cwd() / "Saved"
palette = {
    "Hide": (0.105, 0.027, 0.016),
    "Paper": (0.70, 0.51, 0.28),
    "Ruby": (0.44, 0.009, 0.025),
    "Bronze": (0.55, 0.29, 0.09),
    "Oak": (0.16, 0.064, 0.023),
    "Silver": (0.65, 0.76, 0.83),
    "Iron": (0.13, 0.16, 0.18),
    "Ice": (0.04, 0.65, 0.76),
}


def portrait(name, view, roll, build=None):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    if build is None:
        bpy.ops.wm.fbx_import(filepath=str(out / f"{name}.fbx"))
    else:
        build()
    objects = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    corners = [o.matrix_world @ Vector(p) for o in objects for p in o.bound_box]
    center = sum(corners, Vector()) / len(corners)
    for mat in bpy.data.materials:
        base = mat.name.split(".")[0]
        if base not in palette:
            continue
        shader = mat.node_tree.nodes.get("Principled BSDF")
        shader.inputs["Base Color"].default_value = (*palette[base], 1)
        shader.inputs["Metallic"].default_value = (
            0.68 if base in ("Bronze", "Iron", "Silver") else 0.08
        )
        shader.inputs["Roughness"].default_value = 0.31 if base != "Paper" else 0.68
        if name == "PassengerRoll" and base == "Oak":
            shader.inputs["Roughness"].default_value = 0.62
        if name == "PassengerRoll" and base == "Paper":
            # Uneven sizing on the exposed sheet, continuous across the winding.
            nodes, link = mat.node_tree.nodes, mat.node_tree.links.new
            coord = nodes.new("ShaderNodeTexCoord")
            noise = nodes.new("ShaderNodeTexNoise")
            noise.inputs["Scale"].default_value = 2.1
            noise.inputs["Detail"].default_value = 5
            ramp = nodes.new("ShaderNodeValToRGB")
            dark, light = ramp.color_ramp.elements
            dark.position, dark.color = 0.28, (0.5, 0.3, 0.12, 1)
            light.position, light.color = 0.71, (0.82, 0.62, 0.36, 1)
            link(coord.outputs["Object"], noise.inputs["Vector"])
            link(noise.outputs["Fac"], ramp.inputs["Fac"])
            link(ramp.outputs["Color"], shader.inputs["Base Color"])
        if name == "FerryFitting" and base == "Oak":
            # Stretch the grain along the deck fragment.
            nodes, link = mat.node_tree.nodes, mat.node_tree.links.new
            coord = nodes.new("ShaderNodeTexCoord")
            mapping = nodes.new("ShaderNodeMapping")
            mapping.vector_type = "TEXTURE"
            mapping.inputs["Scale"].default_value = (33, 2.4, 2.2)
            mapping.inputs["Rotation"].default_value[2] = math.radians(4)
            noise = nodes.new("ShaderNodeTexNoise")
            ramp = nodes.new("ShaderNodeValToRGB")
            dark, light = ramp.color_ramp.elements
            dark.position, dark.color = 0.34, (0.025, 0.006, 0.002, 1)
            light.position, light.color = 0.68, (0.23, 0.079, 0.024, 1)
            link(coord.outputs["Object"], mapping.inputs["Vector"])
            link(mapping.outputs["Vector"], noise.inputs["Vector"])
            link(noise.outputs["Fac"], ramp.inputs["Fac"])
            link(ramp.outputs["Color"], shader.inputs["Base Color"])
            shader.inputs["Roughness"].default_value = 0.72

    if "--swords" in sys.argv or name in ("Dagger", "RoundShield", "HandAxe"):
        for obj in objects:
            if name in ("HandAxe", "RoundShield"):
                for slot in obj.data.materials:
                    nodes = slot.node_tree.nodes
                    shader = nodes.get("Principled BSDF")
                    sources = {
                        "NightWatch": "Axe",
                        "StarOak": "Shield",
                        "WornOak": "Reverse",
                    }
                    if slot.name in sources:
                        label = sources[slot.name]
                        source = nodes.new("ShaderNodeTexImage")
                        source.image = bpy.data.images.load(
                            str(
                                out.parent
                                / "docs"
                                / "equipment"
                                / "refinement"
                                / (label + ".png")
                            )
                        )
                    else:
                        source = nodes.new("ShaderNodeVertexColor")
                    slot.node_tree.links.new(
                        source.outputs["Color"], shader.inputs["Base Color"]
                    )
                continue
            mat = bpy.data.materials.new("Inlay")
            shader = mat.node_tree.nodes.get("Principled BSDF")
            dye = mat.node_tree.nodes.new("ShaderNodeVertexColor")
            mat.node_tree.links.new(dye.outputs["Color"], shader.inputs["Base Color"])
            obj.data.materials.clear()
            obj.data.materials.append(mat)
    scene = bpy.context.scene
    if name in ("Leather", "PassengerRoll"):
        scene.view_settings.exposure = -1.35
    if name in ("RoundShield", "HandAxe", "FieldBook"):
        scene.view_settings.exposure = -1.4
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 24
    scene.cycles.use_denoising = True
    scene.render.film_transparent = True
    scene.render.resolution_x = scene.render.resolution_y = 512
    scene.render.resolution_percentage = 100
    scene.world = bpy.data.worlds.new("Studio")
    scene.world.color = (0.32, 0.32, 0.32)
    bpy.ops.object.camera_add(location=center + Vector(view).normalized() * 3)
    camera = bpy.context.object
    camera.rotation_euler = (
        (center - camera.location).to_track_quat("-Z", "Y").to_euler()
    )
    camera.rotation_euler.rotate_axis("Z", math.radians(roll))
    scene.camera = camera
    camera.data.type = "ORTHO"
    bpy.context.view_layer.update()
    points = [camera.matrix_world.inverted() @ p for p in corners]
    camera.data.ortho_scale = 2.16 * max(max(abs(p.x), abs(p.y)) for p in points)
    for position, energy, size in [
        ((1, -2, 3), 330, 2),
        ((-2, 1, 2), 270, 1.5),
        ((1, 2, 1), 140, 1),
    ]:
        bpy.ops.object.light_add(type="AREA", location=center + Vector(position))
        light = bpy.context.object
        light.rotation_euler = (
            (center - light.location).to_track_quat("-Z", "Y").to_euler()
        )
        light.data.energy = energy
        light.data.size = size
    scene.render.filepath = str(out / f"Portrait{name}.png")
    bpy.ops.render.render(write_still=True)


if "--ingot" in sys.argv:
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(Path(__file__).parent))
    import PortraitIngot

    portrait("IronIngot", (-1.12, -1, 0.91), -8, PortraitIngot.build)
elif "--armour" in sys.argv:
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(Path(__file__).parent))
    import PortraitArmour

    portrait("LeatherArmour", (0.48, -1, 0.16), -4, PortraitArmour.build)
elif "--leather" in sys.argv:
    sys.dont_write_bytecode = True
    sys.path.insert(0, str(Path(__file__).parent))
    import PortraitLeather

    portrait("Leather", (0.35, -1, 1.08), 2, PortraitLeather.build)
elif "--swords" in sys.argv:
    for name in ("IronSword", "Sunbrand"):
        portrait(name, (0, -0.18, 1), -43)
elif "--chapel" in sys.argv:
    palette["Glaze"] = (0.015, 0.27, 0.26)
    portrait("RootPhial", (0.4, -1, 0.32), -8)
elif "--pair" in sys.argv:
    portrait("RoundShield", (0.22, -0.53, 1), -16)
    portrait("HandAxe", (0.15, -0.35, 1), -34)
elif "--shield" in sys.argv:
    portrait("RoundShield", (0.22, -0.53, 1), -16)
elif "--axe" in sys.argv:
    portrait("HandAxe", (0.15, -0.35, 1), -34)
elif "--roll" in sys.argv:
    portrait("PassengerRoll", (0.85, 1, 0.94), -27)
elif "--fitting" in sys.argv:
    portrait("FerryFitting", (0.46, -1, 0.45), -29)
elif "--dagger" in sys.argv:
    portrait("Dagger", (0, -0.45, 1), -38)
else:
    portrait("FieldBook", (0.45, -0.68, 1), -16)
    if "--book" not in sys.argv:
        portrait("Flask", (0.4, -1, 0.32), -8)
        portrait("Namesake", (-1, -0.3, 0.28), 0)
