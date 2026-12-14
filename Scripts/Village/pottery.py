"""Wheel-thrown Provisions stoneware. Coordinates and profile radii in cm."""

from math import cos, sin, tau
import bpy
import numpy as np
from Village.joinery import cuts, colour


def turn(x, y, z, profile, facing, tint="ffffff", scale=1, count=56):
    """Follow (height, radius, texture station) up the outside and down the inside."""
    vertices = []
    faces: list[tuple[int, ...]] = []
    coords: list[tuple[float, float]] = []
    for row, (h, radius, v) in enumerate(profile):
        radius *= scale
        for i in range(count):
            a = facing + tau * (i / count - 0.5)
            r = radius * (1 + 0.005 * sin(3 * a + h * 0.14) + 0.003 * cos(5 * a))
            vertices.append(
                ((x + r * cos(a)) / 100, -(y + r * sin(a)) / 100, (z + h * scale) / 100)
            )
            if row:
                # Reverse winding for mirrored Y. Keep normals shared across the UV seam.
                left = row * count + i
                right = row * count + (i + 1) % count
                faces.append((left - count, left, right, right - count))
                u, next_u = i / count, (i + 1) / count
                prev = profile[row - 1][2]
                coords.extend(((u, prev), (u, v), (next_u, v), (next_u, prev)))
    # Close the underside and knob with small planar islands in the foot and handle colours.
    for perimeter, station in (
        (range(count), 20),
        (range(len(vertices) - 1, len(vertices) - count - 1, -1), 890),
    ):
        faces.append(tuple(perimeter))
        for i in perimeter:
            angle = tau * i / count
            coords.append((0.5 + 0.01 * cos(angle), station + 14 * sin(angle)))
    mesh = bpy.data.meshes.new("Pottery")
    mesh.from_pydata(vertices, [], faces)
    mesh.polygons.foreach_set("use_smooth", [True] * len(faces))
    uv = mesh.uv_layers.new(name="UVMap")
    for loop, (u, v) in zip(uv.data, coords, strict=True):
        loop.uv = (u, v / 1000)
    paint = mesh.color_attributes.new(name="Tint", type="BYTE_COLOR", domain="POINT")
    for c in paint.data:
        c.color_srgb = colour(tint)
    mesh.materials.append(cuts.materials["Pottery"])
    obj = bpy.data.objects.new("Pottery", mesh)
    bpy.context.collection.objects.link(obj)
    cuts.parts.append(obj)


def jar(x, y, z, facing=-0.52, **finish):
    turn(
        x,
        y,
        z,
        [
            (0, 6.6, 10),
            (0, 6.95, 18),
            (0.16, 7.2, 24),
            (0.5, 7.25, 33),
            (0.84, 7, 41),
            (1.05, 7, 47),
            (1.32, 7.5, 54),
            (2.2, 8.75, 79),
            (3.7, 10, 118),
            (5.4, 11, 160),
            (7.5, 11.7, 207),
            (10, 12, 265),
            (12, 11.96, 310),
            (14.4, 11.53, 364),
            (16.35, 10.67, 411),
            (17.65, 9.55, 450),
            (18.52, 8.2, 486),
            (18.9, 7.85, 500),
            (19.35, 7.78, 510),
            (19.63, 7.9, 519),
            (19.9, 8.34, 531),
            (20.28, 8.42, 540),
            (20.62, 8.25, 549),
            (20.85, 7.88, 559),
            (20.8, 7.53, 567),
            (20.48, 7.29, 578),
            (20.12, 7.23, 586),
            (20, 7, 590),
            (20, 6.5, 601),
            (20.65, 6.48, 615),
            (20.96, 6.94, 624),
            (21.23, 7.01, 631),
            (21.5, 6.89, 638),
            (21.75, 6.34, 652),
            (22.08, 6.03, 663),
            (22.7, 5.68, 679),
            (23, 5.4, 689),
            (23.17, 4.65, 707),
            (23.45, 4.17, 720),
            (24.13, 3.55, 740),
            (24.27, 3.21, 749),
            (24.43, 2.17, 773),
            (24.64, 1.88, 782),
            (25.05, 1.66, 793),
            (25.48, 1.72, 803),
            (25.93, 2.13, 817),
            (26.38, 2.26, 828),
            (26.94, 2.18, 841),
            (27.38, 1.87, 854),
            (27.72, 1.25, 870),
            (27.94, 0.61, 885),
            (28, 0.36, 898),
        ],
        facing,
        **finish,
    )


def prepare():
    """Bake a cylindrical atlas in Blender. Station 0 is the foot."""
    cuts.materials["Pottery"] = bpy.data.materials.new("Pottery")
    width, height = 1024, 512
    rng = np.random.default_rng(139)
    y, x = np.indices((height, width))
    u = (x + 0.5) / width
    v = (y + 0.5) / height * 1000

    def noise(step):
        grid = rng.standard_normal((height // step, width // step))

        # Periodic bilinear interpolation keeps the rear join clean.
        def blend(axis, t):
            i = t.astype(int)
            f = t - i
            return (
                np.take(axis, i, mode="wrap", axis=0) * (1 - f[:, None])
                + np.take(axis, i + 1, mode="wrap", axis=0) * f[:, None]
            )

        return blend(blend(grid, y[:, 0] / step).T, x[0] / step).T

    clouds = noise(32) * 0.65 + noise(8) * 0.5 + noise(4) * 0.25
    grain = noise(1)
    rings = v + 1.3 * np.sin(tau * u * 2 + v * 0.018) + 0.36 * clouds
    wheel = np.sin(rings * 0.35) + 0.43 * np.cos(rings * 0.61)
    glaze = np.clip((rings - 420 + 13 * clouds + 2 * grain) / 19, 0, 1) * np.clip(
        (538 - rings + 6 * clouds) / 22, 0, 1
    )
    clay = np.array([201, 135, 73])
    pine = np.array([43, 68, 45]) + clouds[:, :, None] * [12, 9, 4]
    rgb = clay + (pine - clay) * glaze[:, :, None]
    rgb[(rings < 44) | (rings > 768)] = (94, 52, 31)
    joint = np.clip((np.abs(v - 596) - 13) / 25, 0, 1)
    slip = (
        np.minimum.reduce([np.abs(rings - h) for h in (377, 400, 634, 690, 749)]) < 4.8
    )
    rgb[slip] = [233, 206, 155]
    # A single brushed sun mark on the widest part of the belly.
    dx = (u - 0.5) * 1700 + 0.68 * clouds
    dy = rings - 282
    radius = np.hypot(dx, dy)
    sun = (radius < 14) | (
        (np.abs(np.sin(4 * np.arctan2(dy, dx))) < 0.53 * (41 - radius) / 23)
        & (radius > 19)
    )
    diamond = np.abs(np.abs(dx) + np.abs(dy) - 54) < 2.6
    dots = np.hypot(np.minimum(abs(dx), abs(dy)), np.maximum(abs(dx), abs(dy)) - 66) < 4
    rgb[sun | diamond | dots] = [96, 45, 21]
    flecks = np.clip((noise(2) + grain * 0.28 - 1.66) * 2, 0, 1)
    tone = 1 + 0.062 * clouds + 0.047 * grain + 0.024 * wheel - 0.62 * flecks
    rgb *= (tone * (0.26 + 0.74 * joint))[:, :, None]
    rough = 0.51 - 0.255 * glaze + 0.052 * clouds + 0.04 * grain + 0.13 * flecks
    relief = 0.13 * wheel + 0.16 * slip + 0.034 * grain - 0.16 * flecks + 0.07 * clouds
    dv, du = np.gradient(relief)
    normal = np.stack((-du, dv, np.ones_like(dv)), axis=2)
    normal /= np.linalg.norm(normal, axis=2, keepdims=True)

    def save(name, values):
        image = bpy.data.images.new(name, width, height, alpha=False)
        image.colorspace_settings.name = "Non-Color"
        rgba = np.ones((height, width, 4), dtype=np.float32)
        rgba[:, :, :3] = np.clip(values, 0, 1)
        image.pixels.foreach_set(rgba.ravel())
        image.filepath_raw = str(cuts.out / (name + ".png"))
        image.file_format = "PNG"
        image.save()

    save("Kiln", rgb / 255)
    save("KilnRough", rough[:, :, None])
    save("KilnNormal", normal * 0.5 + 0.5)


def bottle(x, y, z, facing=-0.86, **finish):
    turn(
        x,
        y,
        z,
        [
            (0, 4.6, 10),
            (0, 5, 20),
            (0.22, 5.4, 30),
            (0.8, 5.4, 40),
            (1, 5.2, 48),
            (1.35, 5.3, 56),
            (2.3, 6.3, 80),
            (4.5, 7.6, 128),
            (7.5, 8.5, 190),
            (11, 8.9, 260),
            (13, 8.95, 300),
            (15, 8.8, 340),
            (17, 8.3, 380),
            (18.5, 7.55, 410),
            (20, 6.25, 432),
            (21.5, 4.35, 449),
            (22.7, 3.4, 461),
            (24, 3.05, 470),
            (26, 2.88, 482),
            (30.9, 2.86, 512),
            (31.5, 3, 518),
            (31.85, 3.6, 524),
            (32.25, 3.85, 530),
            (33.35, 3.85, 542),
            (33.85, 3.55, 550),
            (34, 3.12, 555),
            (33.95, 2.55, 560),
            (33.68, 2.25, 544),
            (33.2, 2.18, 526),
            (26, 2.15, 509),
            (23, 2.42, 498),
            (21, 3.4, 489),
            (18, 6.6, 478),
            (15, 7.8, 467),
            (12, 8, 459),
            (8, 7.65, 450),
            (5, 6.9, 442),
            (2.5, 5.25, 436),
            (1.7, 4.25, 430),
            (1.4, 3, 425),
            (1.4, 0.4, 420),
        ],
        facing,
        **finish,
    )


def crock(x, y, z, facing=0.46, **finish):
    turn(
        x,
        y,
        z,
        [
            (0, 7.45, 10),
            (0, 7.9, 18),
            (0.22, 8.3, 26),
            (0.72, 8.4, 35),
            (1.08, 8.15, 44),
            (1.4, 8.35, 51),
            (2.3, 9.35, 69),
            (3.5, 10.35, 94),
            (5, 11, 125),
            (7, 11.4, 165),
            (10, 11.6, 225),
            (13, 11.7, 282),
            (16, 11.65, 340),
            (18, 11.5, 377),
            (19.2, 11.35, 400),
            (20.2, 11.08, 418),
            (21.3, 10.58, 443),
            (22.1, 9.9, 466),
            (22.65, 9.58, 481),
            (23.25, 9.58, 493),
            (23.65, 9.85, 503),
            (23.95, 10.6, 517),
            (24.25, 10.95, 524),
            (24.85, 11, 533),
            (25.45, 10.8, 543),
            (25.88, 10.35, 551),
            (26, 9.8, 556),
            (25.98, 9.25, 560),
            (25.75, 8.82, 551),
            (25.1, 8.58, 537),
            (23.4, 8.58, 512),
            (22.25, 8.7, 501),
            (20.15, 10, 487),
            (18, 10.45, 479),
            (13, 10.65, 467),
            (8, 10.44, 455),
            (5, 9.98, 446),
            (3.6, 9.28, 440),
            (2.6, 8.2, 434),
            (2, 6.5, 429),
            (1.8, 4, 425),
            (1.8, 0.45, 420),
        ],
        facing,
        **finish,
    )
