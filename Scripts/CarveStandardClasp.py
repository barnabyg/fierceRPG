"""Blender 5.2. Riveted repair folded around the Standard's tapered rim."""

from pathlib import Path
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).parent))
import VaultCuts as cuts  # noqa: E402

cuts.out = Path(sys.argv[-1])


# Local origin on the outside edge, +Y outward. Match CarveTreasury's
# 5 cm flare over 112 cm. The folded spine binds both faces of the 26 cm body.
def rim(inset, z):
    return 5 * z / 112 - inset, z


cuts.prism(
    0,
    28,
    [rim(i, z) for i, z in [(1, -7.7), (-1.5, -7.7), (-1.5, 7.7), (1, 7.7)]],
    "Iron",
    0.5,
)
for face in (-1, 1):
    cuts.prism(
        face * 15,
        4.6,
        [
            rim(i, z)
            for i, z in [
                (-1, -8),
                (6, -8),
                (10, -5),
                (17, -5),
                (21, 0),
                (17, 5),
                (10, 5),
                (6, 8),
                (-1, 8),
            ]
        ],
        "Iron",
        0.55,
    )
    for inset, z in [(4, 4), (4, -4), (15, 0)]:
        cuts.lozenge(face * 17, -inset, z, 2.1, 2.4, 2, "Bronze")
cuts.export("StandardClasp")
