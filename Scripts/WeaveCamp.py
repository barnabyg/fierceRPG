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
    # Turn the hem towards the aisle. Each strap pulls the lap tight and
    # gathers the shoulders of the blanket either side of its buckle.
    count = 48
    angles = [math.tau * i / count for i in range(count)]
    straps = (-27.5, 30.5)
    profile: list[tuple[float, float]] = [(-44, 16.1)]
    for centre in straps:
        profile.extend(
            (centre + dx, radius)
            for dx, radius in (
                (-10, 16.8),
                (-6, 16),
                (-4, 14.1),
                (-3.2, 12.5),
                (0, 12.5),
                (3.2, 12.5),
                (4, 14.1),
                (6, 16),
                (10, 16.8),
            )
        )
        if centre < 0:
            profile.extend([(-9, 16.4), (2, 17), (12, 16.5)])
    profile.append((44, 16.3))

    lap = {0: 1.5, 1: 1, 2: 0.5, count - 1: -0.9}

    def blanket(x, radius, i):
        t = angles[i]
        loose = (radius - 12.5) / 4.5
        fold = 0.48 * math.sin(5 * t + x * 0.13) + 0.32 * math.cos(3 * t - x * 0.09)
        radius += loose * (fold + lap.get(i, 0))
        t += loose * (0.09 * math.sin(x / 10) - 0.06)
        # Flatten along the top of the 8 cm stretcher centred at 19 cm.
        return x, radius * math.cos(t), max(23, 37.8 + radius * math.sin(t))

    def end(side):
        # A continuous spiral valley separates three turns. Recess the core
        # and soften the outer rim where the folds meet the wrapper.
        rings = []
        for step in range(1, 25):
            ring = []
            r = step * 0.6
            for t in angles:
                valley = (0.5 + 0.5 * math.cos(math.tau * r / 5 - t)) ** 2
                depth = 48.7 - 2.5 * valley - 2 * math.exp(-r / 3)
                y = r * math.cos(t)
                z = 37.8 + r * math.sin(t) * 0.94
                ring.append((side * depth, y, z))
            rings.append(ring)
        return rings

    body = [[blanket(x, r, i) for i in range(count)] for x, r in profile]
    left = end(-1)
    cut.loft(left + body + end(1)[::-1], "Wool")
    mesh = cut.parts[-1].data
    for face in mesh.polygons:
        face.use_smooth = True
        on_wrapper = all(
            len(left) <= v // count < len(left) + len(body) for v in face.vertices
        )
        seam = any(i % count == count - 1 for i in face.vertices)
        for idx in face.loop_indices:
            vert = mesh.loops[idx].vertex_index
            x, y, z = mesh.vertices[vert].co
            v = vert % count
            uv = (
                (x + 0.5, 1 if seam and v == 0 else v / count)
                if on_wrapper
                else (0.5 + y, z)
            )
            mesh.uv_layers.active.data[idx].uv = uv
    for x in straps:
        cut.loft(
            [
                [(x + dx, r * math.cos(t), 37.8 + r * math.sin(t)) for t in angles]
                for dx, r in [(-3.4, 12.7), (-3, 13.4), (3, 13.4), (3.4, 12.7)]
            ],
            "Iron",
        )
        for side in (-1, 1):
            cut.box(x + side * 3.35, 13.8, 37.8, 1, 1.8, 7.8, "Bronze", 0.3)
            cut.box(x, 13.8, 37.8 + side * 3.45, 6.9, 1.8, 1, "Bronze", 0.3)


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
