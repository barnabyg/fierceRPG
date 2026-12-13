"""Import the deep rooms on a clean staging project with existing vault finishes."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Unreal needs the path setup above until these are installed modules.
from VaultFinishes import import_asset, lib, tools, edit, stage  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Deep"
for file in sorted(stage.glob("*.fbx")):
    mesh = import_asset(file.name, dest, static_mesh_options())
    for i, slot in enumerate(mesh.static_materials):
        material = lib.load_asset(f"/Game/Vault/M_{slot.material_slot_name}")
        assert material
        mesh.set_material(i, material)
    assert lib.save_loaded_asset(mesh, False)

for label, roughness in [("Wear", 0.48), ("Scale", 0.34)]:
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
