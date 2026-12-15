"""Import the cottage hinge meshes and audio in a disposable Unreal project."""

import sys
from pathlib import Path
import unreal as ue

# Embedded Blender and Unreal need this path before local imports until these modules are packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import edit, import_asset, lib, material  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Puzzle"
sun = material(
    dest, "SunCourt", 0.39, 0.24, "SunCourt", False, None, fill=0.18, skinned=False
)
assert lib.save_loaded_asset(sun, False)
finishes = {"SunCourt": sun}
for label in ("Heartwood", "Linen"):
    finishes[label] = material(
        dest,
        label,
        label + "Rough",
        0,
        label,
        False,
        label + "Normal",
        skinned=False,
        polish=label == "Heartwood",
    )
    if label == "Linen":
        finishes[label].set_editor_property("two_sided", True)
    specular = edit.create_material_expression(
        finishes[label], ue.MaterialExpressionConstant, -300, 700
    )
    specular.set_editor_property("r", 0.24 if label == "Heartwood" else 0.16)
    assert edit.connect_material_property(specular, "", ue.MaterialProperty.MP_SPECULAR)
    assert lib.save_loaded_asset(finishes[label], False)
pottery = material(
    dest, "Pottery", "KilnRough", 0, "Kiln", False, "KilnNormal", skinned=False
)
assert lib.save_loaded_asset(pottery, False)
glass = material(dest, "Casement", 0.14, 0, None, False, None, skinned=False)
glass.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
glass.set_editor_property("two_sided", True)
glass.set_editor_property(
    "translucency_lighting_mode",
    ue.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING,
)
# Green carries the density of each pane as well as its tint.
density = edit.create_material_expression(
    glass, ue.MaterialExpressionVertexColor, -600, 650
)
assert edit.connect_material_property(density, "G", ue.MaterialProperty.MP_OPACITY)
assert lib.save_loaded_asset(glass, False)

finishes.update(Pottery=pottery, Casement=glass)
for name in ("CottageFrame", "CottageLeaf", "Provisions", "TradePan"):
    opts = static_mesh_options()
    opts.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(name + ".fbx", dest, opts)
    for i, slot in enumerate(mesh.static_materials):
        label = str(slot.material_slot_name)
        path = (
            "/Game/Village/M_"
            if label.startswith("Frontage")
            or label in {"Slate", "Timber", "Paint", "Lime"}
            else "/Game/Vault/M_"
        )
        mat = finishes.get(label) or lib.load_asset(
            "/Game/Camp/M_Glass" if label == "Glow" else path + label
        )
        assert mat
        mesh.set_material(i, mat)
    if name in ("Provisions", "TradePan"):
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    assert lib.save_loaded_asset(mesh, False)
    ue.log(name + " " + str(mesh.get_bounding_box()))
for name in ("CottageSwing", "CottageLatch"):
    import_asset(name + ".wav", dest)
