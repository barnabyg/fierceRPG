"""Build only scanned meshes in a stage containing the original camp finishes."""

from pathlib import Path
import sys
import unreal as u

# Unreal needs the local import modules on its path until packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import import_asset, lib  # noqa: E402

dest = "/Game/Camp"
for name in ("Bucket", "Crate", "Hearth", "Lantern", "Rubble0", "Rubble1", "Rubble2"):
    if lib.does_asset_exist(f"{dest}/{name}"):
        raise RuntimeError(f"Expected a fresh stage without {name}")
    opts = u.FbxImportUI()
    opts.import_mesh = True
    opts.import_as_skeletal = False
    opts.import_materials = False
    opts.import_textures = False
    opts.automated_import_should_detect_type = False
    opts.mesh_type_to_import = u.FBXImportType.FBXIT_STATIC_MESH
    opts.static_mesh_import_data.combine_meshes = True
    opts.static_mesh_import_data.auto_generate_collision = False
    opts.static_mesh_import_data.generate_lightmap_u_vs = False
    mesh = import_asset(name + ".fbx", dest, opts)
    for index, slot in enumerate(mesh.get_editor_property("static_materials")):
        key = str(slot.material_slot_name)
        finish = "Glass" if key == "wooden_lantern_01_glass" else key
        material = lib.load_asset(f"{dest}/M_{finish}")
        if not material:
            raise RuntimeError(f"Missing finish for {name} slot {key}")
        mesh.set_material(index, material)
        u.log(f"Camp {name} slot {index} {key} -> M_{finish}")
    assert lib.save_loaded_asset(mesh, False)
    u.log("Camp bounds " + name + " " + str(mesh.get_bounding_box()))
