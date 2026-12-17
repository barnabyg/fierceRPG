"""Import the decorative clasp alone, preserving the Standard collision."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import assign_vault_finishes, import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

mesh = import_asset("StandardClasp.fbx", "/Game/Supplies", static_mesh_options())
assign_vault_finishes(mesh)
assert lib.save_loaded_asset(mesh, False)
ue.log("Clasp bounds " + str(mesh.get_bounding_box()))
