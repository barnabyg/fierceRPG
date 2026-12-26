"""Food and drink from Halvar's shelves for the pack studio. Dimensions in centimetres."""

from math import cos, pi, radians, sin

import bpy
from mathutils import Matrix, Vector

from PortraitMaterial import noise_colour


def surface(name, low, high, roughness, scale=20, bump=0.0, metal=0.0):
    """Mottled pigment, with the same noise raised as relief when bump is set (cm)."""
    mat = bpy.data.materials.new(name)
    tree = mat.node_tree
    shader = tree.nodes.get("Principled BSDF")
    shader.inputs["Roughness"].default_value = roughness
    shader.inputs["Metallic"].default_value = metal
    coords = tree.nodes.new("ShaderNodeTexCoord")
    height = noise_colour(
        tree,
        shader,
        coords.outputs["Object"],
        (0.32, low),
        (0.68, high),
        scale=scale,
        detail=5,
    )
    if bump:
        relief = tree.nodes.new("ShaderNodeBump")
        relief.inputs["Distance"].default_value = bump / 100
        tree.links.new(height, relief.inputs["Height"])
        tree.links.new(relief.outputs["Normal"], shader.inputs["Normal"])
    return mat


def loft(name, rings, mat, smooth=True):
    """Skin a run of closed rings and cap both ends."""
    count = len(rings[0])
    verts = [tuple(c / 100 for c in p) for ring in rings for p in ring]
    faces = [tuple(reversed(range(count)))]
    for start in range(0, len(verts) - count, count):
        for i in range(count):
            a, b = start + i, start + (i + 1) % count
            faces.append((a, b, b + count, a + count))
    faces.append(tuple(range(len(verts) - count, len(verts))))
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(verts, [], faces)
    mesh.materials.append(mat)
    for face in mesh.polygons:
        face.use_smooth = smooth and len(face.vertices) == 4
    obj = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(obj)
    return obj


def turned(name, profile, mat, sides=64, wobble=0.0):
    """Turn (height, radius) pairs about Z. Wobble roughens the round by a share of the radius."""
    return loft(
        name,
        [
            [
                (
                    r * (1 + wobble * rough(a, z)) * cos(a),
                    r * (1 + wobble * rough(a, z)) * sin(a),
                    z,
                )
                for a in (2 * pi * i / sides for i in range(sides))
            ]
            for z, r in profile
        ],
        mat,
    )


def rough(angle, z):
    return 0.5 * sin(5 * angle + z) + 0.3 * sin(11 * angle) + 0.2 * sin(23 * angle - z)


def cord(name, points, radius, mat, closed=False):
    curve = bpy.data.curves.new(name, "CURVE")
    curve.dimensions = "3D"
    curve.bevel_depth = radius / 100
    curve.bevel_resolution = 3
    curve.materials.append(mat)
    line = curve.splines.new("POLY")
    line.points.add(len(points) - 1)
    line.use_cyclic_u = closed
    for point, value in zip(line.points, points):
        point.co = (*(Vector(value) / 100), 1)
    obj = bpy.data.objects.new(name, curve)
    bpy.context.collection.objects.link(obj)
    return obj


def ball(place, size, mat):
    bpy.ops.mesh.primitive_uv_sphere_add(
        segments=20, ring_count=12, radius=0.01, location=Vector(place) / 100
    )
    obj = bpy.context.object
    obj.scale = size if isinstance(size, tuple) else (size,) * 3
    obj.data.materials.append(mat)
    for face in obj.data.polygons:
        face.use_smooth = True
    return obj


def leaf(root, direction, length, width, mat):
    """A pointed leaf, creased along the middle and facing the camera."""
    along = Vector(direction).normalized()
    across = along.cross(Vector((0, -1, 0))).normalized()
    verts, faces = [], []
    for i in range(9):
        t = i / 8
        half = width / 2 * sin(pi * t**0.8)
        middle = Vector(root) + along * length * t + Vector((0, -0.6 * sin(pi * t), 0))
        for side in (-1, 0, 1):
            lift = Vector((0, -0.25 * abs(side), 0))
            verts.append(tuple((middle + across * half * side + lift) / 100))
        if i:
            for k in (0, 1):
                a = 3 * i + k
                faces.append((a - 3, a - 2, a + 1, a))
    mesh = bpy.data.meshes.new("Leaf")
    mesh.from_pydata(verts, [], faces)
    mesh.materials.append(mat)
    obj = bpy.data.objects.new("Leaf", mesh)
    bpy.context.collection.objects.link(obj)
    obj.modifiers.new("Thickness", "SOLIDIFY").thickness = 0.001


def finish():
    """Join everything so that the camera frames the whole outline."""
    bpy.ops.object.select_all(action="SELECT")
    bpy.context.view_layer.objects.active = bpy.context.selected_objects[0]
    bpy.ops.object.convert(target="MESH")
    bpy.ops.object.join()
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
    bpy.context.view_layer.update()


def strong_tonic():
    glass = surface("Winter red", (0.12, 0.002, 0.008), (0.3, 0.006, 0.014), 0.12, 9)
    brass = surface(
        "Rubbed brass", (0.42, 0.2, 0.05), (0.7, 0.4, 0.13), 0.3, 40, 0, 0.85
    )
    wax = surface("Seal", (0.44, 0.3, 0.12), (0.62, 0.45, 0.2), 0.42, 30, 0.08)
    twine = surface("Twine", (0.3, 0.19, 0.08), (0.55, 0.38, 0.19), 0.85, 90, 0.05)
    berry = surface("Berry", (0.62, 0.035, 0.01), (0.85, 0.09, 0.015), 0.25, 12)
    green = surface("Rowan leaf", (0.03, 0.09, 0.02), (0.09, 0.2, 0.05), 0.55, 30)

    turned(
        "Flask",
        [(1.2, 4.2), (1.8, 6), (4, 8.6), (7, 10.1), (10, 10.4), (13, 9.6), (16, 7.3)]
        + [(18, 4.9), (20, 3.4), (23, 2.9), (26, 2.9)],
        glass,
    )
    turned("Foot", [(0, 5.8), (0.6, 6.2), (1.7, 5.6), (2.3, 6.3), (2.6, 5.9)], brass)
    turned("Belt", [(9.2, 10.3), (9.4, 10.9), (10.8, 10.9), (11, 10.3)], brass)
    turned("Collar", [(19.4, 3.6), (19.6, 4.3), (20.8, 4.1), (21, 3.3)], brass)
    # Wax over the stopper, with two runs down the neck.
    turned(
        "Cap",
        [(24.6, 3.3), (25.2, 3.7), (27.4, 3.6), (28.6, 3.1), (29.1, 1.8)],
        wax,
        wobble=0.05,
    )
    for angle, drop in ((-80, 21.6), (-128, 23)):
        a = radians(angle)
        ball((3.1 * cos(a), 3.1 * sin(a), (drop + 25) / 2), (0.8, 0.8, 2.1), wax)
    for side in (-1, 1):
        cord(
            "Handle",
            [
                (
                    side * (3.6 + 6.2 * sin(pi * t)),
                    0,
                    20.3 - 6.6 * t + 1.6 * sin(pi * t),
                )
                for t in (i / 24 for i in range(25))
            ],
            0.6,
            brass,
        )
    for z in (21.6, 22.3):
        cord(
            "Tie",
            [
                (3.3 * cos(a), 3.3 * sin(a), z)
                for a in (2 * pi * i / 32 for i in range(32))
            ],
            0.36,
            twine,
            True,
        )
    # A sprig of rowan hangs from the tie and says what is inside.
    knot = Vector((1.4, -3.4, 21.8))
    for x, z, size in [
        (-0.6, -4.2, 1.35), (1.7, -3.6, 1.3), (3.6, -5, 1.25), (0.9, -6.2, 1.4),
        (-1.4, -6.8, 1.2), (3, -7.4, 1.3), (0.9, -8.7, 1.25),
    ]:  # fmt: skip
        reach = 7.4 + 0.35 * abs(z + 4)
        place = Vector((knot.x + x, -reach, knot.z + z))
        ball(place, size, berry)
        cord(
            "Stalk",
            [knot, (knot + place) / 2 + Vector((0, -1.4, 1)), place],
            0.16,
            twine,
        )
    for direction in [(-1, -0.6, -0.5), (1.1, -0.5, -0.15), (-0.8, -0.8, -1.4)]:
        leaf(knot, direction, 7.6, 2.8, green)
    finish()


def heather_ale():
    salt = surface(
        "Salt glaze", (0.2, 0.105, 0.045), (0.47, 0.31, 0.16), 0.36, 34, 0.05
    )
    slip = surface("Iron slip", (0.055, 0.022, 0.01), (0.13, 0.055, 0.02), 0.25, 22)
    cork = surface("Cork", (0.24, 0.12, 0.05), (0.5, 0.31, 0.15), 0.9, 80, 0.12)
    twine = surface("Twine", (0.33, 0.22, 0.1), (0.6, 0.44, 0.23), 0.85, 90, 0.05)
    stem = surface("Stem", (0.05, 0.075, 0.02), (0.13, 0.16, 0.05), 0.7, 40)
    bloom = surface("Heather", (0.3, 0.06, 0.29), (0.62, 0.23, 0.58), 0.65, 40)

    turned(
        "Bottle",
        [(0, 6.6), (0.5, 7.1), (3, 7.5), (9, 8.2), (13.5, 8.3), (17, 7.5)],
        salt,
    )
    # The shoulder was dipped in a darker slip.
    turned(
        "Shoulder",
        [(16.8, 7.62), (18.6, 6.7), (20.6, 5), (22.4, 3.6), (24.5, 2.9), (27, 2.8)]
        + [(27.3, 3.4), (28.7, 3.5), (29.1, 2.9)],
        slip,
    )
    turned("Stopper", [(28.6, 2.1), (29.4, 2.3), (31.3, 2.5), (31.6, 2.1)], cork)
    for z in (3.4, 4.3):
        turned("Throwing line", [(z, 7.45), (z + 0.2, 7.85), (z + 0.5, 7.5)], slip)
    cord(
        "Handle",
        [
            (
                3 + 7.4 * sin(pi * t) ** 0.8 + 4.2 * t,
                0,
                25.6 - 10.8 * t + 1.4 * sin(pi * t),
            )
            for t in (i / 32 for i in range(33))
        ],
        0.95,
        slip,
    )
    for z in (24.2, 24.9, 25.6):
        cord(
            "Tie",
            [
                (3.15 * cos(a), 3.15 * sin(a), z)
                for a in (2 * pi * i / 32 for i in range(32))
            ],
            0.36,
            twine,
            True,
        )
    # Three heather stems tied at the neck, thick with bells towards the tip.
    for lean, length in ((-5.4, 15), (-1.6, 17), (2.2, 13.5)):
        path = [
            Vector((-0.6 + lean * t, -3.4 - 5.6 * sin(0.5 * pi * t), 25 - length * t))
            for t in (i / 20 for i in range(21))
        ]
        cord("Stem", path, 0.2, stem)
        for i in range(5, 21):
            for k in range(4):
                a = 2.4 * (4 * i + k)
                spread = 0.95 * (1.15 - 0.5 * i / 20)
                offset = Vector((cos(a), 0.6 * sin(a) - 0.3, 0.5 * sin(3 * a))) * spread
                ball(path[i] + offset, (0.42, 0.42, 0.56), bloom)
    finish()


def oatcakes():
    oat = surface("Oat", (0.36, 0.19, 0.07), (0.72, 0.5, 0.25), 0.88, 60, 0.28)
    toast = surface("Toasted edge", (0.17, 0.07, 0.022), (0.4, 0.2, 0.07), 0.9, 45, 0.2)
    flake = surface("Flake", (0.66, 0.48, 0.25), (0.86, 0.7, 0.44), 0.85, 50)
    twine = surface("Twine", (0.33, 0.22, 0.1), (0.62, 0.46, 0.25), 0.85, 90, 0.05)

    def cake(place, turn, tilt=0.0, flakes=70):
        before = set(bpy.data.objects)
        turned(
            "Crust",
            [(0, 8.9), (0.3, 9.6), (1.2, 9.9), (1.8, 9.6), (2.05, 9.1)],
            toast,
            sides=96,
            wobble=0.035,
        )
        turned("Crumb", [(1.9, 9.25), (2.25, 8.8)], oat, sides=96, wobble=0.035)
        # Scored into quarters before baking.
        for angle in (0, 90):
            a = radians(angle)
            across = Vector((cos(a), sin(a), 0))
            cord(
                "Score",
                [
                    across * -8.7 + Vector((0, 0, 2.2)),
                    across * 8.7 + Vector((0, 0, 2.2)),
                ],
                0.27,
                toast,
            )
        for i in range(flakes):
            a, r = 2.39996 * i, 8.3 * ((i + 0.5) / flakes) ** 0.5
            if min(abs(r * cos(a)), abs(r * sin(a))) < 0.7:
                continue
            chip = ball((r * cos(a), r * sin(a), 2.27), (0.55, 0.3, 0.13), flake)
            chip.rotation_euler.z = 1.7 * i
        bpy.context.view_layer.update()
        move = (
            Matrix.Translation(Vector(place) / 100)
            @ Matrix.Rotation(radians(tilt), 4, "X")
            @ Matrix.Rotation(radians(turn), 4, "Z")
        )
        for obj in set(bpy.data.objects) - before:
            obj.matrix_world = move @ obj.matrix_world

    cake((0, 0, 0), 20, flakes=0)
    cake((0.5, 0.3, 2.4), 64, flakes=0)
    cake((-0.4, 0, 4.8), 33)
    # One more leans against the pile and shows its face.
    cake((3.2, -11.4, 6.6), 8, tilt=58)
    # String around the pile, tied on top.
    for angle in (35, 125):
        a = radians(angle)
        across = Vector((cos(a), sin(a), 0))
        up = Vector((0, 0, 1))
        cord(
            "String",
            [
                across * x + up * z
                for x, z in [(-9.7, 7.3), (-10.4, 6), (-10.4, 0.8), (-9.4, -0.2)]
                + [(9.4, -0.2), (10.4, 0.8), (10.4, 6), (9.7, 7.3)]
            ],
            0.3,
            twine,
            True,
        )
    for side in (-1, 1):
        cord(
            "Bow",
            [
                (
                    side * 3.6 * sin(pi * t),
                    1.7 * side * sin(2 * pi * t),
                    7.6 + 1.3 * sin(pi * t),
                )
                for t in (i / 20 for i in range(21))
            ],
            0.3,
            twine,
        )
    ball((0, 0, 7.6), 0.62, twine)
    finish()


def smoked_trout():
    # Dark along the back, copper on the flank and pale below. X runs from tail to nose.
    skin = bpy.data.materials.new("Smoked skin")
    tree = skin.node_tree
    link = tree.links.new
    shader = tree.nodes.get("Principled BSDF")
    shader.inputs["Metallic"].default_value = 0.35
    shader.inputs["Roughness"].default_value = 0.3
    coords = tree.nodes.new("ShaderNodeTexCoord")
    split = tree.nodes.new("ShaderNodeSeparateXYZ")
    link(coords.outputs["Object"], split.inputs["Vector"])
    band = tree.nodes.new("ShaderNodeMapRange")
    band.inputs["From Min"].default_value = -0.055
    band.inputs["From Max"].default_value = 0.055
    link(split.outputs["Y"], band.inputs["Value"])
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    stops = ramp.color_ramp.elements
    stops[0].position, stops[0].color = 0.05, (0.8, 0.5, 0.2, 1)
    stops[1].position, stops[1].color = 0.92, (0.055, 0.025, 0.012, 1)
    for position, colour in ((0.36, (0.68, 0.3, 0.07)), (0.62, (0.36, 0.115, 0.026))):
        stops.new(position).color = (*colour, 1)
    link(band.outputs["Result"], ramp.inputs["Fac"])
    link(ramp.outputs["Color"], shader.inputs["Base Color"])
    scales = tree.nodes.new("ShaderNodeTexVoronoi")
    scales.inputs["Scale"].default_value = 125
    link(coords.outputs["Object"], scales.inputs["Vector"])
    bump = tree.nodes.new("ShaderNodeBump")
    bump.inputs["Distance"].default_value = 0.0012
    link(scales.outputs["Distance"], bump.inputs["Height"])
    link(bump.outputs["Normal"], shader.inputs["Normal"])

    fin = surface("Fin", (0.12, 0.045, 0.014), (0.36, 0.15, 0.045), 0.5, 30)
    dark = surface("Spot", (0.02, 0.009, 0.005), (0.045, 0.02, 0.01), 0.45, 30)
    white = surface("Clouded eye", (0.55, 0.47, 0.32), (0.75, 0.68, 0.5), 0.2, 20)
    twine = surface("Twine", (0.33, 0.22, 0.1), (0.62, 0.46, 0.25), 0.85, 90, 0.05)

    def outline(x):
        """Half height and half thickness of the fish at x, tail to nose."""
        points = [
            (-17, 1.7, 0.7), (-13, 2, 1.2), (-7, 4.4, 2.1), (0, 6, 2.9),
            (7, 6, 3), (12, 4.9, 2.7), (16, 2.9, 2), (18.6, 1.5, 1.1), (19.5, 0.5, 0.4),
        ]  # fmt: skip
        for (a, *low), (b, *high) in zip(points, points[1:]):
            if x <= b:
                t = (x - a) / (b - a)
                t = t * t * (3 - 2 * t) * 0.35 + t * 0.65
                return [p + (q - p) * t for p, q in zip(low, high)]
        return points[-1][1:]

    rings = []
    for i in range(121):
        x = -17 + 36.5 * i / 120
        tall, thick = outline(x)
        rings.append(
            [
                (x, tall * sin(a), 3.4 + thick * cos(a))
                for a in (2 * pi * k / 48 for k in range(48))
            ]
        )
    loft("Trout", rings, skin)

    def on_flank(x, y, lift=0.05):
        tall, thick = outline(x)
        return (x, y, 3.4 + thick * max(0, 1 - (y / tall) ** 2) ** 0.5 + lift)

    def blade(corners, mat=fin):
        loft("Fin", [[(x, y, z) for x, y in corners] for z in (3.1, 3.7)], mat, False)

    blade([(-16, -1.7), (-22.5, -6.2), (-20.9, 0), (-22.5, 6.2), (-16, 1.7)])
    blade([(-1.5, 5.2), (-4, 10), (1, 9.6), (4.5, 5.6)])
    blade([(-11.5, 2.2), (-13.6, 4), (-11.4, 4), (-9.6, 2.8)])
    blade([(-9.5, -2.9), (-11.8, -7.2), (-8, -6.6), (-5.6, -4.3)])
    blade([(-0.5, -5.3), (-3.2, -8.8), (0.6, -8.4), (2.8, -5.7)])
    for i in range(9):
        # Rays of the tail.
        y = (i - 4) / 4
        cord("Ray", [(-16.4, 1.3 * y, 3.75), (-21.3, 5.2 * y, 3.75)], 0.11, dark)
    for i in range(34):
        x = -12 + 23 * ((i * 0.618) % 1)
        tall, _ = outline(x)
        y = tall * (0.12 + 0.66 * ((i * 0.381) % 1))
        ball(on_flank(x, y, -0.02), (0.36, 0.3, 0.1), dark)
    # Gill cover, side fin, eye and mouth.
    cord(
        "Gill",
        [on_flank(12 - 1.5 * cos(t * 1.25), 3.3 * sin(t * 1.25), 0.02)
         for t in (i / 12 - 1 for i in range(25))],
        0.19,
        dark,
    )  # fmt: skip
    ball(on_flank(8.4, -1.6, 0.05), (2.3, 0.85, 0.22), fin).rotation_euler.z = 0.35
    ball(on_flank(15.7, 0.9, -0.15), (0.95, 0.95, 0.42), white)
    ball(on_flank(15.7, 0.9, 0.16), (0.5, 0.5, 0.25), dark)
    cord(
        "Mouth",
        [on_flank(x, -0.55 - 0.13 * (19 - x), 0.03) for x in (16, 17, 18, 19)],
        0.13,
        dark,
    )

    for x in (-13.4, -12.6):
        tall, thick = outline(x)
        cord(
            "Tie",
            [
                (x, (tall + 0.2) * sin(a), 3.4 + (thick + 0.2) * cos(a))
                for a in (2 * pi * k / 32 for k in range(32))
            ],
            0.3,
            twine,
            True,
        )
    finish()
