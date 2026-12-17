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
    # Lay the runner beneath the trestle, leaving the aisle inlay exposed.
    def surface(i, j):
        u, v = i / 80, j / 40
        x = 244 * u - 90 + 1.1 * math.cos(13 * v + u)
        y = 122 * v - 77 + 1.4 * math.sin(11 * u + v)
        z = 1.3 + 0.28 * math.sin(40 * u + 6 * v) + 0.17 * math.sin(32 * v)
        z += 1.6 * math.exp(-(((u - 0.9) * 48 + v * 4) ** 2)) * v**2
        return x, y, z

    verts = [surface(i, j) for i in range(81) for j in range(41)]
    faces = [(a, a + 1, a + 42, a + 41) for a in range(80 * 41) if a % 41 < 40]
    mesh = bpy.data.meshes.new("Runner")
    mesh.from_pydata([(x / 100, -y / 100, z / 100) for x, y, z in verts], [], faces)
    uv = mesh.uv_layers.new()
    for loop in mesh.loops:
        i, j = divmod(loop.vertex_index, 41)
        uv.data[loop.index].uv = (i / 80, j / 40)
    mesh.materials.append(cut.materials["Wool"])
    cloth = bpy.data.objects.new("Runner", mesh)
    bpy.context.collection.objects.link(cloth)
    hem = cloth.modifiers.new("Hem", "SOLIDIFY")
    hem.thickness = 0.014
    bpy.context.view_layer.objects.active = cloth
    bpy.ops.object.modifier_apply(modifier=hem.name)
    # Unwrap the new vertical hem faces along their edge to avoid collapsed tangents.
    mesh = cloth.data
    for face in mesh.polygons:
        if abs(face.normal.z) < 0.6:
            axis = 1 if abs(face.normal.x) > 0.7 else 0
            for idx in face.loop_indices:
                pos = mesh.vertices[mesh.loops[idx].vertex_index].co
                mesh.uv_layers.active.data[idx].uv = (pos[axis], pos.z)
    cut.parts.append(cloth)
    for side in (-1, 1):
        for j in range(61):
            x, y, z = surface(0 if side == -1 else 80, (j + 0.5) * 40 / 61)
            length = rng.uniform(3, 8)
            cut.box(
                x + side * length * 0.45,
                y,
                z * 0.48,
                length,
                1.18,
                z * 0.8,
                "Wool",
                0.22,
            )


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
    # The hearth also projects onto the flue wall. Let the smoke spread
    # above the mouth, leaving broken skirts around the floor stones.
    draft = wrapped_noise(u, v, 291)
    height = 2 * v - 1
    drift = 2 * u - 1 + 0.12 * height + 0.065 * draft(5, 4)
    width = 0.8 + 0.24 * height
    plume = np.hypot(drift / width, (height - 0.13) * 0.94)
    wisps = draft(15, 6) * 0.15 + draft(38, 13) * 0.07
    density = 1.61 - 1.37 * plume + wisps + grain * 1.25
    edge = np.clip((0.99 - radius) * 5, 0, 1)
    carbon = np.clip(density, 0, 1) * edge * np.minimum(0.86 + grain, 0.92)
    ash = 0.009 + grain * 0.04
    save(
        out,
        "Soot",
        np.stack((ash, ash * 0.90, ash * 0.84, 0.88 * carbon), axis=-1),
    )

    # A broad wet patch with narrow mineral trails down the stone.
    wash = noise(21, 4) + 0.57 * noise(71, 8) + 0.37 * noise(150, 12)
    wet = np.clip(0.76 - radius * 0.76 + wash * 0.24 + grain, 0, 1) * falloff
    chalk = 0.035 + 0.28 * np.clip((wash - 1.55) * 0.62 + grain, 0, 1)
    save(out, "Seep", np.stack((chalk * 0.86, chalk, chalk * 0.94, wet * 0.8), axis=-1))


deposits()
