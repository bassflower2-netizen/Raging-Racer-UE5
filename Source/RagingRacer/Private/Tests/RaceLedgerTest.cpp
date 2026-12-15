#include "RaceLedger.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceLedgerTest, "RagingRacer.Career.Ledger", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceLedgerTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Race = FGuid::NewGuid(), Player = FGuid::NewGuid(), Enemy = FGuid::NewGuid(), Pickup = FGuid::NewGuid();
    FRaceLedger Ledger;
    FRaceReward Reward;
    TestTrue(TEXT("Begin"), Ledger.Begin(Race, Player, ERaceMode::Career));
    TestFalse(TEXT("Self kill rejected"), Ledger.RecordDestruction(Race, Player, Player, 1, 20));
    TestFalse(TEXT("Environment rejected"), Ledger.RecordDestruction(Race, FGuid(), Enemy, 1, 20));
    TestFalse(TEXT("Wrong race rejected"), Ledger.RecordDestruction(FGuid::NewGuid(), Player, Enemy, 1, 20));
    TestTrue(TEXT("First life"), Ledger.RecordDestruction(Race, Player, Enemy, 1, 20));
    TestFalse(TEXT("Duplicate life"), Ledger.RecordDestruction(Race, Player, Enemy, 1, 20));
    TestTrue(TEXT("Second life"), Ledger.RecordDestruction(Race, Player, Enemy, 2, 20));
    TestTrue(TEXT("Value pickup"), Ledger.RecordValuePickup(Race, Player, Pickup, 15));
    TestFalse(TEXT("Duplicate pickup"), Ledger.RecordValuePickup(Race, Player, Pickup, 15));
    TestEqual(TEXT("Credits separate from rank"), Ledger.GetCredits(), int64(55));
    TestTrue(TEXT("Finish"), Ledger.Finish(Race, 2, Reward));
    TestEqual(TEXT("Credits"), Reward.Credits, int64(55));
    TestEqual(TEXT("Points"), Reward.CareerPoints, 9);
    TestFalse(TEXT("No double settlement"), Ledger.Finish(Race, 1, Reward));
    TestEqual(TEXT("No duplicate credits"), Reward.Credits, int64(0));
    TestFalse(TEXT("No reopen"), Ledger.Begin(Race, Player, ERaceMode::Career));
    FRaceLedger Dev;
    Dev.Begin(Race, Player, ERaceMode::Development);
    Dev.RecordValuePickup(Race, Player, Pickup, 15);
    Dev.Finish(Race, 1, Reward);
    TestEqual(TEXT("Development credits not career"), Reward.Credits, int64(0));
    TestEqual(TEXT("Development points not career"), Reward.CareerPoints, 0);
    FRaceLedger Aborted;
    Aborted.Begin(Race, Player, ERaceMode::Career);
    Aborted.Abort();
    TestFalse(TEXT("Aborted race cannot settle"), Aborted.Finish(Race, 1, Reward));
    return true;
}
#endif
