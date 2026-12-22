"""Recolour the garments, then import the apron and idle onto the game's skeleton."""

import traceback
from pathlib import Path

import unreal as ue

BUILD = Path(__file__).resolve().parents[2] / "Saved/MetaHumans"
GAME = "/Game/MetaHumans"
SMITH = f"{GAME}/MHC_Smith"
LOOK = f"{SMITH}/Look"
lib = ue.EditorAssetLibrary
materials = ue.MaterialEditingLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()


def colour(red, green, blue):
    return ue.LinearColor(red, green, blue, 1)


def fresh(name):
    path = f"{LOOK}/{name}"
    if lib.does_asset_exist(path):
        assert lib.delete_asset(path)
    return path


def find(folder, name):
    paths = lib.list_assets(folder, True, False)
    return ue.load_asset(next(path for path in paths if path.endswith("." + name)))


def linen():
    fresh("MI_Linen")
    shirt = find(f"{GAME}/Outfits/Shirt", "MI_Shirt_01")
    look = tools.create_asset(
        "MI_Linen",
        LOOK,
        ue.MaterialInstanceConstant,
        ue.MaterialInstanceConstantFactoryNew(),
    )
    materials.set_material_instance_parent(look, shirt)
    for switch in (
        "UseCustomColors",
        "Turn_OFF_dots_pattern",
        "ApplyDirtColor",
        "ApplyDirtNormal",
        "ApplyDirtRoughness",
        "UseDirtRecolor",
    ):
        materials.set_material_instance_static_switch_parameter_value(
            look, switch, True
        )
    colours = {
        f"Color_layer{number}": colour(0.80, 0.62, 0.41) for number in range(1, 6)
    }
    colours["Color_neck"] = colour(0.22, 0.17, 0.11)
    colours["Color_Buttons"] = colour(0.05, 0.03, 0.018)
    colours["Dirt_recolor"] = colour(0.10, 0.065, 0.035)
    for name, value in colours.items():
        materials.set_material_instance_vector_parameter_value(look, name, value)
    materials.set_material_instance_scalar_parameter_value(
        look, "Dirt_mask_multiplier", 0.5
    )
    materials.update_material_instance(look)
    assert lib.save_loaded_asset(look, False)
    return look


def tinted(source, name, tint):
    """Copy a material and multiply its colour."""
    look = lib.duplicate_asset(source, fresh(name))
    channel = ue.MaterialProperty.MP_BASE_COLOR
    node = materials.get_material_property_input_node(look, channel)
    pin = materials.get_material_property_input_node_output_name(look, channel)
    dye = materials.create_material_expression(
        look, ue.MaterialExpressionConstant3Vector, -450, -350
    )
    dye.set_editor_property("constant", tint)
    mix = materials.create_material_expression(
        look, ue.MaterialExpressionMultiply, -200, -300
    )
    assert materials.connect_material_expressions(node, pin, mix, "A")
    assert materials.connect_material_expressions(dye, "", mix, "B")
    assert materials.connect_material_property(mix, "", channel)
    materials.recompile_material(look)
    assert lib.save_loaded_asset(look, False)
    return look


def wear(mesh, choose):
    slots = mesh.get_editor_property("materials")
    for index, slot in enumerate(slots):
        look = choose(str(slot.get_editor_property("material_slot_name")))
        slot.set_editor_property("material_interface", look)
        slots[index] = slot
    mesh.set_editor_property("materials", slots)
    assert lib.save_loaded_asset(mesh, False)


def bring(name, options):
    task = ue.AssetImportTask()
    task.filename = str(BUILD / f"{name}.fbx")
    task.destination_path = LOOK
    task.automated = task.save = task.replace_existing = True
    options.import_materials = options.import_textures = False
    options.create_physics_asset = False
    task.options = options
    tools.import_asset_tasks([task])
    assert task.imported_object_paths, name


def apron(skeleton):
    fresh("SmithApron")
    options = ue.FbxImportUI()
    options.import_mesh = options.import_as_skeletal = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_SKELETAL_MESH
    options.skeleton = skeleton
    options.import_animations = False
    options.skeletal_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    bring("SmithApron", options)
    return ue.load_asset(f"{LOOK}/SmithApron")


def idle(skeleton):
    name = "AS_MH_Neutral_Stand_Idle_Loop"
    fresh("Idle")
    fresh(name)
    options = ue.FbxImportUI()
    options.import_mesh = False
    options.import_animations = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_ANIMATION
    options.skeleton = skeleton
    bring(name, options)
    (path,) = (
        asset
        for asset in lib.list_assets(LOOK, False, False)
        if isinstance(ue.load_asset(asset), ue.AnimSequence)
    )
    assert lib.rename_asset(path, f"{LOOK}/Idle")
    ue.log(f"METAHUMAN idle {ue.load_asset(f'{LOOK}/Idle').get_play_length():.2f} s")


def build():
    knit = find(f"{GAME}/Outfits/Trousers", "M_BaseSweatpants").get_path_name()
    wool = tinted(knit, "M_WoolTrousers", colour(0.42, 0.27, 0.17))
    wraps = tinted(knit, "M_LegWraps", colour(0.80, 0.60, 0.40))
    leather = tinted(
        "/Game/Bryn/Outfit/M_Leather", "M_ApronLeather", colour(0.42, 0.56, 0.62)
    )
    brass = ue.load_asset("/Game/Bryn/Outfit/M_Brass")
    flax = linen()
    wear(ue.load_asset(f"{SMITH}/Clothing/Shirt"), lambda _: flax)
    wear(ue.load_asset(f"{SMITH}/Clothing/Trousers"), lambda _: wool)
    shoes = find(f"{SMITH}/Clothing", "MI_WI_BaisicOutfit_M_Shoes_White")
    materials.set_material_instance_vector_parameter_value(
        shoes, "LeatherColor", colour(0.13, 0.06, 0.028)
    )
    materials.update_material_instance(shoes)
    assert lib.save_loaded_asset(shoes, False)
    wear(ue.load_asset(f"{SMITH}/Clothing/Shoes"), lambda _: shoes)
    body = ue.load_asset(f"{SMITH}/Body/SKM_MHC_Smith_BodyMesh")
    wear(
        apron(body.skeleton),
        {"Leather": leather, "Brass": brass, "Wool": wraps}.__getitem__,
    )
    idle(body.skeleton)
    ue.log("METAHUMAN finished")


try:
    build()
except Exception:
    ue.log_error("METAHUMAN failed " + traceback.format_exc())
finally:
    ue.SystemLibrary.quit_editor()
