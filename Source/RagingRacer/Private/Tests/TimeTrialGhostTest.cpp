#include "TimeTrialGhost.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTimeTrialGhostTest,"RagingRacer.Race.TimeTrialGhost",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTimeTrialGhostTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto Id=FGuid::NewGuid();
    FRaceDirectorState Race;
    const FTrialKey Key{2,4,0,1};
    const TArray<FRaceGateGeometry> Gates={FRaceGateGeometry{},{{1000.,0.,0.}}};
    FTimeTrialGhost Ghost;
    Ghost.Begin(Key);
    if(!TestTrue(TEXT("Solo race"),Race.Begin({Id},Id,2,2,0.)))return false;
    const auto Move=[&](double X,double Seconds)
    {
        const FRacerMotion Motion{Id,{X-10.,0.,0.},{X+10.,0.,0.},true,true};
        TestTrue(TEXT("Motion"),FRaceMotionBatch::Advance(Race,Gates,{Motion},Seconds));
        Ghost.Observe(Race,Motion,Gates[0]);
    };
    Move(1000.,.5);
    Move(0.,.2);
    Move(1000.,1.4);
    TestTrue(TEXT("No incomplete lap"),Ghost.ReferenceTime()==0.);
    Move(0.,1.0);
    TestTrue(TEXT("Only racing time"),FMath::IsNearlyEqual(Ghost.ReferenceTime(),2.,1.e-6));
    FVector At;
    TestTrue(TEXT("Exact crossing"),Ghost.Project(Race.Find(Id)->LapStartedAt,At)&&At.IsNearlyZero());
    Move(1000.,.4);
    double Delta=0.;
    TestTrue(TEXT("Compare against first lap"),Ghost.GetLastDelta(Delta)&&FMath::IsNearlyEqual(Delta,-.1,1.e-6));
    Move(0.,.8);
    TestTrue(TEXT("Faster reference"),Ghost.ImprovedOnLap()==2&&FMath::IsNearlyEqual(Ghost.ReferenceTime(),1.3,1.e-6));
    TestFalse(TEXT("No ghost after finish"),Ghost.Project(Race.GetElapsed(),At));
    Ghost.Begin(Key);
    TestTrue(TEXT("Keep for retry"),Ghost.BestAtStart()>0.&&Ghost.ImprovedOnLap()==0);
    Ghost.Begin({2,4,1,1});
    TestTrue(TEXT("Reject a different driver"),Ghost.ReferenceTime()==0.);
    return true;
}
#endif
