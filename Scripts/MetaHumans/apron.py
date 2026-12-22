"""Make the smith's leather apron, belt, straps and leg wraps around his dressed body.

Lengths are in metres until export. He faces -Y with his left side towards +X.
"""

import math
import sys
from pathlib import Path

import bmesh
import bpy
from mathutils import Matrix, Vector, geometry
from mathutils.bvhtree import BVHTree
from mathutils.kdtree import KDTree

BUILD = Path(__file__).resolve().parents[2] / "Saved/MetaHumans"
LEATHER, BRASS, WOOL = range(3)
APRON, BELT, STRAP, WRAP = range(4)
TOP, BOTTOM = 1.345, 0.535
ROWS, COLUMNS = 82, 49
RING = 240
ARMS = tuple(
    "upperarm lowerarm hand thumb index middle ring pinky wrist bicep tricep".split()
)


def smooth(start, end, value):
    amount = max(0.0, min(1.0, (value - start) / (end - start)))
    return amount * amount * (3 - 2 * amount)


def load(name):
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=str(BUILD / f"{name}.fbx"), use_anim=False)
    added = set(bpy.data.objects) - before
    (rig,) = (thing for thing in added if thing.type == "ARMATURE")
    (mesh,) = (thing for thing in added if thing.type == "MESH")
    return rig, mesh


def weights(thing):
    """Return each vertex's world position and bone weights without the arms."""
    names = {group.index: group.name for group in thing.vertex_groups}
    points = []
    for vertex in thing.data.vertices:
        bones = {names[group.group]: group.weight for group in vertex.groups}
        if bones and not max(bones, key=lambda bone: bones[bone]).startswith(ARMS):
            kept = {b: w for b, w in bones.items() if not b.startswith(ARMS)}
            points.append((thing.matrix_world @ vertex.co, kept))
    return points


class Outline:
    """A smoothed convex slice through the clothes, starting at the front."""

    def __init__(self, points, gap, passes=6):
        hull = [points[i] for i in geometry.convex_hull_2d(points)]
        self.centre = sum((Vector(point) for point in hull), Vector((0, 0))) / len(hull)
        ring = []
        for step in range(RING):
            angle = step / RING * math.tau
            way = Vector((math.sin(angle), -math.cos(angle)))
            reach = 0.0
            for index, corner in enumerate(hull):
                hit = geometry.intersect_line_line_2d(
                    self.centre,
                    self.centre + way * 2,
                    Vector(corner),
                    Vector(hull[(index + 1) % len(hull)]),
                )
                if hit:
                    reach = max(reach, (hit - self.centre).length)
            ring.append(self.centre + way * (reach + gap))
        for _ in range(passes):
            ring = [
                (ring[i - 1] + ring[i] * 2 + ring[(i + 1) % RING]) / 4
                for i in range(RING)
            ]
        self.ring = ring

    def along(self, distance):
        side = 1 if distance >= 0 else -1
        left = abs(distance)
        for step in range(RING):
            start = self.ring[(step * side) % RING]
            end = self.ring[((step + 1) * side) % RING]
            length = (end - start).length
            if left <= length:
                return start.lerp(end, left / length)
            left -= length
        raise ValueError(distance)


class Costume:
    def __init__(self):
        self.mesh = bmesh.new()
        self.uv = self.mesh.loops.layers.uv.new("UV")
        self.part = self.mesh.verts.layers.int.new("part")

    def sheet(self, grid, place, material, part, closed=False):
        rows = [[self.mesh.verts.new(point) for point in row] for row in grid]
        for row in rows:
            for vertex in row:
                vertex[self.part] = part
        count = len(grid[0])
        for i in range(len(grid) - 1):
            for j in range(count if closed else count - 1):
                k = (j + 1) % count
                face = self.mesh.faces.new(
                    (rows[i][j], rows[i + 1][j], rows[i + 1][k], rows[i][k])
                )
                face.material_index = material
                face.smooth = True
                corners = ((i, j), (i + 1, j), (i + 1, j + 1), (i, j + 1))
                for loop, corner in zip(face.loops, corners, strict=True):
                    loop[self.uv].uv = place(*corner)

    def slab(self, grid, normals, thickness, place, material, part, capped=True):
        """Close a sheet's front, back and edges into one solid band."""
        count = len(grid[0])
        rows = [
            [p + n * thickness for p, n in zip(row, facing, strict=True)]
            + list(reversed(row))
            for row, facing in zip(grid, normals, strict=True)
        ]

        def fold(i, j):
            return place(i, j if j < count else 2 * count - 1 - j)

        self.sheet(rows, fold, material, part, closed=True)
        if not capped:
            return
        for row in (rows[0], rows[-1]):
            front, back = row[:count], list(reversed(row[count:]))
            pair = [back, front] if row is rows[0] else [front, back]
            self.sheet(pair, lambda i, j: (j * 0.02, i * 0.02), material, part)

    def tube(self, path, radius, material, part):
        """Sweep a round wire along points that each carry two cross directions."""
        turns = [step / 8 * math.tau for step in range(8)]
        grid = [
            [p + (a * math.cos(t) + b * math.sin(t)) * radius for t in turns]
            for p, a, b in path
        ]
        self.sheet(grid, lambda i, j: (i * 0.1, j * 0.1), material, part, closed=True)


def apron(costume, cloth):
    rows = []
    hung: list[tuple[float, float]] = []
    for i in range(ROWS):
        z = TOP + (BOTTOM - TOP) * i / (ROWS - 1)
        slice_ = [(p.x, p.y) for p in cloth if abs(p.z - z) < 0.02]
        fall = smooth(1.0, 0.8, z)
        outline = Outline(slice_ + hung, 0.011 + 0.008 * fall)
        if z < 1:
            # Leather hangs straight from the widest point above it.
            hung = [(p.x, p.y) for p in Outline(slice_ + hung, 0).ring[::4]]
        half = 0.265 - 0.02 * smooth(1.0, 0.55, z)
        if z > 1.06:
            half = 0.115 + 0.15 * smooth(1.30, 1.06, z)
        drape = smooth(0.98, 0.55, z)
        row = []
        for j in range(COLUMNS):
            across = j / (COLUMNS - 1) * 2 - 1
            s = across * half
            point = outline.along(s)
            way = (point - Vector((0, -0.02))).normalized()
            ripple = 1 + math.cos(s * 42 + 0.6 * math.sin(z * 9))
            grain = 0.0012 * math.sin(z * 70 + s * 31)
            point += way * (0.007 * drape * ripple + grain)
            if min((1 - abs(across)) * half, z - BOTTOM, TOP - z) < 0.02:
                point += way * 0.0022  # A folded hem.
            sag = 0.012 * drape * math.cos(across * 2.4)
            row.append(Vector((point.x, point.y, z - sag)))
        rows.append(row)
    for _ in range(2):
        middle = [
            [
                (rows[i - 1][j] + rows[i][j] * 2 + rows[i + 1][j]) / 4
                for j in range(COLUMNS)
            ]
            for i in range(1, ROWS - 1)
        ]
        rows = [rows[0], *middle, rows[-1]]
    normals = []
    for i in range(ROWS):
        facing = []
        for j in range(COLUMNS):
            across = rows[i][min(j + 1, COLUMNS - 1)] - rows[i][max(j - 1, 0)]
            down = rows[min(i + 1, ROWS - 1)][j] - rows[max(i - 1, 0)][j]
            normal = across.cross(down).normalized()
            outward = Vector((rows[i][j].x, rows[i][j].y + 0.02, 0))
            facing.append(normal if normal.dot(outward) > 0 else -normal)
        normals.append(facing)
    costume.slab(
        rows,
        normals,
        0.0035,
        lambda i, j: (j / (COLUMNS - 1) * 2.9, i / (ROWS - 1) * 4.4),
        LEATHER,
        APRON,
    )


def belt(costume, cloth):
    bands = []
    for step in range(5):
        z = 1.022 + 0.045 * step / 4
        slice_ = [(p.x, p.y) for p in cloth if abs(p.z - z) < 0.02]
        ring = Outline(slice_, 0.0205).ring[::3]
        bands.append([Vector((p.x, p.y, z)) for p in ring])
    count = len(bands[0])
    grid = [[band[j % count] for band in bands] for j in range(count + 1)]
    normals = [[Vector((p.x, p.y + 0.02, 0)).normalized() for p in row] for row in grid]
    costume.slab(
        grid,
        normals,
        0.004,
        lambda i, j: (i * 0.06, j * 0.085),
        LEATHER,
        BELT,
        capped=False,
    )
    front = min(p.y for row in grid for p in row) - 0.007
    middle = 1.0445
    path = []
    for step in range(33):
        angle = step / 32 * math.tau
        x, z = (
            math.copysign(abs(turn) ** 0.45, turn)
            for turn in (math.cos(angle), math.sin(angle))
        )
        centre = Vector((0.031 * x, front, middle + 0.031 * z))
        path.append((centre, Vector((x, 0, z)).normalized(), Vector((0, 1, 0))))
    costume.tube(path, 0.0042, BRASS, BELT)
    pin = [Vector((x, front - 0.003, middle)) for x in (-0.03, -0.01, 0.01, 0.03)]
    axes = Vector((0, 1, 0)), Vector((0, 0, 1))
    costume.tube([(p, *axes) for p in pin], 0.003, BRASS, BELT)


def straps(costume, surface):
    for side in (1, -1):
        points = []
        for step in range(71):
            u = step / 70
            angle = math.radians(8 + u * 246)
            x = side * (0.098 - 0.012 * smooth(0, 0.35, u) - 0.23 * smooth(0.5, 1, u))
            centre = Vector((x, 0, 1.31))
            way = Vector((0, -math.cos(angle), math.sin(angle)))
            hit = surface.ray_cast(centre + way * 0.5, -way, 0.5)[0]
            if hit is None:
                continue
            point = hit + way * (0.008 if side > 0 else 0.012)
            if point.z > (TOP - 0.03 if point.y < 0 else 1.04):
                points.append(point)
        for _ in range(5):
            middle = [
                (points[i - 1] + points[i] * 2 + points[i + 1]) / 4
                for i in range(1, len(points) - 1)
            ]
            points = [points[0], *middle, points[-1]]
        grid, normals = [], []
        for i, point in enumerate(points):
            ahead = points[min(i + 1, len(points) - 1)] - points[max(i - 1, 0)]
            along = ahead.normalized()
            outward = (point - Vector((point.x * 0.6, 0, 1.27))).normalized()
            across = along.cross(outward).normalized()
            normal = across.cross(along).normalized()
            grid.append([point + across * w for w in (-0.016, -0.0055, 0.0055, 0.016)])
            normals.append([normal] * 4)
        costume.slab(
            grid,
            normals,
            0.0035,
            lambda i, j: (i * 0.06, j * 0.09),
            LEATHER,
            STRAP,
        )
        rivet = bmesh.ops.create_uvsphere(
            costume.mesh, u_segments=12, v_segments=8, radius=0.0085
        )["verts"]
        for vertex in rivet:
            vertex.co.y *= 0.45
            vertex.co += points[1] + Vector((0, -0.007, -0.004))
            vertex[costume.part] = STRAP
        for face in {face for vertex in rivet for face in vertex.link_faces}:
            face.material_index = BRASS
            face.smooth = True


def wraps(costume, cloth):
    """Wind wool strips over the elasticated ankles and into the shoes."""
    for side in (1, -1):
        leg = [p for p in cloth if p.x * side > 0]
        rows = []
        for i in range(70):
            z = 0.085 + 0.29 * i / 69
            # The knitted cuff has few vertices, so take the nearest band of cloth.
            close = sorted(leg, key=lambda p: abs(p.z - z))[:60]
            near = [(p.x, p.y) for p in close]
            outline = Outline(near, 0.006)
            row = []
            for j, point in enumerate(outline.ring[::5]):
                turn = j / (RING / 5)
                # Each strip overlaps the one below it as it climbs the calf.
                lap = (z / 0.036 + side * turn) % 1
                way = (point - outline.centre).normalized()
                edge = 0.0035 * smooth(0, 0.12, lap) * (1 - 0.75 * lap)
                spot = point + way * edge
                row.append(Vector((spot.x, spot.y, z)))
            rows.append(row)
        costume.sheet(
            rows,
            lambda i, j: (j / (RING / 5) * 2, i / 69 * 1.8),
            WOOL,
            WRAP,
            closed=True,
        )


def skin(thing, parts, shirt, trousers):
    """Follow the shirt above the belt, the thighs below it and trousers at the ankle."""
    trees = {}
    for name, source in (("torso", shirt), ("legs", trousers)):
        trees[name] = KDTree(len(source)), source
        for index, (point, _) in enumerate(source):
            trees[name][0].insert(point, index)
        trees[name][0].balance()
    for index, vertex in enumerate(thing.data.vertices):
        part = parts[index]
        tree, source = trees["legs" if part == WRAP else "torso"]
        spot = vertex.co.copy()
        if part == BELT:
            spot.z = 1.045
        bones: dict[str, float] = {}
        for _, nearest, distance in tree.find_n(spot, 24):
            for bone, weight in source[nearest][1].items():
                share = weight / (distance + 0.02)
                bones[bone] = bones.get(bone, 0) + share
        total = sum(bones.values())
        bones = {bone: weight / total for bone, weight in bones.items()}
        if part == APRON:
            thigh = 0.97 * smooth(0.96, 0.76, vertex.co.z)
            left = smooth(-0.10, 0.10, vertex.co.x)
            upper = smooth(0.88, 1.02, vertex.co.z)
            bones = {bone: weight * upper for bone, weight in bones.items()}
            for bone, weight in (
                ("pelvis", 1 - thigh),
                ("thigh_l", thigh * left),
                ("thigh_r", thigh * (1 - left)),
            ):
                bones[bone] = bones.get(bone, 0) + weight * (1 - upper)
        strongest = sorted(bones.items(), key=lambda pair: -pair[1])[:8]
        total = sum(weight for _, weight in strongest)
        for bone, weight in strongest:
            if weight / total > 0.002:
                group = thing.vertex_groups.get(bone) or thing.vertex_groups.new(
                    name=bone
                )
                group.add([index], weight / total, "REPLACE")


def export(rig, body, thing):
    """Export in centimetres, so Unreal's root bone carries no hidden scale."""
    placed = rig.matrix_world.copy()
    rig.parent = None
    rig.matrix_world = placed
    body.parent = None
    bpy.ops.object.select_all(action="DESELECT")
    bpy.context.view_layer.objects.active = rig
    rig.select_set(True)
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    bpy.context.scene.unit_settings.scale_length = 0.01
    rig.scale = (100, 100, 100)
    bpy.ops.object.transform_apply(location=True, rotation=False, scale=True)
    thing.data.transform(Matrix.Scale(100, 4))
    thing.parent = rig
    thing.modifiers.new("Skin", "ARMATURE").object = rig
    missing = {g.name for g in thing.vertex_groups} - set(rig.data.bones.keys())
    assert not missing, missing
    thing.select_set(True)
    bpy.ops.export_scene.fbx(
        filepath=str(BUILD / "SmithApron.fbx"),
        use_selection=True,
        object_types={"ARMATURE", "MESH"},
        add_leaf_bones=False,
        bake_anim=False,
        mesh_smooth_type="FACE",
        axis_forward="-Y",
        axis_up="Z",
        use_armature_deform_only=False,
    )


def main():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    rig, body = load("SKM_MHC_Smith_BodyMesh")
    shirt = load("Shirt")[1]
    trousers = load("Trousers")[1]
    shirt_weights, trouser_weights = weights(shirt), weights(trousers)
    cloth = [point for point, _ in shirt_weights + trouser_weights]
    solid = bmesh.new()
    for thing in (shirt, body):
        copy = thing.data.copy()
        copy.transform(thing.matrix_world)
        solid.from_mesh(copy)
    costume = Costume()
    apron(costume, cloth)
    belt(costume, cloth)
    straps(costume, BVHTree.FromBMesh(solid))
    wraps(costume, [point for point, _ in trouser_weights])
    bmesh.ops.recalc_face_normals(costume.mesh, faces=costume.mesh.faces)
    parts = [vertex[costume.part] for vertex in costume.mesh.verts]
    mesh = bpy.data.meshes.new("SmithApron")
    costume.mesh.to_mesh(mesh)
    for name in ("Leather", "Brass", "Wool"):
        mesh.materials.append(bpy.data.materials.new(name))
    thing = bpy.data.objects.new("SmithApron", mesh)
    bpy.context.scene.collection.objects.link(thing)
    skin(thing, parts, shirt_weights, trouser_weights)
    export(rig, body, thing)
    print(
        f"APRON {len(mesh.vertices)} vertices, hem {min(p.z for p, _ in trouser_weights):.3f} m"
    )


sys.dont_write_bytecode = True
main()
