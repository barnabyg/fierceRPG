"""Finish and import the rooms of the mine, over textures that the game already has."""

from pathlib import Path
import sys
import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from VaultFinishes import assign_vault_finishes, edit, import_asset, lib  # noqa: E402
from VaultFinishes import stage, tools  # noqa: E402
from VaultFbx import static_mesh_options  # noqa: E402

DEST = "/Game/Mine/Rooms"


class Finish:
    """A material whose vertex colour carries the tint, and its alpha how dry the surface is."""

    def __init__(self, label):
        self.mat = tools.create_asset(
            "M_" + label, DEST, ue.Material, ue.MaterialFactoryNew()
        )
        self.paint = self.node("VertexColor", -1000, 0)

    def node(self, kind, x, y, **settings):
        made = edit.create_material_expression(
            self.mat, getattr(ue, "MaterialExpression" + kind), x, y
        )
        for key, value in settings.items():
            made.set_editor_property(key, value)
        return made

    def wire(self, source, target, pin, out=""):
        assert edit.connect_material_expressions(source, out, target, pin), pin

    def output(self, source, prop, out=""):
        slot = getattr(ue.MaterialProperty, "MP_" + prop)
        assert edit.connect_material_property(source, out, slot), prop

    def sample(self, path, kind, y):
        texture = lib.load_asset("/Game/" + path)
        assert texture, path
        sampler = getattr(ue.MaterialSamplerType, "SAMPLERTYPE_" + kind)
        return self.node(
            "TextureSample", -1000, y, texture=texture, sampler_type=sampler
        )

    def times(self, a, b, y, out_a="", out_b=""):
        made = self.node("Multiply", -500, y)
        self.wire(a, made, "A", out_a)
        if isinstance(b, float):
            made.set_editor_property("const_b", b)
        else:
            self.wire(b, made, "B", out_b)
        return made

    def build(self, colour, normal, rough, grey, bright, relief, kind="COLOR"):
        """Grey takes the colour out of the texture, so that the tint decides it."""
        base = self.sample(colour, kind, -500)
        out = "RGB"
        if grey:
            plain = self.node("Desaturation", -760, -500)
            self.wire(base, plain, "", out)
            self.wire(self.node("Constant", -900, -380, r=grey), plain, "Fraction")
            base, out = plain, ""
        tinted = self.times(self.times(base, self.paint, -400, out), bright, -300)
        self.output(tinted, "BASE_COLOR")
        bumps = self.sample(normal, "NORMAL", 300)
        strength = self.node("Constant3Vector", -760, 420)
        strength.set_editor_property("constant", ue.LinearColor(relief, relief, 1, 1))
        self.output(self.times(bumps, strength, 300, "RGB"), "NORMAL")
        # A wet surface keeps its relief and loses most of its roughness.
        if isinstance(rough, float):
            source, pin = self.node("Constant", -760, 700, r=rough), ""
        else:
            source, pin = self.sample(rough, "MASKS", 700), "G"
        self.output(self.times(source, self.paint, 700, pin, "A"), "ROUGHNESS")
        assert lib.save_loaded_asset(self.mat, False)


ROCK = "Vault/rock_face_03_"
BARK = "Camp/pine_bark_"
Finish("MineRock").build(
    ROCK + "Diffuse", ROCK + "nor_dx", ROCK + "arm", 0.85, 1.9, 1.5
)
Finish("MineGround").build(
    ROCK + "Diffuse", ROCK + "nor_dx", ROCK + "arm", 0.6, 1.7, 1.0
)
Finish("MineBark").build(BARK + "Diffuse", BARK + "nor_dx", BARK + "arm", 0.3, 1.6, 1.0)
Finish("MineTimber").build(
    "Puzzle/Heartwood", "Puzzle/HeartwoodNormal", 0.78, 0.0, 1.0, 1.3
)
finishes = {
    name: f"{DEST}/M_{name}"
    for name in ("MineRock", "MineGround", "MineBark", "MineTimber")
}
for name in ("Forged", "Brass", "Canvas", "Strap", "Copper"):
    finishes[name] = "/Game/Mine/Gear/M_" + name
for path in sorted(stage.glob("*.fbx")):
    options = static_mesh_options()
    options.static_mesh_import_data.normal_import_method = (
        ue.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS
    )
    mesh = import_asset(path.name, DEST, options)
    assign_vault_finishes(mesh, finishes)
    assert lib.save_loaded_asset(mesh, False)
    ue.log(f"Room {path.stem} {mesh.get_num_triangles(0)} {mesh.get_bounding_box()}")
for path in sorted(stage.glob("*.wav")):
    sound = import_asset(path.name, DEST)
    sound.set_editor_property("looping", True)
    sound.set_editor_property(
        "virtualization_mode", ue.VirtualizationMode.PLAY_WHEN_SILENT
    )
    assert lib.save_loaded_asset(sound, False)
