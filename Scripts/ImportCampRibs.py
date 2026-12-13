"""Import only the visual camp ribs using the original kit finishes."""

from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Unreal needs the local import modules on its path until packaged.
from VaultFinishes import import_asset, lib  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

for name in ("CampRibNear", "CampRibFar"):
    mesh = import_asset(name + ".fbx", "/Game/Vault", static_mesh_options())
    for i, slot in enumerate(mesh.static_materials):
        material = lib.load_asset(f"/Game/Vault/M_{slot.material_slot_name}")
        assert material
        mesh.set_material(i, material)
    assert lib.save_loaded_asset(mesh, False)
