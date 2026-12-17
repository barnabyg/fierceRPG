"""Import scanned meshes and tint their original maps with local vertex colours."""

from pathlib import Path
import sys
import unreal as u

# Unreal needs the local import modules on its path until packaged.
sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from VaultFinishes import edit, import_asset, lib, tools  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Camp"


def make_finish(key):
    mat = tools.create_asset(f"M_{key}", dest, u.Material, u.MaterialFactoryNew())

    def sample(suffix, kind, y):
        tex = lib.load_asset(f"{dest}/{key}_{suffix}")
        if not tex:
            raise RuntimeError(f"Missing {key}_{suffix}")
        node = edit.create_material_expression(
            mat, u.MaterialExpressionTextureSample, -720, y
        )
        node.set_editor_property("texture", tex)
        node.set_editor_property(
            "sampler_type", getattr(u.MaterialSamplerType, "SAMPLERTYPE_" + kind)
        )
        return node

    def output(expr, channel, prop):
        assert edit.connect_material_property(
            expr, channel, getattr(u.MaterialProperty, "MP_" + prop)
        )

    diffuse = sample("Diffuse", "COLOR", -350)
    tint = edit.create_material_expression(
        mat, u.MaterialExpressionVertexColor, -700, -50
    )
    colour = edit.create_material_expression(
        mat, u.MaterialExpressionMultiply, -320, -160
    )
    assert edit.connect_material_expressions(diffuse, "RGB", colour, "A")
    assert edit.connect_material_expressions(tint, "", colour, "B")
    # Recover the cleats and broken stone in firelight without adding light.
    gain = {"wooden_crate_01": 1.65, "rock_moss_set_01": 1.55}.get(key)
    if gain:
        albedo = edit.create_material_expression(
            mat, u.MaterialExpressionMultiply, -150, -160
        )
        albedo.set_editor_property("const_b", gain)
        assert edit.connect_material_expressions(colour, "", albedo, "A")
        colour = albedo
    output(colour, "", "BASE_COLOR")
    output(sample("nor_dx", "NORMAL", 170), "RGB", "NORMAL")
    masks = sample("arm", "MASKS", 470)
    for channel, prop in zip(
        "RGB", ("AMBIENT_OCCLUSION", "ROUGHNESS", "METALLIC"), strict=True
    ):
        output(masks, channel, prop)
    assert lib.save_loaded_asset(mat, False)
    return mat


def lantern_glass():
    # M_Glass also lights the stalls. Only this lantern has painted panes.
    mat = tools.create_asset("M_LanternGlass", dest, u.Material, u.MaterialFactoryNew())
    mat.set_editor_property("shading_model", u.MaterialShadingModel.MSM_UNLIT)
    glow = edit.create_material_expression(
        mat, u.MaterialExpressionConstant3Vector, -640, 0
    )
    glow.set_editor_property("constant", u.LinearColor(4, 1.1, 0.13, 1))
    tint = edit.create_material_expression(
        mat, u.MaterialExpressionVertexColor, -640, 210
    )
    light = edit.create_material_expression(mat, u.MaterialExpressionMultiply, -300, 0)
    assert edit.connect_material_expressions(glow, "", light, "A")
    assert edit.connect_material_expressions(tint, "", light, "B")
    assert edit.connect_material_property(
        light, "", u.MaterialProperty.MP_EMISSIVE_COLOR
    )
    assert lib.save_loaded_asset(mat, False)
    return mat


finishes = {"wooden_lantern_01_glass": lantern_glass()}
for name in ("Bucket", "Crate", "Hearth", "Lantern", "Rubble0", "Rubble1", "Rubble2"):
    if lib.does_asset_exist(f"{dest}/{name}"):
        raise RuntimeError(f"Expected a fresh stage without {name}")
    mesh = import_asset(name + ".fbx", dest, static_mesh_options())
    for index, slot in enumerate(mesh.get_editor_property("static_materials")):
        key = str(slot.material_slot_name)
        if key not in finishes:
            finishes[key] = make_finish(key)
        material = finishes[key]
        if not material:
            raise RuntimeError(f"Missing finish for {name} slot {key}")
        mesh.set_material(index, material)
        u.log(f"Camp {name} slot {index} {key} -> {material.get_name()}")
    assert lib.save_loaded_asset(mesh, False)
    u.log("Camp bounds " + name + " " + str(mesh.get_bounding_box()))
