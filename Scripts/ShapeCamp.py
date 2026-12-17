"""Blender 5.2. Centre scanned props and put their bases on the floor."""

from pathlib import Path
import bpy
import json
import runpy
import sys
from mathutils import Vector

staging = "--" in sys.argv
out = Path(sys.argv[sys.argv.index("--") + 1]) if staging else Path.cwd() / "Saved"
for source, name, width in [
    ("wooden_bucket_01", "Bucket", 0.38),
    ("wooden_crate_01", "Crate", 0.72),
    ("stone_fire_pit", "Hearth", 1.22),
    ("wooden_lantern_01", "Lantern", 0.26),
    ("rock_moss_set_01", "Rubble", 1.0),
]:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    # Unreal binds the DirectX maps separately. Import geometry and slot names only.
    data = json.loads((out / (source + ".gltf")).read_text())
    for key in ("images", "textures", "samplers"):
        data.pop(key, None)
    data["materials"] = [{"name": m["name"]} for m in data["materials"]]
    geometry = out / "geometry.gltf"
    geometry.write_text(json.dumps(data))
    bpy.ops.import_scene.gltf(filepath=str(geometry))
    objects = [o for o in bpy.context.scene.objects if o.type == "MESH"]
    for obj in objects:
        matrix = obj.matrix_world.copy()
        obj.parent = None
        obj.matrix_world = matrix
    groups = [[o] for o in objects[:3]] if name == "Rubble" else [objects]
    for i, group in enumerate(groups):
        bpy.ops.object.select_all(action="DESELECT")
        for obj in group:
            obj.select_set(True)
        bpy.context.view_layer.objects.active = group[0]
        if len(group) > 1:
            bpy.ops.object.join()
        obj = bpy.context.object
        bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
        low, high = map(Vector, (obj.bound_box[0], obj.bound_box[6]))
        pivot = (low + high) / 2
        pivot.z = low.z
        scale = width / max(obj.dimensions.x, obj.dimensions.y)
        for v in obj.data.vertices:
            v.co = (v.co - pivot) * scale
        asset = name + (str(i) if name == "Rubble" else "")
        hook = Path(__file__).parent / "Camp" / f"{name}.py"
        if hook.is_file():
            runpy.run_path(
                str(hook), init_globals={"obj": obj, "name": name, "asset": asset}
            )
        print(asset, (high - low) * scale, [m.name for m in obj.data.materials])
        bpy.ops.export_scene.fbx(
            filepath=str(out / (asset + ".fbx")),
            use_selection=True,
            mesh_smooth_type="FACE",
            axis_forward="Y",
            axis_up="Z",
            bake_space_transform=True,
            object_types={"MESH"},
            path_mode="STRIP",
        )

if not staging:
    runpy.run_path(str(Path(__file__).with_name("CarveBillet.py")))
