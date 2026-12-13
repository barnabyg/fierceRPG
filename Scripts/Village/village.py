"""Blender entry point. Run Build.ps1 from this directory."""

import sys
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
# Blender needs the local path until the artist modules are available as packages.
from Village import joinery  # noqa: E402
from Village import valley, planting  # noqa: E402

joinery.cottage("Cottage", 305, 200, "cf764d", "a84f3a")
joinery.cottage("Manor", 431, 237, "859bab", "427979")
joinery.wagon(True)
joinery.bench()
joinery.stall(False)
joinery.well()
valley.fir()
planting.turf()
valley.uplands()
valley.ground()
valley.meadow_sound()

# Keep subsequent commissions out of the shared valley scatter sequence.
joinery.cottage("ShutterHouse", 319, 232, "779093", "247977")
joinery.cottage("SmokeHouse", 447, 207, "985c45", "9a5542")
joinery.cottage("HighCroft", 331, 180, "b85f3d", "64836d")
joinery.wagon(False)
joinery.stall(True)
joinery.cottage("RidgeHall", 490, 348, "92513a", "558174")
joinery.cottage("PottersHall", 463, 273, "5a7476", "9f6843")
