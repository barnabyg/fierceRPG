"""Import the decorative clasp alone, preserving the Standard collision."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

mesh = import_asset("StandardClasp.fbx", "/Game/Supplies", static_mesh_options())
for index, slot in enumerate(mesh.get_editor_property("static_materials")):
    path = "/Game/Vault/M_" + str(slot.material_slot_name)
    finish = lib.load_asset(path)
    assert finish, path
    mesh.set_material(index, finish)
    ue.log("Clasp finish " + str(index) + " " + path)
assert lib.save_loaded_asset(mesh, False)
ue.log("Clasp bounds " + str(mesh.get_bounding_box()))
