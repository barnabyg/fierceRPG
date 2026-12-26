"""Riveted mail shirt for the pack studio. Pattern dimensions in centimetres."""

from math import cos, pi, sin

import bpy
from mathutils import Vector

from PortraitProvisions import cord, finish, loft, surface

WAIST = 0.36
RING, WIRE = 1.42, 0.27


def torso(angle, v):
    """Hem at v = 0, neck at v = 1. The front faces -Y."""
    stations = [
        (0, 25, 15, 0), (0.18, 23.5, 14, 11), (WAIST, 21, 12.5, 22), (0.58, 24, 14.5, 36),
        (0.76, 25, 14, 48), (0.88, 21, 11.5, 55), (0.95, 14, 9.5, 58.5), (1, 9.5, 8.5, 60),
    ]  # fmt: skip
    for (a, *low), (b, *high) in zip(stations, stations[1:]):
        if v <= b:
            t = (v - a) / (b - a)
            wide, deep, z = (p + (q - p) * t for p, q in zip(low, high))
            break
    # The cloth hangs in shallow folds below the belt.
    fold = 1 + 0.035 * max(0, 1 - v / WAIST) * cos(9 * angle)
    # The neck dips in front.
    z -= 5 * max(0, (v - 0.8) / 0.2) * max(0, -sin(angle)) ** 2
    return Vector((wide * fold * cos(angle), deep * fold * sin(angle), z))


def sleeve(side):
    shoulder, cuff = Vector((side * 14.5, 0, 49.5)), Vector((side * 38, -1, 27))
    along = (cuff - shoulder).normalized()
    across = along.cross(Vector((0, 1, 0))).normalized()

    def surface_at(angle, v):
        radius = 10.2 - 1.2 * v
        return (
            shoulder.lerp(cuff, v)
            + across * radius * cos(angle)
            + Vector((0, 0.92 * radius * sin(angle), 0))
        )

    return surface_at


def weave(name, point, around, rows, low, high, mat):
    """Lay rings flat on a surface, each row half a ring over and leaning on the last."""
    verts: list[tuple[float, float, float]] = []
    faces: list[tuple[int, int, int, int]] = []
    major, minor = 14, 6
    for row in range(rows):
        v = low + (high - low) * (row + 0.5) / rows
        for column in range(around):
            angle = 2 * pi * (column + 0.5 * (row % 2)) / around
            here = point(angle, v)
            u = (point(angle + 0.02, v) - here).normalized()
            w = (point(angle, min(v + 0.01, 1)) - point(angle, v - 0.01)).normalized()
            normal = u.cross(w).normalized()
            if normal.dot(here - point(angle + pi, v)) < 0:
                normal = -normal
            w = (w + normal * (0.3 if row % 2 else -0.3)).normalized()
            out = u.cross(w).normalized()
            start = len(verts)
            for i in range(major):
                a = 2 * pi * i / major
                spoke = u * cos(a) + w * sin(a)
                for k in range(minor):
                    b = 2 * pi * k / minor
                    p = here + normal * 0.5 + spoke * (RING + WIRE * cos(b))
                    verts.append(tuple((p + out * WIRE * sin(b)) / 100))
                    following = start + (i + 1) % major * minor
                    faces.append(
                        (
                            start + i * minor + k,
                            following + k,
                            following + (k + 1) % minor,
                            start + i * minor + (k + 1) % minor,
                        )
                    )
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.materials.append(mat)
    for face in mesh.polygons:
        face.use_smooth = True
    bpy.context.collection.objects.link(bpy.data.objects.new(name, mesh))


def lining(name, point, low, high, mat):
    """Dark cloth just under the rings, open at both ends."""
    sides, steps = 64, 48
    verts = [
        tuple(point(2 * pi * i / sides, low + (high - low) * j / steps) / 100)
        for j in range(steps + 1)
        for i in range(sides)
    ]
    faces = [
        (j * sides + i, j * sides + (i + 1) % sides)
        + ((j + 1) * sides + (i + 1) % sides, (j + 1) * sides + i)
        for j in range(steps)
        for i in range(sides)
    ]
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.materials.append(mat)
    bpy.context.collection.objects.link(bpy.data.objects.new(name, mesh))


def build():
    iron = surface("Ring iron", (0.2, 0.225, 0.25), (0.5, 0.54, 0.58), 0.3, 25, 0, 0.9)
    cloth = surface("Lining", (0.012, 0.012, 0.015), (0.03, 0.028, 0.03), 0.95, 60)
    leather = surface("Belt", (0.11, 0.03, 0.01), (0.24, 0.075, 0.025), 0.5, 40, 0.04)
    brass = surface("Brass", (0.45, 0.22, 0.06), (0.75, 0.43, 0.14), 0.3, 40, 0, 0.9)

    lining("Body lining", torso, 0, 1, cloth)
    weave("Body", torso, 52, 31, 0, 0.985, iron)
    for side in (-1, 1):
        arm = sleeve(side)
        lining("Sleeve lining", arm, 0, 1, cloth)
        weave("Sleeve", arm, 24, 15, 0.05, 1, iron)
        # Brass rings finish each cuff.
        weave("Cuff", arm, 24, 1, 0.99, 1.01, brass)
    weave("Hem", torso, 52, 1, -0.005, 0.015, brass)

    turn = [2 * pi * i / 96 for i in range(96)]
    cord("Neck", [torso(a, 1) + Vector((0, 0, 0.3)) for a in turn], 1.15, leather, True)

    def belt(angle, z, out):
        p = torso(angle, WAIST)
        flat = Vector((p.x, p.y, 0))
        return flat + flat.normalized() * out + Vector((0, 0, p.z + z))

    loft(
        "Belt",
        [[belt(a, z, out) for a in turn] for z, out in [(-2.1, 0.7), (-1.9, 1.7), (1.9, 1.7), (2.1, 0.7)]],
        leather,
    )  # fmt: skip
    front = belt(-pi / 2, 0, 2.2)
    cord(
        "Buckle",
        [front + Vector((x, 0, z)) for x, z in [(-3, -3), (3, -3), (3, 3), (-3, 3)]],
        0.55,
        brass,
        True,
    )
    cord("Tongue", [front + Vector((x, -0.4, 0)) for x in (-3, 3.2)], 0.4, brass)
    # The free end of the belt hangs below the buckle.
    end = [
        front + Vector((4.4 + 0.5 * t, -0.2 + 0.8 * sin(3 * t), -13 * t))
        for t in (0, 0.3, 0.6, 1)
    ]
    loft(
        "Strap end",
        [[p + Vector((x, y, 0)) for x, y in [(-1.7, -0.3), (1.7, -0.3), (1.7, 0.3), (-1.7, 0.3)]] for p in end],
        leather,
        False,
    )  # fmt: skip
    finish()
