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

    v_samples = samples(40)
    coords = [(u, v) for u in samples(80) for v in v_samples]
    verts = [surface(u, v) for u, v in coords]
    stride = len(v_samples)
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

    # Keep the original 61 warp lengths per end. Some short ends disappear
    # into the binding, opening uneven gaps between the tied groups.
    state = cut.rng.getstate()
    ties = random.Random(288)
    for side in (-1, 1):
        sweep = 0.0
        for j in range(61):
            length = rng.uniform(3, 8) - 0.55
            if ties.random() < 0.24:
                continue
            if ties.random() < 0.45:
                sweep = ties.uniform(-0.38, 0.38)
            slope = sweep + ties.uniform(-0.13, 0.13)
            v = (j + ties.uniform(0.35, 0.65)) / 61
            x, y, _ = surface(0 if side == -1 else 1, v)
            width = ties.uniform(0.48, 0.88)
            rings = [
                (-0.6, 1.05, 0.40),
                (0.55, 0.64, 0.38),
                (1.03, 1.0, 0.58),
                (1.53, 0.56, 0.31),
                (length - 0.45, 0.87, 0.27),
                (length, 0.52, 0.14),
            ]
            points = []
            quads = []
            for i, (distance, radius, height) in enumerate(rings):
                bend = slope * distance * (0.55 + 0.45 * distance / length)
                for k in range(6):
                    angle = math.tau * k / 6
                    points.append(
                        (
                            x + side * distance,
                            y + bend + width * radius * math.cos(angle),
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
            # Pick up rust and blue from the field with occasional gold ends.
            dye = ties.choice((0.25, 0.25, 0.25, 0.1875, 0.1875, 0.125))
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
                        dye + s / 5,
                        0.25 + t / 1.22,
                    )
    cut.restore_uv_stream(state, 122)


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
    # DeferredDecal maps local Z to U. Transpose both wall masks on export.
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
        np.stack((ash, ash * 0.90, ash * 0.84, 0.88 * carbon), axis=-1).swapaxes(0, 1),
    )

    # Start at the foot of the projection. Water spreads along
    # bedding joints before spilling down a few uneven paths between stones.
    wash = noise(21, 4) + 0.57 * noise(71, 8) + 0.37 * noise(150, 12)
    joints = wrapped_noise(u, v, 292)
    x = u + 0.016 * joints(7, 9) + 0.004 * joints(31, 24)
    height = v + 0.021 * joints(8, 5) + 0.006 * joints(28, 19)
    spread = np.clip(1 - 2.3 * height, 0, 1)

    def run(centre, width, head):
        distance = abs(x - centre) / (width + 0.09 * spread)
        return np.clip(1.3 - distance, 0, 1) * np.clip((head - height) * 9, 0, 1)

    def bed(centre, level, length, depth):
        return np.clip(
            1.4 - np.hypot((u - centre) / length, (height - level) / depth), 0, 1
        )

    flow = np.maximum.reduce(
        [
            run(0.23, 0.026, 0.54),
            run(0.39, 0.086, 0.91),
            run(0.49, 0.017, 0.71),
            run(0.68, 0.051, 0.68),
            run(0.76, 0.012, 0.43),
            0.6 * bed(0.45, 0.68, 0.108, 0.022),
            0.7 * bed(0.635, 0.45, 0.132, 0.031),
            bed(0.43, 0.17, 0.33, 0.135),
            bed(0.74, 0.23, 0.14, 0.072),
        ]
    )
    edge = np.clip(np.minimum.reduce([u, 1 - u, v, 1 - v]) * 11 - 0.15, 0, 1)
    wet = np.clip(0.84 * flow + 0.24 * wash + grain, 0, 0.86) * edge * np.sqrt(flow)
    stone = 0.033 - 0.021 * wet + 0.004 * grain
    seep = np.stack((stone * 0.82, stone, stone * 0.96, wet), axis=-1)
    save(out, "Seep", seep.swapaxes(0, 1))


deposits()
