"""Check the finished report against the manual pilot using a local reviewer checkout."""

import subprocess
import sys
import tempfile
from pathlib import Path

with tempfile.TemporaryDirectory() as temp:
    evidence = Path(temp) / "opening.json"
    evidence.write_bytes(
        subprocess.check_output([sys.executable, "Scripts/AdventureReview.py"])
    )
    result = subprocess.check_output(
        [
            "node",
            str(Path(sys.argv[1]) / "src/report.ts"),
            str(evidence),
            "Scripts/OpeningReview.json",
        ]
    ).decode()
    for expected in (
        "CRE-003/01 · Concern",
        "sentinel and wisp",
        "lone hound",
        "INF-001/01 · Unknown",
        "camera",
        "perception",
        "2 doses",
        "worn suit",
        "8 marks left",
        "VaultRoutes.cpp",
    ):
        if expected not in result:
            raise AssertionError(expected)
