"""Import the smith's shelter and three independent workstations."""

import sys
from pathlib import Path

import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Unreal's Python only sees the shared tools once Scripts is on its path.
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

for name in ("Smithy", "Anvil", "Materials", "LeatherBench"):
    opts = static_mesh_options()
    opts.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(name + ".fbx", "/Game/Village/Smithy", opts)
    for i, slot in enumerate(mesh.static_materials):
        label = str(slot.material_slot_name)
        folder = {
            "Slate": "Village",
            "Timber": "Village",
            "Paint": "Village",
            "Leather": "Bryn/Outfit" if name == "LeatherBench" else "Runa/Outfit",
            "Brass": "Runa/Outfit",
        }.get(label, "Vault")
        if label.startswith("Frontage"):
            folder = "Village"
        material = lib.load_asset(f"/Game/{folder}/M_{label}")
        assert material
        mesh.set_material(i, material)
    mesh.get_editor_property("body_setup").set_editor_property(
        "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
    )
    assert lib.save_loaded_asset(mesh, False)
