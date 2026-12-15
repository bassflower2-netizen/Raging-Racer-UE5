import json
from pathlib import Path
root = Path(__file__).resolve().parents[1]
project = json.loads((root / "RagingRacer.uproject").read_text())
assert project["Modules"][0]["Name"] == "RagingRacer"
for p in ("Source/RagingRacer.Target.cs", "Source/RagingRacerEditor.Target.cs", "Source/RagingRacer/RagingRacer.Build.cs", "Source/RagingRacer/Private/RagingRacer.cpp", "Source/RagingRacer/Private/Tests/CareerPointsTest.cpp"):
    assert (root / p).is_file(), p
json.loads((root / "Reference/Godot/data/drivers.json").read_text())
print("PASS: source structure and reference JSON (not Unreal compilation)")
