"""The sound of the mine: moving air, dripping water and settling timber. Blender runs it, for its NumPy.

Nothing here knocks or scrapes. Those sounds belong to the miners.
"""

import sys
import wave
from pathlib import Path

import numpy as np

OUT = Path(sys.argv[-1])
RATE = 44100
rng = np.random.default_rng(495)


def band(x, low, high):
    """Keep what lies between two pitches, with soft edges. The ends join, so a loop stays a loop."""
    pitch = np.fft.rfftfreq(len(x), 1 / RATE)
    pitch[0] = 1e-3
    gain = 1 / np.sqrt(1 + (low / pitch) ** 4) / np.sqrt(1 + (pitch / high) ** 4)
    return np.fft.irfft(np.fft.rfft(x) * gain, len(x))


def noise(count, low, high):
    x = band(rng.normal(size=count), low, high)
    return x / x.std()


def echo(x, seconds, low, high, wet):
    """Rock walls round a sound, as a burst of noise that dies away. The tail runs back into the loop."""
    count = int(RATE * seconds)
    tail = np.zeros(len(x))
    tail[:count] = noise(count, low, high) * np.exp(-6.2 * np.arange(count) / count)
    tail /= np.sqrt((tail**2).sum())
    return x + wet * np.fft.irfft(np.fft.rfft(x) * np.fft.rfft(tail), len(x))


def save(name, x, peak):
    samples = np.round(x * (peak / abs(x).max()) * 32767).astype("<i2")
    with wave.open(str(OUT / f"{name}.wav"), "wb") as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(samples.tobytes())


def air():
    """A low draught that never quite repeats its swell. 31 seconds."""
    count = RATE * 31
    t = np.arange(count) / RATE
    x = noise(count, 38, 140) * (0.8 + 0.2 * np.sin(2 * np.pi * t / 15.5))
    x += (
        0.3 * noise(count, 180, 520) * (0.6 + 0.4 * np.sin(2 * np.pi * t / 10.3334 + 1))
    )
    x += 0.05 * noise(count, 1200, 3000) * (0.5 + 0.5 * np.sin(2 * np.pi * t / 31))
    save("MineAir", x, 0.5)


def drips():
    """Water falling into puddles, near and far. 23 seconds."""
    count = RATE * 23
    x = np.zeros(count)
    at = 0.4
    while at < 22.4:
        near = rng.uniform(0.15, 1) ** 2
        length = int(RATE * 0.12)
        s = np.arange(length) / RATE
        # A bubble rings upwards as it closes.
        pitch = rng.uniform(850, 1900)
        ring = np.sin(2 * np.pi * (pitch * s + rng.uniform(900, 2600) * s**2))
        drop = ring * np.exp(-s * rng.uniform(45, 80)) * (1 - np.exp(-s * 1800))
        drop += 0.16 * noise(length, 2200, 7000) * np.exp(-s * 260)
        start = int(at * RATE)
        x[start : start + length] += near * drop
        at += rng.gamma(2.2, 0.62)
    save("MineDrips", echo(x, 1.6, 300, 4200, 0.55), 0.6)


def timber():
    """Props taking up the weight, with a trickle of grit after some of them. 37 seconds."""
    count = RATE * 37
    x = np.zeros(count)
    for at, long, pitch in (
        (3.1, 0.9, 92),
        (12.6, 1.4, 71),
        (21.9, 0.7, 118),
        (30.4, 1.2, 83),
    ):
        length = int(RATE * long)
        s = np.arange(length) / RATE
        # Wood sticks and slips faster as it moves, then stops.
        rate = pitch * (0.5 + 0.6 * np.sin(np.pi * s / long) + 0.05 * np.sin(23 * s))
        slip = 2 * (np.cumsum(rate) / RATE % 1) - 1
        body = np.zeros(length)
        for tone, width, gain in ((190, 30, 1), (410, 50, 0.6), (760, 90, 0.3)):
            body += gain * band(slip, tone - width, tone + width)
        body *= np.sin(np.pi * s / long) ** 1.4
        start = int(at * RATE)
        x[start : start + length] += body / abs(body).max()
        for _ in range(rng.integers(8, 26)):
            grain = int(RATE * 0.012)
            when = start + length + int(RATE * rng.gamma(2, 0.22))
            click = noise(grain, 1500, 6500) * np.exp(-np.arange(grain) / 70)
            x[when : when + grain] += rng.uniform(0.01, 0.06) * click
    save("MineTimbers", echo(x, 1.2, 120, 2600, 0.5), 0.5)


air()
drips()
timber()
