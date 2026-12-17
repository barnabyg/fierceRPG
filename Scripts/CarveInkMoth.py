"""The Registry niche, lift sheave and WingRattle audio. See InkMoth.py for the insect."""

from array import array
from math import cos, exp, sin, tau
from pathlib import Path
from random import Random
import sys
import wave

import bpy

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts  # noqa: E402
from VaultCuts import box, export, loft, materials, prism, solid  # noqa: E402

materials["Ivory"] = bpy.data.materials.new("Ivory")


def oval(x, y, z, long, wide, tall, finish):
    points = []
    count = 12
    for i in range(1, 8):
        a = tau * i / 16
        for j in range(count):
            b = tau * j / count
            points.append(
                (
                    x + long * cos(a),
                    y + wide * sin(a) * cos(b),
                    z + tall * sin(a) * sin(b),
                )
            )
    faces = [list(range(count)), list(range(len(points) - count, len(points)))]
    for k in range(0, len(points) - count, count):
        for j in range(count):
            p, q = k + j, k + (j + 1) % count
            faces.append([p, q, q + count, p + count])
    solid(points, faces, finish, 0, 35)


def carve_niche(index):
    wear = Random(233 + index)
    box(3, 0, 105, 6, 184, 210, "Granite")
    for side in (-1, 1):
        box(9, side * 91, 95, 19, 20, 190, "Ashlar")
        box(11, side * 91, 180, 24, 26, 9, "Flagstone")

    # Vary the beds but keep both spring points and the eleven stone rhythm.
    chipped = wear.sample(range(11), 3)
    for j in range(11):
        gap = wear.uniform(0.006, 0.014)
        a, b = j * tau / 22 + gap, (j + 1) * tau / 22 - gap
        corners: list[tuple[float, float]] = [(81, a), (103, a), (103, b), (81, b)]
        if j in chipped:
            corners[0:1] = [
                (81, a + wear.uniform(0.045, 0.095)),
                (wear.uniform(84, 87), a),
            ]
        prism(
            11,
            wear.uniform(18, 22),
            [(r * cos(t), 182 + r * sin(t)) for r, t in corners],
            "Flagstone",
            wear.uniform(0.5, 1.1),
        )
        if j:
            seam = j * tau / 22
            prism(
                8,
                wear.uniform(12, 17),
                [
                    (r * cos(t), 182 + r * sin(t))
                    for r, t in (
                        (82, seam - 0.02),
                        (102, seam - 0.02),
                        (102, seam + 0.02),
                        (82, seam + 0.02),
                    )
                ],
                "Flagstone",
                0.2,
            )

    # A projecting, undercut lip. Knock back the two exposed ends differently.
    left, right = Random(110 + index).sample(range(4, 11), 2)
    loft(
        [
            [
                (-1.5, -98, z),
                (x - 3, -98, z),
                (x, -98 + left, z),
                (x, 98 - right, z),
                (x - 3, 98, z),
                (-1.5, 98, z),
            ]
            for x, z in ((20, 22), (22, 25), (22, 29), (27.5, 31), (27.5, 34), (25, 36))
        ],
        "Ashlar",
        0.65,
    )
    for column in (-1, 1):
        y = column * 37
        # Set two bearing stones behind the face to leave a shadow beneath it.
        for foot in (-18, 18):
            box(10, y + foot, 39.5, 8, 13, 9, "Flagstone", 0.8)

        # Cut back the arris in two steps, clear of the outermost name strips.
        chip = wear.uniform(4, 10)
        edge = wear.choice((-1, 1))
        loft(
            [
                [
                    (x, y + edge * dy, z)
                    for dy, z in (
                        (-30.5 + inset, 43.5 + inset),
                        (30.5 - inset, 43.5 + inset),
                        (30.5 - inset, 188.5 - inset - chip),
                        (30.5 - inset - chip * 0.65, 188.5 - inset),
                        (-30.5 + inset, 188.5 - inset),
                    )
                ]
                for x, inset in ((5, 0), (13, 0), (15, 2), (17, 2), (18.5, 3.5))
            ],
            "Flagstone",
            0.45,
            (193, 225, 242, 210)[index] + column * 8,
        )
        for j in range(9):
            length = 29 + ((j * 13 + column * 7) % 19)
            box(19, column * 37 + 2, 61 + j * 13, 1.6, length, 1.8, "Bronze")
            box(20, column * 37 - 21, 61 + j * 13, 2, 3.3, 3.3, "Ivory")
    oval(16, 0, 217, 5, 14, 14, "Bronze")
    export("TabletNiche" + (str(index) if index else ""))


staged = "--" in sys.argv
if staged:
    VaultCuts.out = Path(sys.argv[-1])
carve_niche(0)
# Keep the original UV random stream for the sheave. Extra cuts use Flagstone,
# which has no random UV offset, and additional niches follow the sheave.
if not staged:
    # Accelerating papery wingbeats introduce the mark before the diving rush.
    rng = Random(41)
    rate = 44100
    samples = array("h")
    previous = 0.0
    for frame in range(int(0.9 * rate)):
        t = frame / rate
        noise = rng.uniform(-1, 1)
        env = sum(
            exp(-58 * max(0.0, t - at)) * min(1.0, max(0.0, (t - at) * 220))
            for at in (0, 0.21, 0.38, 0.52, 0.63, 0.72)
        )
        samples.append(round(14000 * (noise - previous) * env))
        previous = noise
    with wave.open(str(Path.cwd() / "Saved" / "WingRattle.wav"), "wb") as out:
        out.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        out.writeframes(samples.tobytes())

    # Iron-banded sheave; its axle is local X.
    for j in range(24):
        a, b = tau * j / 24, tau * (j + 1) / 24
        prism(
            0,
            12,
            [(r * cos(t), r * sin(t)) for r, t in ((27, a), (34, a), (34, b), (27, b))],
            "Iron",
            0.15,
        )
        for x in (-6.5, 6.5):
            prism(
                x,
                2,
                [
                    (r * cos(t), r * sin(t))
                    for r, t in ((30, a), (36, a), (36, b), (30, b))
                ],
                "Bronze",
                0.15,
            )
    for j in range(8):
        a = tau * j / 8
        prism(
            0,
            8,
            [
                (r * cos(a) - s * sin(a), r * sin(a) + s * cos(a))
                for r, s in ((0, -3), (30, -3), (30, 3), (0, 3))
            ],
            "Oak",
            0.15,
        )
    oval(0, 0, 0, 11, 9, 9, "Bronze")
    export("CageSheave")

for index in range(1, 4):
    carve_niche(index)
