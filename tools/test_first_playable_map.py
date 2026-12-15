"""Unit tests for bootstrap control flow with a fake unreal module, not UE integration."""
import importlib.util
import sys
import tempfile
import types
import unittest
from pathlib import Path
from unittest.mock import patch


class Vector:
    def __init__(self, x, y, z):
        self.xyz = (x, y, z)

    def __sub__(self, other):
        return Vector(*(a - b for a, b in zip(self.xyz, other.xyz)))

    def length(self):
        return sum(x * x for x in self.xyz) ** 0.5


class PlayerStart:
    def __init__(self, location):
        self.location = location

    def get_actor_location(self):
        return self.location


class FakeEditor:
    def __init__(self, root):
        self.root = root
        self.target = root / "Content/Maps/FirstPlayableGenerated.umap"
        self.starts = []
        self.calls = []
        self.messages = []
        self.load_ok = True
        self.save_ok = True
        self.module = types.ModuleType("unreal")
        self.module.Paths = types.SimpleNamespace(
            project_dir=lambda: str(root),
            convert_relative_path_to_full=lambda p: p,
        )
        self.module.LevelEditorSubsystem = object()
        self.module.EditorActorSubsystem = object()
        self.module.get_editor_subsystem = lambda _: self
        self.module.PlayerStart = PlayerStart
        self.module.Vector = Vector
        self.module.Rotator = Vector
        self.module.log = self.messages.append

    def new_level(self, path, is_partitioned_world):
        self.calls.append(("new", path, is_partitioned_world))
        self.target.write_bytes(b"fake map")
        return True

    def load_level(self, path):
        self.calls.append(("load", path))
        return self.load_ok

    def spawn_actor_from_class(self, cls, position, rotation):
        self.calls.append(("spawn", position.xyz))
        start = cls(position)
        self.starts.append(start)
        return start

    def save_current_level(self):
        self.calls.append(("save",))
        return self.save_ok

    def get_all_level_actors(self):
        return self.starts


class MapBootstrapTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.editor = FakeEditor(Path(self.temp.name))
        spec = importlib.util.spec_from_file_location(
            "rr_map", Path(__file__).with_name("Prepare-FirstPlayableMap.py"))
        self.subject = importlib.util.module_from_spec(spec)
        with patch.dict(sys.modules, {"unreal": self.editor.module}):
            spec.loader.exec_module(self.subject)

    def existing(self, starts, content=b"existing map"):
        self.editor.target.parent.mkdir(parents=True)
        self.editor.target.write_bytes(content)
        self.editor.starts = starts

    def test_create_and_save(self):
        self.subject.prepare()
        self.assertEqual(self.editor.calls, [
            ("new", self.subject.MAP, False),
            ("spawn", (1600, 0, 120)),
            ("save",),
        ])
        self.assertEqual(self.editor.messages, [self.subject.SUCCESS])

    def test_existing_map_not_overwritten(self):
        self.existing([PlayerStart(Vector(1600, 0, 120))])
        self.subject.prepare()
        self.assertEqual(self.editor.calls, [("load", self.subject.MAP)])
        self.assertEqual(self.editor.target.read_bytes(), b"existing map")
        self.assertEqual(self.editor.messages, [self.subject.SUCCESS])

    def test_failed_load(self):
        self.existing([])
        self.editor.load_ok = False
        with self.assertRaises(RuntimeError):
            self.subject.prepare()
        self.assertFalse(self.editor.messages)

    def test_wrong_grid(self):
        for starts in ([], [PlayerStart(Vector(0, 0, 0))],
                       [PlayerStart(Vector(1600, 0, 120))] * 2):
            with self.subTest(starts=starts):
                self.editor.target.parent.mkdir(parents=True, exist_ok=True)
                self.editor.target.write_bytes(b"existing map")
                self.editor.starts = starts
                with self.assertRaises(RuntimeError):
                    self.subject.prepare()
                self.assertFalse(self.editor.messages)

    def test_empty_map(self):
        self.existing([PlayerStart(Vector(1600, 0, 120))], b"")
        with self.assertRaises(RuntimeError):
            self.subject.prepare()
        self.assertFalse(self.editor.messages)

    def test_failed_save(self):
        self.editor.save_ok = False
        with self.assertRaises(RuntimeError):
            self.subject.prepare()
        self.assertFalse(self.editor.messages)


if __name__ == "__main__":
    unittest.main()
