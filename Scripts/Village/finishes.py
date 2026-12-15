"""Shop-local seamless finishes. U crosses the grain, V follows it."""

import bpy
import numpy as np
from Village.joinery import cuts


def noise(rng, width, height, size=1024):
    grid = rng.standard_normal((height, width))

    def resize(a):
        t = np.arange(size) * a.shape[0] / size
        i = t.astype(int)
        f = (t - i)[:, None]
        return a[i] * (1 - f) + a[(i + 1) % len(a)] * f

    return resize(resize(grid).T).T


def bake(name, tone, rough, relief):
    cuts.materials[name] = bpy.data.materials.new(name)

    def save(suffix, values):
        h, w = rough.shape
        image = bpy.data.images.new(name + suffix, w, h, alpha=False)
        image.colorspace_settings.name = "Non-Color"
        pixels = np.ones((h, w, 4), dtype=np.float32)
        pixels[:, :, :3] = np.clip(values, 0, 1)
        image.pixels.foreach_set(pixels.ravel())
        image.filepath_raw = str(cuts.out / (name + suffix + ".png"))
        image.file_format = "PNG"
        image.save()

    dv, du = [(np.roll(relief, -1, i) - np.roll(relief, 1, i)) / 2 for i in (0, 1)]
    normal = np.stack((-du, dv, np.ones_like(du)), axis=2)
    normal /= np.linalg.norm(normal, axis=2, keepdims=True)
    save("", tone[:, :, None] if tone.ndim == 2 else tone)
    save("Rough", rough[:, :, None])
    save("Normal", 0.5 + normal * 0.5)


def oak():
    rng = np.random.default_rng(812)
    y, x = np.indices((1024, 1024))
    drift = 6 * noise(rng, 8, 4) + 1.5 * noise(rng, 24, 8) + 0.35 * noise(rng, 128, 64)
    # Deflect fibres around occasional knots. Wrap both axes at tile edges.
    heart = np.zeros_like(drift)
    for cx, cy, r in [(162, 352, 13), (664, 818, 8), (498, 118, 5)]:
        dx = (x - cx + 512) % 1024 - 512
        dy = (y - cy + 512) % 1024 - 512
        d = (dx**2 + 0.36 * dy**2) / r**2
        drift -= dx * np.exp(-d / 6)
        heart += np.exp(-d)
    u = np.rint(x + drift).astype(int) % 1024

    def fibres(w, h):
        return noise(rng, w, h)[y, u]

    grit = noise(rng, 1024, 1024)
    streak = fibres(40, 5) + 0.55 * fibres(128, 12)
    pores = np.maximum(0, fibres(640, 42) + 0.3 * grit - 0.92)
    weather = noise(rng, 24, 24) + 0.6 * noise(rng, 128, 128)
    grain = 0.065 * streak + 0.07 * fibres(376, 16) - 0.25 * pores - 0.48 * heart
    bake(
        "Heartwood",
        0.76 + grain + 0.05 * grit + 0.028 * weather,
        0.59 - 0.38 * grain + 0.028 * weather,
        1.65 * grain + 0.065 * grit + 0.08 * weather,
    )


def linen():
    rng = np.random.default_rng(161)
    y, x = np.indices((1024, 1024))
    nap = noise(rng, 1024, 1024)
    dye = noise(rng, 16, 16) + 0.6 * noise(rng, 64, 64)
    warp = noise(rng, 512, 12)
    weft = noise(rng, 12, 512)
    crossing = np.sin(x * np.pi / 2) * np.cos(y * np.pi / 2)
    thread = 0.05 * (warp + weft) + 0.1 * crossing + 0.06 * nap
    # Left half is the runner, upper right the hanging, lower right plain
    # undyed linen. Keep a gutter between islands for the lower mip levels.
    pigment = np.full((1024, 1024, 3), 255.0)
    u = abs(x - 256)
    v = abs(y - 512)
    edge = np.minimum(244 - u, 500 - v)
    field = x < 512
    pigment[field] = [136, 47, 35]
    pigment[field & (edge < 7)] = [80, 38, 28]
    pigment[field & (abs(edge - 37) < 15)] = [71, 52, 38]
    for line in (10, 17, 22, 52, 60):
        pigment[field & (abs(edge - line) < 2)] = [202, 148, 83]
    # Broken lozenges in the selvedge, a faded stepped figure down the centre.
    along = np.where(244 - u < 500 - v, y, x)
    border = abs(edge - 37) + abs(along % 32 - 16)
    pigment[field & ((border < 5) | (abs(border - 13) < 2))] = [211, 162, 96]
    dx = abs((y - 512 + 96.5) % 193 - 96.5)
    radius = (u // 6 + dx // 6) * 6
    pigment[field & (edge > 65) & (radius <= 72)] = [105, 48, 32]
    pigment[field & (edge > 65) & ((radius == 66) | (radius == 24))] = [184, 118, 66]
    pigment[field & (edge > 65) & (radius < 21)] = [62, 72, 50]
    fade = np.clip(0.44 * np.exp(-((u / 83) ** 2)) + 0.12 * dye + 0.1 * nap, 0, 0.8)
    pigment[field] += (fade[:, :, None] * ([150, 76, 48] - pigment))[field]
    banner = (x >= 512) & (y >= 512)
    a, b = abs(x - 768), abs(y - 768)
    pigment[banner] = [25, 65, 56]
    badge = a + b
    seam = (abs(a - 221) < 4) | (abs(b - 222) < 5)
    stitch = seam | (abs(badge - 138) < 5) | (badge < 89) | (abs(a - 162) + b < 22)
    pigment[banner & stitch] = [185, 125, 54]
    bake(
        "Linen",
        pigment / 255 * (0.83 + thread + 0.045 * dye)[:, :, None],
        0.83 + 0.04 * nap,
        1.5 * thread,
    )
