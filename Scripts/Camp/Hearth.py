"""Seat the cut perimeter of the Poly Haven fire pit. Units are metres."""

from math import atan2, degrees, hypot, radians, sin

import bmesh
import bpy

mesh = globals()["obj"].data

# Valleys between stones on the original scan, in plan around the fire.
joints = (-177, -149, -117, -91, -55, -17, 17, 42, 68, 82, 112, 131, 157)


def ramp(value: float) -> float:
    t = min(1.0, max(0.0, value))
    return t * t * (3 - 2 * t)


extent = [max(v.co[i] for v in mesh.vertices) for i in (0, 1)]
for vertex in mesh.vertices:
    x, y, z = vertex.co
    radius = hypot(x, y)
    if radius < 0.39:
        continue
    angle = degrees(atan2(y, x))
    distance = min(abs((angle - joint + 180) % 360 - 180) for joint in joints)
    seam = ramp(1 - distance / 5)
    crown = ramp((z - 0.155) / 0.085)
    # The scan stops at a cut edge 13–16 cm above the bowl floor.
    # Draw the outside down and tuck in the foot. Leave the fuel bed alone.
    outside = ramp((radius - 0.485) / 0.06)
    foot = outside * ramp((0.25 - z) / 0.086)
    seat = z - 0.165 * foot
    # Broaden the inner shoulders and deepen the gaps at the existing splits.
    shoulder = ramp((radius - 0.39) / 0.08) * (1 - outside) * crown
    inset = 0.039 * foot + 0.012 * shoulder + 0.014 * outside * seam
    scale = 1 - inset / radius
    # Keep the low fire visible between stones and soften the radial shadow.
    drop = crown * (0.018 * seam + 0.024 + 0.009 * sin(7 * radians(angle)))
    vertex.co = (x * scale, y * scale, max(0.0, seat - drop))

# Restore the original plan dimensions without moving the inner bowl.
for axis, target in enumerate(extent):
    positive = target / max(v.co[axis] for v in mesh.vertices)
    negative = -target / min(v.co[axis] for v in mesh.vertices)
    for vertex in mesh.vertices:
        x, y, _ = vertex.co
        factor = positive if vertex.co[axis] >= 0 else negative
        vertex.co[axis] *= 1 + (factor - 1) * ramp((hypot(x, y) - 0.45) / 0.11)

if mesh.has_custom_normals:
    bpy.ops.mesh.customdata_custom_splitnormals_clear()
# Weld coincident glTF UV splits for continuous shading across the scan.
# UV coordinates remain per face corner.
surface = bmesh.new()
surface.from_mesh(mesh)
bmesh.ops.remove_doubles(surface, verts=surface.verts[:], dist=0.000001)
surface.to_mesh(mesh)
surface.free()
mesh.update()

# Warm soot is strongest on the fire side, breaking up over high shoulders.
# Keep the sunlit outer faces at the full brightness of the original maps.
tint = mesh.color_attributes.new(name="Hearth", type="FLOAT_COLOR", domain="POINT")
for vertex in mesh.vertices:
    x, y, z = vertex.co
    angle = atan2(y, x)
    radius = hypot(x, y)
    inward = max(0.0, -(x * vertex.normal.x + y * vertex.normal.y) / max(radius, 0.01))
    reach = 0.50 + 0.018 * sin(7 * angle) + 0.012 * sin(19 * angle + 17 * z)
    soot = ramp((reach - radius + 0.045 * inward) / 0.14)
    foot_shadow = 0.86 + 0.14 * ramp(z / 0.11)
    tint.data[vertex.index].color = (
        foot_shadow * (1 - 0.49 * soot),
        foot_shadow * (1 - 0.56 * soot),
        foot_shadow * (1 - 0.60 * soot),
        1.0,
    )
