"""Fabric and dry goods for Provisions. UV islands are laid out in finishes.linen."""

from math import cos, sin, tau
from random import Random
from Village.joinery import Sheet, block, cuts, shaft

sides = (-1, 1)


def grain_sack(x, y, z, size, tone):
    """Sag around the grain, then gather the cloth under a flax tie."""
    cloth = Sheet("Linen")
    profile = [
        (0, 10),
        (2, 14),
        (9, 16),
        (21, 15),
        (30, 11),
        (35, 5),
        (37, 4),
        (42, 8),
        (43, 6),
        (39, 2),
        (38, 0.5),
    ]

    def sample(i, j):
        a = tau * i / 36
        h, r = profile[j]
        r *= size * (
            1 + 0.05 * cos(a * 3) + 0.08 * sin(a * 7 + h * 0.12) + 0.06 * cos(a * 11)
        )
        point = (
            x + r * cos(a),
            y + r * sin(a) + size * h * 0.09,
            z + size * (h + min(h / 30, 1) * sin(5 * a)),
        )
        return point, (0.55 + 0.4 * i / 36, 0.05 + j * 0.04)

    for j in range(len(profile) - 1):
        for i in range(36):
            points, uv = zip(
                sample(i, j),
                sample(i + 1, j),
                sample(i + 1, j + 1),
                sample(i, j + 1),
                strict=True,
            )
            cloth.face(points, tone, uv)
    cloth.build()
    for h in (35, 36, 37):
        shaft(
            (x, y + 3 * size, z + h * size),
            (x, y + 3 * size, z + (h + 1) * size),
            5.5 * size,
            "Paint",
            "694327",
            16,
        )
    for dx in (-1, 1):
        shaft(
            (x + 4 * size, y + 5 * size, z + 36 * size),
            (x + 10 * size, y + dx * 5, z + 29 * size),
            0.6,
            "Paint",
            "6f4828",
            6,
        )


def herb_bundle(x, y, top, z):
    sprigs = Random(y)
    shaft((x, y, top), (x, y, z), 0.48, "Paint", "ad8552", 6)
    foliage = Sheet("Linen")
    for i in range(14):
        a = tau * i / 14
        length = sprigs.uniform(23, 41)

        def stem(t):
            return (x + 9 * t * cos(a), y + 10 * t * sin(a), z - length * t)

        shaft(stem(-0.14), stem(1), 0.42, "Paint", "796431", 5)
        for j in range(6):
            t = 0.22 + j * 0.13
            bx, by, bz = stem(t)
            b = a + j * 2.4

            def leaf(w, d):
                return (
                    bx + w * cos(b) - d * sin(b),
                    by + w * sin(b) + d * cos(b),
                    bz - 0.72 * w - 0.45 * abs(d),
                )

            dye = sprigs.choice(("657035", "9f9443", "757e3e", "ab7834"))
            for side in sides:
                foliage.face(
                    [leaf(0, 0), leaf(3, 1.8 * side), leaf(7, 0)],
                    dye,
                    [(0.6, 0.1), (0.63, 0.16), (0.6, 0.21)],
                )
    foliage.build()
    shaft((x, y, z - 2), (x, y, z + 2), 2.7, "Paint", "c29e68", 10)


def crate_linen():
    cloth = Sheet("Linen")
    # Travel over the top rail, then fall freely in front of the slats.
    path = [
        (-183, 151),
        (-161, 151),
        (-145, 151),
        (-141, 146),
        (-140, 138),
        (-139, 122),
        (-138, 108),
    ]

    def sample(i, j):
        x, z = path[j]
        fold = 1.2 * sin(i * 0.59) + 0.5 * cos(i * 1.1)
        # The top rests on the lid. Let the pleats deepen beyond the edge.
        drop = 0.15 + 0.75 * max(0, j - 2)
        return (x + fold, -335 + i * 1.6, z + drop * (fold + 0.12 * i)), (
            0.75 + i * 0.009,
            0.45 - j * 0.06,
        )

    for i in range(-17, 17):
        for j in range(len(path) - 1):
            points, uv = zip(
                sample(i, j),
                sample(i, j + 1),
                sample(i + 1, j + 1),
                sample(i + 1, j),
                strict=True,
            )
            cloth.face(points, "61412c" if abs(i) in (11, 14, 15) else "c7a478", uv)
    cloth.build()


def merchant_banner():
    shaft((-320, -72, 281), (-320, 72, 281), 4, "Bronze", n=12)
    for side in sides:
        block(-330, side * 60, 281, 24, 6, 7, "Iron")
        block(-320, side * 48, 274, 9, 8, 20, "Timber", "956331")
    cloth = Sheet("Linen")

    def point(i, j):
        y = i * 2
        drop = j / 20
        sag = 3 * (1 - (y / 48) ** 2)
        fold = (1.7 * cos(y * 0.24) + 0.8 * sin(y * 0.44)) * (1 - 0.52 * drop)
        z = 267 - sag - (82 - 13 * abs(y) / 56) * drop
        return (-317 + fold, y, z), ((768 + 8.5 * i) / 1024, (1004 - 472 * drop) / 1024)

    for i in range(-28, 28):
        for j in range(20):
            points, uv = zip(
                point(i, j),
                point(i, j + 1),
                point(i + 1, j + 1),
                point(i + 1, j),
                strict=True,
            )
            cloth.face(points, "ffffff", uv)
    cloth.build()


def runner():
    # Keep the pile profile underfoot. Complex collision uses the rendered
    # surface, so flattening these low rises shifts the trade and runner poses.
    first = len(cuts.parts)
    block(85, 0, 4.6, 373, 173, 1, "Linen", "ffffff", 0)
    for centre in range(-59, 230, 72):
        for radius, level in ((34, 5.2), (29, 5.4), (17, 5.6), (11, 5.8)):
            shaft(
                (centre, 0, 5.1),
                (centre, 0, level + 0.2),
                radius,
                "Linen",
                "ffffff",
                8,
            )
    for part in cuts.parts[first:]:
        mesh = part.data
        for face in mesh.polygons:
            if abs(face.normal.z) < 0.5:
                # Project the thin binding onto a strip of the brick ground.
                for index in face.loop_indices:
                    uv = mesh.uv_layers.active.data[index]
                    uv.uv = (0.14 + 0.02 * uv.uv.x, 0.5 + 0.02 * uv.uv.y)
                continue
            for index in face.loop_indices:
                x, y, _ = mesh.vertices[mesh.loops[index].vertex_index].co
                mesh.uv_layers.active.data[index].uv = (
                    (256 + y * 244 / 0.865) / 1024,
                    (512 + (x - 0.85) * 500 / 1.865) / 1024,
                )
    fringe = Random(312)
    for side in sides:
        # Keep the bound tufts at the old contact height on the approach.
        for tuft in range(-81, 82, 6):
            block(
                85 + 190 * side,
                tuft,
                4.7,
                10,
                3,
                1,
                "Paint",
                fringe.choice(("986337", "b9895c", "a57a4b")),
                0,
            )
        for i in range(-42, 43):
            y = i * 2
            shaft(
                (85 + side * 186, y, 4.52),
                (
                    85 + side * fringe.uniform(191, 196),
                    y + fringe.uniform(-0.7, 0.7),
                    4.42,
                ),
                0.58,
                "Paint",
                fringe.choice(("bf975e", "a57a4b", "b9895c")),
                5,
                0.36,
            )
