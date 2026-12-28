#include "RaceMapReplay.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRaceMapReplayTest,"RagingRacer.UI.MapReplay",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FRaceMapReplayTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FRaceMapReplay Replay;
    FMapReplayFrame Frame,Out;
    for(int32 I=0;I<4;++I){Frame.Cars[I].Rank=I+1;Frame.Cars[I].Lap=1;}
    TestTrue(TEXT("Green"),Replay.Record(Frame,false));
    Frame.Time=.1;
    Frame.Cars[0].Position.X=100.;
    Frame.Cars[1].State=EMapCarState::Offline;
    TestTrue(TEXT("Next sample"),Replay.Record(Frame,false));
    TestFalse(TEXT("Not accessible in live race"),Replay.Sample(.05,Out));
    Frame.Cars[0].State=EMapCarState::Finished;
    Frame.Cars[0].Lap=3;
    Frame.Time=.11;
    TestTrue(TEXT("End between ticks"),Replay.Record(Frame,true));
    TestTrue(TEXT("Continuous XY interpolation"),Replay.Sample(.05,Out)&&FMath::IsNearlyEqual(Out.Cars[0].Position.X,50.,1.e-6));
    TestTrue(TEXT("Status not anticipated"),Out.Cars[1].State==EMapCarState::Racing);
    TestTrue(TEXT("Confirmed finish"),Replay.Sample(.11,Out)&&Out.Cars[0].State==EMapCarState::Finished);
    FMapReplayPlayback Controls;
    Controls.Poll({true},0.,.01);
    Controls.Poll({true},Replay.Duration(),.01);
    TestFalse(TEXT("Holding fire through finish"),Controls.IsOpen());
    Controls.Poll({},Replay.Duration(),.01);
    Controls.Poll({true},Replay.Duration(),.01);
    Controls.Poll({},Replay.Duration(),1.);
    TestTrue(TEXT("Stop on last sample"),Controls.IsOpen()&&Controls.IsPaused()&&Controls.Time()==.11);
    TestTrue(TEXT("Finish is a jump target"),Replay.Jump(0.,true)==Replay.Duration());
    FMapReplayKeys Keys;
    Keys.PreviousMoment=true;
    Controls.Poll(Keys,Replay.Duration(),.01,&Replay);
    TestTrue(TEXT("Jump back to green"),Controls.IsPaused()&&Controls.Time()==0.);
    Replay.Reset();
    TestTrue(TEXT("No stale jumps"),Replay.GetMoments().IsEmpty());
    TestFalse(TEXT("Restart clears tape"),Replay.Ready());
    return true;
}
#endif
