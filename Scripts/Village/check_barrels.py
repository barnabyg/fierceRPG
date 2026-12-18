"""Only the two local loads may disappear from the historical Wagon export."""

import sys
from collections import Counter
from pathlib import Path

import bpy
from mathutils import Matrix


def read(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.wm.fbx_import(filepath=str(path.resolve()))
    (obj,) = bpy.context.scene.objects
    mesh = obj.data
    (uv,) = mesh.uv_layers
    (tint,) = mesh.color_attributes
    assert uv.name == "UVMap" and tint.name == "Tint" and tint.domain == "CORNER"
    assert mesh.has_custom_normals and obj.matrix_world == Matrix.Scale(0.01, 4)
    positions = [tuple(v.co) for v in mesh.vertices]
    triangles: Counter[tuple[str, tuple]] = Counter()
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
        # Ignore face order and first corner, but preserve winding and attributes.
        face_key = min(tuple(corners[i:] + corners[:i]) for i in range(3))
        triangles[material, face_key] += 1
    return triangles


if __name__ == "__main__":
    control, rebuilt = map(Path, sys.argv[sys.argv.index("--") + 1 :])
    original = read(control)
    chassis = read(rebuilt)
    assert original.total() == 32266
    assert chassis.total() == 21620, chassis.total()
    assert chassis <= original, "Chassis geometry or mapping changed"
    removed = original - chassis
    counts: Counter[int] = Counter()
    for (material, face), count in removed.items():
        assert material in ("FrontageTimber", "FrontageIron")
        axis = -39 if face[0][0][0] < -5 else 32
        for (x, y, z), *_ in face:
            assert (x - axis) ** 2 + y**2 < 35**2 and 63.99 <= z <= 164.31
        counts[axis] += count
    assert counts == {-39: 5204, 32: 5442}, counts
    print("Only 5,204 Chestnut and 5,442 Oak faces removed")
