"""Rebuild only the bell against the original cistern and vault finishes."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import assign_vault_finishes, import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

mesh = import_asset("FoundersBell.fbx", "/Game/Cistern", static_mesh_options())
assign_vault_finishes(mesh, {"Bronze": "/Game/Cistern/M_CastBronze"})
mesh.get_editor_property("body_setup").set_editor_property(
    "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
)
assert lib.save_loaded_asset(mesh, False)
ue.log("Bell bounds " + str(mesh.get_bounding_box()))
