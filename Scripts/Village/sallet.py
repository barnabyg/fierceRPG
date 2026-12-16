"""One display helmet in cm, facing the aisle. Keep the shelf at z=130.5."""

from math import cos, sin, tau
from Village.joinery import cuts, shaft, tint


def loft(rings, material, pigment="a76b47", bevel=0):
    """Join closed cross sections and retain a crisp edge around the end caps."""
    n = len(rings[0])
    points = [p for ring in rings for p in ring]
    end = len(points) - n
    faces = [list(range(n)), list(range(end, end + n))]
    for start in range(0, end, n):
        for i in range(n):
            a, b = start + i, start + (i + 1) % n
            faces.append([a, b, b + n, a + n])
    cuts.solid(points, faces, material, bevel, 82)
    mesh = cuts.parts[-1].data
    mesh.polygons.foreach_set("use_smooth", [True] * len(mesh.polygons))
    mesh.set_sharp_from_angle(angle=0.86)
    tint(pigment, (0, 0, 1) if material == "Timber" else None)


def display_helm(x, side, colour):
    y = side * 395

    def point(angle, r, z):
        return (x + r * sin(angle), y - side * r * cos(angle), z)

    def turn(material, profile):
        loft(
            [[point(i * tau / 40, r, z) for i in range(40)] for r, z in profile],
            material,
        )

    turn(
        "Timber",
        [
            (15, 130.5),
            (15, 131),
            (14.6, 131.6),
            (12, 133.8),
            (11.2, 134),
            (11, 134.6),
            (8, 135),
            (6, 135.2),
            (4.6, 136.4),
            (5.2, 137),
            (5, 137.7),
            (3.7, 138),
            (2.8, 149),
            (4, 153),
            (7, 154),
        ],
    )
    # Deep shade behind the eye line. Leave the post visible below it.
    loft(
        [
            [point(i * tau / 40, r, z) for i in range(40)]
            for r, z in [(6, 149), (13.8, 151), (15, 154)]
        ],
        "Paint",
        "201614",
    )
    turn(
        "Iron",
        [(16 * cos(i * tau / 48), 153 + 14 * sin(i * tau / 48)) for i in range(12)],
    )
    turn(
        "Bronze",
        [
            (15.6, 151.7),
            (16.2, 151.8),
            (16.4, 152.2),
            (16.25, 153.6),
            (16.75, 153.9),
            (16.9, 154.4),
            (16.7, 154.8),
            (15.7, 155.2),
        ],
    )
    turn(
        "Bronze",
        [
            (4, 166.4),
            (4.2, 166.9),
            (3.5, 167.5),
            (3.4, 168.7),
            (3.9, 169),
            (3.8, 169.6),
        ],
    )

    # The leading edges curve around the eyes before dropping towards the chin.
    cheek = [
        (138, 16.8, 0.49),
        (140, 16.4, 0.5),
        (144, 16, 0.53),
        (145.3, 15.9, 0.58),
        (146, 15.9, 0.71),
        (147.3, 15.9, 0.82),
        (149, 16, 0.87),
        (153, 16, 0.88),
    ]

    def skirt(rows, inset, lip):
        rings = []
        for z, r, a in rows:
            angles = [a + (tau - 2 * a) * i / 32 for i in range(33)]
            rings.append(
                [point(t, r + lip, z) for t in angles]
                + [point(t, r - inset, z) for t in reversed(angles)]
            )
        return rings

    loft(skirt(cheek, 1.5, 0), "Iron")
    loft(
        skirt([(137.8, 16.8, 0.48), (138.8, 16.7, 0.48)], 1.6, 0.2),
        "Bronze",
    )
    for s in (-1, 1):
        loft(
            [
                [
                    point(s * (a + da), r + dr, z)
                    for da, dr in [
                        (-0.01, -1.45),
                        (-0.01, 0.15),
                        (0.04, 0.15),
                        (0.04, -1.45),
                    ]
                ]
                for z, r, a in cheek
            ],
            "Bronze",
            bevel=0.12,
        )
        for a in (0.48, 1.05, 1.65):
            shaft(
                point(s * a, 15.5, 156.2),
                point(s * a, 16.35, 156.2),
                0.55,
                "Bronze",
                n=12,
                tip=0.38,
            )
        for a, z in ((0.62, 140.2), (1.03, 150)):
            shaft(
                point(s * a, 15.7, z),
                point(s * a, 16.9, z),
                0.52,
                "Bronze",
                n=12,
                tip=0.33,
            )

    # Folded nose and a faceted lozenge echo the banner over Halvar.
    loft(
        [
            [
                (x + w * i, y - side * d, z)
                for i, d in [(-1, 15.3), (-1, 16.8), (0, 17.6), (1, 16.8), (1, 15.3)]
            ]
            for w, z in [
                (0.16, 141.8),
                (1.45, 144.5),
                (1.2, 149),
                (1.5, 151),
                (3, 153.5),
            ]
        ],
        "Bronze",
        bevel=0.12,
    )
    loft(
        [
            [
                (x + w * i, y - side * d, 154.5 + w * j)
                for i, j in [(0, -1), (1, 0), (0, 1), (-1, 0)]
            ]
            for w, d in [(3.15, 16), (3.15, 17), (2.55, 17.25), (0.15, 18.35)]
        ],
        "Bronze",
        bevel=0.08,
    )

    # Overlapping folded ribbons. The next board begins at z=174.5.
    for j, shade in enumerate(("10373e", colour, "247477")):
        loft(
            [
                [
                    (
                        x + dx,
                        y + side * (dy + j * 1.3 + width * 0.55 * cos(i * tau / 12)),
                        z - j * 0.42 + width * 0.78 * sin(i * tau / 12),
                    )
                    for i in range(12)
                ]
                for dx, dy, z, width in [
                    (0, -1, 168, 2),
                    (1, -1, 170.7, 2.7),
                    (4, 0, 171.8, 2.3),
                    (8, 1, 171, 2.1),
                    (12, 2, 167.5, 2.2),
                    (16, 3, 163, 1.8),
                    (19, 4, 162, 0.9),
                    (21, 4, 163, 0.12),
                ]
            ],
            "Paint",
            shade,
        )
