"""Working timber for Ferry Grave, in cm relative to the hull pivot."""

from math import cos, radians, sin, tau
from random import Random

import bpy
from mathutils import Vector

import VaultCuts as cuts

cuts.materials["Heartwood"] = bpy.data.materials.new("Heartwood")


def weather(span, stain, damp):
    """Project Heartwood down the span and thin the roughness mask near water."""
    mesh = cuts.parts[-1].data
    axis = Vector((span[0], -span[1], span[2])).normalized()
    uv = mesh.uv_layers.active.data
    offset = Vector(min(tuple(corner.uv) for corner in uv))
    for face in mesh.polygons:
        across = axis.cross(face.normal)
        if across.length < 0.1:
            continue
        across.normalize()
        for i in face.loop_indices:
            p = mesh.vertices[mesh.loops[i].vertex_index].co
            uv[i].uv = offset + Vector((p.dot(across), p.dot(axis))) / 1.85

    paint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for vertex, color in zip(mesh.vertices, paint.data, strict=True):
        p = vertex.co * 100
        wet = max(0, min(1, damp(p.x, -p.y, p.z)))
        rgb = tuple(
            (dry * (1 - wet) + soaked * wet) / 255
            for dry, soaked in zip(stain, (70, 67, 52), strict=True)
        )
        color.color_srgb = (*rgb, 1 - 0.52 * wet)


def deck_run(board, joints, repair):
    x = -0.5 + board * 29
    rng = Random(180 + board)
    limits = [-530, *[-510 + 131 * rib for rib in joints], 515]
    for index, (a, b) in enumerate(zip(limits, limits[1:])):
        stain = rng.choice([(176, 136, 95), (161, 131, 101), (152, 112, 77)])
        if index == repair:
            stain = (208, 160, 98)
        cuts.box(x, (a + b) / 2, 6, 27, b - a - 1, 8, "Heartwood", 0.85, 185)
        weather(
            (0, 1, 0),
            stain,
            lambda x, y, z: 0.12 + abs(x) / 122 + (10 - z) * 0.08,
        )


def rivet(x, y, radius):
    # Low hammered iron heads directly over the cross timbers.
    cuts.solid(
        [
            (x + r * cos(i * tau / 8), y + r * sin(i * tau / 8), z)
            for r, z in ((radius, 9.85), (radius * 0.82, 10.33))
            for i in range(8)
        ],
        [list(range(8)), list(range(8, 16))]
        + [(i, (i + 1) % 8, (i + 1) % 8 + 8, i + 8) for i in range(8)],
        "Iron",
        0,
    )


def bilge(x, y, z):
    return 0.21 + (35 - z) / 62 + 0.1 * sin(y * 0.14 + x)


def ribs():
    rng = Random(308)
    for rib in range(8):
        y = -510 + 131 * rib
        beam = 182 - 17 * abs(rib - 3)
        cuts.box(0, y, -5.5, 2 * beam, 14, 15, "Heartwood", 0.8)
        weather((1, 0, 0), (148, 108, 75), bilge)
        for side in (-1, 1):
            # Hewn ribs match the tilted boxes. Fracture the upper ends.
            angle = radians(21 * side)
            dx, dz = sin(angle), cos(angle)
            rim = [(-7.5, -7.5), (7.5, -7.5), (7.5, 7.5), (-7.5, 7.5)]
            crown = [rng.uniform(43, 52) for _ in rim]
            cuts.solid(
                [
                    (side * beam + t * dx + u * dz, y + v, 35 + t * dz - u * dx)
                    for heights in ([-51.5] * 4, crown)
                    for (u, v), t in zip(rim, heights, strict=True)
                ],
                [[0, 1, 2, 3], [4, 5, 6, 7]]
                + [(i, (i + 1) % 4, (i + 1) % 4 + 4, i + 4) for i in range(4)],
                "Heartwood",
                0.65,
            )
            weather(
                (dx, 0, dz),
                rng.choice([(167, 132, 91), (140, 109, 81), (189, 159, 118)]),
                bilge,
            )


def seat():
    for x in (-111.5, 111.5):
        cuts.box(x, 465, 34.5, 11, 50, 49, "Heartwood", 0.8)
        weather((0, 0, 1), (166, 122, 84), bilge)
    cuts.box(0, 465, 63, 270, 50, 8, "Heartwood", 1.05)
    weather(
        (1, 0, 0), (134, 87, 55), lambda x, y, z: 0.12 + abs(x) / 480 + (67 - z) * 0.055
    )


def deck():
    # Isolate the grain seed from changes to the number of hull planks.
    cuts.rng.seed(168)
    deck_run(0, (3, 4), 1)
    deck_run(-1, (2, 5), None)
    deck_run(1, (1, 5, 6), 2)
    deck_run(-2, (1, 2, 4, 6), 1)
    deck_run(2, (2, 6), None)
    ribs()
    seat()
    rng = Random(761)
    for board in range(-2, 3):
        for rib in range(8):
            for side in (-1, 1):
                if rng.random() > 0.12:
                    rivet(
                        board * 29 + side * rng.uniform(6, 9),
                        -510 + 131 * rib + side * rng.uniform(3.5, 5),
                        rng.uniform(1.15, 1.55),
                    )
    cuts.export("WreckDeck")
