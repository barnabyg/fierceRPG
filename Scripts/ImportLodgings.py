"""Scratch import for Runa's travel kit and source-specific stone weathering."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Unreal needs the path setup above until these are installed modules.
from VaultFinishes import import_asset, material, lib, tools, edit  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Lodgings"
wool = material(dest, "Wool", 0.91, 0, "WoolDye", False, "WoolFold", skinned=False)
assert lib.save_loaded_asset(wool, False)
kit = import_asset("TravellersKit.fbx", dest, static_mesh_options())
for i, slot in enumerate(kit.static_materials):
    label = str(slot.material_slot_name)
    finish = wool if label == "Wool" else lib.load_asset("/Game/Vault/M_" + label)
    assert finish
    kit.set_material(i, finish)
assert lib.save_loaded_asset(kit, False)

for label, roughness in [("Soot", 0.98), ("Seep", 0.28)]:
    tex = import_asset(label + ".png", dest)
    mat = tools.create_asset("M_" + label, dest, ue.Material, ue.MaterialFactoryNew())
    mat.set_editor_property("material_domain", ue.MaterialDomain.MD_DEFERRED_DECAL)
    mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
    dye = edit.create_material_expression(
        mat, ue.MaterialExpressionTextureSample, -450, 0
    )
    dye.set_editor_property("texture", tex)
    rough = edit.create_material_expression(
        mat, ue.MaterialExpressionConstant, -450, 300
    )
    rough.set_editor_property("r", roughness)
    assert edit.connect_material_property(dye, "RGB", ue.MaterialProperty.MP_BASE_COLOR)
    assert edit.connect_material_property(dye, "A", ue.MaterialProperty.MP_OPACITY)
    assert edit.connect_material_property(rough, "", ue.MaterialProperty.MP_ROUGHNESS)
    assert lib.save_loaded_asset(mat, False)
