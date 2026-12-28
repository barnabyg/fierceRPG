"""Materials that borrow the textures of the game and take their colour from the mesh."""

import unreal as ue

from VaultFinishes import edit, lib, tools


class Finish:
    """A material whose vertex colour carries the tint, and its alpha how dry the surface is."""

    def __init__(self, folder, label):
        self.mat = tools.create_asset(
            "M_" + label, folder, ue.Material, ue.MaterialFactoryNew()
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
