"""Build the dyed glove material from the undyed one. Run with Unreal's PythonScript commandlet."""

import unreal as ue

library = ue.EditorAssetLibrary
edit = ue.MaterialEditingLibrary
supplies = "/Game/Supplies/"
material = library.duplicate_asset(supplies + "M_Glove", supplies + "M_GloveDye")
base = edit.get_material_property_input_node(
    material, ue.MaterialProperty.MP_BASE_COLOR
)
paint = next(
    node
    for node in edit.get_inputs_for_material_expression(material, base)
    if isinstance(node, ue.MaterialExpressionVertexColor)
)
dye = edit.create_material_expression(
    material, ue.MaterialExpressionVectorParameter, -700, 120
)
dye.set_editor_property("parameter_name", "Dye")
dye.set_editor_property("default_value", ue.LinearColor(1, 1, 1, 1))

# One mesh paints the leather, thread, brass and sleeve. Shading scales each paint without changing the
# ratios between its channels, so they tell leather apart: brass has less blue, thread and gold have more
# green, and the sleeve has more of both. The red channel carries the painted folds and finger gaps.
stain = edit.create_material_expression(material, ue.MaterialExpressionCustom, -350, 60)
stain.set_editor_property("description", "Dye the leather")
stain.set_editor_property("output_type", ue.CustomMaterialOutputType.CMOT_FLOAT3)
inputs = []
for name in ("Paint", "Dye"):
    pin = ue.CustomInput()
    pin.set_editor_property("input_name", name)
    inputs.append(pin)
stain.set_editor_property("inputs", inputs)
stain.set_editor_property(
    "code",
    """float2 Ratio = Paint.gb / max(Paint.r, .001);
float Leather = smoothstep(.33, .38, Ratio.y) * (1 - smoothstep(.52, .58, Ratio.y))
	* (1 - smoothstep(.68, .73, Ratio.x));
return lerp(Paint, Paint.r * Dye, Leather);""",
)
for source, target in ((paint, "Paint"), (dye, "Dye")):
    if not edit.connect_material_expressions(source, "", stain, target):
        raise RuntimeError(f"Could not connect {target}")
if not edit.connect_material_expressions(stain, "", base, "A"):
    raise RuntimeError("Could not connect the dyed leather")
if not library.save_loaded_asset(material, False):
    raise RuntimeError(f"Could not save {material.get_path_name()}")
