"""Shapes and sounds shared by the creatures of the mine. Set cuts.out before importing this."""

from array import array
from math import cos, sin, tau
import wave

import numpy as np
from Humans.textures import save_rgb
from Plate.pelt import skin
import VaultCuts as cuts

RATE = 44100


def relief_normal(part, name, height, strength):
    x = strength * (np.roll(height, 1, 1) - np.roll(height, -1, 1))
    y = strength * (np.roll(height, -1, 0) - np.roll(height, 1, 0))
    k = 0.5 / np.sqrt(1 + x * x + y * y)
    save_rgb(part, name, [0.5 + x * k, 0.5 + y * k, 0.5 + k])


def dye(color):
    mesh = cuts.parts[-1].data
    layer = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
    shade_of = tuple(k / 255 for k in bytes.fromhex(color)) + (1,)
    for item in layer.data:
        item.color_srgb = shade_of


def block(x, y, z, sx, sy, sz, color, material, bevel=1.2, scale=60):
    cuts.box(x, y, z, sx, sy, sz, material, bevel, scale)
    dye(color)


def tube(points, radius, color, material, n=10):
    """A bent bar through points, for horns, bows and chain links."""
    pts = [np.array(p, float) for p in points]
    rings = []
    up = np.array([0.3, 0.2, 1.0])
    for i, p in enumerate(pts):
        ahead = pts[min(i + 1, len(pts) - 1)] - pts[max(i - 1, 0)]
        ahead /= np.linalg.norm(ahead)
        a = np.cross(ahead, up)
        a /= np.linalg.norm(a)
        b = np.cross(a, ahead)
        r = radius[i] if isinstance(radius, (list, tuple)) else radius
        rings.append(
            [
                tuple(p + r * (cos(tau * k / n) * a + sin(tau * k / n) * b))
                for k in range(n)
            ]
        )
    cuts.loft(rings, material, 0, 45)
    dye(color)
    mesh = cuts.parts[-1].data
    travelled = [0.0]
    for p, q in zip(pts, pts[1:]):
        travelled.append(travelled[-1] + float(np.linalg.norm(q - p)))
    widest = max(radius) if isinstance(radius, (list, tuple)) else radius
    for face in mesh.polygons:
        face.use_smooth = True
        columns = [i % n for i in face.vertices]
        if len({i // n for i in face.vertices}) == 1:
            continue
        # Wrap the finish round the bar, so that its light does not flip from face to face.
        wrap = 0 in columns and n - 1 in columns
        for loop, i in zip(face.loop_indices, face.vertices):
            column = i % n + (n if wrap and i % n == 0 else 0)
            mesh.uv_layers[0].data[loop].uv = (
                travelled[i // n] / 45,
                column / n * max(0.1, tau * widest / 45),
            )


def chain(start, end, sag, links, size=3.4):
    """Links between two points, each turned a quarter from the last."""
    a, b = np.array(start, float), np.array(end, float)
    points = [
        a + (b - a) * t + np.array([0, 0, -sag * 4 * t * (1 - t)])
        for t in np.linspace(0, 1, links + 1)
    ]
    for i in range(links):
        p, q = points[i], points[i + 1]
        ahead = (q - p) / np.linalg.norm(q - p)
        across = np.cross(ahead, [0, 0, 1])
        across /= np.linalg.norm(across)
        if i % 2:
            across = np.cross(ahead, across)
        half = np.linalg.norm(q - p) * 0.66
        middle = (p + q) / 2
        ring = [
            middle
            + ahead * half * cos(tau * k / 12)
            + across * size * 0.62 * sin(tau * k / 12)
            for k in range(12)
        ]
        tube(ring + [ring[0], ring[1]], size * 0.2, "b7b4b0", "WroughtIron", 6)


def rock(rng, x, y, z, size, flat=0.6, color="8d8480", material="Shale"):
    """A split block of shale. Its faces lean, so no two edges run parallel."""
    turn = rng.uniform(0, tau)
    n = rng.choice((5, 6, 7))
    rows = []
    for level, inset in ((-1, 0.82), (-0.25, 1.0), (0.45, 0.93), (1, 0.6)):
        rows.append(
            (
                x + rng.uniform(-0.1, 0.1) * size,
                y + rng.uniform(-0.1, 0.1) * size,
                z + level * size * flat,
                size * inset * rng.uniform(0.85, 1.1),
                size * inset * rng.uniform(0.65, 0.95),
            )
        )
    skin(rows, color, material, vertical=True, n=n)
    mesh = cuts.parts[-1].data
    for face in mesh.polygons:
        face.use_smooth = False
    c, s = cos(turn), sin(turn)
    for vertex in mesh.vertices:
        dx, dy = vertex.co.x - x / 100, vertex.co.y + y / 100
        vertex.co.x = x / 100 + c * dx - s * dy
        vertex.co.y = -y / 100 + s * dx + c * dy


def write(name, seconds, sample, peak=0.88, rise=40, fall=1500):
    data = [sample(frame / RATE) for frame in range(round(RATE * seconds))]
    top = max(abs(x) for x in data)
    ends = [
        x * min(1, i / rise, (len(data) - i) / fall) * peak / top
        for i, x in enumerate(data)
    ]
    with wave.open(str(cuts.out / (name + ".wav")), "wb") as f:
        f.setparams((1, 2, RATE, 0, "NONE", ""))
        f.writeframes(array("h", (round(32767 * x) for x in ends)).tobytes())
