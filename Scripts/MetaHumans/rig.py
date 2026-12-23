"""Copy an Epic preset, then get its face rig and textures from Epic's cloud.

This is the only step that sends anything to Epic. It needs an Epic sign-in.
"""

import sys
import traceback
from pathlib import Path

import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from MetaHumans.cast import GAME, character as chosen  # noqa: E402

PRESETS = "/MetaHumanCharacter/Optional/Presets"
lib = ue.EditorAssetLibrary


def rig():
    _, entry = chosen(ue.SystemLibrary.get_command_line())
    preset = entry["preset"]
    path = f"{GAME}/Source/MHC_{preset}"
    if lib.does_asset_exist(path):
        character = ue.load_asset(path)
    else:
        character = lib.duplicate_asset(f"{PRESETS}/{preset}", path)
    editor = ue.get_editor_subsystem(ue.MetaHumanCharacterEditorSubsystem)
    assert editor.try_add_object_to_edit(character)
    if not character.get_editor_property("has_face_dna_blendshapes"):
        request = ue.MetaHumanCharacterAutoRiggingRequestParams()
        request.blocking = True
        request.report_progress = False
        request.rig_type = ue.MetaHumanRigType.JOINTS_AND_BLEND_SHAPES
        editor.request_auto_rigging(character, request)
        assert character.get_editor_property("has_face_dna_blendshapes"), "No rig"
        assert lib.save_loaded_asset(character, False)
    if not editor.can_build_meta_human(character, False):
        request = ue.MetaHumanCharacterTextureRequestParams()
        request.blocking = True
        request.report_progress = False
        editor.request_texture_sources(character, request)
        assert editor.can_build_meta_human(character, True), "Textures incomplete"
        assert lib.save_loaded_asset(character, False)
    ue.log("METAHUMAN rigged")


class Start:
    """Leave the editor a moment to finish loading the character tools."""

    ticks = 0

    def __init__(self):
        self.handle = ue.register_slate_post_tick_callback(self.tick)

    def tick(self, _seconds):
        self.ticks += 1
        if self.ticks < 60:
            return
        ue.unregister_slate_post_tick_callback(self.handle)
        try:
            rig()
        except Exception:
            ue.log_error("METAHUMAN failed " + traceback.format_exc())
        finally:
            ue.SystemLibrary.quit_editor()


start = Start()
