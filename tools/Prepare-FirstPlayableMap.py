"""Editor-only, non-destructive bootstrap for the local first-playable map."""
from pathlib import Path
import unreal

MAP = "/Game/Maps/FirstPlayableGenerated"
SUCCESS = "RAGING_RACER_FIRST_PLAYABLE_MAP_READY"


def prepare():
    project = Path(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()))
    target = project / "Content" / "Maps" / "FirstPlayableGenerated.umap"
    levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if levels is None:
        raise RuntimeError("LevelEditorSubsystem unavailable")
    if target.exists():
        # Never replace or silently edit an existing level.
        if not levels.load_level(MAP):
            raise RuntimeError("Existing generated map could not be loaded: " + str(target))
    else:
        target.parent.mkdir(parents=True, exist_ok=True)
        if not levels.new_level(MAP, is_partitioned_world=False):
            raise RuntimeError("Could not create " + MAP)
        actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
        if actors is None:
            raise RuntimeError("EditorActorSubsystem unavailable")
        start = actors.spawn_actor_from_class(
            unreal.PlayerStart, unreal.Vector(1600, 0, 120), unreal.Rotator(0, 0, 0))
        if start is None or not levels.save_current_level():
            raise RuntimeError("Could not save starting grid")
    actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    if actors is None:
        raise RuntimeError("EditorActorSubsystem unavailable")
    starts = [a for a in actors.get_all_level_actors() if isinstance(a, unreal.PlayerStart)]
    if len(starts) != 1 or (starts[0].get_actor_location() - unreal.Vector(1600, 0, 120)).length() > 1:
        raise RuntimeError("Generated map has an invalid starting grid; inspect or move it manually")
    if not target.is_file() or target.stat().st_size == 0:
        raise RuntimeError("No saved map at " + str(target))
    unreal.log(SUCCESS)


if __name__ == "__main__":
    prepare()
