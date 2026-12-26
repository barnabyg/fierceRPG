"""Import a recorded line and turn it into mouth movement for one character's face."""

import sys
import traceback
from pathlib import Path

import unreal as ue

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from MetaHumans.cast import BUILD, GAME, ROOT, character as chosen  # noqa: E402

VOICES = f"{GAME}/Voice"
lib = ue.EditorAssetLibrary
tools = ue.AssetToolsHelpers.get_asset_tools()


def recording(name, line):
    task = ue.AssetImportTask()
    for key, value in {
        "filename": str(BUILD / name / f"{line}.wav"),
        "destination_path": VOICES,
        "automated": True,
        "replace_existing": True,
        "save": True,
    }.items():
        task.set_editor_property(key, value)
    tools.import_asset_tasks([task])
    sound = ue.load_asset(f"{VOICES}/{line}")
    assert isinstance(sound, ue.SoundWave), f"{line} did not import"
    return sound


def solve(sound):
    """Move the mouth only. The game already turns the head and eyes and blinks."""
    # Leave the working asset unsaved. Only the exported animation is needed.
    take = tools.create_asset(
        f"{sound.get_name()}_Take",
        VOICES,
        ue.MetaHumanPerformance,
        ue.MetaHumanPerformanceFactoryNew(),
    )
    for key, value in {
        "input_type": ue.DataInputType.AUDIO,
        "audio": sound,
        "audio_driven_animation_output_controls": ue.AudioDrivenAnimationOutputControls.MOUTH_ONLY,
        "head_movement_mode": ue.PerformanceHeadMovementMode.DISABLED,
    }.items():
        take.set_editor_property(key, value)
    take.set_blocking_processing(True)
    problem = take.start_pipeline()
    assert problem == ue.StartPipelineErrorType.NONE, f"Solve failed: {problem}"
    return take


def export(take, face, line):
    settings = ue.MetaHumanPerformanceExportAnimationSettings()
    for key, value in {
        "show_export_dialog": False,
        "package_path": VOICES,
        "asset_name": f"{line}_Lips",
        "target_skeleton_or_skeletal_mesh": face.skeleton,
        "enable_head_movement": False,
        "export_range": ue.PerformanceExportRange.PROCESSING_RANGE,
    }.items():
        settings.set_editor_property(key, value)
    lips = ue.MetaHumanPerformanceExportUtils.export_animation_sequence(take, settings)
    assert lips, "No animation exported"
    return lips


def check(sound, lips):
    """Reject a silent or truncated solve before the game loads it."""
    length = lips.get_play_length()
    assert abs(length - sound.get_editor_property("duration")) < 0.1, (
        f"Lips last {length:.2f} s"
    )
    curves = ue.AnimationLibrary.get_animation_curve_names(
        lips, ue.RawCurveTrackTypes.RCT_FLOAT
    )
    peaks = {}
    for curve in curves:
        _, values = ue.AnimationLibrary.get_float_keys(lips, curve)
        peaks[str(curve)] = max(map(abs, values), default=0)
    moving = {curve: peak for curve, peak in peaks.items() if peak > 0.05}
    ue.log(f"METAHUMAN curves {len(peaks)}, moving {moving}")
    assert moving.get("CTRL_expressions_jawOpen", 0) > 0.1, "The jaw never opens"


def done(name, line, lips):
    """Leave a line alone when its assets are newer than its recording."""
    made = ROOT / "Content/MetaHumans/Voice" / (f"{line}_Lips" if lips else line)
    made = made.with_suffix(".uasset")
    wav = BUILD / name / f"{line}.wav"
    return made.is_file() and made.stat().st_mtime > wav.stat().st_mtime


def build():
    name, entry = chosen(ue.SystemLibrary.get_command_line())
    # Hakon is made of rigid parts, so nothing on his face can move.
    face = (
        ue.load_asset(f"{GAME}/MHC_{name}/Face/SKM_MHC_{name}_FaceMesh")
        if "preset" in entry
        else None
    )
    for line in entry["voice"]:
        if done(name, line, face is not None):
            continue
        for asset in (f"{line}_Lips", f"{line}_Take"):
            if lib.does_asset_exist(f"{VOICES}/{asset}"):
                assert lib.delete_asset(f"{VOICES}/{asset}")
        sound = recording(name, line)
        if face is None:
            continue
        lips = export(solve(sound), face, line)
        check(sound, lips)
        assert lib.save_loaded_asset(lips, False)
    ue.log("METAHUMAN voiced")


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
            build()
        except Exception:
            ue.log_error("METAHUMAN failed " + traceback.format_exc())
        finally:
            ue.SystemLibrary.quit_editor()


start = Start()
