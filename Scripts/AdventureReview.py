"""Export the reviewed opening only while its authored sources still match."""

from hashlib import sha256
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
pilot = json.loads((root / "Scripts/OpeningEvidence.json").read_text(encoding="utf8"))
digests = pilot.pop("sha256")
sources = {item["source"].split(":")[0] for item in pilot["evidence"]}
for path in sorted(sources):
    content = (root / path).read_text(encoding="utf8").encode()
    if sha256(content).hexdigest() != digests[path]:
        raise SystemExit(f"{path} changed. Reassess the opening before exporting.")
print(json.dumps(pilot, indent=2))
