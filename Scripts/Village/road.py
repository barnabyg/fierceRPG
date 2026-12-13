"""Hollowmere's road, in world centimetres. The walk surface stays at Z=301."""

from math import cos, hypot, sin, tau
from random import Random

import bpy
from mathutils import Vector, noise

from Village.joinery import Sheet, colour, cuts, tint


def fade(t):
    t = max(0, min(1, t))
    return t * t * (3 - 2 * t)


def surface(x, y):
    # Overlapping footprints of the thoroughfare, shop path, well and forge.
    lane = y - 15 * sin(x / 147)
    shop = x + 2700 - 21 * sin(y / 187)
    well = hypot(x + 2650, y - 255)
    edge = min(
        abs(lane) - 123,
        hypot(shop, max(0, y, -730 - y)) - 135,
        well - 202,
        hypot(max(0, abs(x + 1960) - 328), y - 215) - 195,
        hypot(x + 2300, y + 280) - 149,
    )
    grain = noise.fractal(Vector((x / 93, y / 93, 1.8)), 0.82, 2.1, 4)
    edge += 65 * grain
    flags = fade((42 - edge) / 98)
    grass = fade((edge - 33) / 105)
    # Wheel ruts lose their dirt in the busy centre. A shallow gutter
    # collects it again beside the southern kerb and bends around the shop.
    wheel = abs(lane) - 59 - 6 * sin(x / 66)
    track = fade(1 - abs(wheel + 7 * grain) / 27)
    track *= 0.32 + 0.68 * fade((abs(x + 2540) - 350) / 530)
    gutter = fade(1 - abs(lane + 158 + 11 * sin(x / 85)) / 28)
    gutter *= fade((abs(shop) - 137) / 120) * fade((abs(x + 2300) - 105) / 140)
    flags *= 1 - 0.64 * track
    shade = (1 + 0.22 * grain) * (1 - 0.41 * gutter - 0.13 * track)
    soil = colour("c49969")
    green = colour("84a24b")
    stone = colour("dbc5a7")
    rgb = tuple(
        shade * ((a + (b - a) * grass) * (1 - flags) + c * flags)
        for a, b, c in zip(soil[:3], green[:3], stone[:3], strict=True)
    )
    z = 300 + 1.7 * flags - 1.8 * gutter - 0.6 * track + 0.6 * grain
    z += (302 - z) * fade((143 - well) / 29)
    z += (300 - z) * fade((x + 1230) / 30)
    return z, (*rgb, flags), edge


def kerb(x, y, length, angle, rand):
    z = surface(x, y)[0]
    width = rand(8, 15)
    top = z + rand(1.5, 5)
    vertices = []
    for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        dx, dy = a * length / 2, b * width + rand(-2, 2)
        vertices.append(
            (
                x + dx * cos(angle) - dy * sin(angle),
                y + dy * cos(angle) + dx * sin(angle),
            )
        )
    cuts.solid(
        [(px, py, h) for h in (z - 8, top) for px, py in vertices],
        [(0, 1, 2, 3), (4, 5, 6, 7)]
        + [(i, (i + 1) % 4, (i + 1) % 4 + 4, i + 4) for i in range(4)],
        "Slate",
        1.8,
        124,
    )
    tint("c8b7a0")


def roadbed():
    cuts.materials["Road"] = bpy.data.materials.new("Road")
    bed = Sheet("Road")
    # Share the grid between adjacent faces so the normals stay continuous.
    xs = range(-4400, -1199, 10)
    for y in range(-1800, 1801, 10):
        for x in xs:
            z, paint, _ = surface(x, y)
            i = len(bed.vertices)
            bed.vertices.append((x / 100, -y / 100, z / 100))
            bed.colors.append(paint)

            # Bend recurring rock fissures across the verge without stretching the flags.
            def drift(seed):
                return 20 * noise.noise(Vector((x / 116, y / 116, seed)))

            bed.uv.append(((x + drift(3)) / 270, (-y + drift(7)) / 270))
            if x > xs.start and y > -1800:
                bed.faces.append((i, i - len(xs), i - len(xs) - 1, i - 1))
    bed.build()
    cuts.parts[-1].data.polygons.foreach_set("use_smooth", [True] * len(bed.faces))


def road():
    roadbed()
    stones = Random(117)
    rand = stones.uniform
    for side in (-1, 1):
        for x in range(-4360, -1230, 56):
            y = side * rand(126, 139) + 15 * sin(x / 147)
            if surface(x, y)[2] > -18 and stones.random() < 0.68:
                kerb(x, y, rand(32, 52), rand(-0.17, 0.17), rand)
        for y in range(-610, -190, 59):
            if stones.random() < 0.7:
                kerb(
                    -2700 + side * 138 + 21 * sin(y / 187),
                    y,
                    rand(38, 54),
                    tau / 4 + rand(-0.14, 0.14),
                    rand,
                )

    scatter_chips(stones)
    cuts.export("Meadow")


def scatter_chips(stones):
    rand = stones.uniform
    # Faceted chips embedded in the verge, with fewer in the wheel tracks.
    chips = Sheet("Slate")
    for _ in range(16700):
        x, y = rand(-4390, -1210), rand(-680, 620)
        z, _, edge = surface(x, y)
        if not -26 < edge < 87 and (edge > 87 or stones.random() > 0.035):
            continue
        r = 1.8 + 7.5 * stones.random() ** 2
        shade = stones.choice(("c5b7a7", "dec8a6", "a79b89", "fff0ce"))
        rim = []
        for i in range(6):
            a = tau * (i + rand(-0.27, 0.27)) / 6
            rim.append((x + r * cos(a), y + r * sin(a) * rand(0.5, 1), z - 0.65))
        tip = (x + r * 0.13, y, z + r * rand(0.19, 0.46))
        for i in range(6):
            chips.face([rim[i - 1], rim[i], tip], shade)
    chips.build()
