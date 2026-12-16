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


# Short ripples ride a pair of slow swells. World space keeps the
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
// Bend the wave fronts together, as if moving through a slow current.
float2 swell = sin(float2(dot(p, float2(.052, .081)) - Seconds * .91,
                          dot(p, float2(-.073, .037)) + Seconds * .74));
float2 q = p + 3.5 * swell;

// Project each wave along its travel direction. Unequal wavelengths
// and oblique returns keep the reflected lights from forming a grid.
float4 longWave = sin(q.x * float4(.18, -.24, .32, .065)
                    + q.y * float4(.13, .09, .22, -.35)
                    - Seconds * float4(1.95, 2.22, 2.73, 2.45));
float4 shortWave = sin(q.x * float4(-.45, .48, -.26, .77)
                     + q.y * float4(-.18, -.38, .61, .15)
                     - Seconds * float4(3.10, 3.53, 3.68, 4.03));
float2 slope = .012 * swell
             + float2(dot(longWave, float4(.019, -.016, .011, .004)),
                      dot(longWave, float4(.014, .006, .008, -.021)))
             + float2(dot(shortWave, float4(-.014, .011, -.005, .009)),
                      dot(shortWave, float4(-.006, -.009, .012, .002)));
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
