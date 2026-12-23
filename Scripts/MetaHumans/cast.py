"""Look up the character named on the command line. Unreal and Blender both use this."""

import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BUILD = ROOT / "Saved/MetaHumans"
GAME = "/Game/MetaHumans"


def character(command):
    """Read -Character=Name and return the name with its entry in characters.json."""
    words = command.replace('"', " ").split()
    (name,) = {word[11:] for word in words if word.startswith("-Character=")}
    cast = json.loads(Path(__file__).with_name("characters.json").read_text("utf8"))
    return name, cast[name]
