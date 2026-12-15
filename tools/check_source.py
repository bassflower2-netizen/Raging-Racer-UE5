import json
from pathlib import Path
root = Path(__file__).resolve().parents[1]
project = json.loads((root / "RagingRacer.uproject").read_text())
assert project["Modules"][0]["Name"] == "RagingRacer"
for p in ("Source/RagingRacer.Target.cs", "Source/RagingRacerEditor.Target.cs", "Source/RagingRacer/RagingRacer.Build.cs", "Source/RagingRacer/Private/RagingRacer.cpp", "Source/RagingRacer/Private/Tests/CareerPointsTest.cpp"):
    assert (root / p).is_file(), p
json.loads((root / "Reference/Godot/data/drivers.json").read_text())
print("PASS: source structure and reference JSON (not Unreal compilation)")

import re
loadouts = (root / "Source/RagingRacer/Public/VehicleLoadouts.h").read_text()
rows = re.findall(r'\{ TEXT\("(V\d\d)"\), \{ ([^\n]+) \} \}', loadouts)
assert {v for v, _ in rows} == {f"V{i:02}" for i in range(1, 13)} and len(rows) == 12
ids = [re.findall(r'TEXT\("([A-Za-z0-9]+)"\)', line) for _, line in rows]
assert all(len(row) == 4 for row in ids)
assert len({x for row in ids for x in row}) == 48
print("PASS: 12 vehicles and 48 unique action IDs (source only)")

assert (root / 'Source/RagingRacer/Public/VehicleActionState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/VehicleActionStateTest.cpp').is_file()

for p in ('Public/VehicleActionInput.h', 'Public/VehicleActionComponent.h', 'Private/VehicleActionComponent.cpp', 'Private/Tests/VehicleActionInputTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

effects = (root / "Source/RagingRacer/Public/VehicleEffectCatalog.h").read_text()
profiles = re.findall(r'\{EEffectKind::[A-Za-z]+,\s*\d+(?:\.\d+)?\}', effects)
assert len(profiles) == 48, len(profiles)
assert (root / "Source/RagingRacer/Private/Tests/VehicleEffectCatalogTest.cpp").is_file()
print("PASS: 48 effect profiles (source only)")

assert (root / 'Source/RagingRacer/Public/VehicleEffectState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/VehicleEffectStateTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/VehicleDamageRules.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/VehicleDamageRulesTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/VehicleLifeState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/VehicleLifeStateTest.cpp').is_file()

for p in ('Public/VehicleCombatComponent.h', 'Private/VehicleCombatComponent.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Public/RaceLedger.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/RaceLedgerTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/CareerProgress.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/CareerProgressTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Private/Tests/CareerGarageTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/CareerUpgrades.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/CareerUpgradesTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/CareerRaceSession.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/CareerRaceSessionTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/CareerSnapshot.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/CareerSnapshotTest.cpp').is_file()

for p in ('Public/CareerSaveCodec.h','Private/CareerSaveCodec.cpp','Private/Tests/CareerSaveCodecTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/CareerSaveStore.h','Private/CareerSaveStore.cpp','Private/Tests/CareerSaveStoreTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Private/Tests/CareerSaveRecoveryTest.cpp').is_file()

for p in ('Public/CareerTransactions.h','Private/CareerTransactions.cpp','Private/Tests/CareerTransactionsTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Private/Tests/CareerTransactionRecoveryTest.cpp').is_file()

for p in ('Public/PendingRaceRecord.h','Public/PendingRaceCodec.h','Private/PendingRaceCodec.cpp','Private/Tests/PendingRaceCodecTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/PendingRaceStore.h','Private/PendingRaceStore.cpp','Private/Tests/PendingRaceStoreTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Private/Tests/CareerJournalReplayTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/RaceCheckpointState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/RaceCheckpointStateTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/RaceDirectorState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/RaceDirectorStateTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/RaceGateGeometry.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/RaceGateGeometryTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/RaceMotionBatch.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/RaceMotionBatchTest.cpp').is_file()

assert (root / 'Source/RagingRacer/Public/ArcadeDriveState.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/ArcadeDriveStateTest.cpp').is_file()

for p in ('Public/RacerPawn.h','Private/RacerPawn.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxRaceMode.h','Private/GreyboxRaceMode.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxTrack.h','Private/GreyboxTrack.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Public/GreyboxRivalBrain.h').is_file()
assert (root / 'Source/RagingRacer/Private/Tests/GreyboxRivalBrainTest.cpp').is_file()

for p in ('Public/GreyboxHazard.h','Private/GreyboxHazard.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxProjectile.h','Private/GreyboxProjectile.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxPickup.h','Private/GreyboxPickup.cpp','Public/GreyboxPickupLayout.h','Private/Tests/GreyboxPickupLayoutTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxHUD.h','Private/GreyboxHUD.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/PickupContact.h','Private/Tests/PickupContactTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/FreezeState.h','Private/Tests/FreezeStateTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxCourse.h','Private/Tests/GreyboxCourseTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GreyboxCareerAccess.h','Private/Tests/GreyboxCareerAccessTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/WorldDriveTuning.h','Private/Tests/WorldDriveTuningTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/MireCombatRules.h','Private/Tests/MireCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/CollisionDamageRules.h','Private/Tests/CollisionDamageRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/VolcanicHeatRules.h','Private/Tests/VolcanicHeatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/MagmaCombatRules.h','Private/Tests/MagmaCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/HydroCombatRules.h','Private/Tests/HydroCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/AeolusWindRules.h','Private/Tests/AeolusWindRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/GaleCombatRules.h','Private/Tests/GaleCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/CorrosiaRules.h','Private/Tests/CorrosiaRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/AcidCombatRules.h','Private/Tests/AcidCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/BaryonGravityRules.h','Private/Tests/BaryonGravityRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/TitanCombatRules.h','Private/Tests/TitanCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/MyceliaRules.h','Private/Tests/MyceliaRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/SporeCombatRules.h','Private/Tests/SporeCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/RubiconRules.h','Private/Tests/RubiconRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/CanyonCombatRules.h','Private/Tests/CanyonCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/SeleneRules.h','Private/Tests/SeleneRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/ZeroGCombatRules.h','Private/Tests/ZeroGCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/AethelgardRules.h','Private/Tests/AethelgardRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

for p in ('Public/NeonCombatRules.h','Private/Tests/NeonCombatRulesTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Private/Tests/CareerCompletionTest.cpp').is_file()

for p in ('Public/CombatDispatch.h','Private/Tests/CombatDispatchTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

assert (root / 'Source/RagingRacer/Private/Tests/CareerBackupJournalTest.cpp').is_file()

for p in ('Public/GreyboxHUDLayout.h','Private/Tests/GreyboxHUDLayoutTest.cpp'):
    assert (root / 'Source/RagingRacer' / p).is_file(), p

# Structural guardrails, not a C++ compiler or Unreal Header Tool.
module = root / "Source/RagingRacer"
headers = {p.name for p in module.rglob("*.h")}
for p in module.rglob("*.h"):
    includes = re.findall(r'^\s*#include\s+"([^"]+)"', p.read_text(), re.M)
    generated = [x for x in includes if x.endswith(".generated.h")]
    if generated:
        assert generated == [p.stem + ".generated.h"], (p, generated)
        assert includes[-1] == generated[0], (p, "generated header must be last")
for p in list(module.rglob("*.cpp")) + list(module.rglob("*.h")):
    for name in re.findall(r'^\s*#include\s+"([^"]+)"', p.read_text(), re.M):
        if name.endswith(".generated.h") or "/" in name:
            continue
        # CoreMinimal and engine headers are supplied by the installed engine.
        if name.startswith(("Greybox","Career","PendingRace","Vehicle","Race","RacerPawn","CombatDispatch","ArcadeDrive","WorldDrive")):
            assert name in headers, (p, name)
print("PASS: local include identities and generated-header ordering (source only)")

assert (root / 'tools/Test-Editor.ps1').is_file()

# Verify all 72 approved numeric driver values, not just row count.
canonical = json.loads((root / "Reference/Godot/data/drivers.json").read_text())["drivers"]
driver_header = (module / "Public/DriverCatalog.h").read_text()
rows = re.findall(r'\{TEXT\("(D\d\d)"\),TEXT\("(V\d\d)"\),TEXT\("(P\d\d)"\),([-\d,]+)\}', driver_header)
keys = ("acceleration","top_speed","handling","offense","weapon_strength","defense")
assert len(rows) == len(canonical) == 12
for row, expected in zip(rows, canonical):
    assert row[:3] == (expected["id"],expected["signature_vehicle"],expected["home_world"])
    assert list(map(int,row[3].split(","))) == [expected["bonuses_percent"][k] for k in keys]
print("PASS: all 72 canonical driver percentages and identities (source only)")

assert (module / 'Private/Tests/DriverCombatTest.cpp').is_file()

assert (module / 'Public/DriverSelection.h').is_file()
assert (module / 'Private/Tests/DriverSelectionTest.cpp').is_file()

assert (module / 'Public/DriverTactics.h').is_file()
assert (module / 'Private/Tests/DriverTacticsTest.cpp').is_file()

assert (module / 'Public/RivalPickupPolicy.h').is_file()
assert (module / 'Private/Tests/RivalPickupPolicyTest.cpp').is_file()

assert (module / 'Public/RivalPassingPolicy.h').is_file()
assert (module / 'Private/Tests/RivalPassingPolicyTest.cpp').is_file()

assert (module / 'Public/RivalRaceStrategy.h').is_file()
assert (module / 'Private/Tests/RivalRaceStrategyTest.cpp').is_file()

assert (module / 'Public/GreyboxSectorProgress.h').is_file()
assert (module / 'Private/Tests/GreyboxSectorProgressTest.cpp').is_file()

assert (module / 'Public/RivalDefensePolicy.h').is_file()
assert (module / 'Private/Tests/RivalDefensePolicyTest.cpp').is_file()

assert (module / 'Private/Tests/RivalPlanningTest.cpp').is_file()

assert (module / 'Public/RivalRouteRecovery.h').is_file()
assert (module / 'Private/Tests/RivalRouteRecoveryTest.cpp').is_file()

assert (module / 'Public/TrackCenterline.h').is_file()
assert (module / 'Private/Tests/TrackCenterlineTest.cpp').is_file()

assert (module / 'Public/TrackDefinition.h').is_file()
assert (module / 'Private/Tests/TrackDefinitionTest.cpp').is_file()

assert (module / 'Public/TrackRoadGeometry.h').is_file()
assert (module / 'Private/Tests/TrackRoadGeometryTest.cpp').is_file()

assert (module / 'Public/DesertPrototype.h').is_file()
assert (module / 'Private/Tests/DesertPrototypeTest.cpp').is_file()

assert (module / 'Public/DefinedRouteRecovery.h').is_file()
assert (module / 'Private/Tests/DefinedRouteRecoveryTest.cpp').is_file()

assert (module / 'Public/DefinedTrackTactics.h').is_file()
assert (module / 'Private/Tests/DefinedTrackTacticsTest.cpp').is_file()

assert (module / 'Private/Tests/TrackWidthParityTest.cpp').is_file()

assert (module / 'Public/DefinedPickupLayout.h').is_file()
assert (module / 'Private/Tests/DefinedPickupLayoutTest.cpp').is_file()

assert (module / 'Public/DefinedWorldCatalog.h').is_file()
assert (module / 'Private/Tests/DefinedWorldCatalogTest.cpp').is_file()

assert (module / 'Public/DefinedEnvironmentZones.h').is_file()
assert (module / 'Private/Tests/DefinedEnvironmentZonesTest.cpp').is_file()

assert (module / 'Public/DefinedSurfaceTuning.h').is_file()
assert (module / 'Private/Tests/DefinedSurfaceTuningTest.cpp').is_file()

assert (module / 'Private/Tests/BogPrototypeTest.cpp').is_file()
