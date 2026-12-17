"""Procedural fir boughs, hills and a seamless breeze with distant calls."""

from collections.abc import Sequence
from math import cos, sin, tau
from random import Random
import wave

import bpy
import numpy as np
from mathutils import Vector, noise

from Village.road import road
from Village.joinery import Sheet, shaft, cuts, colour, u, rng, block, tint


def fir():
    # Paint a single cutout with branching sprays, including the warm spring growth at their ends.
    image = bpy.data.images.new("Needles", 512, 512, alpha=True)
    rgba = np.zeros((512, 512, 4), dtype=np.float32)

    def line(x, y, a, b, w, shade):
        n = int(max(abs(x - a), abs(y - b))) + 1
        xx, yy = np.linspace(x, a, n).astype(int), np.linspace(y, b, n).astype(int)
        for i in range(-w, w + 1):
            for j in range(-w, w + 1):
                rgba[np.clip(yy + i, 0, 511), np.clip(xx + j, 0, 511)] = (
                    shade * 0.88,
                    shade,
                    shade * 0.83,
                    1,
                )

    line(256, 0, 256, 482, 3, 0.31)
    for i in range(36):
        sign = 1 if i % 2 else -1
        y = 9 + 12 * i
        length = u(119, 222) * (1 - i / 41)
        for k in range(17):
            x1 = 256 + sign * length * k / 17
            y1 = y + k * 4
            x2 = x1 + sign * u(16, 32)
            y2 = y1 + u(8, 38) * (1 if k % 2 else -1)
            line(256, y, x1, y1, 1, 0.21)
            line(x1, y1, x2, y2, 2, u(0.32, 0.61))
            for j in range(7):
                line(
                    x1 + sign * j * 2,
                    y1 + (y2 - y1) * j / 8,
                    x2 + u(-16, 16),
                    y2 + u(-17, 18),
                    1,
                    u(0.37, 0.95),
                )
    image.pixels.foreach_set(rgba.ravel())
    image.filepath_raw = str(cuts.out / "Needles.png")
    image.file_format = "PNG"
    image.save()
    # Preserve the scatter stream used by turf, hills and later commissions.
    # Each of the former 135 branches drew three scalars and four sprays.
    for _ in range(135):
        for _ in range(3):
            rng.random()
        for _ in range(4):
            rng.random()
            rng.random()
            rng.randrange(4)
            rng.random()
    # VaultCuts also advances its UV offset once per solid. Retain the
    # original trunk and 45 bough offsets for the next village commission.
    offsets = cuts.rng.getstate()
    crown(
        "Fir",
        731,
        (216, 268, 311, 418, 462, 511, 579, 672, 707, 783, 845, 903, 952, 994),
        1,
        0,
        folded_levels=14,
        trailing_levels=6,
        leader_spread=1.45,
    )
    crown(
        "FirMantle",
        418,
        (
            184,
            244,
            292,
            343,
            386,
            454,
            531,
            578,
            623,
            682,
            731,
            796,
            849,
            895,
            941,
            976,
            1014,
        ),
        1.12,
        0.27,
        trailing_levels=6,
    )
    crown(
        "FirSpire",
        927,
        (
            317,
            362,
            418,
            485,
            536,
            588,
            643,
            704,
            756,
            804,
            849,
            885,
            924,
            964,
            998,
            1021,
        ),
        0.81,
        0.12,
        folded_levels=2,
        trailing_levels=4,
        shoot_clearance=190,
    )
    cuts.rng.setstate(offsets)
    for _ in range(46 * 2):
        cuts.rng.random()


def trunk(seed, lean, heights):
    # A single skin runs from the leader to below grade. Eight angular
    # samples per root keep each ridge narrow where it meets the soil.
    vary = Random(seed + 2).uniform
    roots = [(h, vary(19, 61), vary(-0.21, 0.21), vary(2, 5)) for h in heights]
    count = len(roots) * 8
    vertices: list[Vector] = []
    faces: list[Sequence[int]] = []
    lengths = [0.0] * count
    grain = []
    for z in (1030, 300, 150, 110, 80, 55, 37, 24, 15, 9, 3, -6, -46):
        center = lean * ((z + 46) / 1076) + Vector((0, 0, z))
        radius = 27 - 25.2 * (z + 46) / 1076
        for i in range(count):
            height, reach, bend, width = roots[i // 8]
            flare = max(0, 1 - max(0, z) / height)
            # Fade twist to zero between roots so adjacent sectors cannot cross.
            profile = sin((i % 8) * tau / 16)
            ridge = profile**width
            angle = tau * i / count + bend * flare * profile
            extent = radius + 4 * flare**2 + reach * ridge * flare ** (width - 0.5)
            point = center + extent * Vector((cos(angle), sin(angle), 0))
            a = len(vertices)
            if a >= count:
                lengths[i] += (point - vertices[a - count]).length
                b = a + 1 if i < count - 1 else a + 1 - count
                faces.append((a - count, b - count, b, a))
            vertices.append(point)
            grain.append((2 * i / count, -lengths[i] / 98))

    faces.extend(
        (list(range(count)), list(range(len(vertices) - count, len(vertices))))
    )
    cuts.solid(vertices, faces, "Bark", 0, 180)
    tint("d5b998")
    mesh = cuts.parts[-1].data
    uv = mesh.uv_layers.active.data
    paint = mesh.color_attributes["Tint"].data
    for v in mesh.vertices:
        dry = min(1, max(0, v.co.z / 0.5))
        paint[v.index].color_srgb = colour("d5b998", 0.53 + 0.38 * dry)
    for face in mesh.polygons:
        if len({i // count for i in face.vertices}) == 1:
            continue  # Retain planar projection on the hidden end caps.
        face.use_smooth = True
        wrap = any(i % count == count - 1 for i in face.vertices)
        for loop in face.loop_indices:
            u_coord, v_coord = grain[mesh.loops[loop].vertex_index]
            uv[loop].uv = (2 if wrap and u_coord == 0 else u_coord, v_coord)

    # Preserve the old six root offsets for the branch UVs and next tree.
    for _ in heights:
        cuts.rng.random()
        cuts.rng.random()


def trailing_spray(boughs, start, end, width, low, high, vary, clearance):
    # Stagger the junctions down the rib and let older side shoots trail.
    # Each uses the full cutout so the painted stem meets the supporting twig.
    up = Vector((0, 0, 1))
    twig = (end - start) * vary(0.69, 0.98)
    uv = [(0, 0), (1, 0), (1, 1), (0, 1)]
    across = width * 0.45
    tip = start + twig
    boughs.face(
        [start - across, start + across, tip + across, tip - across],
        [low, low, high, high],
        uv,
    )
    for i in range(5):
        hand = -1 if i % 2 else 1
        t = 0.15 * i + vary(0.04, 0.18)
        root = start + twig * t
        shoot = (
            twig * vary(0.18, 0.35)
            + width * hand * vary(0.56, 1.05) * (1 - t * 0.7)
            - up * width.length * vary(0.16, 0.68)
        )
        # Keep the free tips above the eye line at the alley turn on Spire.
        shoot.z = max(shoot.z, clearance - root.z)
        tip = root + shoot
        across = (
            (up.cross(shoot) + up * width.length * vary(-0.72, 0.72)).normalized()
            * width.length
            * vary(0.23, 0.38)
        )
        tint = tuple(a + (b - a) * t for a, b in zip(low, high))
        boughs.face(
            [root - across, root + across, tip + across, tip - across],
            [tint, tint, high, high],
            uv,
        )


def crown(
    name,
    seed,
    tiers,
    spread,
    droop,
    *,
    folded_levels=0,
    trailing_levels=0,
    shoot_clearance=135,
    leader_spread=1,
):
    tree = Random(seed)
    vary = tree.uniform
    # Keep details independent of whorl spacing and trunk UV offsets.
    bend = Random(seed + 1).uniform
    trail = Random(seed + 3).uniform
    up = Vector((0, 0, 1))
    lean = Vector((23, -31, 0))
    trunk(seed, lean, [vary(70, 108) for _ in range(6)])
    # Broken lower limbs below the live crown.
    for i in range(6, 12):
        t = i * 2.4
        radial = Vector((cos(t), sin(t), 0))
        base = up * vary(79, 201)
        shaft(
            base,
            base + radial * vary(35, 69) - up * vary(5, 28),
            5,
            "Bark",
            "b59b7c",
            5,
            2,
        )

    boughs = Sheet("Needles")
    for level, h in enumerate(tiers):
        # Preserve the original branch positions under the new shoots.
        # Fold the roadside fir and the two exposed skirts of the spire.
        folded = level < folded_levels
        count = tree.randint(5, 8)
        phase = vary(0, tau)
        for i in range(count):
            t = phase + tau * (i + vary(-0.2, 0.2)) / count
            radial = Vector((cos(t), sin(t), 0))
            side = Vector((-sin(t), cos(t), 0))
            z = h + (vary(-33, 21) if folded else vary(-17, 17))
            base = up * z + lean * ((z + 46) / 1076)
            # A scoured flank lets the sky through several successive tiers.
            reach = (vary(162, 261) if folded else vary(176, 271)) * (
                (1060 - z) / 840
            ) ** 0.72
            reach *= spread
            # Give the upper shoots enough overlap to frame the stem.
            # Ease back towards the tip to retain the original height.
            if h >= 783:
                reach *= 1 + (leader_spread - 1) * min(1, (1030 - z) / 85)
            if 3 <= level <= 7 and radial.x > 0.55:
                reach *= 0.44
            rise = (
                (vary(-0.62, -0.06) if folded else vary(-0.48, -0.19))
                - droop
                + (0.58 + droop) * (z / 1030) ** 3
            )
            # Keep the lowest sprays clear of the ground even on broad trees.
            # Six fans span at most 1.18 times reach, with additional tip sag.
            rise = max(rise, (135 - z) / (1.18 * reach))
            axis = radial + up * rise
            shaft(
                base,
                base + axis * reach * 0.85,
                1 + reach * 0.019,
                "Bark",
                "a08c72",
                4,
                0.6,
            )
            # Each spray grows from the woody rib. Hang the outer fans over
            # the branch edge and sweep the terminal shoot back into the light.
            for j in range(6):
                hand = 1 if j % 2 else -1
                start = base + axis * reach * (0.11 * j)
                if j == 5:
                    direction = (
                        axis + up * bend(0.03, 0.4) + side * bend(-0.23, 0.23)
                        if folded
                        else axis + up * 0.32
                    )
                else:
                    direction = (
                        axis
                        + side * hand * vary(0.42, 0.93)
                        - up * (vary(0.02, 0.42) if folded else vary(0.03, 0.36))
                    )
                end = start + direction * reach * (
                    vary(0.38, 0.63) if folded else vary(0.45, 0.63)
                )
                w = (
                    (
                        up.cross(direction)
                        + up * (vary(-0.6, 0.6) if folded else vary(-0.8, 0.8))
                    ).normalized()
                    * reach
                    * (vary(0.21, 0.36) if folded else vary(0.19, 0.34))
                )
                low = colour("31483d", vary(0.79, 1.11))
                high = colour(
                    tree.choice(("809850", "648960", "709270", "8ba659")),
                    vary(0.86, 1.16),
                )
                if level < trailing_levels:
                    if folded:
                        # Preserve the subdued tips on folded tiers.
                        high = tuple(a + (b - a) * 0.824 for a, b in zip(low, high))
                        if trailing_levels < folded_levels:
                            # Keep the upper folds in phase. Each replaced fan
                            # sampled one bow and three bends on each wing.
                            for _ in range(7):
                                bend(0, 1)
                    trailing_spray(
                        boughs, start, end, w, low, high, trail, shoot_clearance
                    )
                    continue
                if not folded:
                    # Bend the outer third away from the plane of the inner fan,
                    # so a spray never vanishes all at once when seen edge-on.
                    mid = start.lerp(end, 0.62) + up * reach * (
                        0.09 if j != 5 else -0.06
                    )
                    tint = tuple(a + (b - a) * 0.62 for a, b in zip(low, high))
                    boughs.face(
                        [start - w, start + w, mid + w, mid - w],
                        [low, low, tint, tint],
                        [(0, 0), (1, 0), (1, 0.62), (0, 0.62)],
                    )
                    boughs.face(
                        [mid - w, mid + w, end + w, end - w],
                        [tint, tint, high, high],
                        [(0, 0.62), (1, 0.62), (1, 1), (0, 1)],
                    )
                    continue
                # Two trailing wings meet along the twig. Curl their tips
                # towards the light while older growth hangs below the rib.
                bow = bend(-0.1, -0.03) if j == 5 else bend(-0.05, 0.12)
                mid = start.lerp(end, 0.56) + up * reach * bow
                tint = tuple(a + (b - a) * 0.56 for a, b in zip(low, high))
                for wing in (-1, 1):
                    fall = up * w.length * bend(0.25, 0.82)
                    edge = w * wing - fall
                    outer = mid + edge * bend(0.95, 1.2)
                    tip = end + edge * 0.98 + up * reach * bend(0, 0.05)
                    uv_edge = 0.5 + wing * 0.5
                    boughs.face(
                        [start, start + edge * 0.77, outer, mid],
                        [low, low, tint, tint],
                        [(0.5, 0), (uv_edge, 0), (uv_edge, 0.56), (0.5, 0.56)],
                    )
                    boughs.face(
                        [mid, outer, tip, end],
                        [tint, tint, high, high],
                        [(0.5, 0.56), (uv_edge, 0.56), (uv_edge, 1), (0.5, 1)],
                    )
    # Narrow upright leader above the topmost radial growth.
    for i in range(3):
        t = i * tau / 6
        w = Vector((cos(t), sin(t), 0)) * 19
        start = lean + up * 992
        end = lean + up * 1048 + w * 0.22
        boughs.face(
            [start - w, start + w, end + w, end - w],
            "799862",
            [(0, 0), (1, 0), (1, 1), (0, 1)],
        )
    boughs.build()
    cuts.export(name)


def uplands():
    # A separate radial skyline keeps the underground rooms clear underneath.
    for far in (False, True):
        mountains = Sheet("Peaks" if far else "Grass")
        prev: list[tuple] = []
        for j in range(27):
            row = []
            for i in range(256):
                a = tau * i / 256
                if far:
                    r = 5600 + 430 * j
                    x, y = r * cos(a), r * sin(a)
                else:
                    # Blend the rectangular meadow into a round rim. Row 23
                    # reaches at most 55 m, inside the peaks on all diagonals.
                    scale = max(abs(cos(a)), abs(sin(a)))
                    t = j / 26
                    x = ((1 - t) * 1600 / scale + t * 5900) * cos(a)
                    y = ((1 - t) * 1800 / scale + t * 5900) * sin(a)
                n = noise.fractal(Vector((x / 2440, y / 2440, 3.5)), 0.82, 2.1, 6)
                if far:
                    # Wind the ridge line around a lower, cooler saddle.
                    crest = 1170 * sin(7 * a + 0.055 * j) + 620 * sin(13 * a)
                    z = 1450 + max(0, j * 166 + 2420 * n + crest) * min(1, j / 5)
                    color = "d7e2ef" if z > 4910 + 490 * sin(a * 27) else "64799d"
                else:
                    rise = 79 * j + min(1, j / 7) * (610 * n + 175 * sin(11 * a))
                    # Even the lowest trough on row 23 hides the 14.5 m
                    # clearance under the peaks. Keep the vault below clear.
                    z = 300 + max(54 * j, rise)
                    # Bury the centre of the east lip inside the sun wall,
                    # above the gate pocket. Rise gradually over the vault.
                    if not j and x > 0 and abs(y) < 590:
                        z = 970
                    elif j and x > 1600:
                        clearance = 1050 + min(400, (x - 1800) * 0.38)
                        shoulder = min(1, abs(y) / 860)
                        relief = 145 + 420 * n + 120 * sin(9 * a)
                        z = max(z, clearance + shoulder * max(0, relief))
                    color = "759251" if z < 1030 else "677969"
                row.append(((x - 2800, y, z), colour(color, u(0.96, 1.04))))
            if j:
                for i in range(256):
                    points, colors = zip(prev[i - 1], row[i - 1], row[i], prev[i])
                    # Map the steep slopes from the side so the moss and
                    # scree retain their scale on the cliff faces.
                    p, q, r, s = (Vector(point) for point in points)
                    normal = (r - p).cross(s - q)
                    axis = max(range(3), key=lambda k: abs(normal[k]))
                    uvs = [
                        (point[(axis + 1) % 3] / 860, point[(axis + 2) % 3] / 860)
                        for point in points
                    ]
                    mountains.face(points, list(colors), uvs)
            prev = row
        mountains.build()
    cuts.export("Hills")


def worn_tread(i, wear):
    # Preserve the 1 cm, two-segment roundover along both walking edges.
    front, top = -1050 + i * 50, 285 - 15 * i
    arc = 1 - 0.5**0.5
    profile = [
        (0, 34),
        (0, 14),
        (0, 5),
        (0, 1),
        (arc, arc),
        (1, 0),
        (7, 0),
        (26, 0),
        (43, 0),
        (49, 0),
        (50 - arc, arc),
        (50, 1),
        (50, 34),
    ]
    rings = [
        [(front - depth, y, top - drop) for depth, drop in profile]
        for y in range(-140, 141, 20)
    ]
    cuts.loft(rings, "Paving", scale=270)
    tint("e8d2b4")
    mesh = cuts.parts[-1].data
    paint = mesh.color_attributes["Tint"].data
    # Dirt survives against the wall and in the angle under the next riser.
    # Foot traffic exposes pale stone in a wandering band at the lip.
    centre = 13 * sin(i * 0.43)
    for ring in range(len(rings)):
        distance = abs(ring * 20 - 140 - centre)
        path = max(0, 1 - (distance / wear.uniform(80, 110)) ** 2)
        rub = wear.uniform(0.72, 1) * path
        for j, (depth, drop) in enumerate(profile):
            # From above the riser is hidden. Carry its shadow across the
            # back half of the tread so the next pale nose stays distinct.
            lip = max(0, 1 - depth / 17 - drop / 2)
            bed = max(0, (depth - 24) / 26)
            face = min(1, drop / 5)
            shade = (0.75 + 0.18 * path) * (1 - 0.54 * max(bed, face))
            shade += lip * (0.23 + 0.14 * rub)
            paint[ring * len(profile) + j].color_srgb = colour("e8d2b4", shade)


def ground():
    road()
    # Weathered stairs and repeated pilasters, with a single connected landing per tread.
    block(-1150, 0, 285, 100, 280, 30, "Paving", "dfd5b3", 0)
    wear = Random(226)
    for i in range(19):
        worn_tread(i, wear)
    block(-675, 0, 665, 1050, 280, 70, "Ashlar", bevel=0)
    for s in (-1, 1):
        block(-630, s * 230, 340, 980, 200, 720, "Moss", bevel=0)
        for i in range(4):
            x = -1000 + 238 * i
            # Shared beds keep the stack closed and the capital seated.
            base = 231 - i * 69
            low: float = base
            for j in range(1, 8):
                high = base + j * 54 + (wear.uniform(-9, 9) if j < 7 else 0)
                block(
                    x,
                    s * 132,
                    (low + high) / 2,
                    54,
                    27,
                    high - low,
                    "Granite",
                    bevel=wear.uniform(1.2, 2.8),
                )
                low = high
            block(x, s * 132, 622 - i * 69, 66, 43, 18, "Granite")
    cuts.export("Steps")


def meadow_sound():
    # Circular FFT filtering leaves a seamless, gusting wind bed.
    audio = Random(9874)
    hz = 24000
    n = hz * 23
    t = np.arange(n) / hz
    frequencies = np.fft.rfftfreq(n, 1 / hz)
    roll = 1 / (1 + (frequencies / 540) ** 1.6)
    breeze = np.fft.irfft(np.fft.rfft(np.random.default_rng(77).normal(size=n)) * roll)
    samples = breeze * (
        0.09 + 0.025 * np.sin(tau * 3 * t / 23) + 0.014 * np.sin(tau * 7 * t / 23)
    )
    for start in (0.6, 2.9, 6.5, 10.0, 12.2, 17.0, 21.0):
        base = audio.uniform(1690, 3250)
        for note in range(audio.randrange(3, 7)):
            count = int(hz * audio.uniform(0.055, 0.19))
            q = np.arange(count) / count
            freq = base * (1 + 0.23 * np.sin(q * 5 + note) + 0.04 * np.sin(q * 28))
            envelope = np.sin(q * np.pi) ** 2
            offset = int(hz * start)
            samples[offset : offset + count] += (
                0.047 * envelope * np.sin(np.cumsum(freq * tau / hz))
            )
            start += count / hz + audio.uniform(0.022, 0.096)
    with wave.open(str(cuts.out / "Breeze.wav"), "w") as stream:
        stream.setparams((1, 2, hz, 0, "NONE", ""))
        stream.writeframes((samples * 32767).astype("<i2").tobytes())
