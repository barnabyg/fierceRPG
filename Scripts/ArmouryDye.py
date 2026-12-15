"""Paint the separate armoury parts before combining for the Inlay material."""

from VaultCuts import materials, parts

palette = {
    "Iron": "576578",
    "Silver": "c1cfd4",
    "Bronze": "d99444",
    "Hide": "683125",
}


def paint():
    plank = 0
    for part in parts:
        mesh = part.data
        name = mesh.materials[0].name
        if name == "Oak":
            color = bytes.fromhex(("af653e", "cb8652", "a05c39", "be7546")[plank % 4])
            plank += 1
        else:
            color = bytes.fromhex(palette[name])
        mesh.materials[0] = materials["Iron"]
        dye = mesh.color_attributes.new(name="Dye", type="BYTE_COLOR", domain="POINT")
        for point, vertex in zip(dye.data, mesh.vertices):
            # Across the original local profile, before the pickup rotation.
            x, _, z = vertex.co
            value = 1.0
            if name == "Iron":
                value = 0.56 + 0.62 * (z > 0.36 or x > 0.09)
            elif name == "Bronze":
                value = 1.22 if abs(x - 0.05) > 0.019 else 0.74
            point.color = tuple(value * (v / 255) ** 2.2 for v in color) + (1,)
