"""Finish and import the rooms of the mine, over textures that the game already has."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import assign_vault_finishes, import_asset, lib, stage  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402
from VaultTints import Finish  # noqa: E402

DEST = "/Game/Mine/Rooms"


ROCK = "Vault/rock_face_03_"
BARK = "Camp/pine_bark_"
Finish(DEST, "MineRock").build(
    ROCK + "Diffuse", ROCK + "nor_dx", ROCK + "arm", 0.85, 1.9, 1.5
)
Finish(DEST, "MineGround").build(
    ROCK + "Diffuse", ROCK + "nor_dx", ROCK + "arm", 0.6, 1.7, 1.0
)
Finish(DEST, "MineBark").build(
    BARK + "Diffuse", BARK + "nor_dx", BARK + "arm", 0.3, 1.6, 1.0
)
Finish(DEST, "MineTimber").build(
    "Puzzle/Heartwood", "Puzzle/HeartwoodNormal", 0.78, 0.0, 1.0, 1.3
)
finishes = {
    name: f"{DEST}/M_{name}"
    for name in ("MineRock", "MineGround", "MineBark", "MineTimber")
}
for name in ("Forged", "Brass", "Canvas", "Strap", "Copper"):
    finishes[name] = "/Game/Mine/Gear/M_" + name
for path in sorted(stage.glob("*.fbx")):
    options = static_mesh_options()
    options.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, DEST, options)
    assign_vault_finishes(mesh, finishes)
    assert lib.save_loaded_asset(mesh, False)
    ue.log(f"Room {path.stem} {mesh.get_num_triangles(0)} {mesh.get_bounding_box()}")
for path in sorted(stage.glob("*.wav")):
    sound = import_asset(path.name, DEST)
    sound.set_editor_property("looping", True)
    sound.set_editor_property(
        "virtualization_mode", ue.VirtualizationMode.PLAY_WHEN_SILENT
    )
    assert lib.save_loaded_asset(sound, False)
