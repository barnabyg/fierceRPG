"""Adapt the lock's still water for the shallow pool around the bell."""

import unreal as u

library = u.EditorAssetLibrary
edit = u.MaterialEditingLibrary
water = library.duplicate_asset("/Game/Cistern/M_StillWater", "/Game/Cistern/M_Basin")
if not water:
    raise RuntimeError("Build in an empty staging project with only M_StillWater")


def expression(kind, x, y, **properties):
    node = edit.create_material_expression(water, kind, x, y)
    for key, value in properties.items():
        node.set_editor_property(key, value)
    return node


# Two crossing trains with a longer, curved wake. World space keeps the
# slopes continuous through the radial fan. Keep specular response view-dependent.
pins = []
for name in ("PointCM", "Seconds"):
    pin = u.CustomInput()
    pin.set_editor_property("input_name", name)
    pins.append(pin)
ripple = expression(
    u.MaterialExpressionCustom,
    -310,
    680,
    inputs=pins,
    output_type=u.CustomMaterialOutputType.CMOT_FLOAT3,
    code="""
float2 p = PointCM.xy - float2(4000,0);
float drift = sin(dot(p, float2(.028, .041)) - Seconds * .57);
float a = sin(dot(p, float2(.097, .23)) + 1.8 * drift - Seconds * 1.65);
float b = sin(dot(p, float2(-.17, .062)) + Seconds * 1.13);
float c = sin(length(p-float2(412,-575)) * .115 - Seconds * 1.29);
float2 slope = float2(.012, .028) * a + float2(-.018, .007) * b
             + float2(.004, .013) * c;
return normalize(float3(slope, 1));
""",
)
for kind, name, y in (
    (u.MaterialExpressionWorldPosition, "PointCM", 620),
    (u.MaterialExpressionTime, "Seconds", 820),
):
    assert edit.connect_material_expressions(
        expression(kind, -700, y), "", ripple, name
    )
water.set_editor_property("tangent_space_normal", False)
assert edit.connect_material_property(ripple, "", u.MaterialProperty.MP_NORMAL)
roughness = edit.get_material_property_input_node(
    water, u.MaterialProperty.MP_ROUGHNESS
)
roughness.set_editor_property("r", 0.26)
assert library.save_loaded_asset(water, False)
