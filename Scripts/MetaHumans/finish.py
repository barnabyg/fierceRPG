"""Recolour the garments, then import the costume and idle onto the game's skeleton."""

import sys
import traceback
from pathlib import Path

import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from MetaHumans.cast import BUILD, GAME, character  # noqa: E402

NAME, ENTRY = character(ue.SystemLibrary.get_command_line())
FOLDER = f"{GAME}/MHC_{NAME}"
LOOK = f"{FOLDER}/Look"
lib = ue.EditorAssetLibrary
materials = ue.MaterialEditingLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()


def colour(rgb):
    return ue.LinearColor(*rgb, 1)


def fresh(name):
    path = f"{LOOK}/{name}"
    if lib.does_asset_exist(path):
        assert lib.delete_asset(path)
    return path


def find(folder, name):
    paths = lib.list_assets(folder, True, False)
    return ue.load_asset(next(path for path in paths if path.endswith("." + name)))


def linen(cloth, neck):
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
    colours = {f"Color_layer{number}": colour(cloth) for number in range(1, 6)}
    colours["Color_neck"] = colour(neck)
    colours["Color_Buttons"] = colour((0.05, 0.03, 0.018))
    colours["Dirt_recolor"] = colour((0.10, 0.065, 0.035))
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
    task.filename = str(BUILD / NAME / f"{name}.fbx")
    task.destination_path = LOOK
    task.automated = task.save = task.replace_existing = True
    options.import_materials = options.import_textures = False
    options.create_physics_asset = False
    task.options = options
    tools.import_asset_tasks([task])
    assert task.imported_object_paths, name


def costume(skeleton):
    fresh("Costume")
    options = ue.FbxImportUI()
    options.import_mesh = options.import_as_skeletal = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_SKELETAL_MESH
    options.skeleton = skeleton
    options.import_animations = False
    options.skeletal_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    bring("Costume", options)
    return ue.load_asset(f"{LOOK}/Costume")


def idle(skeleton):
    fresh("Idle")
    options = ue.FbxImportUI()
    options.import_mesh = False
    options.import_animations = True
    options.mesh_type_to_import = ue.FBXImportType.FBXIT_ANIMATION
    options.skeleton = skeleton
    bring("Idle", options)
    ue.log(f"METAHUMAN idle {ue.load_asset(f'{LOOK}/Idle').get_play_length():.2f} s")


def finish(slot, source, tint=None):
    """Use a project material, or a garment's own, with an optional dye."""
    if source == "Trousers":
        source = find(f"{GAME}/Outfits/Trousers", "M_BaseSweatpants").get_path_name()
    if tint is None:
        return ue.load_asset(source)
    return tinted(source, f"M_{slot}", colour(tint))


def recolour_hair(values):
    """Change the preset's hair colour settings. Presets often have dyed ends."""
    for path in lib.list_assets(f"{FOLDER}/Grooms", False, False):
        look = ue.load_asset(path)
        if not isinstance(look, ue.MaterialInstanceConstant):
            continue
        if not look.get_name().startswith("MI_WI_Hair_"):
            continue
        for name, value in values.items():
            if isinstance(value, list):
                materials.set_material_instance_vector_parameter_value(
                    look, name, colour(value)
                )
            else:
                materials.set_material_instance_scalar_parameter_value(
                    look, name, value
                )
        materials.update_material_instance(look)
        assert lib.save_loaded_asset(look, False)


def build():
    wool = finish("Trousers", "Trousers", ENTRY["trousers"])
    flax = linen(**ENTRY["shirt"])
    looks = {slot: finish(slot, *how) for slot, how in ENTRY["finishes"].items()}
    wear(ue.load_asset(f"{FOLDER}/Clothing/Shirt"), lambda _: flax)
    wear(ue.load_asset(f"{FOLDER}/Clothing/Trousers"), lambda _: wool)
    shoes = find(f"{FOLDER}/Clothing", "MI_WI_BaisicOutfit_M_Shoes_White")
    materials.set_material_instance_vector_parameter_value(
        shoes, "LeatherColor", colour(ENTRY["shoes"])
    )
    materials.update_material_instance(shoes)
    assert lib.save_loaded_asset(shoes, False)
    wear(ue.load_asset(f"{FOLDER}/Clothing/Shoes"), lambda _: shoes)
    recolour_hair(ENTRY.get("hair", {}))
    body = ue.load_asset(f"{FOLDER}/Body/SKM_MHC_{NAME}_BodyMesh")
    wear(costume(body.skeleton), looks.__getitem__)
    idle(body.skeleton)
    ue.log("METAHUMAN finished")


try:
    build()
except Exception:
    ue.log_error("METAHUMAN failed " + traceback.format_exc())
finally:
    ue.SystemLibrary.quit_editor()
