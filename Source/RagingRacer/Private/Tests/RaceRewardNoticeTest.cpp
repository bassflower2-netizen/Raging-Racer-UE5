#include "RaceRewardNotice.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceRewardNoticeTest,"RagingRacer.Career.RewardNotice",EAutomationTestFlags::EditorContext|EAutomationTestFlags::EngineFilter)
bool FRaceRewardNoticeTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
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
