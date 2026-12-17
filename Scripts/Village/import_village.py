"""Load the original models and tint the existing Vault and Camp PBR maps."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import import_asset, lib, stage, tools, edit  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

dest = "/Game/Village"
materials = {}


def node(kind, x, y, **properties):
    expr = edit.create_material_expression(
        mat, getattr(ue, "MaterialExpression" + kind), x, y
    )
    for key, val in properties.items():
        expr.set_editor_property(key, val)
    return expr


def wire(expr, target, socket, channel=""):
    assert edit.connect_material_expressions(expr, channel, target, socket)


def output(expr, prop, channel=""):
    assert edit.connect_material_property(
        expr, channel, getattr(ue.MaterialProperty, "MP_" + prop)
    )


def finish():
    assert lib.save_loaded_asset(mat, False)


for label, source, brightness in (
    ("Timber", "Vault/medieval_wood", 1.55),
    ("Slate", "Vault/rock_face_03", 1.5),
    ("Lime", "Vault/rock_face_03", 3.6),
    ("Grass", "Vault/rock_face_03", 2.1),
    ("Bark", "Camp/pine_bark", 1.3),
    ("Paint", None, 1.0),
    ("Needles", "Needles", 1.5),
    ("Peaks", "Vault/rock_face_03", 1.45),
    ("Paving", "Vault/monastery_stone_floor", 1.4),
):
    mat = materials[label] = tools.create_asset(
        "M_" + label, dest, ue.Material, ue.MaterialFactoryNew()
    )
    color = node("VertexColor", -900, 50)
    if source:
        leaf = label == "Needles"
        tex = (
            import_asset("Needles.png", dest)
            if leaf
            else lib.load_asset("/Game/" + source + "_Diffuse")
        )
        diffuse = node("TextureSample", -900, -300, texture=tex)
        tint = node("Multiply", -600, 0)
        wire(diffuse, tint, "A", "RGB")
        wire(color, tint, "B")
        color = node("Multiply", -400, 0, const_b=brightness)
        wire(tint, color, "A")
        if leaf:
            mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_MASKED)
            mat.set_editor_property("two_sided", True)
            output(diffuse, "OPACITY_MASK", "A")
        else:
            normal = node(
                "TextureSample",
                -500,
                340,
                texture=lib.load_asset("/Game/" + source + "_nor_dx"),
                sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_NORMAL,
            )
            output(normal, "NORMAL", "RGB")
    else:
        mat.set_editor_property("two_sided", True)
    output(color, "BASE_COLOR")
    output(node("Constant", -210, 200, r=0.81), "ROUGHNESS")
    fill = node(
        "Multiply",
        -230,
        -200,
        const_b={"Lime": 0.75, "Paint": 0.68, "Needles": 1.4, "Peaks": 3.8}.get(
            label, 0.59
        ),
    )
    wire(color, fill, "A")
    output(fill, "EMISSIVE_COLOR")
    finish()

# Alpha carries the coverage of flags across the ruts and broken verges.
# Keep gravel at a finer scale, blending relief along with colour.
mat = materials["Road"] = tools.create_asset(
    "M_Road", dest, ue.Material, ue.MaterialFactoryNew()
)
paint = node("VertexColor", -960, -660)
gravel = node("TextureCoordinate", -1320, 90, u_tiling=3.7, v_tiling=3.7)
for suffix, sampler, y in (
    ("Diffuse", "COLOR", -360),
    ("nor_dx", "NORMAL", 260),
    ("arm", "MASKS", 880),
):
    blend = node("LinearInterpolate", -660, y)
    for pin, source, offset in (
        ("A", "rock_face_03", 0),
        ("B", "monastery_stone_floor", 300),
    ):
        layer = node(
            "TextureSample",
            -1000,
            y + offset,
            texture=lib.load_asset(f"/Game/Vault/{source}_{suffix}"),
            sampler_type=getattr(ue.MaterialSamplerType, "SAMPLERTYPE_" + sampler),
        )
        if pin == "A":
            wire(gravel, layer, "UVs")
        wire(layer, blend, pin, "G" if sampler == "MASKS" else "RGB")
    wire(paint, blend, "Alpha", "A")
    if sampler == "COLOR":
        tint = node("Multiply", -440, y)
        wire(paint, tint, "A")
        wire(blend, tint, "B")
        colour = node("Multiply", -220, y, const_b=1.85)
        wire(tint, colour, "A")
        output(colour, "BASE_COLOR")
    elif sampler == "NORMAL":
        output(blend, "NORMAL")
    else:
        output(blend, "ROUGHNESS")
finish()


# Closed houses have no interior. Tint the backing of each pane in the mesh.
mat = materials["Leadlight"] = tools.create_asset(
    "M_Leadlight", dest, ue.Material, ue.MaterialFactoryNew()
)
pins = []
for label in ("PaneUV", "Dye", "Reflection", "Grain"):
    pin = ue.CustomInput()
    pin.set_editor_property("input_name", label)
    pins.append(pin)
pane = node(
    "Custom",
    -370,
    -260,
    inputs=pins,
    code=(Path(__file__).parent / "Leadlight.ush").read_text(),
    output_type=ue.CustomMaterialOutputType.CMOT_FLOAT3,
)
uv = node("TextureCoordinate", -1100, -470)
dye = node("VertexColor", -1100, -180)
wire(uv, pane, "PaneUV")
wire(dye, pane, "Dye", "RGB")
wire(node("ReflectionVectorWS", -700, -50), pane, "Reflection")
# Offset the mottling with the pane tint, keeping corners independent of the grain.
offset = node("Add", -930, 250)
wire(uv, offset, "A")
channels = node("ComponentMask", -1130, 190, r=True, g=True, b=False, a=False)
wire(dye, channels, "", "RGB")
wire(channels, offset, "B")
fleck = node(
    "TextureSample",
    -710,
    280,
    texture=lib.load_asset("/Game/Vault/rock_face_03_arm"),
    sampler_type=ue.MaterialSamplerType.SAMPLERTYPE_MASKS,
)
wire(offset, fleck, "UVs")
wire(fleck, pane, "Grain", "G")
output(pane, "BASE_COLOR")
glint = node("Multiply", -180, -370, const_b=1.38)
wire(pane, glint, "A")
output(glint, "EMISSIVE_COLOR")
polish = node("LinearInterpolate", -240, 170, const_a=0.06, const_b=0.29)
wire(fleck, polish, "Alpha", "G")
output(polish, "ROUGHNESS")
finish()

# Structural surfaces across the square. Use the existing Poly Haven packed masks
# (red occlusion, green roughness) at the same scale as colour and relief.
for label, source, gain, wash, relief, smooth, rough, repeat in (
    ("Timber", "medieval_wood", 2.15, 0.04, 0.78, 0.32, 0.87, 1.0),
    ("Paint", "medieval_wood", 1.0, 0.72, 0.24, 0.20, 0.61, 270 / 185),
    ("Slate", "rock_face_03", 1.9, 0.02, 0.63, 0.16, 0.71, 1.0),
    ("Lime", "rock_face_03", 1.0, 0.55, 0.22, 0.69, 0.98, 2.5),
    ("Iron", "rock_face_03", 1.0, 0.48, 0.16, 0.09, 0.47, 4.5),
):
    mat = materials["Frontage" + label] = tools.create_asset(
        "M_Frontage" + label, dest, ue.Material, ue.MaterialFactoryNew()
    )
    uv = node("TextureCoordinate", -1320, 0, u_tiling=repeat, v_tiling=repeat)

    def sample(suffix, sampler, y):
        texture = node(
            "TextureSample",
            -1100,
            y,
            texture=lib.load_asset(f"/Game/Vault/{source}_{suffix}"),
            sampler_type=getattr(ue.MaterialSamplerType, "SAMPLERTYPE_" + sampler),
        )
        wire(uv, texture, "UVs")
        return texture

    diffuse = sample("Diffuse", "COLOR", -430)
    normal = sample("nor_dx", "NORMAL", 360)
    masks = sample("arm", "MASKS", 0)
    if label == "Iron":
        tint = node(
            "Constant3Vector", -700, -530, constant=ue.LinearColor(0.34, 0.37, 0.41, 1)
        )
        output(node("Constant", -220, -90, r=0.58), "METALLIC")
    else:
        tint = node("VertexColor", -700, -530)
    contrast = node("LinearInterpolate", -730, -300, const_b=1.0, const_alpha=wash)
    wire(diffuse, contrast, "A", "RGB")
    colour = node("Multiply", -490, -350)
    wire(tint, colour, "A")
    wire(contrast, colour, "B")
    base = node("Multiply", -260, -350, const_b=gain)
    wire(colour, base, "A")
    output(base, "BASE_COLOR")

    variation = node("LinearInterpolate", -480, 80, const_a=smooth, const_b=rough)
    wire(masks, variation, "Alpha", "G")
    output(variation, "ROUGHNESS")
    output(masks, "AMBIENT_OCCLUSION", "R")
    flat = node("Constant3Vector", -720, 560, constant=ue.LinearColor(0, 0, 1, 1))
    bumps = node("LinearInterpolate", -480, 400, const_alpha=relief)
    wire(flat, bumps, "A")
    wire(normal, bumps, "B", "RGB")
    output(bumps, "NORMAL")
    finish()


mat = materials["Smoke"] = tools.create_asset(
    "M_Smoke", dest, ue.Material, ue.MaterialFactoryNew()
)
mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
mat.set_editor_property("shading_model", ue.MaterialShadingModel.MSM_UNLIT)
mat.set_editor_property("two_sided", True)
inputs = []
for name in ["UV", "Seconds"]:
    pin = ue.CustomInput()
    pin.set_editor_property("input_name", name)
    inputs.append(pin)
smoke = node(
    "Custom",
    -350,
    0,
    inputs=inputs,
    code=(Path(__file__).parent / "Smoke.ush").read_text(),
    output_type=ue.CustomMaterialOutputType.CMOT_FLOAT1,
)
wire(node("TextureCoordinate", -640, 0), smoke, "UV")
wire(node("Time", -640, 220), smoke, "Seconds")
output(smoke, "OPACITY")
output(
    node("Constant3Vector", -260, -240, constant=ue.LinearColor(0.82, 0.76, 0.69, 1)),
    "EMISSIVE_COLOR",
)
finish()

for label in ("Moss", "Iron", "Bronze", "Ashlar", "Granite", "Flagstone"):
    materials[label] = lib.load_asset("/Game/Vault/M_" + label)
materials["Glow"] = lib.load_asset("/Game/Camp/M_Glass")
materials["LanternPane"] = lib.load_asset("/Game/Camp/M_LanternGlass")
if not materials["LanternPane"]:
    raise RuntimeError("Rebuild the camp props before importing the market lamps")
for path in sorted(stage.glob("*.fbx")):
    opts = static_mesh_options()
    opts.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, dest, opts)
    for i, slot in enumerate(mesh.static_materials):
        mesh.set_material(i, materials[str(slot.material_slot_name)])
    if path.stem in (
        "Cottage",
        "Manor",
        "ShutterHouse",
        "SmokeHouse",
        "HighCroft",
        "RidgeHall",
        "PottersHall",
        "Wagon",
        "LogCart",
        "Greengrocer",
        "Stall",
        "Bench",
        "Well",
        "WellBucket",
        "Steps",
    ):
        mesh.get_editor_property("body_setup").set_editor_property(
            "collision_trace_flag", ue.CollisionTraceFlag.CTF_USE_COMPLEX_AS_SIMPLE
        )
    assert lib.save_loaded_asset(mesh, False)
    ue.log("Village bounds " + path.stem + " " + str(mesh.get_bounding_box()))

wind = import_asset("Breeze.wav", dest)
wind.set_editor_property("looping", True)
assert lib.save_loaded_asset(wind, False)
