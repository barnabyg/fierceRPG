"""Import the Blender portraits alongside the cooked supply meshes."""

import importlib
import sys
from pathlib import Path

import unreal

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
catalog = importlib.import_module("PortraitSelection")

root = Path(
    unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_saved_dir())
)
selection = catalog.select(unreal.SystemLibrary.get_command_line().split(), unreal=True)
names = catalog.groups.get(selection, ("FieldBook", "Flask", "Namesake"))
for name in names:
    task = unreal.AssetImportTask()
    task.filename = str(root / f"Portrait{name}.png")
    task.destination_path = "/Game/Supplies"
    task.automated = True
    task.replace_existing = True
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    texture = unreal.load_asset(task.imported_object_paths[0])
    texture.set_editor_property("lod_group", unreal.TextureGroup.TEXTUREGROUP_UI)
    texture.set_editor_property(
        "compression_settings", unreal.TextureCompressionSettings.TC_EDITOR_ICON
    )
    unreal.EditorAssetLibrary.save_loaded_asset(texture)
