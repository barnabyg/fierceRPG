"""Import the lock joinery without changing the ferry wreck or its materials."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# The Unreal Python host needs access to the project helpers.
from VaultFinishes import import_asset, lib, material  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

brass = material(
    "/Game/Crab", "GaugeBrass", 0.49, 0.52, None, False, None, fill=0.04, skinned=False
)
assert lib.save_loaded_asset(brass, False)

for name in ("LockIntake", "LockReturn", "LockRail", "LockGauge"):
    mesh = import_asset(name + ".fbx", "/Game/Crab", static_mesh_options())
    for i, slot in enumerate(mesh.static_materials):
        label = str(slot.material_slot_name)
        folder = "Puzzle" if label == "Heartwood" else "Vault"
        finish = (
            brass
            if label == "GaugeBrass"
            else lib.load_asset(f"/Game/{folder}/M_{label}")
        )
        assert finish
        mesh.set_material(i, finish)
    assert lib.save_loaded_asset(mesh, False)
    ue.log(name + " " + str(mesh.get_bounding_box()))
