#include "CareerProgress.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerSnapshotTest, "RagingRacer.Career.Snapshot", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerSnapshotTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FCareerProgress Original;
    const auto Race = FGuid::NewGuid();
    Original.Settle(Race, TEXT("P01"), {100,10});
    Original.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine);
    const auto Snapshot = Original.ExportSnapshot();
    FCareerProgress Restored;
    TestTrue(TEXT("Restore"), Restored.ImportSnapshot(Snapshot));
    TestTrue(TEXT("Identity restored"), Restored.GetProfileId() == Original.GetProfileId());
    TestEqual(TEXT("Credits restored"), Restored.GetCredits(), int64(60));
    TestEqual(TEXT("Upgrade restored"), int32(Restored.GetUpgrades(TEXT("V01")).GetLevel(EUpgradeCategory::Engine)), 1);
    TestFalse(TEXT("Duplicate race remains blocked"), Restored.Settle(Race, TEXT("P01"), {100,10}));
    auto Bad = Snapshot;
    Bad.Credits = -1;
    TestFalse(TEXT("Negative balance rejected"), Restored.ImportSnapshot(Bad));
    Bad = Snapshot;
    Bad.SchemaVersion = 99;
    TestFalse(TEXT("Unknown schema rejected"), Restored.ImportSnapshot(Bad));
    Bad = Snapshot;
    Bad.OwnedVehicles.Add(TEXT("V03"));
    TestFalse(TEXT("Locked ownership rejected"), Restored.ImportSnapshot(Bad));
    Bad = Snapshot;
    Bad.SchemaVersion = 4;
    Bad.InstalledUpgrades.FindOrAdd(TEXT("V01")).Levels[0] = 2;
    TestFalse(TEXT("Legacy schema rejects higher level"), Restored.ImportSnapshot(Bad));
    Bad = Snapshot;
    Bad.InstalledUpgrades.FindOrAdd(TEXT("V01")).Levels[0] = MaxUpgradeLevel+1;
    TestFalse(TEXT("Unsupported upgrade rejected"), Restored.ImportSnapshot(Bad));
    TestEqual(TEXT("Failed import preserves balance"), Restored.GetCredits(), int64(60));
    TestTrue(TEXT("Failed import preserves identity"), Restored.GetProfileId() == Original.GetProfileId());
    return true;
}
#endif
