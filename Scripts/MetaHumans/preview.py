"""Draw a character's costume in the idle pose without opening Unreal.

blender -b --factory-startup -P Scripts/MetaHumans/preview.py -- -Character=Halvar
"""

import math
import sys
from pathlib import Path

import bpy
from mathutils import Vector

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from MetaHumans.cast import BUILD, character  # noqa: E402

COLOURS = {
    "Leather": (0.20, 0.09, 0.04, 1),
    "Brass": (0.80, 0.55, 0.20, 1),
    "Wool": (0.10, 0.22, 0.17, 1),
    "Embroidery": (0.10, 0.40, 0.32, 1),
    "Linen": (0.75, 0.68, 0.55, 1),
    "Shirt": (0.35, 0.40, 0.20, 1),
    "Trousers": (0.15, 0.18, 0.12, 1),
    "Body": (0.70, 0.48, 0.38, 1),
}


def main():
    name, _ = character(" ".join(sys.argv))
    folder = BUILD / name
    bpy.ops.wm.read_factory_settings(use_empty=True)
    rigs = []
    for part in ("Idle", "Body", "Shirt", "Trousers", "Costume"):
        before = set(bpy.data.objects)
        bpy.ops.import_scene.fbx(
            filepath=str(folder / f"{part}.fbx"), use_anim=part == "Idle"
        )
        added = set(bpy.data.objects) - before
        rigs += [thing for thing in added if thing.type == "ARMATURE"]
        for thing in added:
            if thing.type != "MESH":
                continue
            for slot in thing.material_slots:
                look = bpy.data.materials.new(part)
                kind = slot.name.split(".")[0] if part == "Costume" else part
                look.diffuse_color = COLOURS[kind]
                slot.material = look
    scene = bpy.context.scene
    scene.frame_set(30)
    idle, *others = rigs
    for rig in others:
        for bone in rig.pose.bones:
            if bone.name in idle.pose.bones:
                bone.rotation_mode = "QUATERNION"
                turn = idle.pose.bones[bone.name].matrix_basis.to_quaternion()
                bone.rotation_quaternion = turn
    camera = bpy.data.objects.new("Camera", bpy.data.cameras.new("Camera"))
    scene.collection.objects.link(camera)
    scene.camera = camera
    camera.data.lens = 60
    scene.render.engine = "BLENDER_WORKBENCH"
    scene.display.shading.color_type = "MATERIAL"
    scene.display.shading.show_cavity = True
    scene.display.shading.show_shadows = True
    scene.render.resolution_x, scene.render.resolution_y = 700, 800
    middle = Vector((0, 0, 1.28))
    for view, degrees in (("front", 0), ("side", 60), ("back", 180)):
        angle = math.radians(degrees)
        way = Vector((math.sin(angle), -math.cos(angle), 0.12))
        camera.location = middle + way * 1.9
        camera.rotation_euler = (-way).to_track_quat("-Z", "Y").to_euler()
        scene.render.filepath = str(folder / f"preview-{view}.png")
        bpy.ops.render.render(write_still=True)


main()
