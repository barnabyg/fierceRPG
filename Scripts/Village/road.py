"""Hollowmere's road, in world centimetres. The walk surface stays at Z=301."""

from math import cos, hypot, sin, tau
from random import Random

import bpy
from mathutils import Vector, noise

from Village.joinery import Sheet, block, colour, cuts, shaft, tint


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
    # Preserve the six scatter draws per block. Local erosion and settling
    # must not shift the gravel downstream or the UV stream of other assets.
    wear_rng = Random(round(x * 1000 + y))
    width = rand(8, 15)
    top = rand(0.4, 3.6)
    scale = wear_rng.uniform(0.46, 1)
    x += wear_rng.uniform(-6, 6)
    y += wear_rng.uniform(-15, 15)
    z = surface(x, y)[0]
    angle += wear_rng.uniform(-0.53, 0.53)
    slope = wear_rng.uniform(-0.19, 0.19)
    rim = []
    for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        dx = a * scale * length * wear_rng.uniform(0.24, 0.51)
        dy = b * width * wear_rng.uniform(0.55, 1.05) + rand(-2, 2)
        rim.append(
            (
                x + dx * cos(angle) - dy * sin(angle),
                y + dy * cos(angle) + dx * sin(angle),
                z + top + slope * dx - 0.13 * dy,
            )
        )
    cuts.solid(
        [(px, py, z - 10) for px, py, _ in rim] + rim,
        [(0, 1, 2, 3), (4, 5, 6, 7)]
        + [(i, (i + 1) % 4, (i + 1) % 4 + 4, i + 4) for i in range(4)],
        "Slate",
        2.7,
        124,
    )
    tint(wear_rng.choice(("c8b7a0", "ac9984", "baaa93")))


def wear(x, y, rgb, flags):
    # Tint the flags themselves. Keep the height field and all planting roots fixed.
    if -2800 < x < -2440 and 0 < y < 370:
        # Water from the pail pools on the apron and drains into the nearer rut.
        fleck = noise.noise(Vector((x / 19, y / 23, 4)))
        splash = fade(1.7 - hypot(x + 2567, y - 192) / 61 + 0.47 * fleck)
        stream = x + 2550 + 0.29 * (y - 190) + 9 * sin(y / 15)
        run = fade(1.3 - abs(stream + 7 * fleck) / 23) * fade((y - 32) / 64)
        run *= fade((220 - y) / 45)
        wet = max(splash, run)
        rgb = tuple(
            c * (1 - wet * k) for c, k in zip(rgb, (0.61, 0.49, 0.34), strict=True)
        )
    elif -2830 < x < -2570 and -750 < y < -440:
        # Staggered muddy steps, breaking up as they leave the sill.
        mud = 0
        for i, offset in enumerate((-14, 18, -22, 11, -31)):
            dx, dy = x + 2700 - offset, y + 701 - 49 * i
            mark = fade(1.5 - hypot((dx + 0.22 * dy) / 18, dy / 28))
            mud = max(mud, mark * (0.91 - 0.13 * i))
        rgb = tuple(
            c + (d - c) * mud for c, d in zip(rgb, colour("a26a3d")[:3], strict=True)
        )
        flags *= 1 - mud
    elif -2350 < x < -1980 and 130 < y < 470:
        grit = noise.noise(Vector((x / 29, y / 26, 2)))
        dust = fade(1.5 - hypot((x + 2180) / 92, (y - 322) / 83) + 0.42 * grit)
        rgb = tuple(c * (1 - 0.74 * dust) for c in rgb)
    return (*rgb, flags)


def shoulder(x, y, rgb, flags, edge):
    # Grass creeps through loose fines up to the kerb. Keep the centre clear
    # and fade out before reaching the well apron or forge.
    bank = fade((edge + 63) / 62) * fade((138 - edge) / 75)
    if not bank:
        return rgb, flags
    clump = noise.fractal(Vector((x / 74, y / 47, 5)), 0.7, 2.2, 3)
    tuft = noise.noise(Vector((x / 21, y / 18, 8)))
    growth = bank * fade((edge - 18 + 132 * clump + 42 * tuft) / 75)
    sod = colour("769041", 0.88 + 0.31 * tuft)
    rgb = tuple(a + growth * (b - a) for a, b in zip(rgb, sod[:3], strict=True))
    return rgb, flags * (1 - growth)


def roadbed():
    cuts.materials["Road"] = bpy.data.materials.new("Road")
    bed = Sheet("Road")
    # Share the grid between adjacent faces so the normals stay continuous.
    xs = range(-4400, -1199, 10)
    for y in range(-1800, 1801, 10):
        for x in xs:
            z, paint, edge = surface(x, y)
            i = len(bed.vertices)
            bed.vertices.append((x / 100, -y / 100, z / 100))
            rgb, flags = shoulder(x, y, paint[:3], paint[3], edge)
            bed.colors.append(wear(x, y, rgb, flags))

            # Bend recurring rock fissures across the verge without stretching the flags.
            def drift(seed):
                return 20 * noise.noise(Vector((x / 116, y / 116, seed)))

            bed.uv.append(((x + drift(3)) / 270, (-y + drift(7)) / 270))
            if x > xs.start and y > -1800:
                bed.faces.append((i, i - len(xs), i - len(xs) - 1, i - 1))
    bed.build()
    cuts.parts[-1].data.polygons.foreach_set("use_smooth", [True] * len(bed.faces))


def square_supplies():
    # A spare line coiled beside the bucket, inside the well's level apron.
    previous = None
    for i in range(73):
        angle = tau * i / 24
        radius = 7 + i * 0.16
        point = (-2591 + radius * cos(angle), 166 + radius * sin(angle), 303.5)
        if previous:
            shaft(previous, point, 1.8, "Timber", "ffdb85", 8)
        previous = point

    # Slatted fruit box under the lantern, well outside the 144 cm doorway.
    x, y = -2854.0, -680.0
    z = surface(x, y)[0] - 2
    block(x, y, z + 10, 56, 36, 20, rgb="74432b")
    for side in (-1, 1):
        for level in (6, 17, 28):
            block(x, y + side * 19, z + level, 60, 3, 9, rgb="e8b575")
            block(x + side * 29, y, z + level, 3, 35, 9, rgb="d29359")
        for end in (-1, 1):
            block(x + side * 25, y + end * 15, z + 17, 5, 5, 34)
    scatter = Random(121)
    for row in range(3):
        for col in range(5):
            a, b = x - 20 + col * 10, y - 10 + row * 10
            top = z + scatter.uniform(29, 33)
            fruit = scatter.choice(("cb4925", "dc7a31", "a63020"))
            mid = (a, b, top - 3)
            shaft((a, b, z + 20), mid, 3, "Paint", fruit, 9, 5.5)
            shaft(mid, (a, b, top), 5.5, "Paint", fruit, 9, 3)
            shaft((a, b, top - 1), (a + 0.7, b, top + 1.7), 0.8, n=5)

    # A spill of charcoal in the nook between the bench and the anvil stump.
    for _ in range(49):
        a = scatter.gauss(-2183, 17)
        b = scatter.gauss(316, 24)
        z = surface(a, b)[0] - 1
        r = scatter.uniform(1.6, 6.1)
        shaft(
            (a, b, z),
            (a + r * 0.43, b, z + r * 1.46),
            r,
            "Slate",
            scatter.choice(("2a2325", "393135", "413a3e")),
            5,
            r * 0.67,
            0,
        )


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
    square_supplies()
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
