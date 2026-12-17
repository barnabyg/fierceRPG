"""Break back the crowns of three moss scans without widening their footprints."""

from math import sin


def clamp(value: float) -> float:
    return min(1.0, max(0.0, value))


mesh = globals()["obj"].data
variant = int(globals()["asset"][-1])
# Two intersecting fracture planes (height, x slope, y slope) per stone.
# Leave a long ridge, a shallow wedge and a block with a clipped corner.
planes = (
    ((0.36, -0.48, 0.22), (0.42, 0.16, -0.32)),
    ((0.29, 0.45, -0.19), (0.35, -0.20, -0.46)),
    ((0.46, 0.38, 0.36), (0.48, -0.25, 0.58)),
)[variant]
colour = mesh.color_attributes.new(name="Stone", type="FLOAT_COLOR", domain="POINT")


def fracture(x: float, y: float, z: float) -> float:
    # Retain some relief across each split. Compression keeps the scanned
    # triangles distinct and preserves the UV seam on both sides.
    limit = min(level + dx * x + dy * y for level, dx, dy in planes)
    return 0.76 * max(0.0, z - max(0.18, limit))


# Restore the original height above the unmodified foot, including on
# Rubble0 and Rubble2 which also form the Hollowmere valley outcrops.
points = [vertex.co.copy() for vertex in mesh.vertices]
height = max(p.z for p in points)
broken = max(p.z - fracture(*p) for p in points)
stretch = (height - 0.18) / (broken - 0.18)
for vertex in mesh.vertices:
    x, y, z = vertex.co
    depth = fracture(x, y, z)
    if z > 0.18:
        vertex.co.z = 0.18 + (z - depth - 0.18) * stretch

    # VaultCamp sinks 13% of the width. Vary the damp edge with the grain
    # and concentrate moss on the sheltered side of unbroken stone.
    grain = sin(21 * x + 8 * y) + 0.5 * sin(38 * y - 17 * z)
    contact = clamp((0.23 + 0.022 * grain - vertex.co.z) / 0.12)
    split = clamp(depth / 0.04)
    lee = (y, -x, x - y)[variant]
    moss = (1 - split) * clamp(0.45 + 2.6 * lee + 0.31 * grain)
    light = (0.76 + 0.24 * split) * (1 - 0.41 * contact)
    colour.data[vertex.index].color = (
        light * (1 - 0.46 * moss),
        min(1, light * (1 + 0.30 * moss - 0.08 * split)),
        light * (1 - 0.72 * moss - 0.12 * split),
        1.0,
    )
mesh.update()
