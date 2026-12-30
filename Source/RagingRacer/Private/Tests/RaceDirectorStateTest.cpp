#include "RaceDirectorState.h"
#include "RaceHUDPresentation.h"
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
    TestTrue(TEXT("New lap-gap race"),D.Begin({Player,Rival},Player,3,3,0));
    TestTrue(TEXT("Empty progress before first start"),ReadLapGateProgress(D,D.Find(Player)).Completed==0);
    int32 Gap=99;
    TestFalse(TEXT("No gap before either start"),D.ReadPlayerLapGap(Rival,Gap));
    for(int32 Gate:{0,1,2,0})
    {
        TestTrue(TEXT("Player progress"),D.Cross(Player,Gate,true,true));
        TestTrue(TEXT("Lap sector bar matches accepted gate"),ReadLapGateProgress(D,D.Find(Player)).Completed==Gate);
    }
    TestFalse(TEXT("Unstarted rival is not treated as lapped"),D.ReadPlayerLapGap(Rival,Gap));
    TestTrue(TEXT("Rival starts"),D.Cross(Rival,0,true,true));
    TestTrue(TEXT("One full lap behind"),D.ReadPlayerLapGap(Rival,Gap)&&Gap==1);
    TestEqual(TEXT("Lap gap label"),PlayerIntervalLabel(D,Rival),FString(TEXT("+1L")));
    TestTrue(TEXT("Rival closes within one lap"),D.Cross(Rival,1,true,true));
    TestFalse(TEXT("No full lap gap"),D.ReadPlayerLapGap(Rival,Gap));
    TestEqual(TEXT("Time label restored"),PlayerIntervalLabel(D,Rival),FString(TEXT("0.00")));
    D.Abort();
    TestFalse(TEXT("Abort hides lap gap"),D.ReadPlayerLapGap(Rival,Gap));
    return true;
}
#endif
