"""Compare original and rebuilt Wagon FBXs and the two standalone load exports."""

import sys
from collections import defaultdict
from pathlib import Path
from math import dist

import bpy
from mathutils import Matrix, Vector, kdtree


def read(path, offset=(0, 0, 0)):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.wm.fbx_import(filepath=str(path.resolve()))
    (obj,) = bpy.context.scene.objects
    mesh = obj.data
    (uv,) = mesh.uv_layers
    (tint,) = mesh.color_attributes
    assert uv.name == "UVMap" and tint.name == "Tint" and tint.domain == "CORNER"
    assert mesh.has_custom_normals and obj.matrix_world == Matrix.Scale(0.01, 4)
    positions = [tuple(v.co + Vector(offset)) for v in mesh.vertices]
    if offset != (0, 0, 0):
        assert set(mesh.materials.keys()) == {"FrontageTimber", "FrontageIron"}
        assert min(p[2] for p in positions) == 64
    triangles = []
    for face in mesh.polygons:
        material = mesh.materials[face.material_index].name
        assert len(face.loop_indices) == 3
        corners = [
            (
                positions[mesh.loops[i].vertex_index],
                tuple(uv.data[i].uv),
                tuple(tint.data[i].color_srgb),
                tuple(mesh.corner_normals[i].vector),
            )
            for i in face.loop_indices
        ]
        triangles.append((material, corners))
    return triangles


def compare(original, candidate, tolerance=0):
    # Preserve winding while allowing arbitrary face and starting corner order.
    points = list({corner[0] for _, face in original for corner in face})
    tree = kdtree.KDTree(len(points))
    for i, p in enumerate(points):
        tree.insert(p, i)
    tree.balance()

    maximum = 0.0

    def index(triangles):
        nonlocal maximum
        result = defaultdict(list)
        for mat, face in triangles:
            mapped = []
            for p, uv, tint, normal in face:
                _, i, error = tree.find(p)
                maximum = max(maximum, error)
                assert error <= tolerance, (mat, p, error)
                mapped.append((points[i], uv, tint, normal))
            ordered = min(mapped[i:] + mapped[:i] for i in range(3))
            result[mat, tuple(c[:3] for c in ordered)].append([c[3] for c in ordered])
        return result

    control = index(original)
    worst = 0.0
    for key, normals in index(candidate).items():
        for ns in normals:
            assert control[key], key
            expected = control[key].pop()
            worst = max(worst, *(dist(a, b) for a, b in zip(expected, ns, strict=True)))
    print(
        f"{len(candidate)} faces matched, max cm {maximum}, maximum normal delta {worst}"
    )
    assert worst <= (0.001 if tolerance else 0)


if __name__ == "__main__":
    control, rebuilt, standalone = map(Path, sys.argv[sys.argv.index("--") + 1 :])
    original = read(control)
    assembled = read(rebuilt)
    assert len(assembled) == len(original) == 32266
    compare(original, assembled)
    chestnut = read(standalone / "Chestnut.fbx", (-39, 0, 64))
    oak = read(standalone / "Oak.fbx", (32, 0, 64))
    assert len(chestnut) == 5204 and len(oak) == 5442
    # Allow float32 translation in cm and custom normal quantization only on loose parts.
    compare(original, chestnut + oak, 0.00002)
