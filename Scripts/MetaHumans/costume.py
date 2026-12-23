"""Make a character's costume pieces around the dressed body.

List the pieces in characters.json. PIECES at the end maps each name to its maker.
Heights below suit the first smith. Figure maps them onto any other body by its joints.

Lengths are in metres until export. Everyone faces -Y with their left side towards +X.
"""

import math
import sys
from collections.abc import Callable
from pathlib import Path

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector, geometry
from mathutils.bvhtree import BVHTree
from mathutils.kdtree import KDTree

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from MetaHumans.cast import BUILD, character  # noqa: E402

MATERIALS = "Leather", "Brass", "Wool", "Embroidery", "Linen"
LEATHER, BRASS, WOOL, EMBROIDERY, LINEN = range(5)
APRON, BELT, STRAP, WRAP, MANTLE, TUNIC, BANDAGE, VEST = range(8)
# Joint heights of the body the pieces were drawn for.
STANDARD = {
    "calf_l": 0.512,
    "pelvis": 0.946,
    "spine_04": 1.224,
    "neck_01": 1.504,
}
TOP, BOTTOM = 1.345, 0.535
ROWS, COLUMNS = 82, 49
RING = 240
ARMS = tuple(
    "upperarm lowerarm hand thumb index middle ring pinky wrist bicep tricep".split()
)


def smooth(start, end, value):
    amount = max(0.0, min(1.0, (value - start) / (end - start)))
    return amount * amount * (3 - 2 * amount)


def load(folder, name):
    before = set(bpy.data.objects)
    bpy.ops.import_scene.fbx(filepath=str(folder / f"{name}.fbx"), use_anim=False)
    added = set(bpy.data.objects) - before
    (rig,) = (thing for thing in added if thing.type == "ARMATURE")
    (mesh,) = (thing for thing in added if thing.type == "MESH")
    return rig, mesh


def weights(thing, limb=None):
    """Return each vertex's world position and bone weights, for one limb or all but the arms."""
    names = {group.index: group.name for group in thing.vertex_groups}
    points = []
    for vertex in thing.data.vertices:
        bones = {names[group.group]: group.weight for group in vertex.groups}
        if not bones:
            continue
        strongest = max(bones, key=lambda bone: bones[bone])
        if limb:
            if strongest.startswith(limb[0]) and strongest.endswith(limb[1]):
                points.append((thing.matrix_world @ vertex.co, bones))
        elif not strongest.startswith(ARMS):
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
        empty = bpy.data.meshes.new("Costume")
        empty.uv_layers.new(name="UV")
        empty.attributes.new("part", "INT", "POINT")
        self.start(empty)

    def start(self, mesh):
        self.mesh = bmesh.new()
        self.mesh.from_mesh(mesh)
        self.uv = self.mesh.loops.layers.uv["UV"]
        self.part = self.mesh.verts.layers.int["part"]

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


def belt(costume, cloth, gap):
    bands = []
    for step in range(5):
        z = 1.022 + 0.045 * step / 4
        slice_ = [(p.x, p.y) for p in cloth if abs(p.z - z) < 0.02]
        ring = Outline(slice_, gap).ring[::3]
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


def wind(costume, limb, start, length, side, place, material, part, uv):
    """Wind overlapping strips up a limb that runs along Z, then place each point."""
    rows = []
    for i in range(70):
        z = start + length * i / 69
        # A knitted cuff has few vertices, so take the nearest band of points.
        close = sorted(limb, key=lambda p: abs(p.z - z))[:60]
        outline = Outline([(p.x, p.y) for p in close], 0.006)
        row = []
        for j, point in enumerate(outline.ring[::5]):
            turn = j / (RING / 5)
            # Each strip overlaps the one below it.
            lap = (z / 0.036 + side * turn) % 1
            way = (point - outline.centre).normalized()
            edge = 0.0035 * smooth(0, 0.12, lap) * (1 - 0.75 * lap)
            spot = point + way * edge
            row.append(place(Vector((spot.x, spot.y, z))))
        rows.append(row)
    across, along = uv
    costume.sheet(
        rows,
        lambda i, j: (j / (RING / 5) * across, i / 69 * along),
        material,
        part,
        closed=True,
    )


def wraps(costume, cloth):
    """Wind wool strips over the elasticated ankles and into the shoes."""
    for side in (1, -1):
        leg = [p for p in cloth if p.x * side > 0]
        wind(costume, leg, 0.085, 0.29, side, lambda p: p, WOOL, WRAP, (2, 1.8))


def bandage(costume, figure):
    """Wind linen around the right forearm, from the wrist to below the elbow."""
    elbow, wrist = figure.joint("lowerarm_r"), figure.joint("hand_r")
    turn = (elbow - wrist).to_track_quat("Z", "Y")
    span = (elbow - wrist).length
    limb = [turn.inverted() @ (point - wrist) for point, _ in figure.forearm]
    wind(
        costume,
        limb,
        0.015,
        span * 0.62,
        1,
        lambda p: wrist + turn @ p,
        LINEN,
        BANDAGE,
        (1, 1),
    )


def tunic(costume, figure, top=1.43):
    """Wrap a sleeveless, belted tunic around the shirt from the chest to the thighs."""
    rows, columns = round((top - 0.79) * 112.5), RING // 2
    grid = []
    hung: list[tuple[float, float]] = []
    for i in range(rows):
        z = top + (0.79 - top) * i / (rows - 1)
        slice_ = [(p.x, p.y) for p in figure.cloth if abs(p.z - z) < 0.02]
        waist = math.exp(-(((z - 1.045) / 0.035) ** 2))
        skirt = smooth(1.03, 0.82, z)
        gap = 0.013 - 0.005 * waist + 0.017 * skirt
        gap -= 0.012 * smooth(1.36, 1.43, z)
        outline = Outline(slice_ + (hung if z < 1.0 else []), gap)
        if z < 1.0:
            hung = [(p.x, p.y) for p in Outline(slice_ + hung, 0).ring[::4]]
        row = []
        for j, point in enumerate(outline.ring[::2]):
            turn = j / columns * math.tau
            way = (point - outline.centre).normalized()
            # Gathers spread from the belt in both directions.
            near = smooth(0.16, 0.02, abs(z - 1.045)) * (1 - waist)
            fold = 0.0035 * near * math.sin(turn * 23 + 2 * math.sin(turn * 3))
            fold += 0.007 * skirt * math.sin(turn * 11 + 1.3 * math.sin(turn * 2))
            point = point + way * fold
            row.append(Vector((point.x, point.y, z)))
        grid.append(row)
    inside = [Vector((p.x * 0.97, p.y * 0.97, p.z + 0.004)) for p in grid[-1]]
    # Close the top, so that a mantle cannot slip down behind it.
    lid = [Vector((p.x * 0.4, p.y * 0.4, p.z + 0.015)) for p in grid[0]]
    costume.sheet(
        [lid, *grid, inside],
        lambda i, j: (j / columns * 6, i * 0.05),
        WOOL,
        TUNIC,
        closed=True,
    )
    worn = [p for row in grid for p in row]
    figure.cloth += worn
    figure.torso += worn
    figure.belted = 0.006


def trim(cloth, field):
    """Cut a triangle mesh along a smooth value at each vertex and keep the negative side."""
    value = {vertex: field(vertex) for vertex in cloth.verts}
    for vertex, amount in value.items():
        if abs(amount) < 1e-4:
            value[vertex] = -1e-4
    for edge in list(cloth.edges):
        a, b = edge.verts
        if value[a] * value[b] < 0:
            share = value[a] / (value[a] - value[b])
            _, cut = bmesh.utils.edge_split(edge, a, share)
            value[cut] = 0.0
    for face in list(cloth.faces):
        ends = [vertex for vertex in face.verts if value[vertex] == 0]
        if len(ends) == 2:
            bmesh.utils.face_split(face, *ends)
    gone = [face for face in cloth.faces if any(value[v] > 0 for v in face.verts)]
    bmesh.ops.delete(cloth, geom=gone, context="FACES")
    bmesh.ops.triangulate(cloth, faces=cloth.faces)


def largest(cloth):
    """Drop buttons, linings and other loose parts."""
    left = set(cloth.verts)
    best: set[bmesh.types.BMVert] = set()
    while left:
        found, edge = set(), [left.pop()]
        while edge:
            vertex = edge.pop()
            found.add(vertex)
            for link in vertex.link_edges:
                other = link.other_vert(vertex)
                if other in left:
                    left.remove(other)
                    edge.append(other)
        best = max(best, found, key=len)
    rest = [vertex for vertex in cloth.verts if vertex not in best]
    bmesh.ops.delete(cloth, geom=rest, context="VERTS")


def even(cloth, passes, bound=False):
    """Relax the cloth, either inside its edges or along them."""
    for _ in range(passes):
        moved = {}
        for vertex in cloth.verts:
            links = [e for e in vertex.link_edges if e.is_boundary == bound]
            if vertex.is_boundary == bound and links:
                near = [e.other_vert(vertex).co for e in links]
                middle = sum(near, Vector()) / len(near)
                moved[vertex] = vertex.co.lerp(middle, 0.5)
        for vertex, place in moved.items():
            vertex.co = place


def vest(costume, figure):
    """Cut a V-necked waistcoat from the shirt's own shape, with a skirt below the belt."""
    tunic(costume, figure, 1.06)
    thing = figure.garment
    names = {group.index: group.name for group in thing.vertex_groups}
    cloth = bmesh.new()
    cloth.from_mesh(thing.data)
    sleeve = cloth.verts.layers.float.new("sleeve")
    skin_ = cloth.verts.layers.deform.active
    for vertex in cloth.verts:
        vertex[sleeve] = sum(
            weight for g, weight in vertex[skin_].items() if names[g].startswith(ARMS)
        )
        spot = thing.matrix_world @ vertex.co
        spot.z = figure.scaled(spot.z, *figure.heights)
        vertex.co = spot
    bmesh.ops.remove_doubles(cloth, verts=cloth.verts, dist=1e-5)
    bmesh.ops.triangulate(cloth, faces=cloth.faces)
    largest(cloth)
    for _ in range(8):
        near = {
            v: sum(e.other_vert(v)[sleeve] for e in v.link_edges) / len(v.link_edges)
            for v in cloth.verts
        }
        for vertex, amount in near.items():
            vertex[sleeve] = amount
    trim(cloth, lambda v: v[sleeve] - 0.3)
    trim(cloth, lambda v: 1.03 - v.co.z)
    # The neck opens in a V at the front and follows the collar behind.
    trim(
        cloth,
        lambda v: v.co.z
        - (
            1.505
            - (0.235 - 2.2 * min(abs(v.co.x), 0.107)) * smooth(0.02, -0.05, v.co.y)
        ),
    )
    largest(cloth)
    even(cloth, 10, bound=True)
    even(cloth, 6)
    cloth.normal_update()
    out = {vertex: vertex.normal.copy() for vertex in cloth.verts}
    for vertex, way in out.items():
        vertex.co += way * 0.010
    made = {}
    for vertex in cloth.verts:
        made[vertex] = costume.mesh.verts.new(vertex.co)
        made[vertex][costume.part] = VEST

    def add(corners, material):
        face = costume.mesh.faces.new(corners)
        face.material_index = material
        face.smooth = True
        turns = [math.atan2(v.co.x, -v.co.y) for v in corners]
        for loop, turn in zip(face.loops, turns, strict=True):
            if max(turns) - turn > math.pi:
                turn += math.tau
            loop[costume.uv].uv = turn / math.tau * 6, loop.vert.co.z * 5.5

    for face in cloth.faces:
        add([made[vertex] for vertex in face.verts], WOOL)
    # Bind the open edges in leather, which also hides the cloth's thickness.
    left = {edge for edge in cloth.edges if edge.is_boundary}
    while left:
        edge = left.pop()
        loop = [edge.verts[0], edge.verts[1]]
        while loop[-1] is not loop[0]:
            step = next((e for e in loop[-1].link_edges if e in left), None)
            if step is None:
                break
            left.remove(step)
            loop.append(step.other_vert(loop[-1]))
        if len(loop) < 20 or max(v.co.z for v in loop) < 1.06:
            continue
        path = []
        for i, vertex in enumerate(loop):
            before, after = loop[i - 1 if i else -2], loop[(i + 1) % (len(loop) - 1)]
            along = (after.co - before.co).normalized()
            across = along.cross(out[vertex]).normalized()
            way = across.cross(along).normalized()
            path.append((vertex.co - way * 0.004, across * 0.8, way * 1.2))
        costume.tube(path, 0.0065, LEATHER, VEST)
    worn = [vertex.co.copy() for vertex in cloth.verts]
    figure.cloth += worn
    figure.torso += worn


def baldric(costume, figure):
    """Run a flat strap from the right shoulder, across the chest, to the left hip."""
    top, hip = Vector((-0.115, 0, 1.47)), Vector((0.165, 0, 1.03))
    along = (hip - top).normalized()
    across = Vector((-along.z, 0, along.x))
    bands = []
    for step in range(4):
        shift = top + across * (0.036 * step / 3 - 0.018)
        slice_ = [
            ((p - shift).dot(along), p.y)
            for p in figure.torso
            if abs((p - shift).dot(across)) < 0.018 and p.z > 0.9
        ]
        ring = Outline(slice_, 0.012).ring[::3]
        bands.append([shift + along * p.x + Vector((0, p.y, 0)) for p in ring])
    count = len(bands[0])
    grid = [[band[j % count] for band in bands] for j in range(count + 1)]
    middle = sum((row[0] for row in grid), Vector()) / len(grid)
    normals = []
    for row in grid:
        way = row[0] - middle
        way -= across * way.dot(across)
        normals.append([way.normalized()] * len(row))
    costume.slab(
        grid,
        normals,
        0.0035,
        lambda i, j: (i * 0.06, j * 0.07),
        LEATHER,
        STRAP,
        capped=False,
    )


def shell(points, bottom, top):
    """Wrap one smooth surface around layered clothes. Draped cloth snags between them."""
    grid = []
    for i in range(int((top - bottom) / 0.01) + 1):
        z = bottom + 0.01 * i
        slice_ = [(p.x, p.y) for p in points if abs(p.z - z) < 0.012]
        ring = Outline(slice_, 0.010, passes=10).ring[::3]
        grid.append([Vector((p.x, p.y, z)) for p in ring])
    count = len(grid[0])
    mesh = bpy.data.meshes.new("Shell")
    mesh.from_pydata(
        [p for row in grid for p in row],
        [],
        [
            (
                i * count + j,
                i * count + (j + 1) % count,
                (i + 1) * count + (j + 1) % count,
                (i + 1) * count + j,
            )
            for i in range(len(grid) - 1)
            for j in range(count)
        ],
    )
    return mesh


def drape(solid, start, rest, faces, pinned, frames=80):
    """Drop a cloth over the posed figure and return its settled points."""
    scene = bpy.context.scene
    scene.frame_start, scene.frame_end = 1, frames
    block = bpy.data.objects.new("Solid", solid)
    scene.collection.objects.link(block)
    block.modifiers.new("Collision", "COLLISION")
    block.collision.thickness_outer = 0.006
    block.collision.cloth_friction = 8
    mesh = bpy.data.meshes.new("Cloth")
    mesh.from_pydata(rest, [], faces)
    thing = bpy.data.objects.new("Cloth", mesh)
    scene.collection.objects.link(thing)
    thing.shape_key_add(name="Rest")
    lifted = thing.shape_key_add(name="Start")
    for point, place in zip(lifted.data, start, strict=True):
        point.co = place
    lifted.value = 1
    thing.vertex_groups.new(name="Pin").add(pinned, 1, "REPLACE")
    cloth = thing.modifiers.new("Cloth", "CLOTH")
    cloth.point_cache.frame_end = frames
    made = cloth.settings
    made.quality = 6
    made.mass = 0.35
    made.air_damping = 5
    made.tension_stiffness = made.compression_stiffness = 25
    made.shear_stiffness = 12
    made.bending_stiffness = 12
    made.vertex_group_mass = "Pin"
    made.rest_shape_key = thing.data.shape_keys.key_blocks["Rest"]
    touch = cloth.collision_settings
    touch.collision_quality = 3
    touch.distance_min = 0.006
    touch.use_self_collision = True
    touch.self_distance_min = 0.005
    for frame in range(1, frames + 1):
        scene.frame_set(frame)
    settled = thing.evaluated_get(bpy.context.evaluated_depsgraph_get())
    points = [vertex.co.copy() for vertex in settled.data.vertices]
    for finished in (thing, block):
        bpy.data.objects.remove(finished)
    return points


def mantle(costume, figure, length=0.40, sweep=0.58, lift=0.0):
    """Drape a short embroidered cape, then fasten it with a brooch.

    Lift the neckline on a slim body, or it settles out on the shoulders.
    """
    rows, columns = 24, 120
    base = figure.moves["neck_01"] @ figure.joint("neck_01")
    base.z += lift
    high = [(p.x, p.y) for p in figure.posed if abs(p.z - base.z + 0.02) < 0.015]
    collar = Outline(high, 0.016, passes=30)
    ring = [collar.ring[int(j / columns * RING) % RING] for j in range(columns)]
    # Blend neighbouring samples, because the outline has its own spacing.
    for _ in range(12):
        ring = [
            (ring[j - 1] + ring[j] * 2 + ring[(j + 1) % columns]) / 4
            for j in range(columns)
        ]
    figure.tuck(costume)
    worn = [vertex.co for vertex in figure.solid.vertices]
    worn += [
        figure.move(bones) @ vertex.co
        for vertex, bones in zip(costume.mesh.verts, figure.bound, strict=True)
    ]
    top = min(base.z + 0.02, max(p.z for p in figure.posed) - 0.02)
    solid = shell(worn, base.z - 0.62, top)
    around = BVHTree.FromPolygons(
        [vertex.co for vertex in solid.vertices],
        [face.vertices for face in solid.polygons],
    )
    rest, start = [], []
    for i in range(rows):
        s = length * i / (rows - 1)
        for j, point in enumerate(ring):
            way = (point - collar.centre).normalized()
            front = max(0.0, -way.y)
            # The neckline dips at the front and rides up behind.
            z = base.z - 0.005 - 0.045 * front**2 + 0.012 * max(0.0, way.y)
            if i == 0:
                # Start outside the chest, wherever the neckline dips.
                far = Vector((*(collar.centre + way * 0.5), z))
                hit = around.ray_cast(far, Vector((-way.x, -way.y, 0)), 0.5)[0]
                reach = (point - collar.centre).length
                if hit:
                    reach = max(reach, (hit.xy - collar.centre).length + 0.012)
                point = ring[j] = collar.centre + way * reach
            flat = point + way * s * sweep
            rest.append(Vector((flat.x, flat.y, z - s * math.sqrt(1 - sweep**2))))
            wide = point + way * s * 0.97
            start.append(Vector((wide.x, wide.y, z + 0.05 * smooth(0, 0.1, s))))
    faces = [
        (
            i * columns + j,
            (i + 1) * columns + j,
            (i + 1) * columns + (j + 1) % columns,
            i * columns + (j + 1) % columns,
        )
        for i in range(rows - 1)
        for j in range(columns)
    ]
    flat = drape(solid, start, rest, faces, list(range(columns)))
    flat, rows, columns = refine(flat, rows, columns)
    for _ in range(3):
        flat = soften(flat, rows, columns)
    grid = [flat[i * columns : (i + 1) * columns] for i in range(rows)]

    def normal(i, j):
        around = grid[i][(j + 1) % columns] - grid[i][j - 1]
        down = grid[min(i + 1, rows - 1)][j] - grid[max(i - 1, 0)][j]
        return down.cross(around).normalized()

    inside = [
        [grid[i][j] - normal(i, j) * 0.004 for j in range(columns)] for i in range(rows)
    ]

    def border(i, j):
        # Only the bottom quarter of the swatch carries the embroidered hem.
        up = length * (rows - 1 - i) / (rows - 1) / 0.18
        plain = 0.36 + abs((up - 0.36) % 1.1 - 0.55)
        return j / columns * 11, up if up < 0.36 else plain

    costume.sheet(grid, border, EMBROIDERY, MANTLE, closed=True)
    costume.sheet(
        [grid[-1], *reversed(inside)],
        lambda i, j: (j / columns * 11, i / rows * 2),
        WOOL,
        MANTLE,
        closed=True,
    )
    # A thick rolled neckline hides the pinned edge.
    neck = [grid[1][j % columns] for j in range(0, columns + 1, 3)]
    centre = sum(neck[:-1], Vector()) / (len(neck) - 1)
    roll = []
    for point in neck:
        out = Vector((point.x - centre.x, point.y - centre.y, 0)).normalized()
        roll.append((point + Vector((0, 0, 0.004)), out * 0.8, Vector((0, 0, 1.25))))
    costume.tube(roll, 0.011, WOOL, MANTLE)
    pin = int(rows * 0.42)
    face = sum((normal(i, 0) for i in range(pin - 3, pin + 4)), Vector())
    brooch(costume, grid[pin][0], face.normalized())


def refine(points, rows, columns):
    """Double a closed sheet's detail in both directions."""
    grid = [points[i * columns : (i + 1) * columns] for i in range(rows)]
    grid = [
        [
            p
            for j in range(columns)
            for p in (row[j], (row[j] + row[(j + 1) % columns]) / 2)
        ]
        for row in grid
    ]
    fine = [grid[0]]
    for above, below in zip(grid, grid[1:], strict=False):
        fine += [[(a + b) / 2 for a, b in zip(above, below, strict=True)], below]
    return [p for row in fine for p in row], len(fine), columns * 2


def soften(points, rows, columns):
    done = list(points)
    for i in range(1, rows):
        for j in range(columns):
            here = i * columns + j
            near = points[i * columns + (j - 1) % columns]
            near = near + points[i * columns + (j + 1) % columns]
            near = near + points[here - columns]
            if i < rows - 1:
                near = near + points[here + columns]
            done[here] = points[here].lerp(near / (4 if i < rows - 1 else 3), 0.3)
    return done


def brooch(costume, spot, facing):
    """Turn a round brass clasp with a dark channel and a raised diamond."""
    side = facing.cross(Vector((0, 0, 1))).normalized()
    up = side.cross(facing)

    def turned(profile, count, material):
        rows = []
        for depth, radius in profile:
            row = []
            for k in range(count):
                angle = k / count * math.tau
                way = side * math.cos(angle) + up * math.sin(angle)
                row.append(spot + facing * depth + way * radius)
            rows.append(row)
        costume.sheet(
            rows,
            lambda i, j: (j / count, i * 0.05),
            material,
            MANTLE,
            closed=True,
        )

    rim = [(-0.014, 0.033), (0.008, 0.0384), (0.0135, 0.0379), (0.0173, 0.0355)]
    turned([*rim, (0.018, 0.033), (0.017, 0.0314), (0.0128, 0.030)], 48, BRASS)
    turned([(0.0126, 0.031), (0.0137, 0.0001)], 48, LEATHER)
    turned([(0.0133, 0.027), (0.0162, 0.025), (0.0173, 0.0001)], 48, BRASS)
    turned([(0.017, 0.0194), (0.0192, 0.0171), (0.0252, 0.0001)], 4, BRASS)


class Figure:
    """The dressed body in its bind pose, and how it stands in the idle."""

    def __init__(self, folder, cut):
        self.cut = cut  # How this character's mantle differs.
        self.rig, self.body = load(folder, "Body")
        dressed = {"Body": (self.rig, self.body)}
        for name in ("Shirt", "Trousers"):
            dressed[name] = load(folder, name)
        own = [0.0, *(self.joint(bone).z for bone in STANDARD)]
        self.heights = own, [0.0, *STANDARD.values()]
        shirt = weights(dressed["Shirt"][1])
        self.shirt = self.standard(shirt)
        self.trousers = self.standard(weights(dressed["Trousers"][1]))
        self.garment = dressed["Shirt"][1]
        self.sleeved = weights(self.garment, ("", ""))
        self.forearm = weights(self.body, ("lowerarm", "_r"))
        self.torso = [point for point, _ in self.shirt]
        self.cloth = self.torso + [point for point, _ in self.trousers]
        solid = self.joined(dressed, ("Shirt", "Body"))
        for vertex in solid.verts:
            vertex.co.z = self.scaled(vertex.co.z, *self.heights)
        self.surface = BVHTree.FromBMesh(solid)
        self.moves = self.stand(folder, [rig for rig, _ in dressed.values()])
        # A mantle only touches the shirt, so leave the hands and legs out.
        self.solid = bpy.data.meshes.new("Solid")
        self.joined(dressed, ("Shirt",)).to_mesh(self.solid)
        self.upright = [(self.move(bones) @ point, bones) for point, bones in shirt]
        self.posed = [point for point, _ in self.upright]
        self.belted = 0.0205  # Clears an apron. A tunic brings the belt closer.
        self.bound: list[dict[str, float]] = []

    def joint(self, bone):
        return self.rig.matrix_world @ self.rig.data.bones[bone].head_local

    @staticmethod
    def scaled(z, start, end):
        """Map a height between two bodies, continuing the last slope above the neck."""
        if z > start[-1]:
            return end[-1] + z - start[-1]
        return float(np.interp(z, start, end))

    def standard(self, source):
        return [
            (Vector((p.x, p.y, self.scaled(p.z, *self.heights))), bones)
            for p, bones in source
        ]

    @staticmethod
    def joined(dressed, names):
        solid = bmesh.new()
        graph = bpy.context.evaluated_depsgraph_get()
        for name in names:
            thing = dressed[name][1].evaluated_get(graph)
            copy = thing.to_mesh().copy()
            copy.transform(thing.matrix_world)
            solid.from_mesh(copy)
        return solid

    @staticmethod
    def stand(folder, rigs):
        """Pose every rig from the idle and return how each bone moved."""
        before = set(bpy.data.objects)
        bpy.ops.import_scene.fbx(filepath=str(folder / "Idle.fbx"))
        added = set(bpy.data.objects) - before
        (source,) = (thing for thing in added if thing.type == "ARMATURE")
        bpy.context.scene.frame_set(30)
        bpy.context.view_layer.update()
        turns = {
            bone.name: bone.matrix_basis.to_quaternion() for bone in source.pose.bones
        }
        for rig in rigs:
            for bone in rig.pose.bones:
                if bone.name in turns:
                    bone.rotation_mode = "QUATERNION"
                    bone.rotation_quaternion = turns[bone.name]
        for thing in added:
            bpy.data.objects.remove(thing)
        bpy.context.view_layer.update()
        rig = rigs[0]
        world = rig.matrix_world
        return {
            bone.name: world
            @ bone.matrix
            @ bone.bone.matrix_local.inverted()
            @ world.inverted()
            for bone in rig.pose.bones
        }

    def move(self, bones):
        total = sum(bones.values())
        mixed = np.zeros((4, 4))
        for bone, weight in bones.items():
            mixed += np.array(self.moves[bone]) * (weight / total)
        return Matrix(mixed.tolist())

    def bind(self, costume):
        """Skin the newest piece and fit it to this body's bind pose."""
        torso, legs = tree(self.shirt), tree(self.trousers)
        upright, forearm = tree(self.upright), tree(self.forearm)
        sleeved = tree(self.sleeved)
        costume.mesh.verts.ensure_lookup_table()
        for vertex in costume.mesh.verts[len(self.bound) :]:
            part, spot = vertex[costume.part], vertex.co.copy()
            if part == MANTLE:
                bones = nearby(upright, self.upright, spot, 160)
                vertex.co = self.move(bones).inverted() @ spot
            elif part == BANDAGE:
                bones = nearby(forearm, self.forearm, spot)
            elif part == VEST:
                vertex.co.z = self.scaled(spot.z, *reversed(self.heights))
                bones = nearby(sleeved, self.sleeved, vertex.co, 12)
            else:
                if part == BELT:
                    spot.z = 1.045
                if part == WRAP:
                    bones = nearby(legs, self.trousers, spot)
                else:
                    bones = nearby(torso, self.shirt, spot)
                if part in (APRON, TUNIC):
                    bones = hang(bones, vertex.co)
                vertex.co.z = self.scaled(vertex.co.z, *reversed(self.heights))
            self.bound.append(bones)

    def tuck(self, costume):
        """Cut straps off beneath the mantle, where they would snag it."""
        top = self.scaled(1.37, *reversed(self.heights))
        costume.mesh.verts.ensure_lookup_table()
        hidden = [
            index
            for index, vertex in enumerate(costume.mesh.verts)
            if vertex[costume.part] == STRAP and vertex.co.z > top
        ]
        gone = set(hidden)
        self.bound = [b for index, b in enumerate(self.bound) if index not in gone]
        bmesh.ops.delete(
            costume.mesh,
            geom=[costume.mesh.verts[index] for index in hidden],
            context="VERTS",
        )
        # Deleting leaves gaps that new vertices would fill, out of step with their bones.
        packed = bpy.data.meshes.new("Packed")
        costume.mesh.to_mesh(packed)
        costume.start(packed)

    def rest(self):
        for bone in self.rig.pose.bones:
            bone.rotation_quaternion = (1, 0, 0, 0)


def tree(source):
    found = KDTree(len(source))
    for index, (point, _) in enumerate(source):
        found.insert(point, index)
    found.balance()
    return found


def nearby(found, source, spot, count=24):
    """Average the bone weights of the closest cloth."""
    bones: dict[str, float] = {}
    for _, nearest, distance in found.find_n(spot, count):
        for bone, weight in source[nearest][1].items():
            bones[bone] = bones.get(bone, 0) + weight / (distance + 0.02)
    total = sum(bones.values())
    return {bone: weight / total for bone, weight in bones.items()}


def hang(bones, spot):
    """Let cloth below the belt follow the thighs."""
    thigh = 0.97 * smooth(0.96, 0.76, spot.z)
    left = smooth(-0.10, 0.10, spot.x)
    upper = smooth(0.88, 1.02, spot.z)
    bones = {bone: weight * upper for bone, weight in bones.items()}
    for bone, weight in (
        ("pelvis", 1 - thigh),
        ("thigh_l", thigh * left),
        ("thigh_r", thigh * (1 - left)),
    ):
        bones[bone] = bones.get(bone, 0) + weight * (1 - upper)
    return bones


def skin(thing, bound):
    for index, bones in enumerate(bound):
        strongest = sorted(bones.items(), key=lambda pair: -pair[1])[:8]
        total = sum(weight for _, weight in strongest)
        for bone, weight in strongest:
            if weight / total > 0.002:
                group = thing.vertex_groups.get(bone) or thing.vertex_groups.new(
                    name=bone
                )
                group.add([index], weight / total, "REPLACE")


def export(rig, body, thing, folder):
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
        filepath=str(folder / "Costume.fbx"),
        use_selection=True,
        object_types={"ARMATURE", "MESH"},
        add_leaf_bones=False,
        bake_anim=False,
        mesh_smooth_type="FACE",
        axis_forward="-Y",
        axis_up="Z",
        use_armature_deform_only=False,
    )


PIECES: dict[str, Callable[[Costume, Figure], None]] = {
    "apron": lambda costume, figure: apron(costume, figure.cloth),
    "belt": lambda costume, figure: belt(costume, figure.cloth, figure.belted),
    "straps": lambda costume, figure: straps(costume, figure.surface),
    "wraps": lambda costume, figure: wraps(costume, [p for p, _ in figure.trousers]),
    "tunic": tunic,
    "vest": vest,
    "baldric": baldric,
    "bandage": bandage,
    "mantle": lambda costume, figure: mantle(costume, figure, **figure.cut),
}


def main():
    name, entry = character(" ".join(sys.argv))
    bpy.ops.wm.read_factory_settings(use_empty=True)
    figure = Figure(BUILD / name, entry.get("mantle", {}))
    costume = Costume()
    for piece in entry["costume"]:
        PIECES[piece](costume, figure)
        figure.bind(costume)
    figure.rest()
    bmesh.ops.recalc_face_normals(costume.mesh, faces=costume.mesh.faces)
    mesh = bpy.data.meshes.new("Costume")
    costume.mesh.to_mesh(mesh)
    # An empty material slot would shift the imported ones, so keep only those in use.
    used = sorted({face.material_index for face in mesh.polygons})
    for face in mesh.polygons:
        face.material_index = used.index(face.material_index)
    for index in used:
        mesh.materials.append(bpy.data.materials.new(MATERIALS[index]))
    thing = bpy.data.objects.new("Costume", mesh)
    bpy.context.scene.collection.objects.link(thing)
    skin(thing, figure.bound)
    export(figure.rig, figure.body, thing, BUILD / name)
    print(f"COSTUME {name} {len(mesh.vertices)} vertices")


main()
