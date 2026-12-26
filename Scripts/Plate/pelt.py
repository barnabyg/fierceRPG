"""Fur, hide and lofted limbs shared by the furred creatures. Set cuts.out before importing this."""

from math import cos, sin, tau
from random import Random

import bpy
import numpy as np
from Humans.textures import wrapped_noise, save_rgb
import VaultCuts as cuts

rng_hair = Random(183)


class Swatches:
    output = cuts.out
    recipes: dict = {}

    def material(
        self, label, roughness, metallic=0, texture=None, normal=None, fill=0.025
    ):
        cuts.materials[label] = bpy.data.materials.new(label)
        self.recipes[label] = dict(
            roughness=roughness,
            metallic=metallic,
            texture=texture,
            normal=normal,
            fill=fill,
            masked=False,
        )
        return label


def brindle(part):
    """One 46 cm repeat. Cool charcoal roots break through a coppery undercoat."""
    size = 512
    v, u = np.indices((size, size)) / size
    noise = wrapped_noise(u, v, 419)
    lock = noise(25, 112)
    fibres = noise(82, 480)
    nap = 0.6 * lock + 0.45 * fibres + 0.28 * noise(134, 240)
    stripe = np.sin(
        tau * (4 * u + 1.7 * np.sin(tau * v) / tau + 0.075 * noise(6, 7)) + 0.4 * nap
    )
    bands = np.clip(0.72 * stripe + 0.65 + 0.25 * noise(7, 5), 0, 1)
    hairs = 0.105 * nap + 0.07 * noise(32)
    save_rgb(
        part,
        "Brindle",
        [
            0.62 + 0.28 * bands + hairs,
            0.62 + 0.23 * bands + hairs,
            0.62 + 0.18 * bands + hairs,
        ],
    )
    relief = 0.19 * lock + 0.08 * fibres + 0.055 * bands
    x = np.roll(relief, 1, 1) - np.roll(relief, -1, 1)
    y = np.roll(relief, -1, 0) - np.roll(relief, 1, 0)
    k = 0.5 / np.sqrt(1 + x * x + y * y)
    save_rgb(part, "GuardHairNormal", [0.5 + x * k, 0.5 + y * k, 0.5 + k])
    part.material("Pelt", 0.83, texture="Brindle", normal="GuardHairNormal", fill=0.053)


def skin(rows, color="aa7857", material="Pelt", vertical=False, n=20):
    """Loft closed sections. One longitudinal UV island keeps hairs aligned around curves."""
    points = []
    faces = [list(range(n))]
    distance = [0.0]
    for i, (x, y, z, a, b) in enumerate(rows):
        if i:
            px, py, pz = rows[i - 1][:3]
            distance.append(
                distance[-1] + ((x - px) ** 2 + (y - py) ** 2 + (z - pz) ** 2) ** 0.5
            )
        for j in range(n):
            c, s = cos(tau * j / n), sin(tau * j / n)
            points.append(
                (x + a * c, y + b * s, z) if vertical else (x, y + a * c, z + b * s)
            )
    for start in range(0, len(points) - n, n):
        for j in range(n):
            p = start + j
            q = start + (j + 1) % n
            faces.append([p, q, q + n, p + n])
    faces.append(list(range(len(points) - n, len(points))))
    cuts.solid(points, faces, material, 0, 18)
    mesh = cuts.parts[-1].data
    tint = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
    for i, point in enumerate(points):
        shade = color(*point) if callable(color) else color
        tint.data[i].color_srgb = tuple(k / 255 for k in bytes.fromhex(shade)) + (1,)
    offset = rng_hair.random()
    circumference = tau * max(0.5 * (a + b) for x, y, z, a, b in rows)
    for face in mesh.polygons:
        if len({i // n for i in face.vertices}) == 1:
            continue
        face.use_smooth = True
        if material != "Pelt":
            continue
        seam = any(i % n == n - 1 for i in face.vertices)
        for loop, i in zip(face.loop_indices, face.vertices, strict=True):
            j = i % n or (n if seam else 0)
            mesh.uv_layers.active.data[loop].uv = (
                offset + distance[i // n] / 46,
                j / n * circumference / 46,
            )


def oval(x, y, z, w, d, h, color, material="Pelt", n=14):
    skin(
        [
            (
                x + w * cos(i * tau / 16),
                y,
                z,
                d * sin(i * tau / 16),
                h * sin(i * tau / 16),
            )
            for i in range(1, 8)
        ],
        color,
        material,
        n=n,
    )


def lock(x, y, z, length, spread, lift, r, color):
    """Tapered guard locks split the long silhouette at the mane, cheek and brush."""
    skin(
        [
            (x, y, z, r * 0.64, r),
            (x - length * 0.42, y + 0.56 * spread, z + lift * 0.6, r * 0.75, r * 0.89),
            (x - length * 0.83, y + spread, z + lift * 0.88, r * 0.35, r * 0.44),
            (x - length, y + spread, z + lift, 0.16, 0.17),
        ],
        color,
        n=8,
    )


def coat(rng, rows, x, angle, length, width, color, lift=0.12):
    """One pointed lock, rooted under the skin of the loft through rows. An angle of 0 is the spine."""
    rows = sorted(rows)

    def skin_at(at):
        at = min(max(at, rows[0][0]), rows[-1][0])
        return [
            np.interp(at, [r[0] for r in rows], [r[k] for r in rows])
            for k in (1, 2, 3, 4)
        ]

    points = []
    for along, out, thick in (
        (-0.12, 0.86, 0.2),
        (0.2, 1.0, 1),
        (0.65, 1.04, 0.75),
        (1, 1.04, 0.1),
    ):
        y, z, wide, high = skin_at(x - along * length)
        out += lift * max(0, along)
        sway = angle + 0.1 * along * rng.uniform(-1, 1)
        points.append(
            (
                x - along * length,
                y + wide * out * sin(sway),
                z + high * out * cos(sway),
                width * thick,
                width * thick * 0.8,
            )
        )
    skin(points, color, n=6)
