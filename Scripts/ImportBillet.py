"""Import a single vertex-scorched billet using the existing pine maps."""

from pathlib import Path
import sys
import unreal as ue

# Unreal needs the local import modules on its path until packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import import_asset, lib, material  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Camp"
pine = material(
    dest,
    "pine_bark",
    0.88,
    0,
    "pine_bark_Diffuse",
    False,
    "pine_bark_nor_dx",
    skinned=False,
)
assert lib.save_loaded_asset(pine, False)
mesh = import_asset("Billet.fbx", dest, static_mesh_options())
mesh.set_material(0, pine)
assert lib.save_loaded_asset(mesh, False)
ue.log("Billet bounds " + str(mesh.get_bounding_box()))
