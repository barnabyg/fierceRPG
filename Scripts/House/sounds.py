"""The sound of Orm's House: lamps, ghosts and bones. Blender runs it with a folder, for its NumPy."""

import sys
import wave
from pathlib import Path

import numpy as np

OUT = Path(sys.argv[-1])
RATE = 44100
rng = np.random.default_rng(1226)


def clock(seconds):
    return np.arange(int(RATE * seconds)) / RATE


def band(x, low, high):
    pitch = np.fft.rfftfreq(len(x), 1 / RATE)
    pitch[0] = 1e-3
    gain = 1 / np.sqrt(1 + (low / pitch) ** 4) / np.sqrt(1 + (pitch / high) ** 4)
    return np.fft.irfft(np.fft.rfft(x) * gain, len(x))


def noise(count, low, high):
    x = band(rng.normal(size=count), low, high)
    return x / x.std()


def echo(x, seconds=1.1, wet=0.35, low=200, high=3500):
    """A bare plastered room."""
    count = int(RATE * seconds)
    tail = noise(count, low, high) * np.exp(-6.5 * np.arange(count) / count)
    tail /= np.sqrt((tail**2).sum())
    size = len(x) + count
    return np.append(x, np.zeros(count)) + wet * np.fft.irfft(
        np.fft.rfft(x, size) * np.fft.rfft(tail, size), size
    )


def save(name, x, peak=0.8):
    fade = int(RATE * 0.02)
    x[-fade:] *= np.linspace(1, 0, fade)
    samples = np.round(x * (peak / abs(x).max()) * 32767).astype("<i2")
    with wave.open(str(OUT / f"{name}.wav"), "wb") as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(samples.tobytes())


def voice(t, pitch, formants, breath):
    """A throat with nothing in it: a wavering tone and air, shaped by a mouth."""
    phase = 2 * np.pi * np.cumsum(pitch) / RATE
    source = sum(np.sin(k * phase + k) / k**1.3 for k in range(1, 14)) + breath * noise(
        len(t), 200, 6000
    )
    return sum(g * band(source, f - w, f + w) for f, w, g in formants)


def wail():
    t = clock(1.35)
    pitch = (
        310
        + 190 * np.sin(np.pi * np.minimum(1, t / 1.1)) ** 1.5
        + 9 * np.sin(2 * np.pi * 6.1 * t)
    )
    x = voice(t, pitch, ((620, 90, 1), (1180, 130, 0.7), (2700, 300, 0.3)), 0.9)
    save("Wail", echo(x * np.sin(np.pi * np.minimum(1, t / 1.35)) ** 0.8), 0.7)


def moan():
    t = clock(2.2)
    pitch = 128 - 34 * t / 2.2 + 3.5 * np.sin(2 * np.pi * 4.3 * t)
    x = voice(t, pitch, ((410, 80, 1), (820, 110, 0.6), (2300, 250, 0.12)), 0.6)
    save("Moan", echo(x * np.sin(np.pi * t / 2.2) ** 0.6, 1.8, 0.5), 0.8)


def breathe():
    """Drawing the light in."""
    t = clock(2.0)
    x = noise(len(t), 500, 2600) * (t / 2) ** 1.6 + 0.4 * noise(len(t), 90, 260) * (
        t / 2
    )
    save("Breathe", echo(x * (1 - np.exp(-(2 - t) * 30)), 0.6, 0.2), 0.5)


def rush():
    t = clock(0.75)
    x = noise(len(t), 250, 1900) * np.exp(-((t - 0.24) ** 2) / 0.022)
    x += 0.7 * noise(len(t), 60, 200) * np.exp(-((t - 0.3) ** 2) / 0.03)
    save("Rush", echo(x, 0.7, 0.25), 0.7)


def click(length, tones, hiss=0.2, damp=60.0):
    t = clock(length)
    x = sum(g * np.sin(2 * np.pi * f * t + f) * np.exp(-d * t) for f, g, d in tones)
    return x + hiss * noise(len(t), 1500, 8000) * np.exp(-damp * 3 * t)


def dry_bone():
    base = rng.uniform(480, 1500)
    return click(0.11, ((base, 1, 60), (base * 2.3, 0.6, 80), (base * 3.9, 0.35, 110)))


def scatter(name, times, seconds, peak, falling=1.0, wet=0.25, extra=None):
    x = np.zeros(int(RATE * seconds))
    for at, loud in times:
        hit = dry_bone() * loud
        start = int(RATE * at)
        x[start : start + len(hit)] += hit[: len(x) - start]
    if extra is not None:
        x[: len(extra)] += extra
    save(name, echo(x, 0.7, wet), peak)


def bones():
    scatter(
        "Rattle",
        [(0.03 + 0.055 * k + rng.uniform(0, 0.03), 0.3 + 0.06 * k) for k in range(11)],
        0.85,
        0.6,
    )
    thump = 1.6 * click(0.3, ((74, 1, 16), (131, 0.6, 22)), 0.2)
    fall = [(rng.gamma(2.2, 0.11), rng.uniform(0.3, 1)) for _ in range(26)]
    scatter("Collapse", [(min(a, 1.0), g) for a, g in fall], 1.2, 0.8, extra=thump)
    scatter(
        "Gather",
        [(0.95 - 0.9 * rng.random() ** 1.7, rng.uniform(0.2, 0.7)) for _ in range(24)],
        1.1,
        0.6,
    )
    scatter("Tread", [(0.0, 1), (0.05, 0.4)], 0.2, 0.4)
    t = clock(0.4)
    x = noise(len(t), 400, 3000) * np.exp(-((t - 0.09) ** 2) / 0.003)
    save("Chop", echo(x, 0.4, 0.15), 0.6)


def lamps():
    t = clock(0.9)
    x = 1.4 * noise(len(t), 2500, 9000) * np.exp(-70 * t)
    later = np.maximum(0, t - 0.16)
    x += (
        noise(len(t), 200, 1500)
        * (t > 0.16)
        * np.exp(-6 * later)
        * (1 - np.exp(-30 * later))
    )
    save("Strike", echo(x, 0.4, 0.15), 0.5)
    t = clock(0.5)
    x = noise(len(t), 150, 1100) * np.exp(-14 * t) * (1 - np.exp(-200 * t))
    save("Puff", echo(x, 0.5, 0.2), 0.5)


def wind():
    """The draught through a house with broken panes. 29 seconds, and its ends join."""
    count = RATE * 29
    t = np.arange(count) / RATE
    turn = 2 * np.pi * t / 29
    x = noise(count, 45, 170) * (0.7 + 0.3 * np.sin(2 * turn))
    x += 0.3 * noise(count, 430, 520) * np.maximum(0, np.sin(3 * turn + 1)) ** 2
    x += 0.18 * noise(count, 690, 760) * np.maximum(0, np.sin(5 * turn + 2)) ** 3
    samples = np.round(x * (0.5 / abs(x).max()) * 32767).astype("<i2")
    with wave.open(str(OUT / "HouseWind.wav"), "wb") as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(samples.tobytes())


wail()
moan()
breathe()
rush()
bones()
lamps()
wind()
