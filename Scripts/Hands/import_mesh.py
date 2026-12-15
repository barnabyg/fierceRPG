"""Run with Unreal's PythonScript commandlet after building the FBX files."""

from pathlib import Path

import unreal as ue

dest = "/Game/Supplies"
tools = ue.AssetToolsHelpers.get_asset_tools()
library = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
# The first-person mesh can sit entirely in shadow at the camera.
# Preserve a little of the worn dye without brightening the traveller.
dye = library.duplicate_asset("/Game/Explorer/Dye", dest + "/M_Glove")
grain = edit.get_material_property_input_node(dye, ue.MaterialProperty.MP_BASE_COLOR)
bounce = edit.create_material_expression(dye, ue.MaterialExpressionMultiply, -160, 440)
bounce.set_editor_property("const_b", 0.06)
edit.connect_material_expressions(grain, "", bounce, "A")
edit.connect_material_property(bounce, "", ue.MaterialProperty.MP_EMISSIVE_COLOR)
# Save the material graphs for the cook. The null RHI cannot compile materials.
if not library.save_loaded_asset(dye, False):
    raise RuntimeError(f"Could not save {dye.get_path_name()}")

metal = library.duplicate_asset("/Game/Explorer/Dye", dest + "/Inlay")
for prop, value in [
    (ue.MaterialProperty.MP_METALLIC, 0.38),
    (ue.MaterialProperty.MP_ROUGHNESS, 0.34),
]:
    node = edit.create_material_expression(
        metal, ue.MaterialExpressionConstant, -140, 280 + int(value * 1000)
    )
    node.set_editor_property("r", value)
    edit.connect_material_property(node, "", prop)
# A small fill keeps the coloured inlay readable in deep shadow.
colour = edit.create_material_expression(
    metal, ue.MaterialExpressionVertexColor, -500, 540
)
fill = edit.create_material_expression(metal, ue.MaterialExpressionMultiply, -180, 540)
fill.set_editor_property("const_b", 0.035)
edit.connect_material_expressions(colour, "", fill, "A")
edit.connect_material_property(fill, "", ue.MaterialProperty.MP_EMISSIVE_COLOR)
if not library.save_loaded_asset(metal, False):
    raise RuntimeError(f"Could not save {metal.get_path_name()}")
variant = (Path(ue.Paths.project_saved_dir()) / "HeldFrost.fbx").exists()
names: tuple[str, ...] = ("HeldFrost",) if variant else ("Grip", "Reach")
command = ue.SystemLibrary.get_command_line()
swords = "-SwordsAssets" in command
equipment = swords or "-DaggerAssets" in command or "-PairAssets" in command
if equipment:
    import runpy

    runpy.run_path(str(Path(__file__).resolve().parents[1] / "ImportPackPortraits.py"))
    names = ("IronSword", "HeldIron", "Sunbrand", "HeldSun")
    if "-DaggerAssets" in command:
        names = ("HeldDagger", "Dagger")
    elif "-PairAssets" in command:
        names = ("HeldAxe", "HandAxe", "RoundShield")
finishes = {}
if "-PairAssets" in command:
    import sys

    sys.dont_write_bytecode = True
    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    from VaultFinishes import material

    for label in ("NightWatch", "StarOak", "WornOak"):
        finish = material(
            dest,
            label,
            0.58 if label == "WornOak" else 0.38,
            0.08 if label == "WornOak" else 0.21,
            label,
            False,
            None,
            fill=0.14,
            skinned=False,
        )
        assert library.save_loaded_asset(finish, False)
        finishes[label] = finish
for name in names:
    task = ue.AssetImportTask()
    task.filename = str(Path(ue.Paths.project_saved_dir()).resolve() / (name + ".fbx"))
    task.destination_path = dest
    task.automated = True
    task.replace_existing = True
    options = ue.FbxImportUI()
    options.import_materials = False
    options.import_textures = False
    options.static_mesh_import_data.vertex_color_import_option = (
        ue.VertexColorImportOption.REPLACE
    )
    options.static_mesh_import_data.auto_generate_collision = False
    options.static_mesh_import_data.generate_lightmap_u_vs = False
    task.options = options
    tools.import_asset_tasks([task])
    mesh = library.load_asset(dest + "/" + name)
    default = metal if equipment or name.startswith("Held") else dye
    for i, slot in enumerate(mesh.static_materials):
        mesh.set_material(i, finishes.get(str(slot.material_slot_name), default))
    if equipment and not swords:
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    library.save_loaded_asset(mesh, False)
    ue.log(str(mesh.get_bounds()))
