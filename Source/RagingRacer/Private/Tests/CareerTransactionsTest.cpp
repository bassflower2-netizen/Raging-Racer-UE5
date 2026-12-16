#include "CareerTransactions.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCareerTransactionsTest, "RagingRacer.Career.Transactions", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FCareerTransactionsTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const FString Dir = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), FGuid::NewGuid().ToString());
    const FString Path = FPaths::Combine(Dir, TEXT("career.bin"));
    FCareerTransactions Owner(Path), Stale(Path);
    if (!TestTrue(TEXT("Create"), Owner.CreateNew() == ESaveStatus::Valid))
    {
        IFileManager::Get().DeleteDirectory(*Dir, false, true);
        return false;
    }
    TestTrue(TEXT("Second reader"), Stale.Load() == ESaveStatus::Valid);
    const auto Player = FGuid::NewGuid();
    FCareerRaceSession Race;
    TestTrue(TEXT("Start"), Race.Begin(Owner.GetProgress(), TEXT("P01"), TEXT("V01"), Player));
    TestTrue(TEXT("Capture initial pickup"),Race.RecordValuePickup(Race.GetRaceId(), Player, FGuid::NewGuid(), 100));
    TestTrue(TEXT("Persist finish"), Owner.FinishRace(Race, Race.GetRaceId(), 1,{1,63000,20000}) == ESaveStatus::Valid);
    TestEqual(TEXT("Credits"), Owner.GetProgress().GetCredits(), int64(100));
    TestTrue(TEXT("Persist upgrade"), Owner.PurchaseUpgrade(TEXT("P01"), TEXT("V01"), EUpgradeCategory::Engine) == ESaveStatus::Valid);
    TestEqual(TEXT("Debit"), Owner.GetProgress().GetCredits(), int64(60));
    FCareerRaceSession StaleRace;
    StaleRace.Begin(Stale.GetProgress(), TEXT("P01"), TEXT("V01"), Player);
    const auto Target=FGuid::NewGuid();
    TestTrue(TEXT("Capture stale race destruction"),StaleRace.RecordDestruction(StaleRace.GetRaceId(),Player,Target,1,20));
    TestFalse(TEXT("Reject duplicate destruction"),StaleRace.RecordDestruction(StaleRace.GetRaceId(),Player,Target,1,20));
    FRecordedRaceTiming Timing{1,62000,19000};
    TestTrue(TEXT("Capture retry split"),MakeSavedLapSplits(42,{6.,13.,19.},19000,Timing.Split));
    TestTrue(TEXT("Stale finish rejected"), Stale.FinishRace(StaleRace, StaleRace.GetRaceId(), 1,Timing) == ESaveStatus::Conflict);
    TestFalse(TEXT("Blocked until reload"), Stale.IsReady());
    TestEqual(TEXT("Failed write does not publish"), Stale.GetProgress().GetCredits(), int64(0));
    TestTrue(TEXT("Explicit reload"), Stale.Load() == ESaveStatus::Valid);
    TestEqual(TEXT("Reload replays staged credits"), Stale.GetProgress().GetCredits(), int64(80));
    const auto Replayed=Stale.GetProgress().GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Replay captures both races"),Replayed.CapturedRaces==2&&Replayed.Destructions==1&&
        Replayed.DestructionCredits==20&&Replayed.Pickups==1&&Replayed.PickupCredits==100);
    TestTrue(TEXT("Pending result retained"), Stale.HasPendingFinish());
    TestFalse(TEXT("Reload alone cannot unblock pending result"), Stale.IsReady());
    TestFalse(TEXT("Late event blocked"), StaleRace.RecordValuePickup(StaleRace.GetRaceId(), Player, FGuid::NewGuid(), 15));
    // Caller-side abort must not erase the internally retained confirmed finish.
    StaleRace.Abort();
    TestTrue(TEXT("Explicit retry from sealed copy"), Stale.RetryPendingFinish(StaleRace) == ESaveStatus::Valid);
    TestTrue(TEXT("Ready after retry"), Stale.IsReady());
    TestEqual(TEXT("Retry adds points once"), Stale.GetProgress().GetPoints(TEXT("P01")), int64(20));
    TestEqual(TEXT("Retry records exactly once"),Stale.GetProgress().GetTrackRecords(TEXT("P01")).Finishes,2);
    TestEqual(TEXT("Retry retains best lap"),Stale.GetProgress().GetTrackRecords(TEXT("P01")).BestLapMs,19000);
    TestTrue(TEXT("Retry retains split"),Stale.GetProgress().GetTrackRecords(TEXT("P01")).Split.Equals(Timing.Split));
    const auto Retried=Stale.GetProgress().GetCombatRecords(TEXT("P01"));
    TestTrue(TEXT("Retry does not recount"),Retried.CapturedRaces==2&&Retried.Destructions==1&&Retried.Pickups==1);
    TestEqual(TEXT("Retry preserves balance"),Stale.GetProgress().GetCredits(),int64(80));
    FCareerTransactions Reopened(Path);
    TestTrue(TEXT("Reopen after retry"),Reopened.Load()==ESaveStatus::Valid);
    TestEqual(TEXT("Persisted combat captures"),Reopened.GetProgress().GetCombatRecords(TEXT("P01")).CapturedRaces,2);
    TestTrue(TEXT("Repeat retry blocked"), Stale.RetryPendingFinish(StaleRace) == ESaveStatus::Conflict);
    TestTrue(TEXT("Duplicate finish rejected"), Owner.FinishRace(Race, Race.GetRaceId(), 1) == ESaveStatus::Invalid);
    IFileManager::Get().DeleteDirectory(*Dir, false, true);
    return true;
}
#endif
