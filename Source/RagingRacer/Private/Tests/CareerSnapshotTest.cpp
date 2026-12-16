#include "CareerProgress.h"
#include "CareerTrackRecords.h"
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
    FCareerTrackRecords Records;
    FRecordedRaceTiming Timing;
    TestTrue(TEXT("Confirmed three-lap timing"),MakeRecordedRaceTiming(2,61.5,TArray<double>{20.,20.5,20.},Timing));
    TestTrue(TEXT("Record valid timing"),Records.Record(Timing));
    TestEqual(TEXT("Best race milliseconds"),Records.BestRaceMs,61500);
    TestEqual(TEXT("Best lap milliseconds"),Records.BestLapMs,20000);
    TestEqual(TEXT("Podium count"),Records.Podiums,1);
    TestEqual(TEXT("No false win"),Records.Wins,0);
    TestFalse(TEXT("Reject incomplete timing"),MakeRecordedRaceTiming(1,40.,TArray<double>{20.,20.},Timing));
    TestFalse(TEXT("Reject invalid result"),Records.Record({1,1,100}));
    TestEqual(TEXT("Invalid result does not mutate count"),Records.Finishes,1);
    int32 Delta=0;
    TestTrue(TEXT("Saved PB comparison"),SavedLapDeltaMs(Records,19.5,Delta));
    TestEqual(TEXT("Half second faster"),Delta,-500);
    auto Next=Records;
    const FRecordedRaceTiming Faster{1,60000,19500};
    TestTrue(TEXT("Record improvement"),Next.Record(Faster));
    const auto Notice=ReadTrackRecordNotice(Records,Next,Faster,true);
    TestTrue(TEXT("Both saved PBs"),Notice.Race&&Notice.Lap&&!Notice.First);
    TestFalse(TEXT("Blocked save has no notice"),ReadTrackRecordNotice(Records,Next,Faster,false).Race);
    FSavedLapSplits Split;
    TestTrue(TEXT("Capture actual lap reference"),MakeSavedLapSplits(1,{5.,11.,19.5},19500,Split));
    int32 SplitDelta=0;
    TestTrue(TEXT("Compatible split"),ReadSavedSplitDelta(Split,1,3,2,10.5,SplitDelta));
    TestEqual(TEXT("Signed split delta"),SplitDelta,-500);
    TestFalse(TEXT("Changed layout rejected"),ReadSavedSplitDelta(Split,2,3,2,10.5,SplitDelta));
    TestFalse(TEXT("Lap time mismatch rejected"),MakeSavedLapSplits(1,{5.,11.,19.5},19499,Split));
    TestEqual(TEXT("Invalid capture preserves reference"),Split.LapMs(),19500);
    FCareerProgress CombatCareer;
    const auto CombatRace=FGuid::NewGuid();
    const FRaceRewardSummary Combat{1,20,1,15,35};
    TestTrue(TEXT("Capture combat"),CombatCareer.Settle(CombatRace,TEXT("P01"),{35,9},{},&Combat));
    TestFalse(TEXT("Duplicate combat"),CombatCareer.Settle(CombatRace,TEXT("P01"),{35,9},{},&Combat));
    TestEqual(TEXT("One captured race"),CombatCareer.GetCombatRecords(TEXT("P01")).CapturedRaces,1);
    TestTrue(TEXT("Legacy-style settlement"),CombatCareer.Settle(FGuid::NewGuid(),TEXT("P01"),{0,0}));
    auto CombatSnapshot=CombatCareer.ExportSnapshot();
    FCareerProgress CombatRestored;
    TestTrue(TEXT("Restore combat"),CombatRestored.ImportSnapshot(CombatSnapshot));
    TestEqual(TEXT("Exact credits"),CombatRestored.GetCombatRecords(TEXT("P01")).DestructionCredits,int64(20));
    const auto Totals=CombatRestored.GetCombatTotals();
    TestTrue(TEXT("Coverage distinguishes captured from older settled"),Totals.Valid&&Totals.Captured==1&&Totals.Settled==2&&Totals.Worlds==1);
    TestEqual(TEXT("Captured earnings"),Totals.Credits,int64(35));
    CombatSnapshot.SchemaVersion=7;
    TestFalse(TEXT("Reject combat fields under legacy schema"),CombatRestored.ImportSnapshot(CombatSnapshot));
    CombatSnapshot.CombatRecords[0]={};
    TestTrue(TEXT("Legacy unknown combat"),CombatRestored.ImportSnapshot(CombatSnapshot));
    TestEqual(TEXT("Unknown history"),CombatRestored.GetCombatRecords(TEXT("P01")).CapturedRaces,0);
    return true;
}
#endif
