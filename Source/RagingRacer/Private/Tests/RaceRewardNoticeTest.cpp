#include "RaceRewardNotice.h"
#include "RaceLedger.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceRewardNoticeTest,"RagingRacer.Career.RewardNotice",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceRewardNoticeTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FRaceLedger Ledger;
    const auto Race=FGuid::NewGuid(),Player=FGuid::NewGuid(),Rival=FGuid::NewGuid(),Pickup=FGuid::NewGuid();
    TestTrue(TEXT("Begin"),Ledger.Begin(Race,Player,ERaceMode::Career));
    TestTrue(TEXT("Empty summary valid"),Ledger.GetSummary().IsConsistent());
    TestTrue(TEXT("Destruction"),Ledger.RecordDestruction(Race,Player,Rival,1,20));
    TestFalse(TEXT("Duplicate"),Ledger.RecordDestruction(Race,Player,Rival,1,20));
    TestTrue(TEXT("Pickup"),Ledger.RecordValuePickup(Race,Player,Pickup,15));
    const auto Summary=Ledger.GetSummary();
    TestTrue(TEXT("Exact summary"),Summary.IsConsistent()&&Summary.Destructions==1&&Summary.Pickups==1&&Summary.Total==35);
    FRaceReward Reward;
    TestTrue(TEXT("Finish"),Ledger.Finish(Race,2,Reward));
    TestEqual(TEXT("Summary retained after finish"),Ledger.GetSummary().Total,int64(35));
    FRaceRewardNotice Feed;
    TestTrue(TEXT("Confirmed destruction"),Feed.Record(ERewardNoticeKind::Destruction,0,20,1.));
    TestFalse(TEXT("No duplicate zero delta"),Feed.Record(ERewardNoticeKind::Destruction,20,20,1.1));
    TestTrue(TEXT("Confirmed pickup"),Feed.Record(ERewardNoticeKind::ValuePickup,20,35,1.25));
    TestTrue(TEXT("Second destruction"),Feed.Record(ERewardNoticeKind::Destruction,35,55,1.5));
    TestEqual(TEXT("Grouped destruction"),Feed.Read(1.5).Destruction,int64(40));
    TestEqual(TEXT("Independent pickup"),Feed.Read(1.5).Pickup,int64(15));
    TestEqual(TEXT("Pickup expires separately"),Feed.Read(3.125).Pickup,int64(0));
    TestFalse(TEXT("All expired"),Feed.Read(3.5).Visible());
    Feed.Reset();
    TestFalse(TEXT("Reset"),Feed.Read(1.5).Visible());
    return true;
}
#endif
