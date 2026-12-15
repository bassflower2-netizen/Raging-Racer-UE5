#include "RaceDirectorState.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceDirectorStateTest, "RagingRacer.Race.Director", EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceDirectorStateTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Player = FGuid::NewGuid(), Rival = FGuid::NewGuid();
    FRaceDirectorState D;
    TestFalse(TEXT("Duplicate grid"), D.Begin({Player,Player},Player,2,1,3));
    TestTrue(TEXT("Begin"), D.Begin({Player,Rival},Player,2,1,3));
    TestFalse(TEXT("Countdown rejects gates"), D.Cross(Player,0,true,true));
    D.Advance(3.5);
    TestTrue(TEXT("Running"), D.GetPhase() == ERacePhase::Running);
    TestEqual(TEXT("Countdown overshoot"), D.GetElapsed(), 0.5);
    TestEqual(TEXT("Grid tie"), D.GetRank(Player), 1);
    TestTrue(TEXT("Rival start"), D.Cross(Rival,0,true,true));
    TestEqual(TEXT("Rival leads"), D.GetRank(Rival), 1);
    TestTrue(TEXT("Rival checkpoint"), D.Cross(Rival,1,true,true));
    TestTrue(TEXT("Rival finish"), D.Cross(Rival,0,true,true));
    TestTrue(TEXT("Player still racing"), D.GetPhase() == ERacePhase::Running);
    D.Advance(1.0);
    TestTrue(TEXT("Player start"), D.Cross(Player,0,true,true));
    TestFalse(TEXT("Offline gate"), D.Cross(Player,1,true,false));
    TestTrue(TEXT("Player checkpoint"), D.Cross(Player,1,true,true));
    TestTrue(TEXT("Player finish"), D.Cross(Player,0,true,true));
    TestEqual(TEXT("Player rank"), D.GetRank(Player), 2);
    TestTrue(TEXT("Finished"), D.GetPhase() == ERacePhase::Finished);
    D.Advance(10);
    TestEqual(TEXT("Frozen clock"), D.GetElapsed(), 1.5);
    TestFalse(TEXT("Finished rejects gates"), D.Cross(Player,1,true,true));
    TestTrue(TEXT("Restart"), D.Begin({Player,Rival},Player,2,1,0));
    D.Abort();
    TestTrue(TEXT("Aborted"), D.GetPhase() == ERacePhase::Aborted);
    return true;
}
#endif
