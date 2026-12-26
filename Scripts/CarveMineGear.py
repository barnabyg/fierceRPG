"""What the fighter carries out of the mine. Centimetres, Z up, one export and one pack portrait each."""

from math import cos, pi, sin, tau
from pathlib import Path
from random import Random
import json
import sys

import bpy
from mathutils import Matrix, Vector
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
from Humans.textures import wrapped_noise, save_rgb  # noqa: E402
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[sys.argv.index("--") + 1])
from Plate.carving import block, dye, relief_normal, rock, tube  # noqa: E402
from Plate.pelt import Swatches, oval, skin  # noqa: E402
from PortraitStudio import photograph  # noqa: E402

rng = Random(494)
part = Swatches()
part.material("Sable", 0.6, fill=0.02)
v, u = np.indices((512, 512)) / 512
noise = wrapped_noise(u, v, 494)

grain = noise(110, 3) + 0.6 * noise(40, 2) + 0.35 * noise(170, 6)
save_rgb(
    part,
    "AshColour",
    [c + s * grain for c, s in ((0.76, 0.14), (0.72, 0.13), (0.66, 0.12))],
)
relief_normal(part, "AshNormal", grain, 0.55)
part.material("AshWood", 0.58, texture="AshColour", normal="AshNormal", fill=0.02)
# Forged iron with the scale left on and rust in the low places.
pits = noise(16) + 0.7 * noise(60) + 0.5 * noise(140)
rust = np.clip(0.28 + 0.8 * noise(7) + 0.4 * noise(33), 0, 1)
save_rgb(
    part,
    "IronColour",
    [
        a * (1 - rust) + b * rust + 0.05 * pits
        for a, b in ((0.6, 0.56), (0.6, 0.4), (0.62, 0.3))
    ],
)
relief_normal(part, "IronNormal", pits, 0.4)
part.material(
    "Forged", 0.45, texture="IronColour", normal="IronNormal", metallic=0.8, fill=0.03
)
scratches = noise(4, 190) + 0.6 * noise(24)
save_rgb(part, "BrassColour", [0.82 + 0.09 * scratches + 0.06 * noise(9)] * 3)
relief_normal(part, "BrassNormal", scratches, 0.2)
part.material(
    "Brass", 0.34, texture="BrassColour", normal="BrassNormal", metallic=0.9, fill=0.03
)
hidegrain = noise(70) + 0.7 * noise(140)
save_rgb(part, "HideColour", [0.74 + 0.1 * noise(8) + 0.09 * hidegrain] * 3)
relief_normal(part, "HideNormal", hidegrain, 0.35)
part.material("Strap", 0.6, texture="HideColour", normal="HideNormal", fill=0.02)
# Heavy canvas, rubbed pale where it has been worn.
weave = np.sin(tau * 72 * u) * np.sin(tau * 72 * v)
worn = noise(6) + 0.7 * noise(17)
save_rgb(part, "CanvasColour", [0.72 + 0.11 * worn + 0.06 * weave] * 3)
relief_normal(part, "CanvasNormal", 0.3 * weave + 0.35 * noise(44), 0.6)
part.material("Canvas", 0.86, texture="CanvasColour", normal="CanvasNormal", fill=0.02)
facets = noise(12) + 0.8 * noise(40) + 0.4 * noise(120)
save_rgb(
    part,
    "OreColour",
    [c + s * facets for c, s in ((0.74, 0.17), (0.69, 0.15), (0.62, 0.14))],
)
relief_normal(part, "OreNormal", facets, 0.8)
part.material("Shale", 0.7, texture="OreColour", normal="OreNormal", fill=0.02)
part.material(
    "Copper", 0.3, texture="OreColour", normal="OreNormal", metallic=0.9, fill=0.04
)

ash = "b08a5c"
iron = "8f8d8c"
bright = "d0d0ce"
brass = "cf9f4c"
leather = "5a3d2a"
meshes: list[str] = []
portraits: list[str] = []


def sheet(point, across, along, thick, color, material, smooth=True):
    """A bent sheet with rounded edges. The point takes (u, v, height above the outside)."""
    rings = []
    for j in range(along + 1):
        k = j / along
        rings.append(
            [point(i / across, k, 0) for i in range(across + 1)]
            + [point(i / across, k, -thick) for i in range(across, -1, -1)]
        )
    cuts.loft(rings, material, 0, 40)
    dye(color)
    for face in cuts.parts[-1].data.polygons:
        face.use_smooth = smooth


def bar(rows, color, material, n=22, facets_=0):
    """A turned or forged length along Z through (z, width, depth). Facets flatten a forged one."""
    skin(
        [(0, 0, z, a, b) for z, a, b in rows],
        color,
        material,
        vertical=True,
        n=facets_ or n,
    )
    if facets_:
        for face in cuts.parts[-1].data.polygons:
            face.use_smooth = False


def rivet(point, size, color=brass, material="Brass"):
    x, y, z = point
    oval(x, y, z, size, size, size, color, material, n=9)


def view_of(name, view, roll):
    """Finish the shown model as the game does and photograph it."""
    finishes = {}
    for label, recipe in part.recipes.items():
        mat = bpy.data.materials.new("Studio" + label)
        mat.use_nodes = True
        nodes, link = mat.node_tree.nodes, mat.node_tree.links.new
        shader = nodes["Principled BSDF"]
        shader.inputs["Roughness"].default_value = recipe["roughness"]
        shader.inputs["Metallic"].default_value = recipe["metallic"]
        tint = nodes.new("ShaderNodeVertexColor")
        colour = tint.outputs["Color"]
        for kind in ("texture", "normal"):
            if not recipe[kind]:
                continue
            image = nodes.new("ShaderNodeTexImage")
            image.image = bpy.data.images.load(str(cuts.out / (recipe[kind] + ".png")))
            if kind == "normal":
                image.image.colorspace_settings.name = "Non-Color"
                bend = nodes.new("ShaderNodeNormalMap")
                link(image.outputs["Color"], bend.inputs["Color"])
                link(bend.outputs["Normal"], shader.inputs["Normal"])
            else:
                mix = nodes.new("ShaderNodeMix")
                mix.data_type = "RGBA"
                mix.blend_type = "MULTIPLY"
                mix.inputs[0].default_value = 1
                link(tint.outputs["Color"], mix.inputs[6])
                link(image.outputs["Color"], mix.inputs[7])
                colour = mix.outputs[2]
        link(colour, shader.inputs["Base Color"])
        finishes[label] = mat
    kept = []
    for shown in cuts.parts:
        kept.append(shown.data.materials[0])
        shown.data.materials[0] = finishes[kept[-1].name.split(".")[0]]
    corners = [
        shown.matrix_world @ vertex.co
        for shown in cuts.parts
        for vertex in shown.data.vertices
    ]
    photograph(corners, view, roll, cuts.out / f"Portrait{name}.png")
    for shown, mat in zip(cuts.parts, kept):
        shown.data.materials[0] = mat
    for extra in [o for o in bpy.data.objects if o.type in ("CAMERA", "LIGHT")]:
        bpy.data.objects.remove(extra)
    portraits.append("Portrait" + name)


def export(name):
    cuts.export(name, colors_type="LINEAR")
    meshes.append(name)


def turn(matrix, offset=(0, 0, 0)):
    for shown in cuts.parts:
        shown.data.transform(Matrix.Translation(Vector(offset) / 100) @ matrix)


# --- The scaling bar. The right hand is at the origin and the left at 46. The tip is at 138.
def scaling_bar():
    bar(
        [
            (-46, 1.5, 1.5),
            (-44, 1.72, 1.72),
            (-20, 1.66, 1.66),
            (0, 1.58, 1.58),
            (30, 1.62, 1.62),
            (60, 1.66, 1.66),
            (92, 1.7, 1.7),
        ],
        ash,
        "AshWood",
    )
    # An iron heel to strike with a hammer, spread by the blows.
    bar(
        [
            (-53, 1.7, 1.7),
            (-52.4, 2.15, 2.15),
            (-51, 2.2, 2.2),
            (-49.6, 1.95, 1.95),
            (-41, 1.92, 1.92),
            (-40.4, 1.8, 1.8),
        ],
        iron,
        "Forged",
        n=16,
    )
    # The socket, two straps nailed down the shaft, and the long flat tip.
    bar(
        [
            (77, 1.78, 1.78),
            (77.6, 2.05, 2.05),
            (79.4, 2.1, 2.1),
            (80, 1.92, 1.92),
            (94, 1.95, 1.95),
            (100, 1.6, 1.7),
            (106, 1.25, 1.45),
        ],
        iron,
        "Forged",
        n=20,
    )
    bar(
        [
            (104, 1.3, 1.5),
            (112, 1.12, 1.45),
            (122, 1.0, 1.6),
            (130, 0.72, 2.15),
            (135, 0.42, 2.6),
            (137.4, 0.16, 2.72),
            (138, 0.05, 2.6),
        ],
        lambda x, y, z: bright if z > 131 else ("a9a8a6" if z > 124 else iron),
        "Forged",
        facets_=8,
    )
    for side in (-1, 1):
        sheet(
            lambda a, b, h, s=side: (
                (1.98 + h - 0.12 * abs(2 * a - 1)) * s,
                (a - 0.5) * 1.7 * (1 - 0.35 * max(0, 0.15 - b) / 0.15) * s,
                56 + 23 * b,
            ),
            4,
            12,
            0.5,
            iron,
            "Forged",
        )
        for z in (59, 66, 73):
            rivet((1.98 * side, 0, z), 0.42, bright, "Forged")
    # Rawhide bound over both grips and shrunk tight, dark from the hands.
    for start, turns in ((-7, 9), (39, 9)):
        tube(
            [
                (
                    1.76 * cos(tau * k / 12),
                    1.76 * sin(tau * k / 12),
                    start + 1.62 * k / 12,
                )
                for k in range(12 * turns + 1)
            ],
            0.86,
            leather,
            "Strap",
            8,
        )
        for ring in (start - 0.7, start + 1.62 * turns + 0.7):
            bar(
                [(ring - 0.5, 1.7, 1.7), (ring, 2.3, 2.3), (ring + 0.5, 1.7, 1.7)],
                brass,
                "Brass",
                n=16,
            )
    # Somebody has cut a notch for every shift.
    for i in range(9):
        block(1.55, 0, 16 + 1.9 * i, 0.5, 2.2, 0.32, "3a2a1c", "Sable", bevel=0.05)


scaling_bar()
export("HeldBar")
scaling_bar()
view_of("ScalingBar", (1, -0.35, 0.1), -43)
# Leaning against a wall that stands behind it at -Y.
turn(Matrix.Rotation(-0.2, 4, "X"), (0, 0, 53.5 * cos(0.2)))
export("ScalingBar")


# --- The brigandine: canvas over iron plates, standing open at the neck.
def torso(angle, z, out=0.0):
    """A chest that narrows to the waist and flares at the hem. An angle of 0 is the front."""
    wide = float(np.interp(z, [0, 12, 22, 36, 48], [21.5, 18.6, 19.6, 22.2, 20.6]))
    deep = float(np.interp(z, [0, 12, 22, 36, 48], [15.5, 13.2, 14.2, 15.6, 13.6]))
    course = 0.55 * (1 - (z / 4.6) % 1)
    return (
        (deep + course + out) * cos(angle),
        (wide + course + out) * sin(angle),
        z,
    )


cloth = "566470"
trim = "3c2b20"


def brigandine():
    # A single wrap up to the armpits, with the right edge lapped over the left.
    def wrap(a, b, h):
        angle = -0.13 + (tau + 0.26) * a
        return torso(
            angle, 31 * b, h + (0.9 if a > 0.98 else 0.9 * max(0, a - 0.9) * 10)
        )

    sheet(wrap, 96, 54, 0.9, cloth, "Canvas")
    # The chest and back plates narrow between the arms and dip at the neck.
    for middle, dip, top in ((0.0, 7.5, 47.0), (pi, 2.0, 50.0)):

        def yoke(a, b, h, m=middle, d=dip, t=top):
            s = 2 * a - 1
            reach = 1.12 - 0.36 * min(1, b * 1.7) + 0.06 * b
            height = 31 + (t - d * max(0, 1 - (s / 0.52) ** 2) ** 0.8 - 31) * b
            return torso(m + s * reach, height, h)

        sheet(yoke, 44, 30, 0.9, cloth, "Canvas")
        for s in (-1, 1):
            tube(
                [yoke((s + 1) / 2, k / 16, 0.1) for k in range(17)],
                0.75,
                trim,
                "Strap",
                8,
            )
        tube([yoke(k / 30, 1, 0) for k in range(31)], 0.8, trim, "Strap", 8)
        for row in range(4):
            for k in range(11):
                across = 0.04 + 0.092 * k
                rivet(yoke(across, 0.12 + 0.22 * row, 0.35), 0.62)
    # Rows of rivets, one line for each course of plates.
    for row in range(7):
        z = 2.6 + 4.6 * row
        if z > 30:
            continue
        for k in range(40):
            rivet(torso(-0.05 + tau * k / 40, z, 0.35), 0.62)
    for z in (0.3, 30.8):
        tube([torso(tau * k / 60, z, 0.1) for k in range(61)], 0.72, trim, "Strap", 8)
    # Canvas torn off the flank, with the plates still riveted underneath.
    for angle, z in ((0.82, 21.4), (0.98, 16.8), (0.72, 16.9), (-1.15, 8.0)):
        sheet(
            lambda a, b, h, m=angle, low=z: torso(
                m + 0.13 * (a - 0.5) * 2, low + 4.3 * b, 0.55 + h
            ),
            6,
            4,
            0.5,
            "a5a3a0",
            "Forged",
        )
        for s in (-1, 1):
            rivet(torso(angle + 0.09 * s, z + 3.5, 0.8), 0.6)
    # Three buckled straps across the opening.
    for z in (6.5, 15.5, 24.5):
        sheet(
            lambda a, b, h, low=z: torso(-0.32 + 0.62 * a, low - 1.5 + 3 * b, 1.7 + h),
            12,
            2,
            0.55,
            leather,
            "Strap",
        )
        corners = [
            (-0.12, -2.2),
            (0.05, -2.2),
            (0.05, 2.2),
            (-0.12, 2.2),
            (-0.12, -2.2),
        ]
        tube(
            [torso(a, z + d, 2.3) for a, d in corners + corners[1:2]],
            0.42,
            brass,
            "Brass",
            8,
        )
        tube([torso(-0.12, z, 2.6), torso(0.07, z, 2.8)], 0.32, brass, "Brass", 8)
        rivet(torso(-0.27, z, 2.0), 0.6)
        rivet(torso(0.26, z, 2.0), 0.6)
    # Padded straps over the shoulders.
    for side in (-1, 1):

        def strap(a, b, h, s=side):
            t = pi * b
            return (
                (10.2 + h) * cos(t) + 0.2,
                s * (13.6 + 5.4 * (a - 0.5) * 2 - 1.2 * sin(t)),
                43.5 + (12 + h) * sin(t) ** 0.8 - 1.2 * abs(2 * a - 1) ** 2,
            )

        sheet(strap, 12, 26, 1.5, leather, "Strap")
        for edge in (0.12, 0.88):
            tube(
                [strap(edge, k / 26, 0.1) for k in range(27)],
                0.3,
                "b9a077",
                "Canvas",
                6,
            )
        for b in (0.05, 0.95):
            for a in (0.25, 0.75):
                rivet(strap(a, b, 0.3), 0.8)
    # What is left of the arming jacket shows inside the neck.
    sheet(
        lambda a, b, h: torso(tau * a, 34 + 8 * b, -2.4 + h),
        60,
        6,
        0.6,
        "8b7a5c",
        "Canvas",
    )


brigandine()
view_of("Brigandine", (1, -0.42, 0.28), -3)
export("Brigandine")


# --- Drill steels in an open leather roll.
sheet(
    lambda a, b, h: (
        -17 + 34 * b,
        -15 + 30 * a,
        1.1 + h + 0.5 * sin(6 * pi * a) ** 2 + 2.6 * max(0, abs(2 * a - 1) - 0.8) * 5,
    ),
    40,
    12,
    0.7,
    "6b4a33",
    "Strap",
)
for i in range(5):
    y = -10 + 5 * i
    length = 17 + 2.6 * i
    lie = Matrix.Rotation(pi / 2, 4, "Y")
    before = len(cuts.parts)
    bar(
        [
            (-19, 1.0, 1.0),
            (-18.6, 1.45, 1.45),
            (-17.4, 1.5, 1.5),
            (-16.6, 1.15, 1.15),
            (length - 5, 1.1, 1.1),
        ],
        iron,
        "Forged",
        facets_=8,
    )
    bar(
        [
            (length - 5.5, 1.1, 1.1),
            (length - 2, 0.8, 1.7),
            (length - 0.2, 0.25, 2.0),
            (length, 0.06, 1.9),
        ],
        bright,
        "Forged",
        facets_=8,
    )
    for steel in cuts.parts[before:]:
        steel.data.transform(Matrix.Translation(Vector((0, -y, 2.7)) / 100) @ lie)
for x in (-10, 8):
    sheet(
        lambda a, b, h, at=x: (
            at - 1.3 + 2.6 * b,
            -14.6 + 29.2 * a,
            4.0 + h + 0.35 * abs(sin(6.2 * pi * a)) - 2.4 * abs(2 * a - 1) ** 9,
        ),
        48,
        2,
        0.4,
        leather,
        "Strap",
    )
view_of("DrillSteels", (0.75, -0.8, 1), -14)
export("DrillSteels")

# --- A miner's lamp: a covered brass bowl with a spout for the wick and a hook to hang it by.
skin(
    [
        (0, 0, 0, 5.2, 5.2),
        (0, 0, 0.7, 6.3, 6.3),
        (0, 0, 1.6, 5.6, 5.6),
        (0, 0, 3, 7.0, 7.0),
        (0, 0, 5.4, 8.0, 8.0),
        (0, 0, 7.6, 7.7, 7.7),
        (0, 0, 9.2, 6.4, 6.4),
        (0, 0, 9.7, 6.7, 6.7),
        (0, 0, 10.4, 6.5, 6.5),
        (0, 0, 11.6, 4.4, 4.4),
        (0, 0, 12.3, 1.6, 1.6),
        (0, 0, 13.6, 1.3, 1.3),
        (0, 0, 14.4, 1.9, 1.9),
        (0, 0, 15.4, 1.2, 1.2),
        (0, 0, 15.7, 0.2, 0.2),
    ],
    lambda x, y, z: "8d6a35" if z < 1 or 9 < z < 9.8 else brass,
    "Brass",
    vertical=True,
    n=40,
)
tube(
    [(6, 0, 5), (9.5, 0, 6.4), (12.6, 0, 9), (14.4, 0, 11.4)],
    [2.6, 2.1, 1.6, 1.35],
    brass,
    "Brass",
    18,
)
tube(
    [(14, 0, 11), (14.9, 0, 12.4), (15.1, 0.2, 13.4)],
    [0.9, 0.8, 0.3],
    "201a16",
    "Sable",
)
skin(
    [
        (-9.2, 0, 9.2, 0.5, 1.5),
        (-7.6, 0, 9.2, 0.7, 1.7),
        (-6.2, 0, 9.4, 0.6, 1.5),
    ],
    brass,
    "Brass",
)
tube(
    [(-8.6, 0, 8.4), (-10.4, 0, 12), (-10.6, 0, 18), (-8.4, 0, 22.6), (-3, 0, 24.6)],
    [0.85, 0.75, 0.7, 0.7, 0.7],
    iron,
    "Forged",
    12,
)
tube(
    [(-3 + 3.4 * sin(k * 0.42), 0, 28 - 3.4 * cos(k * 0.42)) for k in range(11)],
    [0.7] * 8 + [0.6, 0.45, 0.2],
    iron,
    "Forged",
    12,
)
for k in range(8):
    rivet((6.7 * cos(tau * k / 8), 6.7 * sin(tau * k / 8), 9.9), 0.45, "e2bd70")
for k in range(3):
    # Koll's pick mark, stamped on the shoulder.
    block(7.9, -1.4 + 1.4 * k, 6.2, 0.5, 0.35, 2.2 - 0.5 * k, "5f451f", "Sable", 0.05)
view_of("BrassLamp", (0.35, -1, 0.35), 0)
export("BrassLamp")

# --- Ore from the vein: split shale with native copper grown through it.
for _ in range(26):
    # Shale breaks into leaves, so the lump is a stack of leaning slabs.
    angle = rng.uniform(0, tau)
    away = rng.uniform(0, 6.5)
    rock(
        rng,
        away * cos(angle),
        away * sin(angle),
        rng.uniform(3.2, 9.6) - 0.35 * away,
        rng.uniform(3.4, 7.2),
        rng.uniform(0.3, 0.55),
        rng.choice(("6d6663", "5a5452", "7b736d", "665f66")),
        "Shale",
    )
for k in range(120):
    # The vein comes up one face, over the top and down the back.
    t = rng.uniform(0.02, 0.98)
    lean = pi * (t - 0.5)
    angle = 0.55 + 0.22 * sin(7 * t) + rng.gauss(0, 0.09)
    out = 10.6 * sin(lean) + rng.uniform(-0.4, 0.4)
    rock(
        rng,
        out * cos(angle) - 1.5 * sin(angle),
        out * sin(angle) + 1.5 * cos(angle),
        5.2 + 6.4 * cos(lean) + rng.uniform(-0.7, 0.5),
        rng.uniform(0.5, 1.5),
        rng.uniform(0.6, 1.3),
        rng.choice(("d08a5a", "c4774a", "e0a06a", "d08a5a", "7fa08c")),
        "Copper",
    )
view_of("OreSample", (1, -0.75, 0.6), 0)
export("OreSample")

(cuts.out / "materials.json").write_text(
    json.dumps(
        dict(
            folder="Mine/Gear",
            meshes=meshes,
            slots=part.recipes,
            portraits=portraits,
        )
    )
)
