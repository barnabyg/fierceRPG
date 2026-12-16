"""Display helmets in cm, facing the aisle. Keep the shelf at z=130.5."""

from collections.abc import Callable
from dataclasses import dataclass
from math import cos, sin, tau
from Village.joinery import cuts, shaft, tint


def loft(rings, material, pigment="a76b47", bevel=0):
    """Join closed cross sections and retain a crisp edge around the end caps."""
    cuts.loft(rings, material, bevel, 82)
    mesh = cuts.parts[-1].data
    mesh.polygons.foreach_set("use_smooth", [True] * len(mesh.polygons))
    mesh.set_sharp_from_angle(angle=0.86)
    tint(pigment, (0, 0, 1) if material == "Timber" else None)


def crown(local, turn, colour):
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


def smooth_folds(rows):
    # Two rounds of corner cutting ease the bends but keep both end caps.
    for _ in range(2):
        rows = [
            rows[0],
            *[
                tuple(a + (b - a) * t for a, b in zip(start, end, strict=True))
                for start, end in zip(rows, rows[1:], strict=False)
                for t in (0.25, 0.75)
            ],
            rows[-1],
        ]
    return rows


def fan(local, turn, colour):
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
                for u, z, drop, width in smooth_folds(
                    [
                        (0, 168, 0, 1.8),
                        (2, 171, 0.4, 2.1),
                        (7, 171.6, 1.5, 2),
                        (11, 170.4, 2.4, 2.3),
                        (14 - j, 169.5, 3.35, 1.45),
                        (18 - j, 171.6, 3.9, 0.12),
                    ]
                )
            ],
            "Paint",
            shade,
        )


def comb(local, turn, colour):
    # Seat both tips in the iron dome. Keep the gold arch broad at the crown.
    seat = []
    ridge = []
    for i in range(-28, 29):
        u = i / 2
        dome = 153 + 14 * (1 - (u / 16) ** 2) ** 0.5
        taper = 1 - 0.94 * (u / 14) ** 4
        shoulder = dome + 1.6 * taper
        seat.append(
            [
                local(u, d * taper, shoulder + h)
                for d, h in [
                    (-2.5, -3),
                    (-2.5, -0.38),
                    (-2.2, 0),
                    (2.2, 0),
                    (2.5, -0.38),
                    (2.5, -3),
                ]
            ]
        )
        # A rolled spine and two smaller folds converge into each end.
        ridge.append(
            [
                local(u, d * taper, shoulder + h * taper)
                for d, h in [
                    (-1.8, -0.3),
                    (-2, 1.2),
                    (-1.9, 2),
                    (-1.5, 2.6),
                    (-1.1, 2.8),
                    (-1.2, 3.7),
                    (-0.9, 4.35),
                    (-0.5, 4.7),
                    (0, 4.8),
                    (0.5, 4.7),
                    (0.9, 4.35),
                    (1.2, 3.7),
                    (1.1, 2.8),
                    (1.5, 2.6),
                    (1.9, 2),
                    (2, 1.2),
                    (1.8, -0.3),
                ]
            ]
        )
    loft(seat, "Bronze")
    loft(ridge, "Paint", colour)


# Overlapping folded ribbons. The next board begins at z=174.5.
RIBBON = [
    (0, -1, 168, 2),
    (1, -1, 170.7, 2.7),
    (4, 0, 171.8, 2.3),
    (8, 1, 171, 2.1),
    (12, 2, 167.5, 2.2),
    (16, 3, 163, 1.8),
    (19, 4, 162, 0.9),
    (21, 4, 163, 0.12),
]


def ribbons(local, shades, folds, sweep):
    folds = smooth_folds(folds)
    for j, shade in enumerate(shades):
        loft(
            [
                [
                    local(
                        sweep * (dx - j * spread),
                        -(dy + j * 1.3 + width * 0.55 * cos(i * tau / 12)),
                        z - j * (0.42 + spread) + width * 0.78 * sin(i * tau / 12),
                    )
                    for i in range(12)
                ]
                for dx, dy, z, width in folds
                for spread in [(dx / folds[-1][0]) ** 4]
            ],
            "Paint",
            shade,
        )


def pine(local, turn, colour):
    ribbons(local, ("10373e", colour, "247477"), RIBBON, 1)


def guard(local, turn, colour):
    ribbons(local, ("6e1811", colour, "d6522d"), RIBBON, -1)


def knot(local, turn, colour):
    folds = [
        (1, -1, 170.6, 1.6),
        (5, -1, 171.2, 2.1),
        (10, 0, 169, 2.4),
        (14, 1, 165, 2.6),
        (16, 2, 160, 2.2),
        (18, 3, 159, 1.8),
        (20, 4, 158, 0.9),
        (22, 4, 160, 0.12),
    ]
    turn("Paint", [(3.6, 169.4), (4.7, 171), (4.2, 172.3), (2.7, 173.2)], colour)
    ribbons(local, ("ab561a", colour, "ffd889"), folds, 1)


@dataclass(frozen=True)
class Helm:
    crest: Callable
    cheek: list[tuple[float, float, float]]
    nose: list[tuple[float, float]] | None
    socket: bool = True
    dome: str = "Iron"


# The leading edges curve around the eyes before dropping towards the chin.
STYLES = {
    "pine": Helm(
        crest=pine,
        cheek=[
            (138, 16.8, 0.49),
            (140, 16.4, 0.5),
            (144, 16, 0.53),
            (145.3, 15.9, 0.58),
            (146, 15.9, 0.71),
            (147.3, 15.9, 0.82),
            (149, 16, 0.87),
            (153, 16, 0.88),
        ],
        nose=[(0.16, 141.8), (1.45, 144.5), (1.2, 149), (1.5, 151), (3, 153.5)],
    ),
    "guard": Helm(
        crest=guard,
        cheek=[
            (137, 17.6, 0.31),
            (140, 16.3, 0.32),
            (145, 16, 0.37),
            (146.5, 16, 0.45),
            (147.5, 16, 0.68),
            (149, 16, 0.77),
            (153, 16, 0.8),
        ],
        nose=[(0.5, 138.9), (3.5, 141), (1.65, 147), (1.9, 151), (3, 153.5)],
    ),
    "comb": Helm(
        crest=comb,
        cheek=[
            (140, 16.4, 0.74),
            (143, 16, 0.66),
            (145, 16, 0.68),
            (148, 16, 0.93),
            (150, 16, 1.04),
            (153, 16, 1.05),
        ],
        nose=None,
        socket=False,
    ),
    "fan": Helm(
        crest=fan,
        cheek=[
            (141, 17, 1.03),
            (143, 16.4, 0.85),
            (146, 16, 0.77),
            (149, 16, 0.89),
            (153, 16, 0.9),
        ],
        nose=None,
        dome="Bronze",
    ),
    "crown": Helm(
        crest=crown,
        cheek=[
            (136.8, 16.9, 0.52),
            (138, 16.7, 0.38),
            (142, 16, 0.42),
            (144, 16, 0.55),
            (148, 16, 0.95),
            (153, 16, 0.98),
        ],
        nose=[(0.3, 139), (2.6, 142), (1.2, 146), (2, 150), (4, 153.5)],
        socket=False,
    ),
    "knot": Helm(
        crest=knot,
        cheek=[
            (139, 17.4, 0.37),
            (142, 16.2, 0.38),
            (146, 16, 0.5),
            (149, 16, 0.91),
            (153, 16, 0.92),
        ],
        nose=[(0.4, 145), (2.1, 147), (1.6, 150), (4, 153.5)],
    ),
}


def display_helm(x, side, colour, style, yaw):
    helm = STYLES[style]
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
        "724326",
    )
    # The turned foot is cut across the grain. Project one continuous board
    # over its bevels and keep the upright grain on the spindle.
    mesh = cuts.parts[-1].data
    mesh.materials[0] = cuts.materials["Heartwood"]
    uv = mesh.uv_layers.active.data
    for face in mesh.polygons:
        nx, ny, nz = map(abs, face.normal)
        for i in face.loop_indices:
            px, py, z = mesh.vertices[mesh.loops[i].vertex_index].co
            if nz > 0.3:
                u, v = px, py
            else:
                u, v = (px if ny > nx else py), z
            uv[i].uv = (u / 1.15, v / 1.15)
    for vertex, tint_data in zip(
        mesh.vertices, mesh.color_attributes["Tint"].data, strict=True
    ):
        # Contact shade falls away over the bottom 11 mm.
        shade = 0.38 + 0.62 * min(1, (vertex.co.z - 1.305) / 0.011)
        r, g, b, a = tint_data.color_srgb
        tint_data.color_srgb = (shade * r, shade * g, shade * b, a)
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
        helm.dome,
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
    if helm.socket:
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

    cheek = helm.cheek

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
    if helm.nose:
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
                for w, z in helm.nose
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

    helm.crest(local, turn, colour)
