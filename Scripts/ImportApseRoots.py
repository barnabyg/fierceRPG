"""Rebuild only the root fan with the existing shrine finish."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

ivory = lib.load_asset("/Game/Puzzle/M_Ivory")
assert ivory
mesh = import_asset("ApseRoots.fbx", "/Game/Supplies", static_mesh_options())
mesh.set_material(0, ivory)
mesh.get_editor_property("body_setup").set_editor_property(
    "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
)
assert lib.save_loaded_asset(mesh, False)
ue.log("ApseRoots bounds " + str(mesh.get_bounding_box()))
