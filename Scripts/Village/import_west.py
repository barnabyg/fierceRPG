"""Import the western road over materials that the village build made."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import assign_vault_finishes, import_asset, lib, stage  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

DEST = "/Game/Village"
slots = "Road Grass Paint Slate FrontageTimber FrontageSlate".split()
finishes = {slot: f"{DEST}/M_{slot}" for slot in slots}
# The iron of the village walls looks blue in shade. The doors of the barrow and the shop wear this one.
finishes["FrontageIron"] = "/Game/Vault/M_Iron"
for path in sorted(stage.glob("West*.fbx")):
    options = static_mesh_options()
    options.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, DEST, options)
    assign_vault_finishes(mesh, finishes)
    if path.stem == "WestRoad":
        # The player walks on the drawn surface.
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    assert lib.save_loaded_asset(mesh, False)
    ue.log("West bounds " + path.stem + " " + str(mesh.get_bounding_box()))
