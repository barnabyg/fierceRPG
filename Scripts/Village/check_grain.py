"""Compare two independent Blender exports by surface, ignoring FBX ordering."""

import sys
from collections import Counter
from pathlib import Path

import bpy


def surfaces(path):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.ops.wm.fbx_import(filepath=str(path.resolve()))
    faces: Counter[tuple] = Counter()
    for obj in bpy.context.scene.objects:
        if obj.type != "MESH":
            continue
        mesh = obj.data
        points = [tuple(obj.matrix_world @ v.co) for v in mesh.vertices]
        uv = [tuple(loop.uv) for loop in mesh.uv_layers.active.data]
        for face in mesh.polygons:
            material = mesh.materials[face.material_index].name
            corners = tuple(
                sorted(
                    (points[mesh.loops[i].vertex_index], uv[i])
                    for i in face.loop_indices
                )
            )
            faces[material, corners] += 1
    if not faces:
        raise ValueError(f"No mapped faces in {path}")
    return faces


def compare(first, second):
    before = surfaces(first)
    after = surfaces(second)
    if before != after:
        raise ValueError(
            f"{first.name}: {(before - after).total()} missing and "
            f"{(after - before).total()} new faces including material, position and UV"
        )
    print(f"{first.name}: {before.total()} mapped faces matched")


def outputs(first, second, pattern):
    names = {path.name for path in first.glob(pattern)}
    if not names or names != {path.name for path in second.glob(pattern)}:
        raise ValueError(f"Missing or inconsistent sets of {pattern} exports")
    return sorted(names)


if __name__ == "__main__":
    a, b = map(Path, sys.argv[sys.argv.index("--") + 1 :])
    if a.samefile(b):
        raise ValueError("Supply two independent export directories")
    for name in outputs(a, b, "*.png"):
        if (a / name).read_bytes() != (b / name).read_bytes():
            raise ValueError(f"Texture changed between runs: {name}")
        print(f"{name}: texture bytes matched")
    for name in outputs(a, b, "*.fbx"):
        compare(a / name, b / name)
