"""Display helmets in cm, facing the aisle. Keep the shelf at z=130.5."""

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


def display_helm(x, side, colour, style, yaw):
    y = side * 395

    def local(u, depth, z):
        return (
            x + u * cos(yaw) + depth * sin(yaw),
            y - side * (depth * cos(yaw) - u * sin(yaw)),
            z,
        )

    def point(angle, r, z):
        return local(r * sin(angle), r * cos(angle), z)

    def turn(material, profile, pigment="a76b47"):
        loft(
            [[point(i * tau / 40, r, z) for i in range(40)] for r, z in profile],
            material,
            pigment,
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
        "Bronze" if style == "fan" else "Iron",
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
    if style not in ("comb", "crown"):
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

    if style == "guard":
        # Close the cheeks below the eye and flare the nape.
        cheek = [
            (137, 17.6, 0.31),
            (140, 16.3, 0.32),
            (145, 16, 0.37),
            (146.5, 16, 0.45),
            (147.5, 16, 0.68),
            (149, 16, 0.77),
            (153, 16, 0.8),
        ]
    elif style == "comb":
        cheek = [
            (140, 16.4, 0.74),
            (143, 16, 0.66),
            (145, 16, 0.68),
            (148, 16, 0.93),
            (150, 16, 1.04),
            (153, 16, 1.05),
        ]
    elif style == "fan":
        # A short, swept-back edge leaves the stand visible in profile.
        cheek = [
            (141, 17, 1.03),
            (143, 16.4, 0.85),
            (146, 16, 0.77),
            (149, 16, 0.89),
            (153, 16, 0.9),
        ]
    elif style == "crown":
        cheek = [
            (136.8, 16.9, 0.52),
            (138, 16.7, 0.38),
            (142, 16, 0.42),
            (144, 16, 0.55),
            (148, 16, 0.95),
            (153, 16, 0.98),
        ]
    elif style == "knot":
        cheek = [
            (139, 17.4, 0.37),
            (142, 16.2, 0.38),
            (146, 16, 0.5),
            (149, 16, 0.91),
            (153, 16, 0.92),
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
    bottom, radius, opening = cheek[0]
    loft(
        skirt(
            [
                (bottom - 0.2, radius, opening - 0.01),
                (bottom + 0.8, radius - 0.1, opening - 0.01),
            ],
            1.6,
            0.2,
        ),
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
        for a, z in (
            (opening + 0.13, bottom + 2.2),
            (max(1.03, cheek[-1][2] + 0.11), 150),
        ):
            shaft(
                point(s * a, 15.7, z),
                point(s * a, 16.9, z),
                0.52,
                "Bronze",
                n=12,
                tip=0.33,
            )

    # Folded nose and a faceted lozenge echo the banner over Halvar.
    if style not in ("comb", "fan"):
        blade = [(0.16, 141.8), (1.45, 144.5), (1.2, 149), (1.5, 151), (3, 153.5)]
        if style == "guard":
            blade = [(0.5, 138.9), (3.5, 141), (1.65, 147), (1.9, 151), (3, 153.5)]
        elif style == "crown":
            blade = [(0.3, 139), (2.6, 142), (1.2, 146), (2, 150), (4, 153.5)]
        elif style == "knot":
            blade = [(0.4, 145), (2.1, 147), (1.6, 150), (4, 153.5)]
        loft(
            [
                [
                    local(w * i, d, z)
                    for i, d in [
                        (-1, 15.3),
                        (-1, 16.8),
                        (0, 17.6),
                        (1, 16.8),
                        (1, 15.3),
                    ]
                ]
                for w, z in blade
            ],
            "Bronze",
            bevel=0.12,
        )
    loft(
        [
            [
                local(w * i, d, 154.5 + w * j)
                for i, j in [(0, -1), (1, 0), (0, 1), (-1, 0)]
            ]
            for w, d in [(3.15, 16), (3.15, 17), (2.55, 17.25), (0.15, 18.35)]
        ],
        "Bronze",
        bevel=0.08,
    )

    if style == "crown":
        # Pine enamel scales overlap like shingles along a bronze saddle.
        for i in range(-4, 5):
            angle = i * 0.205
            shaft(
                local(15 * sin(angle), 0, 153 + 13 * cos(angle)),
                local(18 * sin(angle), 0, 153 + 15 * cos(angle)),
                2.2,
                "Bronze",
                n=12,
            )
            reach = 20.4 - abs(i) * 0.55
            loft(
                [
                    [
                        local(
                            r * sin(angle) + width * u * cos(angle),
                            depth,
                            153 + r * cos(angle) - width * u * sin(angle),
                        )
                        for u, depth in [
                            (-1, -1),
                            (0, -2),
                            (1, -1),
                            (1, 1),
                            (0, 2),
                            (-1, 1),
                        ]
                    ]
                    for r, width in [(14, 1.4), (reach - 1.9, 2.3), (reach, 0.25)]
                ],
                "Paint",
                colour if i % 2 else "278280",
                bevel=0.12,
            )
        return

    if style == "fan":
        # Three red feather tips splay out over the open side.
        for j, shade in enumerate(("761713", colour, "dc582f")):
            loft(
                [
                    [
                        local(
                            -u,
                            1.6 * j - 2 + width * 0.57 * cos(i * tau / 12),
                            z - j * drop + width * sin(i * tau / 12),
                        )
                        for i in range(12)
                    ]
                    for u, z, drop, width in [
                        (0, 168, 0, 1.8),
                        (2, 171, 0.4, 2.1),
                        (7, 171.6, 1.5, 2),
                        (11, 170.4, 2.4, 2.3),
                        (15, 170, 3.2, 1.8),
                        (18 - j, 171, 3.9, 0.2),
                    ]
                ],
                "Paint",
                shade,
            )
        return

    # A transverse horsehair comb on a curved bronze saddle.
    if style == "comb":
        for material, shade, low, high in [
            ("Bronze", "a76b47", 165.5, 168.6),
            ("Paint", colour, 168.4, 173.4),
        ]:
            spread = 1.25 if material == "Bronze" else 1
            loft(
                [
                    [
                        local(u, d * spread, z - 0.036 * u * u)
                        for d, z in [
                            (-2, low),
                            (-2, high - 0.6),
                            (-1, high),
                            (1, high),
                            (2, high - 0.6),
                            (2, low),
                        ]
                    ]
                    for u in range(-14, 15)
                ],
                material,
                shade,
            )
        return

    # Overlapping folded ribbons. The next board begins at z=174.5.
    shades = ("10373e", colour, "247477")
    folds = [
        (0, -1, 168, 2),
        (1, -1, 170.7, 2.7),
        (4, 0, 171.8, 2.3),
        (8, 1, 171, 2.1),
        (12, 2, 167.5, 2.2),
        (16, 3, 163, 1.8),
        (19, 4, 162, 0.9),
        (21, 4, 163, 0.12),
    ]
    sweep = 1
    if style == "guard":
        shades = ("6e1811", colour, "d6522d")
        sweep = -1
    elif style == "knot":
        shades = ("ab561a", colour, "ffd889")
        folds = [
            (1, -1, 170.6, 1.6),
            (5, -1, 171.2, 2.1),
            (10, 0, 169, 2.4),
            (14, 1, 165, 2.6),
            (16, 2, 160, 2.2),
            (18, 3, 156, 1.8),
            (21, 4, 155, 0.9),
            (22, 4, 156, 0.12),
        ]
        turn("Paint", [(3.6, 169.4), (4.7, 171), (4.2, 172.3), (2.7, 173.2)], colour)
    for j, shade in enumerate(shades):
        loft(
            [
                [
                    local(
                        sweep * dx,
                        -(dy + j * 1.3 + width * 0.55 * cos(i * tau / 12)),
                        z - j * 0.42 + width * 0.78 * sin(i * tau / 12),
                    )
                    for i in range(12)
                ]
                for dx, dy, z, width in folds
            ],
            "Paint",
            shade,
        )
