#include "TrackRoadGeometry.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTrackWidthParityTest,"RagingRacer.Track.WidthParity",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTrackWidthParityTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    FTrackDefinition D;
    TestTrue(TEXT("Variable width circuit"),D.Initialize({FVector(0,0,120),FVector(6000,0,120),FVector(6000,6000,120),FVector(0,6000,120)},
        {900,400,900,400},{3000,9000,15000,21000}));
    FTrackRoadPlan P;
    if(!TestTrue(TEXT("Valid geometry"),BuildTrackRoadPlan(D,P)))return false;
    const auto Gates=D.Gates();
    if(!TestEqual(TEXT("All gates"),Gates.Num(),4))return false;
    for(const auto& G:Gates)
    {
        TestTrue(TEXT("Conservative width"),G.HalfWidth<=350.001);
        const FVector R=FVector::CrossProduct(FVector::UpVector,G.Forward);
        TestTrue(TEXT("Left gate end on deck"),IsInsideRoad(P,G.Center-R*G.HalfWidth,0));
        TestTrue(TEXT("Right gate end on deck"),IsInsideRoad(P,G.Center+R*G.HalfWidth,0));
    }
    FTrackDefinition Bad;
    TestTrue(TEXT("Crossed centreline input"),Bad.Initialize({FVector(0,0,120),FVector(6000,6000,120),FVector(0,6000,120),FVector(6000,0,120)},
        {500,500,500,500},{1000,5000}));
    TestFalse(TEXT("Crossed geometry rejected"),BuildTrackRoadPlan(Bad,P));
    for(int32 I=1;I<=12;++I)
    {
        FGreyboxCourse C;
        if(!FGreyboxCourse::Resolve(FString::Printf(TEXT("P%02d"),I),C))return false;
        const auto Legacy=C.Gates();
        TestEqual(TEXT("Legacy count"),Legacy.Num(),4);
        for(const auto& G:Legacy)TestTrue(TEXT("Legacy width unchanged"),FMath::IsNearlyEqual(G.HalfWidth,600.0));
    }
    return true;
}
#endif
