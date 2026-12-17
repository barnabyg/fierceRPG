"""Exercise export isolation with the UV cost of one more solid per wheel."""

from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from Village import joinery  # noqa: E402
from Village.check_grain import compare  # noqa: E402


def export_pair(folder, wheel):
    folder.mkdir()
    joinery.cuts.out = folder
    joinery.wheel = wheel
    joinery.wagon(True)
    joinery.bench()


if __name__ == "__main__":
    root = Path(sys.argv[-1])
    original = joinery.wheel
    start = joinery.cuts.rng.getstate()

    def extended_wheel(x, y, z, radius):
        original(x, y, z, radius)
        joinery.block(x, y, z, 3, 3, 3)

    export_pair(root / "Original", original)
    joinery.cuts.rng.setstate(start)
    export_pair(root / "Extended", extended_wheel)
    compare(root / "Original/Bench.fbx", root / "Extended/Bench.fbx")
