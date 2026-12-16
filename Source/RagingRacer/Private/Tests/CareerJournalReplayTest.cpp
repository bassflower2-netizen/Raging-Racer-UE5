#include "CareerTransactions.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerJournalReplayTest, "RagingRacer.Career.JournalReplay", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerJournalReplayTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerTransactions Initial(Path);
    if (!TestTrue(TEXT("Create"), Initial.CreateNew() == ESaveStatus::Valid))
    {
        IFileManager::Get().DeleteDirectory(*Dir, false, true);
        return false;
    }
    FPendingRaceRecord R;
    R.Race = FGuid::NewGuid();
    R.Profile = Initial.GetProgress().GetProfileId();
    R.World = TEXT("P01"); R.Vehicle = TEXT("V01"); R.Rank = 2; R.Credits = 35; R.Timing={2,61500,20000};
    TestTrue(TEXT("Capture journal split"),MakeSavedLapSplits(42,{7.,13.,20.},20000,R.Timing.Split));
    R.bHasRewardSummary=true;
    R.RewardSummary={1,20,1,15,35};
    FPendingRaceStore Journal(Path);
    TestTrue(TEXT("Stage before simulated restart"), Journal.Stage(R) == ESaveStatus::Valid);
    FCareerTransactions Restarted(Path);
    TestTrue(TEXT("Replay on load"), Restarted.Load() == ESaveStatus::Valid);
    TestEqual(TEXT("Credits"), Restarted.GetProgress().GetCredits(), int64(35));
    TestEqual(TEXT("Points"), Restarted.GetProgress().GetPoints(TEXT("P01")), int64(9));
    TestEqual(TEXT("Timing replayed"),Restarted.GetProgress().GetTrackRecords(TEXT("P01")).BestRaceMs,61500);
    TestTrue(TEXT("Split replayed"),Restarted.GetProgress().GetTrackRecords(TEXT("P01")).Split.Equals(R.Timing.Split));
    const auto Combat=Restarted.GetProgress().GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Combat replayed"),Combat.CapturedRaces==1&&Combat.Destructions==1&&Combat.Pickups==1);
    TestTrue(TEXT("Journal cleared"), Journal.Load(R) == ESaveStatus::Missing);
    TestTrue(TEXT("Simulate interrupted cleanup"), Journal.Stage(R) == ESaveStatus::Valid);
    TestTrue(TEXT("Reload already settled"), Restarted.Load() == ESaveStatus::Valid);
    TestEqual(TEXT("No duplicate credits"), Restarted.GetProgress().GetCredits(), int64(35));
    TestEqual(TEXT("No duplicate records"),Restarted.GetProgress().GetTrackRecords(TEXT("P01")).Finishes,1);
    TestEqual(TEXT("No duplicate combat"),Restarted.GetProgress().GetCombatRecords(TEXT("P01")).CapturedRaces,1);
    TestEqual(TEXT("No duplicate source credits"),Restarted.GetProgress().GetCombatRecords(TEXT("P01")).DestructionCredits,int64(20));
    R.Race = FGuid::NewGuid(); R.Profile = FGuid::NewGuid();
    TestTrue(TEXT("Foreign journal fixture"), Journal.Stage(R) == ESaveStatus::Valid);
    TestTrue(TEXT("Foreign profile rejected"), Restarted.Load() == ESaveStatus::Conflict);
    TestFalse(TEXT("Blocked"), Restarted.IsReady());
    IFileManager::Get().DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
