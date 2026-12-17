"""Runa's floor runner, travel blanket and local traces of fire and water."""

import math
from pathlib import Path
import random
import sys
from types import SimpleNamespace

import bpy
import numpy as np

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
# Blender needs the path setup above until these are installed modules.
import VaultCuts as cut  # noqa: E402
from Humans.textures import save, save_rgb, wrapped_noise  # noqa: E402

cut.out = Path(sys.argv[-1])
out = SimpleNamespace(output=cut.out)
cut.materials["Wool"] = bpy.data.materials.new("Wool")
rng = random.Random(124)


def weave():
    v, u = np.mgrid[:512, :1024] / np.array([512, 1024])[:, None, None]
    noise = wrapped_noise(u, v, 124)
    # Offset by whole stitches. The large stepped medallions sit between narrow borders.
    x = np.floor(240 * u + noise(15) * 0.4)
    y = np.floor(120 * v + noise(15) * 0.4)
    edge = np.minimum(np.minimum(x, 239 - x), np.minimum(y, 119 - y))
    diamond = abs(x // 3 % 20 - 9.5) + abs(y // 3 % 20 - 9.5)
    dye = np.select(
        [
            edge < 2,
            edge == 3,
            edge < 6,
            edge < 12,
            edge < 14,
            edge < 16,
            diamond < 3,
            diamond == 4,
            diamond < 7,
            diamond == 8,
        ],
        [0, 2, 1, np.where((x // 3 + y // 3) % 2, 2, 3), 1, 2, 2, 3, 1, 2],
        0,
    )
    colors = np.array(
        [
            (0.35, 0.057, 0.029),
            (0.036, 0.080, 0.092),
            (0.60, 0.36, 0.165),
            (0.24, 0.178, 0.081),
        ]
    )
    thread = 0.12 * np.sin(2 * math.pi * (u * 241 + v * 78)) + 0.09 * np.sin(
        2 * math.pi * v * 171
    )
    fade = 0.92 + thread + 0.11 * noise(17) + 0.10 * noise(540) + 0.05 * noise(41, 230)
    rgb = colors[dye] * fade[:, :, None]
    save_rgb(out, "WoolDye", rgb.transpose(2, 0, 1), data=False)
    save_rgb(
        out,
        "WoolFold",
        (
            0.5 + 0.13 * np.cos(2 * math.pi * (u * 241 + v * 78)),
            0.5 + 0.13 * np.cos(2 * math.pi * v * 171),
            np.ones_like(u),
        ),
    )


def runner():
    # Sample the turned edge more closely than the field, keeping the weave
    # anchored to the same 244 × 122 cm rectangle.
    def samples(n):
        return [0, 0.34 / n, *(i / n for i in range(1, n)), 1 - 0.34 / n, 1]

    def surface(u, v):
        x = 244 * u - 90 + 1.1 * math.cos(13 * v + u)
        y = 122 * v - 77 + 1.4 * math.sin(11 * u + v)
        edge = min(u, 1 - u, v / 2, (1 - v) / 2) * 244
        z = 1.12 + 0.68 * math.exp(-(((edge - 1.1) / 1.12) ** 2))
        # A push in from the aisle buckles the free edge between the feet.
        # Let a second, skewed crease die out towards the fire end.
        for centre, skew, width, height in ((-27, 52, 5, 2.75), (105, -74, 7, 2.3)):
            t = (x - centre - skew * (1 - v)) / width
            crest = math.exp(-(t**2)) + 0.42 * math.exp(-((t - 2.4) ** 2))
            lift = height * crest * v**8
            z += lift
            y -= 0.82 * lift
        return x, y, z

    coords = [(u, v) for u in samples(80) for v in samples(40)]
    verts = [surface(u, v) for u, v in coords]
    stride = len(samples(40))
    faces = [
        (a, a + 1, a + stride + 1, a + stride)
        for a in range(len(verts) - stride)
        if a % stride < stride - 1
    ]
    mesh = bpy.data.meshes.new("Runner")
    mesh.from_pydata([(x / 100, -y / 100, z / 100) for x, y, z in verts], [], faces)
    uv = mesh.uv_layers.new()
    for loop in mesh.loops:
        uv.data[loop.index].uv = coords[loop.vertex_index]
    mesh.materials.append(cut.materials["Wool"])
    cloth = bpy.data.objects.new("Runner", mesh)
    bpy.context.collection.objects.link(cloth)
    hem = cloth.modifiers.new("Hem", "SOLIDIFY")
    hem.thickness = 0.011
    bpy.context.view_layer.objects.active = cloth
    bpy.ops.object.modifier_apply(modifier=hem.name)
    # Bind the rim with the checked border yarn. Map by depth along the
    # return so even a folded section stays in the same band of dye.
    mesh = cloth.data
    for face in mesh.polygons:
        # Only the rim spans both layers of the solidified mesh.
        if min(face.vertices) >= len(verts) or max(face.vertices) < len(verts):
            face.use_smooth = True
            continue
        axis = 1 if abs(face.normal.x) > 0.7 else 0
        for idx in face.loop_indices:
            vert = mesh.loops[idx].vertex_index
            pos = mesh.vertices[vert].co
            mesh.uv_layers.active.data[idx].uv = (
                pos[axis] / 2.44,
                (8 if vert < len(verts) else 10) / 120,
            )
    cut.parts.append(cloth)

    # Pair adjacent warp ends into one tied bundle. A short neck just past
    # the knot opens into a flattened brush which trails over the stone.
    state = cut.rng.getstate()
    for side in (-1, 1):
        lengths = [rng.uniform(3, 8) for _ in range(61)]
        for j in range(30):
            x, y, _ = surface(0 if side == -1 else 1, (j + 0.5) / 30)
            length = 3.6 + 0.5 * lengths[2 * j]
            sweep = 1.6 * math.sin(0.7 * j + side) + 0.32 * (lengths[2 * j + 1] - 5)
            rings = [
                (-0.6, 1.8, 0.48),
                (1.0, 0.92, 0.54),
                (1.9, 1.36, 0.89),
                (2.8, 0.78, 0.42),
                (length - 0.65, 1.23, 0.36),
                (length, 0.86, 0.18),
            ]
            points = []
            quads = []
            for i, (distance, radius, height) in enumerate(rings):
                bend = sweep * (distance / length) ** 2
                for k in range(6):
                    angle = math.tau * k / 6
                    points.append(
                        (
                            x + side * distance,
                            y + bend + radius * math.cos(angle),
                            height * (1 + math.sin(angle)) + 0.04,
                        )
                    )
                    if i:
                        a = 6 * i + k
                        b = 6 * i + (k + 1) % 6
                        quads.append((a - 6, b - 6, b, a))
            cut.solid(
                points,
                [list(range(6)), *quads, list(range(len(points) - 6, len(points)))],
                "Wool",
                0,
            )
            # Use the gold centre of a medallion for pale warp. Keep
            # each projected face's axes, including those on the end caps.
            mesh = cut.parts[-1].data
            for face in mesh.polygons:
                face.use_smooth = True
                axis = max(range(3), key=lambda n: abs(face.normal[n]))
                for idx in face.loop_indices:
                    pos = mesh.vertices[mesh.loops[idx].vertex_index].co
                    s, t = [
                        p - origin
                        for n, (p, origin) in enumerate(
                            zip(pos, (x / 100, -y / 100, 0))
                        )
                        if n != axis
                    ]
                    mesh.uv_layers.active.data[idx].uv = (
                        0.125 + s / 4,
                        0.25 + t / 1.22,
                    )
    cut.restore_uv_stream(state, 122)


def roll():
    # Let the blanket bulge either side of its two straps on the lower crossbar.
    profile = [
        (-49, 12),
        (-47, 15),
        (-41, 16),
        (-33, 15),
        (-30, 13.5),
        (-25, 13.5),
        (-21, 15),
        (0, 16),
        (25, 15),
        (28, 13.5),
        (33, 13.5),
        (37, 15),
        (45, 16),
        (48, 14),
        (49, 11),
    ]

    def lathe(rings, material):
        verts = []
        for x, r in rings:
            for i in range(32):
                t = math.tau * i / 32
                bulge = 0.35 * math.sin(5 * t + x * 0.1) if material == "Wool" else 0
                verts.append(
                    (x, (r + bulge) * math.cos(t), 37.8 + (r + bulge) * math.sin(t))
                )
        faces = [list(range(32)), list(range(len(verts) - 32, len(verts)))]
        for a in range(len(verts) - 32):
            b = a + 1 if a % 32 != 31 else a - 31
            faces.append([a, b, b + 32, a + 32])
        cut.solid(verts, faces, material, 0)

    lathe(profile, "Wool")
    mesh = cut.parts[-1].data
    for face in mesh.polygons:
        if abs(face.normal.x) > 0.999:
            continue
        face.use_smooth = True
        seam = any(i % 32 == 31 for i in face.vertices)
        for idx in face.loop_indices:
            vert = mesh.loops[idx].vertex_index
            x = mesh.vertices[vert].co.x
            mesh.uv_layers.active.data[idx].uv = (
                x + 0.5,
                1 if seam and vert % 32 == 0 else (vert % 32) / 32,
            )
    for x in (-27.5, 30.5):
        lathe(
            [(x - 2.75, 13.9), (x - 2.4, 14.45), (x + 2.4, 14.45), (x + 2.75, 13.9)],
            "Iron",
        )
        for side in (-1, 1):
            cut.box(x + side * 2.8, 14.5, 38, 0.65, 1, 6, "Bronze", 0.2)
            cut.box(x, 14.5, 38 + side * 2.7, 6, 0.9, 0.65, "Bronze", 0.2)


weave()
runner()
roll()
# Blender joins layers by name. Keep both the BMesh cuts and runner on UV0.
for piece in cut.parts:
    piece.data.uv_layers.active.name = "UVMap"
cut.export("TravellersKit")


def deposits():
    v, u = np.mgrid[:512, :512] / 512
    noise = wrapped_noise(u, v, 122)
    grain = 0.07 * noise(13) + 0.04 * noise(45) + 0.04 * noise(152)
    radius = np.hypot(2 * u - 1, 2 * v - 1)
    falloff = np.clip((1 - radius) * 5, 0, 1)
    carbon = np.clip(1.55 - 1.75 * radius + grain * 1.7, 0, 1) * falloff
    ash = 0.009 + grain * 0.04
    save(out, "Soot", np.stack((ash, ash * 0.90, ash * 0.84, 0.88 * carbon), axis=-1))

    # A broad wet patch with narrow mineral trails down the stone.
    wash = noise(21, 4) + 0.57 * noise(71, 8) + 0.37 * noise(150, 12)
    wet = np.clip(0.76 - radius * 0.76 + wash * 0.24 + grain, 0, 1) * falloff
    chalk = 0.035 + 0.28 * np.clip((wash - 1.55) * 0.62 + grain, 0, 1)
    save(out, "Seep", np.stack((chalk * 0.86, chalk, chalk * 0.94, wet * 0.8), axis=-1))


deposits()
