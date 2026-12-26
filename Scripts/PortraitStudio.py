"""One camera and set of lights for every picture of an item in the pack."""

import math

import bpy
from mathutils import Vector


def photograph(corners, view, roll, path):
    """Frame the corners from the direction of view and render them on a transparent ground."""
    center = sum(corners, Vector()) / len(corners)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 24
    scene.cycles.use_denoising = True
    scene.render.film_transparent = True
    scene.render.resolution_x = scene.render.resolution_y = 512
    scene.render.resolution_percentage = 100
    scene.world = bpy.data.worlds.new("Studio")
    scene.world.color = (0.32, 0.32, 0.32)
    bpy.ops.object.camera_add(location=center + Vector(view).normalized() * 3)
    camera = bpy.context.object
    camera.rotation_euler = (
        (center - camera.location).to_track_quat("-Z", "Y").to_euler()
    )
    camera.rotation_euler.rotate_axis("Z", math.radians(roll))
    scene.camera = camera
    camera.data.type = "ORTHO"
    bpy.context.view_layer.update()
    points = [camera.matrix_world.inverted() @ p for p in corners]
    camera.data.ortho_scale = 2.16 * max(max(abs(p.x), abs(p.y)) for p in points)
    for position, energy, size in [
        ((1, -2, 3), 330, 2),
        ((-2, 1, 2), 270, 1.5),
        ((1, 2, 1), 140, 1),
    ]:
        bpy.ops.object.light_add(type="AREA", location=center + Vector(position))
        light = bpy.context.object
        light.rotation_euler = (
            (center - light.location).to_track_quat("-Z", "Y").to_euler()
        )
        light.data.energy = energy
        light.data.size = size
    scene.render.filepath = str(path)
    bpy.ops.render.render(write_still=True)
