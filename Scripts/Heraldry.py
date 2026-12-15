"""Relief meshes with local UVs in the three colour studies (top-left pixels)."""

from math import cos, sin, tau

import bpy
import VaultCuts as cuts


def project(label, size, sample, tint=(1, 1, 1), attribute="Dye"):
    mesh = cuts.parts[-1].data
    if label not in cuts.materials:
        cuts.materials[label] = bpy.data.materials.new(label)
    mesh.materials[0] = cuts.materials[label]
    uv = mesh.uv_layers.active
    uv.name = "UVMap"
    paint = mesh.color_attributes.new(name=attribute, type="BYTE_COLOR", domain="POINT")
    for point in paint.data:
        point.color = (*tint, 1)
    # Fold the projection over returns perpendicular to the painted face.
    # A straight projection there would collapse each triangle to a line.
    for face in mesh.polygons:
        n = face.normal
        for index in face.loop_indices:
            x, y, z = mesh.vertices[mesh.loops[index].vertex_index].co
            if abs(n.x) < 0.24:
                depth = (x - face.center.x) * 0.5
                y += depth * n.y
                z += depth * n.z
            u, v = sample(100 * x, -100 * y, 100 * z)
            uv.data[index].uv = (u / size[0], 1 - v / size[1])


def relief(y, z, profile, steps=64):
    # Closed section revolved around X. Include front and return surfaces.
    points = [
        (x, y + r * cos(i * tau / steps), z + r * sin(i * tau / steps))
        for x, r in profile
        for i in range(steps)
    ]
    faces = []
    for row in range(len(profile)):
        a, b = row * steps, ((row + 1) % len(profile)) * steps
        for i in range(steps):
            j = (i + 1) % steps
            faces.append((a + i, a + j, b + j, b + i))
    cuts.solid(points, faces, "Iron", 0)


def roundel(x, y, z, radius, decorate, centre, stud_count, *, trim=None):
    def band(profile, *, painted=True):
        relief(y, z, [(x + d * radius, r * radius) for d, r in profile])
        if painted:
            decorate()
        else:
            trim()

    band(
        [
            (-0.088, 0.91),
            (-0.088, 0.99),
            (-0.075, 1),
            (0.012, 1),
            (0.025, 0.988),
            (0.025, 0.905),
            (0.013, 0.89),
            (-0.02, 0.89),
        ],
        painted=trim is None,
    )
    band(
        [
            (-0.012, 0.004),
            (0.24, 0.004),
            (0.233, 0.061),
            (0.21, 0.118),
            (0.17, 0.173),
            (0.112, 0.22),
            (0.04, 0.248),
            (0.035, centre),
            (0.013, centre + 0.01),
            (-0.012, centre + 0.01),
        ]
    )
    for distance, n, scale, depth in [
        (0.946, stud_count, 0.024, 0.024),
        (centre - 0.023, 8, 0.016, 0.035),
    ]:
        for i in range(n):
            angle = tau * i / n
            relief(
                y + radius * distance * cos(angle),
                z + radius * distance * sin(angle),
                [
                    (x + radius * (depth + scale * d), radius * scale * r)
                    for d, r in [
                        (-0.3, 0.04),
                        (-0.3, 1),
                        (0.3, 0.96),
                        (0.7, 0.65),
                        (0.82, 0.04),
                    ]
                ],
                12,
            )
            if trim is not None:
                cuts.parts[-1].data.materials[0] = cuts.materials["Bronze"]
            else:
                decorate()
