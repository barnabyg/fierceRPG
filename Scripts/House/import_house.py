"""Finish and import Orm's House and its dead, over textures that the game already has."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import assign_vault_finishes, import_asset, lib, stage  # noqa: E402
from VaultFinishes import use_as_portrait  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402
from VaultTints import Finish  # noqa: E402

HOME = "/Game/OrmsHouse/"
FOLDERS = {
    "Bones": ("Skull", "Ribs", "Pelvis", "UpperArm", "Forearm", "Hand", "Thigh", "Shin", "Foot", "Hatchet",
              "Rattle", "Collapse", "Gather", "Tread", "Chop"),
    "Shade": ("Shroud", "ShadeHand", "Wail", "Moan", "Breathe", "Rush"),
    "Orm": ("Robe", "Head", "Sleeve", "Cuff", "Palm"),
    "Gear": ("LampStand", "LampFlame", "HearthFire", "HearthFlame", "Candle", "CandleFlame", "InnerDoor",
             "Candlesticks", "Sabre", "HeldSabre", "PortraitCandle", "PortraitCandlesticks", "PortraitSabre",
             "Strike", "Puff"),
}  # fmt: skip
ROCK = ("Vault/rock_face_03_Diffuse", "Vault/rock_face_03_nor_dx")
CLOTH = ("Mine/Gear/CanvasColour", "Mine/Gear/CanvasNormal")
IRON = ("Mine/Gear/BrassColour", "Mine/Gear/BrassNormal")
finishes = {}


def folder(name):
    return HOME + next((k for k, v in FOLDERS.items() if name in v), "Rooms")


def finish(
    place,
    name,
    textures: tuple[str, str],
    rough,
    bright,
    relief,
    metallic=0.0,
    rim=None,
):
    """Each takes its colour from the mesh alone. A rim is an edge that glows, for Orm."""
    made = Finish(HOME + place, name)
    if metallic:
        made.output(made.node("Constant", -400, 500, r=metallic), "METALLIC")
    if rim:
        edge = made.node("Fresnel", -900, 1000, exponent=3.2, base_reflect_fraction=0.0)
        anger = made.node(
            "ScalarParameter", -900, 1150, parameter_name="Anger", default_value=0.0
        )
        glow = shader(
            made,
            "return Rim * float3(.30, .52, 1.) * (%s + 1.6 * Anger);" % rim,
            {"Rim": edge, "Anger": anger},
            3,
            1000,
        )
        made.output(glow, "EMISSIVE_COLOR")
    made.build(textures[0], textures[1], rough, 1.0, bright, relief)
    finishes[name] = f"{HOME}{place}/M_{name}"


def shader(made, code, inputs, size, y):
    """A few lines of HLSL. Inputs are nodes, or a node and the name of its output."""
    node = made.node("Custom", -400, y)
    node.set_editor_property("code", code)
    node.set_editor_property(
        "output_type", getattr(ue.CustomMaterialOutputType, f"CMOT_FLOAT{size}")
    )
    pins = []
    for name in inputs:
        pin = ue.CustomInput()
        pin.set_editor_property("input_name", name)
        pins.append(pin)
    node.set_editor_property("inputs", pins)
    for name, source in inputs.items():
        source, out = source if isinstance(source, tuple) else (source, "")
        made.wire(source, node, name, out)
    return node


def glowing(place, name, blend, colour, opacity=None, skinned=False, sway=""):
    """Unlit. The code can use Paint and Dry from the mesh, Rim, Seconds, and whatever the game sets."""
    made = Finish(HOME + place, name)
    made.mat.set_editor_property("shading_model", ue.MaterialShadingModel.MSM_UNLIT)
    made.mat.set_editor_property("blend_mode", getattr(ue.BlendMode, "BLEND_" + blend))
    if skinned:
        made.mat.set_editor_property("used_with_skeletal_mesh", True)
    rim = made.node("Fresnel", -900, 200, exponent=2.0, base_reflect_fraction=0.02)
    known = {
        "Paint": (made.paint, ""), "Dry": (made.paint, "A"), "Rim": rim,
        "Seconds": made.node("Time", -900, 400), "Place": made.node("WorldPosition", -900, 500),
    }  # fmt: skip
    for k, value in {"Solid": 0.0, "Fade": 1.0, "Anger": 0.0}.items():
        known[k] = made.node(
            "ScalarParameter",
            -900,
            600 + 90 * len(known),
            parameter_name=k,
            default_value=value,
        )

    def used(code):
        return {k: v for k, v in known.items() if k in code}

    made.output(shader(made, colour, used(colour), 3, 0), "EMISSIVE_COLOR")
    if opacity:
        made.output(shader(made, opacity, used(opacity), 1, 300), "OPACITY")
    if sway:
        made.output(shader(made, sway, used(sway), 3, 600), "WORLD_POSITION_OFFSET")
    assert lib.save_loaded_asset(made.mat, False)
    finishes[name] = f"{HOME}{place}/M_{name}"


finish("Rooms", "Plaster", ROCK, 0.92, 2.0, 0.35)
finish("Rooms", "Flag", ROCK, 0.86, 2.0, 0.45)
finish("Rooms", "Block", ROCK, 0.9, 2.0, 1.0)
finish("Rooms", "Slate", ROCK, 0.6, 1.9, 0.6)
finish("Bones", "Bone", ROCK, 0.68, 2.1, 0.3)
finish("Orm", "Coat", CLOTH, 0.85, 1.0, 1.0, rim=0.1)
finish("Orm", "Flesh", ROCK, 0.6, 2.0, 0.2, rim=0.14)
finish("Gear", "Wax", ROCK, 0.45, 2.2, 0.1)
finish("Gear", "Silver", IRON, 0.34, 1.0, 0.3, 0.9)
finish("Gear", "Blade", IRON, 0.24, 1.1, 0.2, 0.9)
glowing(
    "Gear",
    "Flame",
    "ADDITIVE",
    "return Paint * (7. + 1.2 * sin(Seconds * 9.) + .8 * sin(Seconds * 23.));",
)
glowing("Gear", "Void", "OPAQUE", "return Paint * .02;")
glowing(
    "Shade", "Shade", "TRANSLUCENT",
    "float3 Cold = float3(.26, .5, .95);"
    "float3 Air = Paint * lerp(Cold * .16, float3(.42, .5, .6), Solid);"
    "return Air + Rim * Cold * lerp(.5, .9, Solid) + Paint * Anger * float3(.25, .5, 1.);",
    "float Wisp = .8 + .2 * sin(Place.z * .06 - Seconds * 2.1 + Place.x * .03);"
    "return saturate(Dry * Fade * (lerp(.34, .86, Solid) + .5 * Rim + .2 * Anger) * Wisp);",
    sway="return float3(sin(Place.z * .045 + Seconds * 2.3), cos(Place.z * .038 + Seconds * 1.7), 0.) * 3.2 * saturate(1. - Dry * .75);",
)  # fmt: skip
glowing(
    "Shade", "Pale", "ADDITIVE",
    "return float3(.34, .56, 1.) * (.012 + .2 * Rim) * (.85 + .15 * sin(Seconds * 1.6 + Place.z * .05));",
    skinned=True,
)  # fmt: skip
glass = Finish(HOME + "Gear", "Glass")
glass.mat.set_editor_property("blend_mode", ue.BlendMode.BLEND_TRANSLUCENT)
glass.mat.set_editor_property(
    "translucency_lighting_mode",
    ue.TranslucencyLightingMode.TLM_SURFACE_PER_PIXEL_LIGHTING,
)
glass.output(glass.paint, "BASE_COLOR")
glass.output(glass.paint, "OPACITY", "A")
glass.output(glass.node("Constant", -400, 300, r=0.12), "ROUGHNESS")
assert lib.save_loaded_asset(glass.mat, False)
finishes["Glass"] = HOME + "Gear/M_Glass"
for name in ("MineRock", "MineGround", "MineBark", "MineTimber"):
    finishes[name] = "/Game/Mine/Rooms/M_" + name
for name in ("Forged", "Brass", "Canvas", "Strap", "Copper"):
    finishes[name] = "/Game/Mine/Gear/M_" + name

for path in sorted(stage.glob("*.fbx")):
    options = static_mesh_options()
    options.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, folder(path.stem), options)
    assign_vault_finishes(mesh, finishes)
    assert lib.save_loaded_asset(mesh, False)
    ue.log(f"House {path.stem} {mesh.get_num_triangles(0)} {mesh.get_bounding_box()}")
for path in sorted(stage.glob("*.wav")):
    sound = import_asset(path.name, folder(path.stem))
    if path.stem == "HouseWind":
        sound.set_editor_property("looping", True)
        sound.set_editor_property(
            "virtualization_mode", ue.VirtualizationMode.PLAY_WHEN_SILENT
        )
    assert lib.save_loaded_asset(sound, False)
for path in sorted(stage.glob("Portrait*.png")):
    picture = import_asset(path.name, folder(path.stem))
    use_as_portrait(picture)
    assert lib.save_loaded_asset(picture, False)
