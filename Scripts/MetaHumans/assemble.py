"""Dress the rigged source character, assemble him for the game and export his body."""

import sys
import traceback
from pathlib import Path

import unreal as ue

ROOT = Path(__file__).resolve().parents[2]
ART = ROOT / "SourceArt/MetaHumans"
BUILD = ROOT / "Saved/MetaHumans"
GAME = "/Game/MetaHumans"
SOURCE = f"{GAME}/Source/MHC_Walter"
SMITH = f"{GAME}/Source/MHC_Smith"
GARMENTS = {
    "Shirt": "oa_shirt_01",
    "Trousers": "oa_basesweatpants",
    "Shoes": "oa_shoseoldwhite",
}
lib = ue.EditorAssetLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()


def assets(folder, kind):
    loaded = (ue.load_asset(path) for path in lib.list_assets(folder, True, False))
    return [asset for asset in loaded if isinstance(asset, kind)]


def garment(name, package):
    folder = f"{GAME}/Outfits/{name}"
    if not lib.does_directory_exist(folder):
        task = ue.AssetImportTask()
        task.filename = str(ART / f"{package}.mhpkg")
        task.destination_path = folder
        task.automated = task.save = True
        tools.import_asset_tasks([task])
    (item,) = assets(folder, ue.MetaHumanWardrobeItem)
    return item


def dress(editor, character):
    collection = editor.get_preview_collection(character)
    outfit = collection.default_instance
    for index, (name, package) in enumerate(GARMENTS.items()):
        item = garment(name, package)
        key = collection.try_add_item_from_wardrobe_item("Outfits", item)
        assert key is not None, f"{name} does not fit the outfit slot"
        if index == 0:
            # Replaces the default T-shirt and shorts.
            outfit.set_single_slot_selection("Outfits", key)
        else:
            outfit.try_add_slot_selection(
                ue.MetaHumanPipelineSlotSelection(
                    slot_name="Outfits", selected_item=key
                )
            )
    editor.on_edit_preview_collection(character)
    editor.assemble_for_preview(character)


def use_cards(groom):
    """The game runs Shader Model 5, which cannot draw hair strands."""
    cards = {
        card.get_editor_property("group_index")
        for card in groom.get_editor_property("hair_groups_cards")
        if card.get_editor_property("imported_mesh")
    }
    groups = groom.get_editor_property("hair_groups_lod")
    for index, group in enumerate(groups):
        levels = group.get_editor_property("lo_ds")
        for number, level in enumerate(levels):
            if (
                level.get_editor_property("geometry_type")
                != ue.GroomGeometryType.STRANDS
            ):
                continue
            if index in cards:
                level.set_editor_property("geometry_type", ue.GroomGeometryType.CARDS)
            else:
                level.set_editor_property("visible", False)
            levels[number] = level
        group.set_editor_property("lo_ds", levels)
        groups[index] = group
    groom.set_editor_property("hair_groups_lod", groups)


def groom_materials(groom, component):
    """Keep the character's hair colours on the asset, where native code finds them."""
    slots = groom.get_editor_property("hair_groups_materials")
    for index, material in enumerate(
        component.get_editor_property("override_materials")
    ):
        if material and index < len(slots):
            slot = slots[index]
            slot.set_editor_property("material", material)
            slots[index] = slot
    groom.set_editor_property("hair_groups_materials", slots)


def name_garments(folder):
    """Assembly numbers the garments in no fixed order, so name them by material."""
    for mesh in assets(f"{folder}/Clothing", ue.SkeletalMesh):
        if "_Outfits" not in mesh.get_name():
            continue
        slot = mesh.get_editor_property("materials")[0]
        look = slot.get_editor_property("material_interface").get_name()
        kinds = {"Shirt": "Shirt", "Sweatpants": "Trousers", "Shoes": "Shoes"}
        (name,) = (kind for word, kind in kinds.items() if word in look)
        path = f"{folder}/Clothing/{name}"
        if lib.does_asset_exist(path):
            assert lib.delete_asset(path)
        assert lib.rename_asset(mesh.get_path_name(), path)


def export(asset, exporter):
    task = ue.AssetExportTask()
    task.object = asset
    task.filename = str(BUILD / f"{asset.get_name()}.fbx")
    task.automated = task.replace_identical = True
    task.prompt = False
    task.options = ue.FbxExportOption()
    task.options.level_of_detail = task.options.collision = False
    task.exporter = exporter
    assert ue.Exporter.run_asset_export_task(task), task.filename


def build():
    BUILD.mkdir(parents=True, exist_ok=True)
    if lib.does_asset_exist(SMITH):
        lib.delete_asset(SMITH)
    character = lib.duplicate_asset(SOURCE, SMITH)
    editor = ue.get_editor_subsystem(ue.MetaHumanCharacterEditorSubsystem)
    assert editor.try_add_object_to_edit(character)
    # The source keeps its rig and textures, so this never contacts Epic.
    assert editor.can_build_meta_human(character, True)
    dress(editor, character)
    options = ue.MetaHumanCharacterEditorBuildParameters()
    options.pipeline_type = ue.MetaHumanDefaultPipelineType.OPTIMIZED
    options.pipeline_quality = ue.MetaHumanQualityLevel.HIGH
    options.absolute_build_path = GAME
    options.common_folder_path = f"{GAME}/Common"
    try:
        editor.build_meta_human(character, options)
    except RuntimeError as problem:
        # Epic's templates log pin links that the assembled copy no longer has.
        lines = [line for line in str(problem).splitlines() if line.strip()]
        unexpected = [line for line in lines if "Cannot break link" not in line]
        if unexpected:
            ue.log_warning(f"Assembly messages: {unexpected[:12]}")
    assert lib.save_loaded_asset(character, False)
    folder = f"{GAME}/MHC_Smith"
    actors = ue.get_editor_subsystem(ue.EditorActorSubsystem)
    figure = actors.spawn_actor_from_object(
        ue.load_asset(f"{folder}/BP_MHC_Smith"), ue.Vector()
    )
    for component in figure.get_components_by_class(ue.GroomComponent):
        groom = component.get_editor_property("groom_asset")
        if groom:
            use_cards(groom)
            groom_materials(groom, component)
            assert lib.save_loaded_asset(groom, False)
    figure.destroy_actor()
    name_garments(folder)
    assert lib.save_directory(GAME, True, True)
    for name in (
        "Body/SKM_MHC_Smith_BodyMesh",
        "Clothing/Shirt",
        "Clothing/Trousers",
    ):
        export(ue.load_asset(f"{folder}/{name}"), ue.SkeletalMeshExporterFBX())
    idle = ue.load_asset(
        "/MetaHumanCharacter/Optional/Animation/UEFNAnimPreset/Locomotion/"
        "AS_MH_Neutral_Stand_Idle_Loop"
    )
    export(idle, ue.AnimSequenceExporterFBX())
    ue.log("METAHUMAN assembled")


class Start:
    """Leave the editor a moment to finish loading the character tools."""

    ticks = 0

    def __init__(self):
        self.handle = ue.register_slate_post_tick_callback(self.tick)

    def tick(self, _seconds):
        self.ticks += 1
        if self.ticks < 60:
            return
        ue.unregister_slate_post_tick_callback(self.handle)
        try:
            build()
        except Exception:
            ue.log_error("METAHUMAN failed " + traceback.format_exc())
        finally:
            ue.SystemLibrary.quit_editor()


sys.dont_write_bytecode = True
start = Start()
