"""Roadside drifts rooted in Hollowmere's painted road surface, in centimetres."""

from math import cos, sin, tau
from random import Random

from mathutils import Vector, noise

from Village.joinery import Sheet, colour, cuts
from Village.road import fade, surface

up = Vector((0, 0, 1))
rng = Random(118)
pick = rng.uniform
triangle = [(0, 0), (1, 0), (0.5, 1)]
quad = [(0, 0), (1, 0), (1, 1), (0, 1)]


def direction(a):
    return Vector((cos(a), sin(a), 0))


def stalk(mesh, foot, head, width, shade):
    cross = direction(pick(0, tau)) * width
    for side in (cross, up.cross(cross)):
        mesh.face(
            [foot - side, foot + side, head + side * 0.6, head - side * 0.6],
            shade,
            quad,
        )


def rosette(mesh, base, size, tint):
    # Each leaf folds along a lighter midrib and dips towards the tip.
    angle = pick(0, tau)
    for i in range(8):
        axis = direction(angle + 2.4 * i)
        length = size * pick(0.75, 1.23)
        side = up.cross(axis) * length * pick(0.16, 0.27)
        tip = base + (axis * (1 - 0.06 * i) + up * (0.18 + 0.094 * i)) * length
        rib = base.lerp(tip, 0.54) + up * length * 0.19
        light = pick(0.71, 1.16)
        for sign in (-1, 1):
            edge = rib + side * sign - up * length * 0.085
            mesh.face(
                [base, edge, tip, rib],
                [
                    colour("26391e"),
                    colour(tint, light * 0.76),
                    colour(tint, light),
                    colour(tint, light * 1.19),
                ],
                quad,
            )


def shrub(mesh, root, size):
    for j in range(14):
        axis = direction(j * 2.4)
        crown = root + (axis * pick(0.16, 0.79) + up * pick(0.46, 1.1)) * size
        stalk(mesh, root, crown, 1.5, "675234")
        for i in range(5):
            bud = root.lerp(crown, 0.48 + 0.13 * i)
            rosette(
                mesh,
                bud,
                size * pick(0.19, 0.29),
                rng.choice(("588145", "77974a", "a1ad4d", "567f52")),
            )


def bloom(mesh, root, height, tint):
    head = root + direction(pick(0, tau)) * pick(1, 9) + up * height
    stalk(mesh, root, head, 0.52, "728337")
    incline = direction(pick(0, tau)) * pick(0.1, 0.72)
    for j in range(6):
        axis = direction(j * tau / 6)
        side = up.cross(axis) * 1.64
        rim = head + axis * 3.7 + up * (1.8 + incline.dot(axis) * 3.7)
        mesh.face(
            [head, rim - side, rim + axis * 0.92, rim + side],
            [colour("e49139"), *[colour(tint)] * 3],
            quad,
        )


def tuft(mesh, root, height, dry):
    tip = rng.choice(
        ("d5ac60", "c8b470") if dry else ("83aa40", "719c4a", "a6b649", "69904d")
    )
    for i in range(14):
        axis = direction(i * 2.4 + pick(-0.45, 0.45))
        foot = root + axis * pick(0, 7)
        side = up.cross(axis) * pick(0.85, 1.95)
        reach = height * pick(0.61, 1.2)
        shoulder = foot + (up * 0.62 + axis * 0.17) * reach
        point = foot + (up + axis * pick(0.21, 0.74)) * reach
        mid = colour(tip, pick(0.43, 0.79))
        mesh.face(
            [foot - side, foot + side, shoulder + side * 0.7, shoulder - side * 0.7],
            [colour("302e17"), colour("384324"), mid, mid],
            quad,
        )
        mesh.face(
            [shoulder - side * 0.7, shoulder + side * 0.7, point],
            [mid, mid, colour(tip)],
            triangle,
        )
    if dry and height > 24:
        for _ in range(3):
            seed = root + direction(pick(0, tau)) * 11 + up * height * pick(1.25, 1.67)
            stalk(mesh, root, seed, 0.44, "b78d4d")
            stalk(mesh, seed, seed + up * 6, 1.1, "daba7b")


def turf():
    mesh = Sheet("Paint")
    # Thickets at the corners of the shop, behind the well and by the carts.
    for sx, sy in (
        (-3270, -581),
        (-3160, -617),
        (-2110, -574),
        (-3650, 537),
        (-4200, -470),
        (-2990, 617),
        (-2650, 591),
        (-1360, -376),
        (-1900, -714),
        (-4110, 683),
        (-3290, 636),
        (-3480, -537),
    ):
        shrub(mesh, Vector((sx, sy, surface(sx, sy)[0] - 3)), pick(57, 91))

    for sx, sy in (
        (-4250, 730),
        (-4090, -644),
        (-3410, 870),
        (-3070, 1050),
        (-1350, 1080),
    ):
        for _ in range(5):
            x, y = sx + pick(-42, 42), sy + pick(-64, 64)
            shrub(mesh, Vector((x, y, surface(x, y)[0] - 4)), pick(29, 62))

    for _ in range(12500):
        x, y = pick(-4360, -1240), pick(-1120, 1120)
        # Keep interiors and covered stalls clear even beyond the worn paths.
        if (
            (y < -661 and -3240 < x < -2160)
            or (-2460 < x < -1460 and 145 < y < 625)
            or (x > -1810 and y < -520)
        ):
            continue
        # Leave broken wheel tracks across the two grass aprons.
        if abs(x + 3930) < 196 and abs(abs(y - 443 - 0.14 * (x + 3930)) - 62) < 21:
            continue
        if abs(x + 3200) < 223 and abs(abs(y - 835 + 0.23 * (x + 3200)) - 62) < 19:
            continue
        z, _, edge = surface(x, y)
        if edge < 10 or abs(y) < 126:
            continue
        bank = fade((edge - 8) / 113)
        patch = noise.noise(Vector((x / 123, y / 93, 8.2)))
        if rng.random() > (0.13 + 0.87 * bank) * (0.78 + patch):
            continue
        damp = y < 0 and y > -500 or (-3000 < x < -2400 and 410 < y < 670)
        dry = not damp and noise.noise(Vector((x / 180, y / 145, 3.6))) > 0.08
        height = pick(12, 34) * (0.32 + 0.68 * bank) * (0.85 + patch * 0.68)
        root = Vector((x, y, z - 2))
        tuft(mesh, root, height, dry)
        if bank > 0.27 and rng.random() < (0.28 if damp else 0.085):
            rosette(
                mesh,
                root,
                pick(17, 33) * (0.45 + 0.55 * bank),
                rng.choice(("5d944c", "61935c", "96ae45", "819c39")),
            )
            if rng.random() < 0.22:
                tint = rng.choice(("ffcb53", "fff5d4", "e69b53", "cbb2ee"))
                for _ in range(rng.randint(3, 7)):
                    bloom(mesh, root, height + pick(8, 23), tint)
    mesh.build()
    cuts.export("Turf")
