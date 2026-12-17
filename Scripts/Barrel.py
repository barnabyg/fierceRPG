"""Closed cargo barrels. Run in Blender 5.2.2 with -- Chestnut|Oak OUTPUT_DIR."""

import argparse
import sys
from math import tau, sin, cos
from pathlib import Path
from random import Random

import bpy
import bmesh
from mathutils import Vector

# Nominal radius, height, historical projection origin (cm), draws from seed 347.
# Projection before recentering preserves bevels and the original grain mapping.
PROFILES = {
    "Chestnut": (31, 86, (-39, 0, 64), 2094),
    "Oak": (34, 99, (32, 0, 64), 2110),
}


def colour(rgb, factor=1):
    return tuple(min(1, int(rgb[i : i + 2], 16) / 255 * factor) for i in (0, 2, 4)) + (
        1,
    )


def build(profile, materials, base=(0, 0, 0)):
    """Return finished parts with the base axis at base (cm, +Y mirrored in Blender)."""
    r, h, (x, y, z), draws = PROFILES[profile]
    rng = Random(347)
    for _ in range(draws):
        rng.random()
    parts: list = []

    # Timber and iron subset of VaultCuts, with private geometry and random state.
    def solid(vertices, faces, material, bevel=2, scale=215):
        mesh = bpy.data.meshes.new("Cut")
        mesh.from_pydata(
            [(x / 100, -y / 100, z / 100) for x, y, z in vertices], [], faces
        )
        bm = bmesh.new()
        bm.from_mesh(mesh)
        bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
        if bevel:
            bmesh.ops.bevel(
                bm,
                geom=list(bm.edges),
                offset=bevel / 100,
                segments=2,
                affect="EDGES",
                clamp_overlap=True,
            )
        uv = bm.loops.layers.uv.new()
        offset = Vector((rng.random(), rng.random()))
        for face in bm.faces:
            n = face.normal
            axis = max(range(3), key=lambda i: abs(n[i]))
            for loop in face.loops:
                x, y, z = loop.vert.co
                pair = [(y, z), (x, z), (x, y)][axis]
                loop[uv].uv = Vector(pair) * (100 / scale) + offset
        bmesh.ops.triangulate(bm, faces=list(bm.faces))
        bm.to_mesh(mesh)
        bm.free()
        mesh.materials.append(materials[material])
        obj = bpy.data.objects.new("Cut", mesh)
        bpy.context.collection.objects.link(obj)
        parts.append(obj)

    def loft(rings, material, bevel=0, scale=215):
        """Cap and connect closed sections with equal vertex counts."""
        n = len(rings[0])
        points = [p for ring in rings for p in ring]
        end = len(points) - n
        faces = [list(range(n)), list(range(end, end + n))]
        for start in range(0, end, n):
            for i in range(n):
                a, b = start + i, start + (i + 1) % n
                faces.append([a, b, b + n, a + n])
        solid(points, faces, material, bevel, scale)

    def tint(rgb, grain=None):
        if grain is not None:
            parts[-1]["grain"] = grain
        mesh = parts[-1].data
        mesh.uv_layers.active.name = "UVMap"
        paint = mesh.color_attributes.new(
            name="Tint", type="BYTE_COLOR", domain="POINT"
        )
        for v, c in zip(mesh.vertices, paint.data, strict=True):
            c.color_srgb = colour(rgb, 0.91 + 0.09 * v.normal.z)

    def shaft(start, end, radius, mat="Timber", rgb="986c4e", n=4, tip=None, bevel=0):
        a, b = Vector(start), Vector(end)
        axis = (b - a).normalized()
        v = axis.cross(
            Vector((0, 0, 1)) if abs(axis.z) < 0.98 else Vector((1, 0, 0))
        ).normalized()
        w = axis.cross(v)
        points = [
            p + r * (v * cos(tau * (i + 0.5) / n) + w * sin(tau * (i + 0.5) / n))
            for p, r in ((a, radius), (b, tip or radius))
            for i in range(n)
        ]
        solid(
            points,
            [list(range(n)), list(range(n, n * 2))]
            + [(i, (i + 1) % n, (i + 1) % n + n, i + n) for i in range(n)],
            mat,
            bevel,
            180,
        )
        tint(rgb, (axis.x, -axis.y, axis.z) if mat == "Timber" else None)

    tall = h > 90
    count = 20 if tall else 18
    turn = tau / count
    phase = 0.13 if tall else -0.05

    def radius(t):
        return r * (1 - 0.16 * (2 * t - 1) ** 2)

    def point(angle, distance, height):
        return x + distance * cos(angle), y + distance * sin(angle), z + height

    # A small V between the planed faces closes at the shoulder of each stave.
    oak = ("b48055", "c89363", "ad764b", "bd8254", "cb925e")
    chestnut = ("a96a40", "b87949", "9f603c", "c0804c", "ab7147")
    for i in range(count):
        left = phase + i * turn
        right = left + turn
        rings = []
        for j in range(9):
            d = radius(j / 8)
            height = (h + 0.5) * j / 8
            rings.append(
                [
                    point(left, d - 3, height),
                    point(left, d - 0.65, height),
                    point(left + 0.016, d, height),
                    point(right - 0.016, d, height),
                    point(right, d - 0.65, height),
                    point(right, d - 3, height),
                ]
            )
        loft(rings, "Timber", bevel=0)
        tint((oak if tall else chestnut)[(i * 3 + i // 5) % 5], (0, 0, 1))

    # Each iron band follows the local slope. Fold the edges back into the wood.
    levels = (0.065, 0.34, 0.66, 0.935) if tall else (0.08, 0.29, 0.71, 0.92)
    for index, level in enumerate(levels):
        half = 2.6 if index in (0, 3) else 2.1
        mid = (h + 0.5) * level
        rings = []
        for offset, lip in (
            (-half, 0.65),
            (0.32 - half, 1),
            (half - 0.32, 1),
            (half, 0.65),
        ):
            d = radius(level + offset / (h + 0.5))
            rings.append(
                [point(phase + i * turn, d + lip, mid + offset) for i in range(count)]
            )
        loft(rings, "Iron", bevel=0)
        tint("ad9180")
        # Stagger the pair of rivets at the join between neighbouring hoops.
        seam = phase + (count // 4 + 0.5 + (index % 2) * 2) * turn
        for angle in (seam - 0.075, seam + 0.075):
            d = radius(level)
            shaft(
                point(angle, d, mid),
                point(angle, d + 1.5, mid),
                0.85,
                "Iron",
                "dac3a1",
                n=8,
                bevel=0.15,
            )

    # Cut parallel boards from a circular head, seating the edge inside the staves.
    for i in range(0, 14, 2):
        arc = [i, i + 1, i + 2] + [-j for j in (i + 2, i + 1, i) if 0 < j < 14]
        loft(
            [
                [point(j * tau / 28, radius(1) - 1.55, height) for j in arc]
                for height in (h - 4, h - 1)
            ],
            "Timber",
            bevel=0.23,
        )
        tint(oak[i % 5], (0, 1, 0))
    shaft((x, y, z), (x, y, z + 2), radius(0) - 1, n=count)
    bung = x + r * (0.335 if tall else -0.335)
    shaft(
        (bung, y, z + h - 1.5),
        (bung, y, z + h + 1.3),
        3.7,
        "Timber",
        "8c5334",
        n=12,
        tip=4,
        bevel=0.35,
    )

    delta = Vector(((base[0] - x) / 100, (y - base[1]) / 100, (base[2] - z) / 100))
    for part in parts:
        mesh = part.data
        if "grain" in part:
            project_grain(part)
        if delta.length:
            # Preserve the lighting of tiny rivet bevels through float32 translation.
            normals = [tuple(n.vector) for n in mesh.corner_normals]
            for vertex in mesh.vertices:
                vertex.co += delta
            mesh.update()
            mesh.normals_split_custom_set(normals)
    return parts


def project_grain(part):
    mesh = part.data
    grain = Vector(part["grain"])
    layer = mesh.uv_layers.active.data
    # Bevel and triangulation can reorder corners between Blender runs.
    # Pick the same seeded UV pair regardless of which corner comes first.
    offset = Vector(min(tuple(corner.uv) for corner in layer))
    for face in mesh.polygons:
        across = grain.cross(face.normal)
        if across.length < 0.1:
            continue
        across.normalize()
        for i in face.loop_indices:
            point = mesh.vertices[mesh.loops[i].vertex_index].co
            layer[i].uv = offset + Vector((point.dot(across), point.dot(grain))) / 1.85


def export(profile, out):
    """Write one FBX from a clean scene. Never stage loose barrels with the village."""
    bpy.ops.wm.read_factory_settings(use_empty=True)
    materials = {
        key: bpy.data.materials.new("Frontage" + key) for key in ("Timber", "Iron")
    }
    parts = build(profile, materials)
    out.mkdir(parents=True, exist_ok=True)
    bpy.ops.object.select_all(action="DESELECT")
    for part in parts:
        part.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    if len(parts) > 1:
        bpy.ops.object.join()
    bpy.context.object.name = profile
    bpy.ops.export_scene.fbx(
        filepath=str(out / (profile + ".fbx")),
        use_selection=True,
        colors_type="SRGB",
        add_leaf_bones=False,
        mesh_smooth_type="FACE",
        axis_forward="Y",
        axis_up="Z",
        bake_space_transform=True,
    )
    bpy.ops.object.delete()
    parts.clear()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("profile", choices=PROFILES)
    parser.add_argument("out", type=Path)
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1 :])
    export(args.profile, args.out.resolve())
