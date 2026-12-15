#include "TrackRoadGeometry.h"
#include "GreyboxCourse.h"
#if WITH_DEV_AUTOMATION_TESTS
#include "Misc/AutomationTest.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FTrackRoadGeometryTest,"RagingRacer.Track.RoadGeometry",EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FTrackRoadGeometryTest::RunTest(const FString& Parameters)
{
    using namespace RagingRacer;
    for(int32 I=1;I<=12;++I)
    {
        FGreyboxCourse C;
        if(!FGreyboxCourse::Resolve(FString::Printf(TEXT("P%02d"),I),C))return false;
        FTrackRoadPlan P;
        if(!TestTrue(TEXT("Rectangular road"),BuildTrackRoadPlan(C.MakeTrackDefinition(),P)))return false;
        TestEqual(TEXT("Eight road triangles"),P.Triangles.Num(),24);
        TestEqual(TEXT("Closed edges"),P.LeftEdge.Num(),4);
        for(const auto& V:P.Vertices)TestEqual(TEXT("Deck height"),V.Z,0.0);
    }
    FTrackDefinition D;
    TestTrue(TEXT("Diagonal track"),D.Initialize({FVector(0,0,120),FVector(4000,0,120),FVector(6000,2000,120),FVector(4000,4000,120),FVector(0,4000,120)},
        {650,450,700,600,650},{1000,5000,9000,13000}));
    FTrackRoadPlan P;
    TestTrue(TEXT("Diagonal road plan"),BuildTrackRoadPlan(D,P));
    TestEqual(TEXT("Ten triangles"),P.Triangles.Num(),30);
    FTrackDefinition Bad;
    TestTrue(TEXT("Crossing input"),Bad.Initialize({FVector(0,0,120),FVector(4000,4000,120),FVector(0,4000,120),FVector(4000,0,120)},
        {500,500,500,500},{1000,5000}));
    TestFalse(TEXT("Reject crossing road"),BuildTrackRoadPlan(Bad,P));
    return true;
}
#endif
