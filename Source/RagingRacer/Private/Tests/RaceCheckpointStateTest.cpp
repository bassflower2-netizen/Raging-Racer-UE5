#include "RaceCheckpointState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceCheckpointStateTest, "RagingRacer.Race.Checkpoints", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceCheckpointStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FRaceCheckpointState S;
    TestFalse(TEXT("Uninitialized"), S.Cross(0,true,true));
    TestFalse(TEXT("Invalid track"), S.Initialize(1,3));
    TestTrue(TEXT("Three-lap fixture"), S.Initialize(4,3));
    TestFalse(TEXT("Reverse"), S.Cross(0,false,true));
    TestFalse(TEXT("Destroyed or disabled"), S.Cross(0,true,false));
    TestFalse(TEXT("Skip start"), S.Cross(2,true,true));
    TestTrue(TEXT("Start"), S.Cross(0,true,true));
    TestEqual(TEXT("Start is not lap"), S.GetCompletedLaps(), 0);
    TestFalse(TEXT("Duplicate start"), S.Cross(0,true,true));
    for (int32 Lap=1; Lap<=3; ++Lap)
    {
        for (int32 Gate=1; Gate<4; ++Gate)
        {
            const auto Before = S.GetProgress();
            TestTrue(TEXT("Ordered gate"), S.Cross(Gate,true,true));
            TestTrue(TEXT("Monotonic progress"), S.GetProgress() > Before);
        }
        TestTrue(TEXT("Complete lap"), S.Cross(0,true,true));
        TestEqual(TEXT("Lap count"), S.GetCompletedLaps(), Lap);
        TestTrue(TEXT("Finish only final lap"), S.IsFinished() == (Lap==3));
    }
    TestFalse(TEXT("No post-finish progress"), S.Cross(1,true,true));
    TestTrue(TEXT("Reset"), S.Initialize(4,3));
    TestEqual(TEXT("Reset progress"), S.GetProgress(), int64(0));
    return true;
}
#endif
