#include "DefinedRouteRecovery.h"
#include "DesertPrototype.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FDefinedRouteRecoveryTest,"RagingRacer.AI.DefinedRouteRecovery",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FDefinedRouteRecoveryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    const auto D=MakeDesertPrototype();
    FTrackRoadPlan Road;
    if(!TestTrue(TEXT("Road plan"),BuildTrackRoadPlan(D,Road)))return false;
    FVector Aim;
    bool Recovery=false;
    TestTrue(TEXT("Grid aim"),ResolveDefinedRoute(D,Road,0,0,FVector(1600,0,120),1000,false,Aim,Recovery));
    TestFalse(TEXT("Normal route"),Recovery);
    TestTrue(TEXT("Missed gate returns"),ResolveDefinedRoute(D,Road,0,0,FVector(3000,0,120),500,false,Aim,Recovery));
    TestTrue(TEXT("Recovery flag and backward target"),Recovery&&Aim.X<3000);
    TestTrue(TEXT("Target on deck"),IsInsideRoad(Road,Aim,150));
    TestFalse(TEXT("Interior rejected"),IsInsideRoad(Road,FVector(5000,5000,120),0));
    TestFalse(TEXT("Interior recovery refused"),ResolveDefinedRoute(D,Road,0,0,FVector(5000,5000,120),500,false,Aim,Recovery));
    double W=0;
    FVector P,F,Expected;
    for(int64 Progress:{int64(0),int64(D.GetGateCount())})
    {
        const double Gate=D.GetGateDistances()[0]+(Progress==0?0.:D.GetLength());
        D.Sample(Gate-.5,P,F,W);
        TestTrue(TEXT("Near gate route"),ResolveDefinedRoute(D,Road,0,Progress,P,1200.,false,Aim,Recovery));
        D.Sample(Gate+300.,Expected,F,W);
        TestTrue(TEXT("Valid approach proceeds"),!Recovery&&FVector::Dist2D(Aim,Expected)<.01);
        D.Sample(Gate-450.,Expected,F,W);
        for(double PlaneOffset:{0.,.5})
        {
            D.Sample(Gate+PlaneOffset,P,F,W);
            TestTrue(TEXT("Unconfirmed plane reapproach"),ResolveDefinedRoute(D,Road,0,Progress,P,1200.,false,Aim,Recovery));
            TestTrue(TEXT("Correct recovery side"),Recovery&&FVector::Dist2D(Aim,Expected)<.01);
            TestTrue(TEXT("Retain recovery"),ResolveDefinedRoute(D,Road,0,Progress,P,1200.,true,Aim,Recovery));
            TestTrue(TEXT("Same approach side"),Recovery&&FVector::Dist2D(Aim,Expected)<.01);
        }
        D.Sample(Gate-450.,P,F,W);
        TestTrue(TEXT("Resume after recovery"),ResolveDefinedRoute(D,Road,0,Progress,P,500.,true,Aim,Recovery));
        TestFalse(TEXT("Recovery released"),Recovery);
    }
    // Failed route resolution must not publish half of a new AI state.
    D.Sample(D.GetGateDistances()[0]+.5,P,F,W);
    FTrackRoadPlan EmptyRoad;
    const FVector PreviousAim(123,456,789);
    Aim=PreviousAim;
    Recovery=false;
    TestFalse(TEXT("No clear chord"),ResolveDefinedRoute(D,EmptyRoad,0,0,P,500.,false,Aim,Recovery));
    TestTrue(TEXT("Failed route preserves aim"),FVector::Dist2D(Aim,PreviousAim)<.01);
    TestFalse(TEXT("Failed route preserves recovery state"),Recovery);
    return true;
}
#endif
