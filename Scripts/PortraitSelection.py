"""Common Blender and Unreal pack portrait selectors."""

import json
from pathlib import Path

recipes = json.loads(Path(__file__).with_name("PackPortraits.json").read_text())
groups = {
    "Dagger": ("Dagger",),
    "Chapel": ("RootPhial",),
    "Axe": ("HandAxe",),
    "Shield": ("RoundShield",),
    "Pair": ("HandAxe", "RoundShield"),
    "Swords": ("IronSword", "Sunbrand"),
    **{key: (entry["name"],) for key, entry in recipes.items()},
}


def select(arguments: list[str], *, unreal: bool = False) -> str:
    flags = {f"-{key}Assets" if unreal else f"--{key.lower()}": key for key in groups}
    matches = [flags[arg] for arg in arguments if arg in flags]
    if len(matches) > 1:
        raise ValueError(f"Choose one portrait set, got {matches}")
    return matches[0] if matches else ""
