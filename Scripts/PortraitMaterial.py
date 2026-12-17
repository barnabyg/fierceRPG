"""Shared two-stop pigment variation for the pack studies."""


def noise_colour(tree, shader, vector, dark, light, *, scale=None, detail=None):
    noise = tree.nodes.new("ShaderNodeTexNoise")
    if scale is not None:
        noise.inputs["Scale"].default_value = scale
    if detail is not None:
        noise.inputs["Detail"].default_value = detail
    tree.links.new(vector, noise.inputs["Vector"])
    ramp = tree.nodes.new("ShaderNodeValToRGB")
    for stop, (position, colour) in zip(ramp.color_ramp.elements, (dark, light)):
        stop.position, stop.color = position, (*colour, 1)
    tree.links.new(noise.outputs["Fac"], ramp.inputs["Fac"])
    tree.links.new(ramp.outputs["Color"], shader.inputs["Base Color"])
    return noise.outputs["Fac"]
