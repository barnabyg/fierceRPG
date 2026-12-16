"""Adapt the bell pool ripples for the top of the moving lock slab."""

import unreal as u

library = u.EditorAssetLibrary
edit = u.MaterialEditingLibrary
water = library.duplicate_asset("/Game/Cistern/M_Basin", "/Game/Cistern/M_LockWater")
if not water:
    raise RuntimeError("Build in an empty staging project with only M_Basin")

# The cube has flat faces. Keep the original M_StillWater finish and geometric
# normal on the sides and base even as the slab moves through both drops.
for prop, output_type, y, other in (
    (u.MaterialProperty.MP_NORMAL, u.CustomMaterialOutputType.CMOT_FLOAT3, 680, "face"),
    (
        u.MaterialProperty.MP_ROUGHNESS,
        u.CustomMaterialOutputType.CMOT_FLOAT1,
        100,
        "0.19",
    ),
):
    source = edit.get_material_property_input_node(water, prop)
    pin = u.CustomInput()
    pin.set_editor_property("input_name", "Basin")
    selector = edit.create_material_expression(
        water, u.MaterialExpressionCustom, -100, y
    )
    selector.set_editor_property("inputs", [pin])
    selector.set_editor_property("output_type", output_type)
    selector.set_editor_property(
        "code",
        f"float3 face = Parameters.TangentToWorld[2]; return face.z > 0.5 ? Basin : {other};",
    )
    assert edit.connect_material_expressions(source, "", selector, "Basin")
    assert edit.connect_material_property(selector, "", prop)

assert library.save_loaded_asset(water, False)
